# 虚拟音频设备输出链路（虚拟扬声器）接入示例

本示例演示完整的虚拟扬声器接入流程：创建输出实例 → 请求用户授权 → 上线 → 接收播放数据 → 断开销毁。

> 接口定义见 `native_audio_accessory_output_stream_manager.h` 等；接入流程见 `audio_accessory_output_guide.md`。

## 完整示例

```c
#include "native_audio_accessory_common.h"
#include "native_audio_accessory_manager.h"
#include "native_audio_accessory_output_stream_manager.h"
#include <string.h>

static OH_AudioAccessoryManager *g_manager = NULL;
static OH_AudioAccessory *g_outputAccessory = NULL;

/* ---- 步骤 3：用户授权结果回调 ---- */
static void OnAuthorizationResult(OH_AudioAccessory *accessory, void *userData,
                                   OH_Audio_AccessoryOutputAuthorizationState state)
{
    if (state != OH_AUDIO_ACCESSORY_OUTPUT_AUTHORIZATION_STATE_AUTHORIZED) {
        /* DENIED 或 FAILED：不得调用 Connected；二者均可重新发起 RequestOutputAuthorization */
        return;
    }
    /* 步骤 4：授权通过，上线 */
    OH_AudioAccessoryManager_Connected(g_manager, accessory);
}

/* ---- 步骤 6：读取播放帧（流启动后以 20ms 节奏调用 Read） ---- */

static bool OnStart(OH_AudioAccessory *a, OH_Audio_AccessoryOutputStream *s) { return true; }
static bool OnStop(OH_AudioAccessory *a, OH_Audio_AccessoryOutputStream *s) { return true; }
static bool OnRelease(OH_AudioAccessory *a, OH_Audio_AccessoryOutputStream *s) { return true; }

static bool OnLatency(OH_AudioAccessory *a, OH_Audio_AccessoryOutputStream *s, uint32_t *latency)
{
    *latency = 40;  /* 上报当前时延（ms） */
    return true;
}

static bool OnFramePosition(OH_AudioAccessory *a, OH_Audio_AccessoryOutputStream *s,
                            uint64_t *frames, int64_t *timestamp)
{
    /* 上报累计已呈现帧数与对应的 CLOCK_MONOTONIC 时间戳（ns） */
    *frames = 0;
    *timestamp = 0;
    return true;
}

/* ---- 必选回调（刷新） ---- */
static bool OnFlush(OH_AudioAccessory *a, OH_Audio_AccessoryOutputStream *s) { return true; }

/* ---- 步骤 5：框架打开输出流回调（在此注册所有流回调） ---- */
static bool OnOpenOutputStream(OH_AudioAccessory *accessory,
                               OH_Audio_AccessoryOutputStream *stream,
                               OH_AudioStreamInfo *streamInfo)
{
    /* 必选回调 —— 必须在此注册 */
    OH_Audio_AccessoryOutputStreamManager_RegisterStartCallback(stream, OnStart);
    OH_Audio_AccessoryOutputStreamManager_RegisterStopCallback(stream, OnStop);
    OH_Audio_AccessoryOutputStreamManager_RegisterReleaseCallback(stream, OnRelease);
    OH_Audio_AccessoryOutputStreamManager_RegisterLatencyCallback(stream, OnLatency);
    OH_Audio_AccessoryOutputStreamManager_RegisterFramePositionCallback(stream, OnFramePosition);
    OH_Audio_AccessoryOutputStreamManager_RegisterFlushCallback(stream, OnFlush);
    return true;  /* true 表示接受该流 */
}

/* ---- 主流程 ---- */
int main(void)
{
    /* 步骤 1：获取管理器 */
    OH_AudioManager_GetAccessoryManager(&g_manager);

    /* 步骤 2：创建输出配件实例 */
    OH_AudioAccessoryInfo info;
    memset(&info, 0, sizeof(info));
    info.structSize = sizeof(info);
    info.accessoryName = "VirtualSpeaker";
    info.manufacturer = "Acme";
    info.modelNumber = "VS-1";
    info.macAddress = "00:11:22:33:44:55";
    info.type = AUDIO_ACCESSORY_TYPE_WLAN;  /* Wi-Fi 接入 */
    info.isUnidirectional = false;

    OH_AudioAccessoryCapabilities caps;
    memset(&caps, 0, sizeof(caps));
    caps.structSize = sizeof(caps);
    OH_AudioStreamInfo streamCfg = {48000, CH_LAYOUT_MONO, AUDIOSTREAM_ENCODING_TYPE_RAW, AUDIOSTREAM_SAMPLE_S16LE};  /* 简化示例 */
    caps.streamProperties = &streamCfg;
    caps.streamPropertyCount = 1;

    OH_AudioAccessoryManager_CreateOutput(g_manager, &info, &caps, OnOpenOutputStream, &g_outputAccessory);

    /* 步骤 3：请求用户授权（异步）—— 授权通过后在回调中执行步骤 4 上线 */
    OH_AudioAccessoryManager_RequestOutputAuthorization(g_manager, g_outputAccessory,
                                                        OnAuthorizationResult, NULL);

    /* ... 主线程持续运行，框架在应用播放时调用 OnOpenOutputStream，之后以 Read 读取播放数据 ... */

    /* 步骤 8：断开与销毁（退出前） */
    OH_AudioAccessoryManager_Disconnected(g_manager, g_outputAccessory);
    OH_AudioAccessoryManager_Destroy(g_manager, g_outputAccessory);
    return 0;
}
```

## 关键说明

1. **授权是输出上线的前置条件**：`RequestOutputAuthorization` 异步返回，必须在 `OnAuthorizationResult` 收到 `AUTHORIZED` 后再调用 `Connected`。
2. **流回调只能在 open 回调内注册**：`OnOpenOutputStream` 是注册必选回调的唯一时机，错过将返回 `ILLEGAL_STATE`。
3. **Read 阻塞与节奏**：`Read` 为阻塞接口，每次读取 20ms 数据，配件须以 20ms 节奏调用，阻塞期间等待数据就绪即可。
4. **流句柄由框架管理**：`OnRelease` 返回后流句柄失效，调用方不要释放；一个配件生命周期内输出流可被多次创建与释放。
5. **双向设备**：同时支持输入与输出时，分别调用 `CreateInput` 与 `CreateOutput` 创建两个独立实例，分别授权/连接。

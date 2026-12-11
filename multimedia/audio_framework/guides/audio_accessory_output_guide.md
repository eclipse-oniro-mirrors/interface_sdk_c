# 虚拟音频设备输出链路（虚拟扬声器）接入指导

## 1. 概述

虚拟音频设备输出链路用于将第三方音频设备（如外接扬声器、投屏/分布式音频接收端、车载音频终端等）作为**虚拟扬声器**接入 OpenHarmony 音频框架。接入后，系统应用播放的音频可路由到该虚拟设备，由配件侧接收并最终播放。

输出链路以渲染 sink 的形式接入，包含：
- 数据读取（`Read`，配件以 20ms 节奏从框架读取播放帧）
- 生命周期控制（start/stop/flush）
- 时延与帧位置查询（用于音视频同步）

> 本指南对应输出链路（虚拟扬声器）。输入链路（虚拟麦克风）请参考输入流头文件 `native_audio_accessory_input_stream_manager.h`。双向设备需分别创建输入实例与输出实例。

## 2. 约束与限制

- **权限**：调用 `OH_AudioAccessoryManager_Connected/Disconnected` 需要 `ohos.permission.MANAGE_AUDIO_ACCESSORY`。建议优先接入智慧生活应用以避免直接管理权限。
- **用户授权**：输出配件上线前**必须**先调用 `OH_AudioAccessoryManager_RequestOutputAuthorization` 获得用户授权（`OH_AUDIO_ACCESSORY_OUTPUT_AUTHORIZATION_STATE_AUTHORIZED`），否则 `Connected` 返回 `ILLEGAL_STATE`。该流程为异步非阻塞，结果通过回调返回。
- **注册时机**：所有输出流回调（共 6 个，均为必选）**只能**在 `OH_Audio_Accessory_OpenOutputStreamCallback` 执行期间注册，其他时机注册返回 `ILLEGAL_STATE`。
- **必选回调**：`Start`、`Stop`、`Release`、`Flush`、`GetLatency`、`GetFramePosition` 为必选，缺失任一框架将拒绝建流并触发清理。
- **数据节奏**：`Read` 为阻塞接口，每次读取 20ms 数据，配件须在流启动后以 20ms 节奏调用。
- **版本控制**：`OH_AudioAccessoryInfo`、`OH_AudioAccessoryCapabilities` 均需调用方设置 `structSize`，以支持向前兼容。
- **API level**：输出链路相关接口自 26.1.0 引入；既有输入链路接口自 26.0.0 起。
- **连接类型**：`OH_AudioAccessoryType` 支持 `AUDIO_ACCESSORY_TYPE_BT_SPP`（蓝牙 SPP）与 `AUDIO_ACCESSORY_TYPE_WLAN`（Wi-Fi）。

## 3. 接入流程

### 步骤 1：获取配件管理器

```c
OH_AudioAccessoryManager *manager = NULL;
OH_AudioManager_GetAccessoryManager(&manager);  // 句柄由系统管理，不要释放
```

### 步骤 2：创建输出配件实例

填写 `OH_AudioAccessoryInfo`（名称/制造商/型号/MAC/连接类型）与 `OH_AudioAccessoryCapabilities`（支持的流配置数组），并传入 `openOutputStream` 回调。此时仅创建实例，不会立即建流。

```c
OH_AudioAccessory *accessory = NULL;
OH_AudioAccessoryManager_CreateOutput(manager, &info, &caps, OnOpenOutputStream, &accessory);
```

### 步骤 3：请求用户授权（异步）

```c
OH_AudioAccessoryManager_RequestOutputAuthorization(manager, accessory, OnAuthorizationResult, userData);
// 非阻塞，等待 OnAuthorizationResult 回调
```

在 `OnAuthorizationResult` 中收到 `OH_AUDIO_ACCESSORY_OUTPUT_AUTHORIZATION_STATE_AUTHORIZED` 后，才可继续步骤 4。若为 `DENIED`，不得调用 `Connected`，可重新发起授权请求；若为 `FAILED`，可直接重试。

### 步骤 4：上线连接

```c
OH_AudioAccessoryManager_Connected(manager, accessory);  // 需 MANAGE_AUDIO_ACCESSORY 权限
```

### 步骤 5：处理框架打开输出流（在 openOutputStream 回调内注册回调）

当应用播放路由到该虚拟扬声器时，框架调用 `OnOpenOutputStream`，在此**必须**注册所有必选回调：

```c
bool OnOpenOutputStream(OH_AudioAccessory *a, OH_Audio_AccessoryOutputStream *s, OH_AudioStreamInfo *info) {
    OH_Audio_AccessoryOutputStreamManager_RegisterStartCallback(s, OnStart);
    OH_Audio_AccessoryOutputStreamManager_RegisterStopCallback(s, OnStop);
    OH_Audio_AccessoryOutputStreamManager_RegisterReleaseCallback(s, OnRelease);
    OH_Audio_AccessoryOutputStreamManager_RegisterLatencyCallback(s, OnLatency);
    OH_Audio_AccessoryOutputStreamManager_RegisterFramePositionCallback(s, OnFramePosition);
    OH_Audio_AccessoryOutputStreamManager_RegisterFlushCallback(s, OnFlush);
    return true;
}
```

### 步骤 6：读取并消费播放数据

流启动后（`OnStart` 回调返回后），配件以 20ms 节奏调用 `Read` 阻塞式读取播放音频数据：

```c
uint8_t buffer[BUF_SIZE];  // BUF_SIZE 对应当前流配置下 20ms 音频数据的字节数
OH_AudioCommon_Result ret = OH_Audio_AccessoryOutputStreamManager_Read(stream, buffer, sizeof(buffer));
if (ret == AUDIOCOMMON_RESULT_SUCCESS) {
    // 将 buffer 中的数据转发到外部设备并等待播放完成
}
```

### 步骤 7：生命周期与查询

框架按需调用 `OnStart/OnStop/OnFlush`（流生命周期），以及 `OnLatency/OnFramePosition`（同步查询）。配件在这些回调中返回状态或数据。

### 步骤 8：断开与销毁

```c
OH_AudioAccessoryManager_Disconnected(manager, accessory);  // 先断开
OH_AudioAccessoryManager_Destroy(manager, accessory);        // 再销毁
```

流句柄由框架管理，`OnRelease` 回调返回后即失效，无需调用方释放。

## 4. 接口清单

| 接口 | 说明 | 必选/可选 |
| --- | --- | --- |
| `OH_AudioManager_GetAccessoryManager` | 获取管理器 | — |
| `OH_AudioAccessoryManager_CreateOutput` | 创建输出配件实例 | — |
| `OH_AudioAccessoryManager_RequestOutputAuthorization` | 异步请求用户授权 | 输出必经 |
| `OH_AudioAccessoryManager_Connected/Disconnected/Destroy` | 上线/下线/销毁 | — |
| `OH_Audio_Accessory_OpenOutputStreamCallback` | 框架打开输出流回调（在此注册流回调） | 必选 |
| `Read` | 阻塞式读取播放音频数据 | — |
| `RegisterStart/Stop/ReleaseCallback` | 注册生命周期回调 | 必选 |
| `RegisterLatency/FramePositionCallback` | 注册时延/帧位置查询回调 | 必选 |
| `RegisterFlushCallback` | 注册刷新回调 | 必选 |
| `OH_Audio_AccessoryOutputAuthorizationState` | 授权状态枚举（AUTHORIZED/DENIED/FAILED） | — |
| `OH_Audio_Accessory_OnOutputAuthorizationCallback` | 授权结果回调 | — |

## 5. 错误码

| 错误码 | 含义 |
| --- | --- |
| `AUDIOCOMMON_RESULT_SUCCESS` | 成功 |
| `AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM` | 参数为空或非法 |
| `AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE` | 状态非法（未授权/未注册必选回调/重复连接等） |
| `AUDIOCOMMON_RESULT_ERROR_PERMISSION_DENIED` | 缺少 `MANAGE_AUDIO_ACCESSORY` 权限 |
| `AUDIOCOMMON_RESULT_ERROR_SYSTEM` | 音频服务进程死亡 |

## 6. 相关文档

- 接口定义：`native_audio_accessory_output_stream_manager.h`、`native_audio_accessory_manager.h`、`native_audio_accessory_common.h`
- 示例代码：见 `audio_accessory_output_sample.md`
- 输入链路接口：`native_audio_accessory_input_stream_manager.h`

/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * @addtogroup OHAudio
 * @{
 *
 * @brief Provide common types for audio accessory device C interface.
 *
 * @since 26.0.0
 */
/**
 * @file native_audio_accessory_common.h
 *
 * @brief 声明外部音频配件设备接口的公共数据结构。
 * <br>定义音频配件接口的公共类型。
 *
 * @library libohaudio.so
 * @syscap SystemCapability.Multimedia.Audio.Core
 * @kit AudioKit
 * @since 26.0.0
 */

#ifndef NATIVE_AUDIO_ACCESSORY_COMMON_H
#define NATIVE_AUDIO_ACCESSORY_COMMON_H

#include <stdbool.h>

#include "native_audio_common.h"
#include "native_audiostream_base.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 声明音频配件管理器。用于管理音频配件相关功能。
 *
 * @since 26.0.0
 */
typedef struct OH_AudioAccessoryManager OH_AudioAccessoryManager;

/**
 * @brief 声明音频配件。用于表示一个音频配件设备实例。
 *
 * @since 26.0.0
 */
typedef struct OH_AudioAccessory OH_AudioAccessory;

/**
 * @brief 声明音频配件输入流。用于表示音频配件的输入音频流。
 *
 * @since 26.0.0
 */
typedef struct OH_AudioAccessoryInputStream OH_AudioAccessoryInputStream;

/**
 * @brief 声明音频配件输出流。
 *
 * 输出流表示一个虚拟音频渲染 sink。当应用播放路由到已连接虚拟输出配件的音频时，
 * 框架会打开输出流，并通过 {@link native_audio_accessory_output_stream_manager.h}
 * 中声明的回调向配件推送播放帧。
 * @since 26.1.0
 */
typedef struct OH_Audio_AccessoryOutputStream OH_Audio_AccessoryOutputStream;

/**
 * @brief 枚举音频配件连接类型。
 *
 * @since 26.0.0
 */
typedef enum {
    /**
     * @brief 蓝牙SPP（Serial Port Profile，即串口通信协议）连接。
     *
     * @since 26.0.0
     */
    AUDIO_ACCESSORY_TYPE_BT_SPP = 1,
    /**
     * @brief WLAN（Wi-Fi）连接。
     * @since 26.1.0
     */
    AUDIO_ACCESSORY_TYPE_WLAN = 2
} OH_AudioAccessoryType;

/**
 * @brief 枚举音频配件的分布式设备管理（DM）设备类型。
 *
 * 当配件关联到分布式设备管理（DM）设备时使用此类型，帮助框架在分布式场景下进行音频路由和配件管理。
 * @since 26.1.0
 */
typedef enum {
    /**
     * @brief 无效设备类型。配件未关联任何分布式设备。
     * @since 26.1.0
     */
    OH_AUDIO_ACCESSORY_DM_DEVICE_TYPE_INVALID = 0,
    /**
     * @brief 智慧屏设备，如用于显示输出的电视或平板。
     * @since 26.1.0
     */
    OH_AUDIO_ACCESSORY_DM_DEVICE_TYPE_SMART_DISPLAY = 1
} OH_Audio_AccessoryDmDeviceType;

/**
 * @brief 定义音频配件的基本信息。<br>调用方在将此结构体传递给系统之前，需将structSize设置为sizeof(OH_AudioAccessoryInfo)。
 *
 * @since 26.0.0
 */
typedef struct {
    /**
     * @brief 结构体大小，单位为字节（Byte）。<br>调用方需初始化此字段。<br>系统通过此字段校验结构体大小。
     *
     * @since 26.0.0
     */
    uint32_t structSize;

    /**
     * @brief 配件名称（外部音频设备名称），用于UX展示。<br>系统会对此字段进行深拷贝。
     *
     * @since 26.0.0
     */
    const char *accessoryName;

    /**
     * @brief 制造商名称。<br>系统会对此字段进行深拷贝。
     *
     * @since 26.0.0
     */
    const char *manufacturer;

    /**
     * @brief 型号编号。<br>系统会对此字段进行深拷贝。
     *
     * @since 26.0.0
     */
    const char *modelNumber;

    /**
     * @brief 配件MAC地址。<br>系统会对此字段进行深拷贝。
     *
     * @since 26.0.0
     */
    const char *macAddress;

    /**
     * @brief 配件连接类型。
     *
     * @since 26.0.0
     */
    OH_AudioAccessoryType type;

    /**
     * @brief 标识配件是否为单向音频设备。true表示单向设备，false表示双向设备。
     *
     * @since 26.0.0
     */
    bool isUnidirectional;
} OH_AudioAccessoryInfo;

/**
 * @brief 定义音频配件的降噪能力。
 *
 * @since 26.0.0
 */
typedef struct {
    /**
     * @brief 结构体大小，单位为字节（Byte）。<br>调用方需初始化此字段。<br>系统通过此字段校验结构体大小。
     *
     * @since 26.0.0
     */
    uint32_t structSize;
    /**
     * @brief 支持的降噪模式数组。
     *
     * @since 26.0.0
     */
    const OH_AudioNoiseReductionMode *supportedModes;

    /**
     * @brief 支持的降噪模式数量。
     *
     * @since 26.0.0
     */
    uint32_t supportedModeCount;

    /**
     * @brief 设备当前降噪模式。<br>表示注册能力时的初始状态。
     *
     * @since 26.0.0
     */
    OH_AudioNoiseReductionMode currentMode;
} OH_AudioAccessoryNoiseReductionCapability;

/**
 * @brief 定义音频配件的能力。<br>调用方需将structSize设置为sizeof(OH_AudioAccessoryCapabilities)。
 *
 * @since 26.0.0
 */
typedef struct {
    /**
     * @brief 结构体大小，单位为字节（Byte）。<br>调用方需初始化此字段。
     *
     * @since 26.0.0
     */
    uint32_t structSize;

    /**
     * @brief 支持的音频流配置数组。
     * <br>每个条目表示采样率、采样格式、声道布局和编码类型的有效组合。
     * <br>系统会对此数组进行深拷贝。
     *
     * @since 26.0.0
     */
    const OH_AudioStreamInfo *streamProperties;

    /**
     * @brief 支持的音频流配置数量。
     *
     * @since 26.0.0
     */
    uint32_t streamPropertyCount;
} OH_AudioAccessoryCapabilities;

#ifdef __cplusplus
}
#endif

/** @} */
#endif // NATIVE_AUDIO_ACCESSORY_COMMON_H
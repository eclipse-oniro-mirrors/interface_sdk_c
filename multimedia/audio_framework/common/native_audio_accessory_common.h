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
 * @brief Declare common types for external audio accessory device interfaces.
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
 * @brief Declare the audio accessory manager.
 *
 * @since 26.0.0
 */
typedef struct OH_AudioAccessoryManager OH_AudioAccessoryManager;

/**
 * @brief Declare the audio accessory.
 *
 * @since 26.0.0
 */
typedef struct OH_AudioAccessory OH_AudioAccessory;

/**
 * @brief Declare the audio accessory input stream.
 *
 * @since 26.0.0
 */
typedef struct OH_AudioAccessoryInputStream OH_AudioAccessoryInputStream;

/**
 * @brief Declare the audio accessory output stream.
 *
 * The output stream represents a virtual audio rendering sink. When an application plays audio that is routed to
 * a connected virtual output accessory.
 * The framework opens the output stream and passes the callbacks declared in
 * {@link native_audio_accessory_output_stream_manager.h} to push the playback frames to the accessory.
 * The callback declared in pushes the playback frame to the accessory.
 * 
 * @since 26.1.0
 */
typedef struct OH_Audio_AccessoryOutputStream OH_Audio_AccessoryOutputStream;

/**
 * @brief Enumerates audio accessory connection types.
 *
 * @since 26.0.0
 */
typedef enum {
    /**
     * @brief Connection of the Bluetooth Serial Port Profile (SPP).
     *
     * @since 26.0.0
     */
    AUDIO_ACCESSORY_TYPE_BT_SPP = 1,
    /**
     * @brief WLAN (Wi-Fi) connection.
     * 
     * @since 26.1.0
     */
    AUDIO_ACCESSORY_TYPE_WLAN = 2
} OH_AudioAccessoryType;

/**
 * @brief Enumerates the Distributed Device Management (DM) device types for audio accessories.
 *
 * Use this type when an accessory is associated with a Distributed Device Management (DM) device to help the
 * framework with audio routing and accessory management in a distributed scenario.
 * 
 * @since 26.1.0
 */
typedef enum {
    /**
     * @brief Invalid device type. The accessory is not associated with any distributed devices.
     * @since 26.1.0
     */
    OH_AUDIO_ACCESSORY_DM_DEVICE_TYPE_INVALID = 0,
    /**
     * @brief A smart screen device, such as a TV or tablet that displays output.
     * @since 26.1.0
     */
    OH_AUDIO_ACCESSORY_DM_DEVICE_TYPE_SMART_DISPLAY = 1
} OH_Audio_AccessoryDmDeviceType;

/**
 * @brief Defines the basic information of an audio accessory.
 *
 * <b>Version Control:</b> Callers MUST set structSize to sizeof(OH_AudioAccessoryInfo)
 * before passing this structure to the framework.
 *
 * @since 26.0.0
 */
typedef struct {
    /**
     * @brief Size of this structure in bytes.
     * Must be initialized by the caller (e.g., info.structSize = sizeof(OH_AudioAccessoryInfo)).
     * The framework uses this to determine which version of the structure is being used.
     *
     * @since 26.0.0
     */
    uint32_t structSize;

    /**
     * @brief Accessory name for UX display, such as "DJI Mic 2".
     * The framework performs a deep copy of this field.
     *
     * @since 26.0.0
     */
    const char *accessoryName;

    /**
     * @brief Manufacturer name, such as "DJI".
     * The framework performs a deep copy of this field.
     *
     * @since 26.0.0
     */
    const char *manufacturer;

    /**
     * @brief Model number, such as "CP236".
     * The framework performs a deep copy of this field.
     *
     * @since 26.0.0
     */
    const char *modelNumber;

    /**
     * @brief MAC address of the accessory, such as "00:11:22:33:44:55".
     * The framework performs a deep copy of this field.
     *
     * @since 26.0.0
     */
    const char *macAddress;

    /**
     * @brief Accessory connection type.
     *
     * @since 26.0.0
     */
    OH_AudioAccessoryType type;

    /**
     * @brief Indicates whether the accessory is a unidirectional audio device.
     * true: unidirectional device; false: bidirectional device.
     *
     * @since 26.0.0
     */
    bool isUnidirectional;
} OH_AudioAccessoryInfo;

/**
 * @brief Defines the noise reduction capability of an audio accessory.
 *
 * @since 26.0.0
 */
typedef struct {
    /**
     * @brief Size of this structure in bytes.
     * Must be initialized by the caller
     * (e.g., info.structSize = sizeof(OH_AudioAccessoryNoiseReductionCapability)).
     * The framework uses this to determine which version of the structure is being used.
     *
     * @since 26.0.0
     */
    uint32_t structSize;
    /**
     * @brief Array of supported noise reduction modes.
     *
     * @since 26.0.0
     */
    const OH_AudioNoiseReductionMode *supportedModes;

    /**
     * @brief Number of supported noise reduction modes.
     *
     * @since 26.0.0
     */
    uint32_t supportedModeCount;

    /**
     * @brief The current noise reduction mode of the device.
     * This represents the initial state when the capability is registered.
     *
     * @since 26.0.0
     */
    OH_AudioNoiseReductionMode currentMode;
} OH_AudioAccessoryNoiseReductionCapability;

/**
 * @brief Defines the capabilities of an audio accessory.
 *
 * <b>Version Control:</b> Callers MUST set structSize to sizeof(OH_AudioAccessoryCapabilities).
 *
 * @since 26.0.0
 */
typedef struct {
    /**
     * @brief Size of this structure in bytes.
     * Must be initialized by the caller (e.g., caps.structSize = sizeof(OH_AudioAccessoryCapabilities)).
     *
     * @since 26.0.0
     */
    uint32_t structSize;

    /**
     * @brief Array of supported audio stream configurations.
     * <br>Each entry indicates a valid combination of the sampling rate, sampling format, audio channel layout, and
     * encoding type.
     * <br>The system performs a deep copy of this array.
     *
     * @since 26.0.0
     */
    const OH_AudioStreamInfo *streamProperties;

    /**
     * @brief Number of supported stream configurations.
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
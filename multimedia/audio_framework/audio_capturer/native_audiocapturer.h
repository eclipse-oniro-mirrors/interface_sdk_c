/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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
 * @brief Provide the definition of the C interface for the audio module.
 *
 * @syscap SystemCapability.Multimedia.Audio.Core
 *
 * @since 10
 * @version 1.0
 */

/**
 * @file native_audiocapturer.h
 *
 * @brief Declare audio stream related interfaces for input type.
 *
 * @library libohaudio.so
 * @syscap SystemCapability.Multimedia.Audio.Core
 * @kit AudioKit
 * @since 10
 * @version 1.0
 */

#ifndef NATIVE_AUDIOCAPTURER_H
#define NATIVE_AUDIOCAPTURER_H

#include <stdbool.h>
#include <sys/types.h>
#include <time.h>
#include "native_audiostream_base.h"
#include "native_audio_device_base.h"
#include "native_audio_session_base.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Request to release the capturer stream.
 *
 * @since 10
 * @permission ohos.permission.MICROPHONE
 *
 * @param capturer reference created by OH_AudioStreamBuilder_GenerateCapturer()
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 *         {@link AUDIOSTREAM_ERROR_ILLEGAL_STATE} Execution status exception.
 */
OH_AudioStream_Result OH_AudioCapturer_Release(OH_AudioCapturer* capturer);

/**
 * Request to start the capturer stream.
 *
 * @since 10
 * @permission ohos.permission.MICROPHONE
 *
 * @param capturer reference created by OH_AudioStreamBuilder_GenerateCapturer()
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 *         {@link AUDIOSTREAM_ERROR_ILLEGAL_STATE} Execution status exception.
 */
OH_AudioStream_Result OH_AudioCapturer_Start(OH_AudioCapturer* capturer);

/**
 * Request to pause the capturer stream.
 *
 * @since 10
 * @permission ohos.permission.MICROPHONE
 *
 * @param capturer reference created by OH_AudioStreamBuilder_GenerateCapturer()
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 *         {@link AUDIOSTREAM_ERROR_ILLEGAL_STATE} Execution status exception.
 */
OH_AudioStream_Result OH_AudioCapturer_Pause(OH_AudioCapturer* capturer);

/**
 * Request to stop the capturer stream.
 *
 * @since 10
 * @permission ohos.permission.MICROPHONE
 *
 * @param capturer reference created by OH_AudioStreamBuilder_GenerateCapturer()
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 *         {@link AUDIOSTREAM_ERROR_ILLEGAL_STATE} Execution status exception.
 */
OH_AudioStream_Result OH_AudioCapturer_Stop(OH_AudioCapturer* capturer);

/**
 * Request to flush the capturer stream.
 *
 * @since 10
 *
 * @param capturer reference created by OH_AudioStreamBuilder_GenerateCapturer()
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 *         {@link AUDIOSTREAM_ERROR_ILLEGAL_STATE} Execution status exception.
 */
OH_AudioStream_Result OH_AudioCapturer_Flush(OH_AudioCapturer* capturer);

/**
 * Query the current state of the capturer client.
 *
 * This function will return the capturer state without updating the state.
 *
 * @since 10
 *
 * @param capturer Reference created by OH_AudioStreamBuilder_GenerateCapturer()
 * @param state Pointer to a variable that will be set for the state value.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 */
OH_AudioStream_Result OH_AudioCapturer_GetCurrentState(OH_AudioCapturer* capturer, OH_AudioStream_State* state);

/**
 * Query the latency mode of the capturer client.
 *
 * @since 10
 *
 * @param capturer Reference created by OH_AudioStreamBuilder_GenerateCapturer()
 * @param latencyMode Pointer to a variable that will be set for the latency mode.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 */
OH_AudioStream_Result OH_AudioCapturer_GetLatencyMode(OH_AudioCapturer* capturer,
    OH_AudioStream_LatencyMode* latencyMode);

/**
 * Query the stream id of the capturer client.
 *
 * @since 10
 *
 * @param capturer Reference created by OH_AudioStreamBuilder_GenerateCapturer()
 * @param streamId Pointer to a variable that will be set for the stream id.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 */
OH_AudioStream_Result OH_AudioCapturer_GetStreamId(OH_AudioCapturer* capturer, uint32_t* streamId);

/**
 * Query the sample rate value of the capturer client.
 *
 * This function will return the capturer sample rate value without updating the state.
 *
 * @since 10
 *
 * @param capturer Reference created by OH_AudioStreamBuilder_GenerateCapturer()
 * @param rate Pointer to a variable that will be set for the sampling rate.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 */
OH_AudioStream_Result OH_AudioCapturer_GetSamplingRate(OH_AudioCapturer* capturer, int32_t* rate);

/**
 * Query the channel count of the capturer client.
 *
 * @since 10
 *
 * @param capturer Reference created by OH_AudioStreamBuilder_GenerateCapturer()
 * @param channelCount Pointer to a variable that will be set for the channel count.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 */
OH_AudioStream_Result OH_AudioCapturer_GetChannelCount(OH_AudioCapturer* capturer, int32_t* channelCount);

/**
 * Query the sample format of the capturer client.
 *
 * @since 10
 *
 * @param capturer Reference created by OH_AudioStreamBuilder_GenerateCapturer()
 * @param sampleFormat Pointer to a variable that will be set for the sample format.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 */
OH_AudioStream_Result OH_AudioCapturer_GetSampleFormat(OH_AudioCapturer* capturer,
    OH_AudioStream_SampleFormat* sampleFormat);

/**
 * Query the encoding type of the capturer client.
 *
 * @since 10
 *
 * @param capturer Reference created by OH_AudioStreamBuilder_GenerateCapturer()
 * @param encodingType Pointer to a variable that will be set for the encoding type.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 */
OH_AudioStream_Result OH_AudioCapturer_GetEncodingType(OH_AudioCapturer* capturer,
    OH_AudioStream_EncodingType* encodingType);

/**
 * Query the capturer info of the capturer client.
 *
 * @since 10
 *
 * @param capturer Reference created by OH_AudioStreamBuilder_GenerateCapturer()
 * @param sourceType Pointer to a variable that will be set for the stream sourceType.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 */
OH_AudioStream_Result OH_AudioCapturer_GetCapturerInfo(OH_AudioCapturer* capturer,
    OH_AudioStream_SourceType* sourceType);

/**
 * Query the frame size in callback, it is a fixed length of the buffer returned by each callback.
 *
 * @since 10
 *
 * @param capturer Reference created by OH_AudioStreamBuilder_GenerateCapturer()
 * @param frameSize Pointer to a variable that will be set for the frame size.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 *         {@link AUDIOSTREAM_ERROR_ILLEGAL_STATE} Execution status exception.
 */
OH_AudioStream_Result OH_AudioCapturer_GetFrameSizeInCallback(OH_AudioCapturer* capturer, int32_t* frameSize);

/**
 * Query the the time at which a particular frame was presented
 *
 * @since 10
 *
 * @param capturer Reference created by OH_AudioStreamBuilder_GenerateCapturer()
 * @param clockId {@link #CLOCK_MONOTONIC}
 * @param framePosition Pointer to a variable to receive the position.
 * @param timestamp Pointer to a variable to receive the timestamp, unit is nanosecond.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM}:
 *                                                 1.The param of capturer is nullptr;
 *                                                 2.The param of clockId invalid.
 *         {@link AUDIOSTREAM_ERROR_ILLEGAL_STATE} Execution status exception.
 */
OH_AudioStream_Result OH_AudioCapturer_GetTimestamp(OH_AudioCapturer* capturer,
    clockid_t clockId, int64_t* framePosition, int64_t* timestamp);

/**
 * Query the the number of frames that have been read since the stream was created.
 *
 * @since 10
 *
 * @param capturer Reference created by OH_AudioStreamBuilder_GenerateCapturer()
 * @param frames Pointer to a variable that will be set for the frame count number.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 */
OH_AudioStream_Result OH_AudioCapturer_GetFramesRead(OH_AudioCapturer* capturer, int64_t* frames);

/**
 * @brief Gets the overflow count on this stream.
 *
 * @since 12
 *
 * @param capturer Capturer generated by OH_AudioStreamBuilder_GenerateCapturer()
 * @param count Pointer to a variable that will be set for the overflow count number.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 */
OH_AudioStream_Result OH_AudioCapturer_GetOverflowCount(OH_AudioCapturer* capturer, uint32_t* count);

/**
 * @brief Called when audio data is available to read. This function is similar to
 * OH_AudioCapturer_Callbacks_Struct.OH_AudioCapturer_OnReadData.
 *
 * @param capturer Pointer to the AudioCapturer instance that triggers the callback.
 * @param userData Pointer to the user data passed when setting the callback via
 * OH_AudioStreamBuilder_SetCapturerReadDataCallback.
 * @param audioData Pointer to the available audio data.
 * @param audioDataSize Size of the available audio data, unit is byte.
 * @see OH_AudioCapturer_Callbacks_Struct.OH_AudioCapturer_OnReadData
 * @since 20
 */
typedef void (*OH_AudioCapturer_OnReadDataCallback)(OH_AudioCapturer* capturer, void* userData, void* audioData,
    int32_t audioDataSize);

/**
 * @brief Called when the input device of an AudioCapturer instance changes.
 * This function is similar to OH_AudioCapturer_Callbacks_Struct.OH_AudioCapturer_OnStreamEvent.
 *
 * @param capturer Pointer to the AudioCapturer instance that triggers the callback.
 * @param userData Pointer to the user data passed when setting the callback via
 * OH_AudioStreamBuilder_SetCapturerDeviceChangeCallback.
 * @param deviceArray Pointer to an array of the new input devices.
 * @see OH_AudioCapturer_Callbacks_Struct.OH_AudioCapturer_OnStreamEvent
 * @since 20
 */
typedef void (*OH_AudioCapturer_OnDeviceChangeCallback)(OH_AudioCapturer* capturer, void* userData,
    OH_AudioDeviceDescriptorArray* deviceArray);

/**
 * @brief Called when an interrupt event occurs in an AudioCapturer instance.
 * This function is similar to OH_AudioCapturer_Callbacks_Struct.OH_AudioCapturer_OnInterruptEvent.
 *
 * @param capturer Pointer to the AudioCapturer instance that triggers the callback.
 * @param userData Pointer to the user data passed when setting the callback via
 * OH_AudioStreamBuilder_SetCapturerInterruptCallback.
 * @param type Type of force that causes the interrupt event.
 * @param hint Hint provided along with the interrupt event.
 * @see OH_AudioCapturer_Callbacks_Struct.OH_AudioCapturer_OnInterruptEvent.
 * @since 20
 */
typedef void (*OH_AudioCapturer_OnInterruptCallback)(OH_AudioCapturer* capturer, void* userData,
    OH_AudioInterrupt_ForceType type, OH_AudioInterrupt_Hint hint);

/**
 * @brief Called when an error event occurs in an AudioCapturer instance.
 * This function is similar to OH_AudioCapturer_Callbacks_Struct.OH_AudioCapturer_OnError.
 *
 * @param capturer Pointer to the AudioCapturer instance that triggers the callback.
 * @param userData Pointer to the user data passed when setting the callback via
 * OH_AudioStreamBuilder_SetCapturerErrorCallback.
 * @param error Specific error information.
 * @see OH_AudioCapturer_Callbacks_Struct.OH_AudioCapturer_OnError
 * @since 20
 */
typedef void (*OH_AudioCapturer_OnErrorCallback)(OH_AudioCapturer* capturer, void* userData,
    OH_AudioStream_Result error);

/**
 * @brief Gets audio capturer running status, check if it works in fast status.
 *
 * @param capturer Reference created by OH_AudioStreamBuilder_GenerateCapturer.
 * @param status Pointer to a variable to receive the status.
 * @return
 *     {@link AUDIOSTREAM_SUCCESS} if the execution is successful.
 *     {@link AUDIOSTREAM_ERROR_INVALID_PARAM} the param of capturer is nullptr.
 *     {@link AUDIOSTREAM_ERROR_ILLEGAL_STATE} function called in invalid state, only available before release state.
 * @since 20
 */
OH_AudioStream_Result OH_AudioCapturer_GetFastStatus(OH_AudioCapturer* capturer,
    OH_AudioStream_FastStatus* status);

/**
 * @brief Callback function of fast status change event for audio capturer.
 *
 * @param capturer Pointer to an audio capturer instance for which this callback occurs.
 * @param userData Userdata which is passed by register.
 * @param status Current fast status.
 * @since 20
 */
typedef void (*OH_AudioCapturer_OnFastStatusChange)(
    OH_AudioCapturer* capturer,
    void* userData,
    OH_AudioStream_FastStatus status
);

/**
 * @brief Callback function to get playback capture start result.
 *
 * @param capturer Pointer to the AudioCapturer instance that triggers the callback.
 * @param userData Pointer to the user data passed when setting the callback via
 *     {@link #OH_AudioCapturer_RequestPlaybackCaptureStart}.
 * @param state The final state to describe whether start request is successful.
 * @since 23
 */
typedef void (*OH_AudioCapturer_OnPlaybackCaptureStartCallback)(
    OH_AudioCapturer* capturer,
    void* userData,
    OH_AudioStream_PlaybackCaptureStartState state);
 
/**
 * Asynchronously request to start the playback capture stream.
 * This function is non-blocking, which means system will continue to process user authorization and
 * stream starting when receiving the start request. And the final result will be returned by callback.
 * @param capturer reference created by {@link #OH_AudioStreamBuilder_GenerateCapturer}
 * @param callback Callback function used to receive the final result of start request.
 * @param userData Pointer to an application data structure that will be passed to the callback functions.
 * @return Function result code:
 *     {@link #AUDIOSTREAM_SUCCESS} If the execution is successful.
 *     {@link #AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr or callback is invalid.
 *     {@link #AUDIOSTREAM_ERROR_ILLEGAL_STATE} Running and released are illegal states.
 *     {@link #AUDIOSTREAM_ERROR_SYSTEM} System internal error, like audio service error.
 * @since 23
 */
OH_AudioStream_Result OH_AudioCapturer_RequestPlaybackCaptureStart(OH_AudioCapturer* capturer,
    OH_AudioCapturer_OnPlaybackCaptureStartCallback callback, void* userData);

/**
 * @brief Sets recording mute state to audio system.
 * This method is used as a hint for power optimization, it does not mute the recording stream, only affects
 * internal processing strategy. Audio system may disable some recording effects when application notifies
 * its muted state to system.
 * Mute hint state can only be set when current stream is in running state.
 *
 * @param capturer Reference created by OH_AudioStreamBuilder_GenerateCapturer().
 * @param mute use true if application recording stream muted by application itself.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 *         {@link AUDIOSTREAM_ERROR_ILLEGAL_STATE} Operation not permitted at current state, stream is not running.
 * @since 24
 */
OH_AudioStream_Result OH_AudioCapturer_SetMuteHint(OH_AudioCapturer* capturer, bool mute);

/**
 * @brief Configure audio session strategy and behavior parameters to adjust the focus preemption policy.
 * Each time you call this interface to set parameters,
 * you need to call the interface {@link #OH_AudioCapturer_Start} again for the settings to take effect.
 *
 * @param capturer Capturer generated by OH_AudioStreamBuilder_GenerateCapturer()
 * @param strategy pointer to {@link #OH_AudioSession_Strategy}
 * which is used to set the audio session strategy.
 * @param behavior Audio session behavior flag, which can be a single flag or a bitwise
 * OR combination of multiple flags {@link #OH_AudioSession_BehaviorFlags}.
 * @return {@link #AUDIOSTREAM_SUCCESS} If the execution is successful.
 *     or {@link #AUDIOSTREAM_ERROR_INVALID_PARAM} If the parameter is null or out of range.
 *     or {@link #AUDIOSTREAM_ERROR_ILLEGAL_STATE} Running and released are illegal states.
 * @since 24
 */
OH_AudioStream_Result OH_AudioCapturer_SetIndependentAudioSessionStrategy(
    OH_AudioCapturer* capturer, const OH_AudioSession_Strategy* strategy, uint32_t behavior);

/**
 * @brief Callback used to receive when the sensitive warning message playback for cellular call
 * recording is finished.
 * The application must wait for the permitted result before starting cellular call recording.
 *
 * @param capturer The pointer to the {@link OH_AudioCapturer} object created
 *     by {@link OH_AudioStreamBuilder_GenerateCapturer}.
 * @param userData The pointer to user data which is set in
 *     {@link OH_AudioStreamBuilder_SetSensitiveRecordPermitCallback}.
 * @param isPermitted Indicates whether the sensitive warning message playback is finished.
 *     If the result is true, the recording can start, otherwise the recording is not permitted.
 * @since 26.0.0
 */
typedef void (*OH_AudioCapturer_SensitiveRecordPermitCallback)(
    OH_AudioCapturer* capturer,
    void* userData,
    bool isPermitted);

/**
 * @brief Describes the information of noise reduction mode changes.
 * This struct is used as the parameter of {@link OH_AudioCapturer_OnNoiseReductionModeChangeCallback}.
 *
 * Version control: The caller must set **structSize** to **sizeof(OH_Audio_NoiseReductionModeChangeInfo)** before
 * passing the struct to the framework.
 *
 * Use case: When the noise reduction mode of a recording stream changes, this struct carries the new noise reduction
 * mode and the change reason.
 * @since 26.1.0
 */
typedef struct OH_Audio_NoiseReductionModeChangeInfo {
    /**
     * @brief Structure size (bytes). The caller must initialize this field, for example, info.structSize =
     * sizeof(OH_Audio_NoiseReductionModeChangeInfo).
     * The framework uses this field to determine the structure version used by the invoker.
     * @since 26.1.0
     */
    uint32_t structSize;

    /**
     * @brief Indicates the current noise reduction mode. The default value is
     * {@link AUDIO_NOISE_REDUCTION_MODE_FIDELITY}.
     * @since 26.1.0
     */
    OH_AudioNoiseReductionMode noiseReductionMode;

    /**
     * @brief Indicates the reason for changing the noise reduction mode.
     * @since 26.1.0
     */
    OH_Audio_NoiseReductionModeChangeReason reason;
} OH_Audio_NoiseReductionModeChangeInfo;

/**
 * @brief Called when the noise reduction mode of the audio capturer changes.
 * The change may be triggered when the user switches the noise reduction mode using the system recording control panel,
 * the application calls {@link OH_AudioCapturer_SetNoiseReductionMode} to set the noise reduction mode, or system
 * adjusts the noise reduction mode due to device changes or concurrent conflicts of the audio capturer. For details,
 * see {@link OH_Audio_NoiseReductionModeChangeReason}.
 *
 * Use scenarios: This API is applicable to scenarios where the application needs to detect noise reduction mode changes
 * in real time, such as live streaming(**AUDIOSTREAM_SOURCE_TYPE_LIVE**), microphone recording(
 * **AUDIOSTREAM_SOURCE_TYPE_MIC**), video recording(**AUDIOSTREAM_SOURCE_TYPE_CAMCORDER**), VoIP(
 * **AUDIOSTREAM_SOURCE_TYPE_VOICE_COMMUNICATION**), and voice messaging(**AUDIOSTREAM_SOURCE_TYPE_VOICE_MESSAGE**).
 * After detecting the change of the noise reduction mode, the application can determine whether to disable its own
 * noise reduction algorithm based on the actual situation to achieve the optimal end-to-end noise reduction experience.
 * Restriction: The callback runs on the audio service thread. Do not call **AudioCapturer** APIs in the callback to
 * avoid deadlock.
 * @param capturer [in] Pointer to the {@link OH_AudioCapturer} instance that triggers the callback.
 * @param userData [in] Pointer to the custom application data passed during callback registration.
 * @param changeInfo [in] Pointer to the noise reduction mode change information. The memory is managed by the
 *     system and is valid only during the callback.
 * @since 26.1.0
 */
typedef void (*OH_AudioCapturer_OnNoiseReductionModeChangeCallback)(OH_AudioCapturer *capturer,
    void *userData, OH_Audio_NoiseReductionModeChangeInfo *changeInfo);

/**
 * @brief Registers a callback for the noise reduction mode changes of a recording stream.
 * After the registration, the callback is triggered when the noise reduction mode changes.
 * Use scenarios: This API is applicable to scenarios where the application needs to detect noise reduction mode changes
 * in real time, such as live streaming(**AUDIOSTREAM_SOURCE_TYPE_LIVE**), microphone recording(
 * **AUDIOSTREAM_SOURCE_TYPE_MIC**), video recording(**AUDIOSTREAM_SOURCE_TYPE_CAMCORDER**), VoIP(
 * **AUDIOSTREAM_SOURCE_TYPE_VOICE_COMMUNICATION**), and voice messaging(**AUDIOSTREAM_SOURCE_TYPE_VOICE_MESSAGE**).
 * After detecting the change of the noise reduction mode, the application can determine whether to disable its own
 * noise reduction algorithm based on the actual situation to achieve the optimal end-to-end noise reduction experience.
 * Constraints: Multiple subscriptions with different callback objects are all retained, and callbacks are invoked
 * sequentially in subscription order.
 * @param capturer [in] Pointer to an audio capturer instance, which is created by calling
 *     {@link OH_AudioStreamBuilder_GenerateCapturer}.
 * @param callback [in] Callback used to receive the noise reduction mode change event.
 * @param userData [in] Pointer to the custom data of the application, which will be passed to the application
 *     during callback.
 * @return <ul>
 *     <li>{@link AUDIOSTREAM_SUCCESS} if the function is executed successfully. </li>
 *     <li>{@link AUDIOSTREAM_ERROR_INVALID_PARAM} if the **capturer** or **callback** parameter is a null pointer.
 *     </li>
 *     </ul>
 * @see OH_AudioCapturer_UnregisterNoiseReductionModeChangeCallback
 * @since 26.1.0
 */
OH_AudioStream_Result OH_AudioCapturer_RegisterNoiseReductionModeChangeCallback(OH_AudioCapturer *capturer,
    OH_AudioCapturer_OnNoiseReductionModeChangeCallback callback, void *userData);

/**
 * @brief Unregisters the noise reduction mode change callback for the voice recording stream.
 * After deregistration, the noise reduction mode change event will not be received.
 * Use case: This API is called when the application no longer needs to detect the noise reduction mode changes.
 * Constraint: If a non-null callback is passed, only the matching registered callback is canceled.
 * If **null** is passed, all registered noise reduction mode change callbacks are canceled.
 * @param capturer [in] Pointer to the audio stream instance created by calling
 *     {@link OH_AudioStreamBuilder_GenerateCapturer}.
 * @param callback [in] Callback function registered previously. Cancels all registered callbacks
 *     when a null pointer is passed.
 * @return <ul> 
 *     <li>{@link AUDIOSTREAM_SUCCESS} The function is executed successfully. </li>
 *     <li>{@link AUDIOSTREAM_ERROR_INVALID_PARAM} The **capturer** parameter is a null pointer. </li>
 *     </ul>
 * @see OH_AudioCapturer_RegisterNoiseReductionModeChangeCallback
 * @since 26.1.0
 */
OH_AudioStream_Result OH_AudioCapturer_UnregisterNoiseReductionModeChangeCallback(OH_AudioCapturer* capturer,
    OH_AudioCapturer_OnNoiseReductionModeChangeCallback callback);

/**
 * @brief Sets the noise reduction mode of the audio capturer. You are advised to call {@link OH_AudioCapturer_GetSupportedNoiseReductionModes} to obtain the noise reduction modes supported by the audio capturer before setting the mode using this API.
 * <br>Currently, noise reduction mode can only be set for audio capturers created using {@link AUDIOSTREAM_SOURCE_TYPE_VOICE_MESSAGE}. For other audio capturers,
 * {@link AUDIO_NOISE_REDUCTION_MODE_FIDELITY} is set by default. The noise reduction effect is affected by the device platform, audio device, and recording concurrency. When multiple audio capturers are running simultaneously, the set noise reduction mode may not take effect.
 * <br>This API can only be called after the audio capturer is created but before recording starts, or after recording stops. If it is called when the audio capturer is in the running or released state, {@link AUDIOSTREAM_ERROR_ILLEGAL_STATE} will be returned.

 *
 * @param capturer [in] Pointer to an audio capturer instance created by calling {@link OH_AudioStreamBuilder_GenerateCapturer}.
 * @param noiseReductionMode [in] Noise reduction mode to set.

 * @return **AUDIOSTREAM_SUCCESS**: The function is executed successfully.
 *     <br>**AUDIOSTREAM_ERROR_INVALID_PARAM** if the **capturer** parameter is a null pointer, or the **noiseReductionMode** parameter is invalid.

 *     <br>**AUDIOSTREAM_ERROR_ILLEGAL_STATE** if the audio capturer is in the running or released state.
 *     <br>**AUDIOSTREAM_ERROR_UNSUPPORTED_ABILITY** if the specified noise reduction mode is not supported.
 *     <br>**AUDIOSTREAM_ERROR_SERVICE_DIED** if the audio service process ends unexpectedly.
 * @since 26.0.0
 */
OH_AudioStream_Result OH_AudioCapturer_SetNoiseReductionMode(OH_AudioCapturer* capturer,
    OH_AudioNoiseReductionMode noiseReductionMode);

/**
 * @brief Gets the noise reduction mode for current audio capturer.
 * The mode will only consider the default and setted status, audio input device and stream concurrency will
 * not be considered.
 *
 * @param capturer [in] Pointer to the audio capturer created by {@link OH_AudioStreamBuilder_GenerateCapturer}.
 * @param noiseReductionMode [out] Pointer to get the input noise reduction mode, the default value is
 *     {@link AUDIO_NOISE_REDUCTION_MODE_FIDELITY}.
 * @return <ul> 
 *         <li>{@link AUDIOSTREAM_SUCCESS} If the execution is successful.</li>
 *         <li>{@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 *                                                     The param of noiseReductionMode is nullptr.</li>
 *         </ul>
 * @since 26.0.0
 */
OH_AudioStream_Result OH_AudioCapturer_GetNoiseReductionMode(OH_AudioCapturer* capturer,
    OH_AudioNoiseReductionMode* noiseReductionMode);

/**
 * @brief Gets all the supported noise reduction modes for current device platform.
 * Currently the noise reduction effect is only supported when using
 * {@link AUDIOSTREAM_SOURCE_TYPE_VOICE_MESSAGE}, other supported usage may be extened later.
 * The supported modes will only consider the audio format and device platform,
 * audio input device and stream concurrency will not be considered.
 * @param capturer [in] Pointer to the audio capturer created by {@link OH_AudioStreamBuilder_GenerateCapturer}.
 * @param noiseReductionModeArray [out] Pointer to a user-allocated array to get the supported noise reduction
 *     modes, at least {@link AUDIO_NOISE_REDUCTION_MODE_FIDELITY} is supported.
 * @param inModeArraySize [in] The allocated size of the 'noiseReductionModeArray' input parameter, it is
 *     recommanded to allocate a larger size, such as 20, to adapt the new modes in the future.
 * @param outModeArraySize [out] Pointer to get the actual modes size. When the supported modes size is larger
 *     than 'inModeArraySize', only part of the modes will be filled into 'noiseReductionModeArray', and
 *     the 'outModeArraySize' will be equal to 'inModeArraySize'.
 * @return <ul>
 *         <li>{@link AUDIOSTREAM_SUCCESS} If the execution is successful.</li>
 *         <li>{@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of capturer is nullptr.
 *                                                     The param of noiseReductionModeArray is nullptr.
 *                                                     The param of outModeArraySize is nullptr.</li>
 *         <li>{@link AUDIOSTREAM_ERROR_SERVICE_DIED} Audio server process died.</li>
 *         </ul>
 * @since 26.0.0
 */
OH_AudioStream_Result OH_AudioCapturer_GetSupportedNoiseReductionModes(OH_AudioCapturer* capturer,
    OH_AudioNoiseReductionMode* noiseReductionModeArray, uint32_t inModeArraySize, uint32_t *outModeArraySize);

#ifdef __cplusplus
}
#endif

#endif // NATIVE_AUDIOCAPTURER_H
/** @} */

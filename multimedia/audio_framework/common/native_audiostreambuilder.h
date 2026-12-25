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
 * @file native_audiostreambuilder.h
 *
 * @brief Declare audio stream builder related interfaces.
 *
 * @library libohaudio.so
 * @syscap SystemCapability.Multimedia.Audio.Core
 * @kit AudioKit
 * @since 10
 * @version 1.0
 */

#ifndef NATIVE_AUDIOSTREAM_BUILDER_H
#define NATIVE_AUDIOSTREAM_BUILDER_H

#include <stdbool.h>
#include "native_audiostream_base.h"
#include "native_audiorenderer.h"
#include "native_audiocapturer.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Create an audio stream builder that can be used to open a renderer or capturer client.
 *
 * OH_AudioStreamBuilder_Destroy() must be called when you are done using the builder.
 *
 * @since 10
 *
 * @param builder The builder reference to the created result.
 * @param type The stream type to be created. {@link #AUDIOSTREAM_TYPE_RENDERER} or {@link #AUDIOSTREAM_TYPE_CAPTURER}
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 */
OH_AudioStream_Result OH_AudioStreamBuilder_Create(OH_AudioStreamBuilder** builder, OH_AudioStream_Type type);

/**
 * Destroy an audio stream builder.
 *
 * This function must be called when you are done using the builder.
 *
 * @since 10
 *
 * @param builder Reference provided by OH_AudioStreamBuilder_Create()
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of builder is nullptr.
 *         {@link AUDIOSTREAM_ERROR_ILLEGAL_STATE} Execution status exception.
 */
OH_AudioStream_Result OH_AudioStreamBuilder_Destroy(OH_AudioStreamBuilder* builder);

/**
 * @brief Set the sampling rate of the stream client.
 *
 * @since 10
 *
 * @param builder Reference created by OH_AudioStreamBuilder_Create().
 * @param rate The target sampling rate.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM}:
 *                                                 1.The param of builder is nullptr;
 *                                                 2.The param of rate invalid.
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetSamplingRate(OH_AudioStreamBuilder* builder, int32_t rate);

/**
 * Set the channel count of the stream client
 *
 * @since 10
 *
 * @param builder Reference provided by OH_AudioStreamBuilder_Create()
 * @param channelCount The channel count.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM}:
 *                                                 1.The param of builder is nullptr;
 *                                                 2.The param of channelCount invalid.
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetChannelCount(OH_AudioStreamBuilder* builder, int32_t channelCount);

/**
 * Set the sample format of the stream client
 *
 * @since 10
 *
 * @param builder Reference provided by OH_AudioStreamBuilder_Create()
 * @param format Sample data format.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of builder is nullptr.
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetSampleFormat(OH_AudioStreamBuilder* builder,
    OH_AudioStream_SampleFormat format);

/**
 * Set the encoding type of the stream client
 *
 * @since 10
 *
 * @param builder Reference provided by OH_AudioStreamBuilder_Create()
 * @param encodingType Encoding type for the stream client, {@link #AUDIOSTREAM_ENCODING_PCM}
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of builder is nullptr.
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetEncodingType(OH_AudioStreamBuilder* builder,
    OH_AudioStream_EncodingType encodingType);

/**
 * Set the latency mode of the stream client
 *
 * @since 10
 *
 * @param builder Reference provided by OH_AudioStreamBuilder_Create()
 * @param latencyMode Latency mode for the stream client.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of builder is nullptr.
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetLatencyMode(OH_AudioStreamBuilder* builder,
    OH_AudioStream_LatencyMode latencyMode);

/**
 * @brief Set the channel layout to the stream client
 *
 * @since 12
 *
 * @param builder Reference provided by OH_AudioStreamBuilder_Create()
 * @param channelLayout is the layout of the speaker.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of builder is nullptr.
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetChannelLayout(OH_AudioStreamBuilder* builder,
    OH_AudioChannelLayout channelLayout);

/**
 * Set the renderer information of the stream client
 *
 * @since 10
 *
 * @param builder Reference provided by OH_AudioStreamBuilder_Create()
 * @param usage Set the stream usage for the renderer client.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM}:
 *                                                 1.The param of builder is nullptr;
 *                                                 2.The param of usage invalid.
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetRendererInfo(OH_AudioStreamBuilder* builder,
    OH_AudioStream_Usage usage);

/**
 * Set the capturer information of the stream client
 *
 * @since 10
 *
 * @param builder Reference provided by OH_AudioStreamBuilder_Create()
 * @param sourceType Set the source type for the capturer client.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM}:
 *                                                 1.The param of builder is nullptr;
 *                                                 2.The param of sourceType invalid.
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetCapturerInfo(OH_AudioStreamBuilder* builder,
    OH_AudioStream_SourceType sourceType);

/**
 * Set the callbacks for the renderer client
 *
 * @deprecated since 20
 * @useinstead Set the callback functions separately using OH_AudioStreamBuilder_SetRendererWriteDataCallback,
 * OH_AudioStreamBuilder_SetRendererInterruptCallback, OH_AudioStreamBuilder_SetRendererOutputDeviceChangeCallback
 * and OH_AudioStreamBuilder_SetRendererErrorCallback.
 * @since 10
 *
 * @param builder Reference provided by OH_AudioStreamBuilder_Create()
 * @param callbacks Callbacks to the functions that will process renderer stream.
 * @param userData Pointer to an application data structure that will be passed to the callback functions.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM}:
 *                                                 1.The param of builder is nullptr;
 *                                                 2.StreamType invalid.
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetRendererCallback(OH_AudioStreamBuilder* builder,
    OH_AudioRenderer_Callbacks callbacks, void* userData);

/**
 * @brief Set the callback when the output device of an audio renderer changed.
 *
 * @since 11
 *
 * @param builder Reference provided by OH_AudioStreamBuilder_Create()
 * @param callback Callback to the function that will process this device change event.
 * @param userData Pointer to an application data structure that will be passed to the callback functions.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM}:
 *                                                 1.The param of builder is nullptr;
 *                                                 2.StreamType invalid.
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetRendererOutputDeviceChangeCallback(OH_AudioStreamBuilder* builder,
    OH_AudioRenderer_OutputDeviceChangeCallback callback, void* userData);

/**
 * @brief Set the privacy of audio render.
 *
 * @since 12
 *
 * @param builder Builder provided by OH_AudioStreamBuilder_Create()
 * @param privacy Privacy type.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM}:
 *                                                 1.The param of builder is nullptr;
 *                                                 2.StreamType invalid.
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetRendererPrivacy(OH_AudioStreamBuilder* builder,
    OH_AudioStream_PrivacyType privacy);

/**
 * Set the callbacks for the capturer client
 *
 * @deprecated since 20
 * @useinstead Set the callback functions separately using OH_AudioStreamBuilder_SetCapturerReadDataCallback,
 * OH_AudioStreamBuilder_SetCapturerDeviceChangeCallback, OH_AudioStreamBuilder_SetCapturerInterruptCallback
 * and OH_AudioStreamBuilder_SetCapturerErrorCallback.
 * @since 10
 *
 * @param builder Reference provided by OH_AudioStreamBuilder_Create()
 * @param callbacks Callbacks to the functions that will process capturer stream.
 * @param userData Pointer to an application data structure that will be passed to the callback functions.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM}:
 *                                                 1.The param of builder is nullptr;
 *                                                 2.StreamType invalid.
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetCapturerCallback(OH_AudioStreamBuilder* builder,
    OH_AudioCapturer_Callbacks callbacks, void* userData);

/**
 * @brief Creates an audio renderer instance.
 * <br>The created audio renderer uses all the configured audio parameters and callbacks. The valid ranges and
 * permission requirements of relevant parameters are validated at this time.
 *
 * In API version 26.1.0 and later, your application can create ultra-low-latency audio streams. To create such an audio
 * stream,
 * your application must hold the `ohos.permission.USE_ULTRA_FAST_AUDIO_STREAM` permission.
 * If the permission is not granted, the function returns {@link AUDIOSTREAM_RESULT_ERROR_PERMISSION_DENIED}.
 * If the current hardware does not support the ultra-low-latency mode, {@link AUDIOSTREAM_ERROR_UNSUPPORTED_ABILITY} is
 * returned.
 *
 * @param builder [in] Pointer to the builder instance created by calling {@link OH_AudioStreamBuilder_Create}.
 * @param audioRenderer [out] Pointer to a variable that receives the created audio renderer instance.
 * @return <ul>
 *     <li>{@link AUDIOSTREAM_SUCCESS}: The function is executed successfully. </li>
 *     <li>{@link AUDIOSTREAM_ERROR_INVALID_PARAM}:
 *     1. The **builder** parameter is a null pointer. 2. The stream created by **builder** is not of the renderer type.
 *     3. The **OHAudioRenderer** instance fails to be created. The possible cause is that the audio service is abnormal
 *     or the system resources are insufficient. </li>
 *     <li>{@link AUDIOSTREAM_RESULT_ERROR_PERMISSION_DENIED}: The required permission is not granted. [since 26.1.0]
 *     </li>
 *     <li>{@link AUDIOSTREAM_ERROR_UNSUPPORTED_ABILITY}: The current hardware does not support the ultra-low-latency
 *     mode. [since 26.1.0]</li>
 *     </ul>
 * @since 10
 */
OH_AudioStream_Result OH_AudioStreamBuilder_GenerateRenderer(OH_AudioStreamBuilder* builder,
    OH_AudioRenderer** audioRenderer);

/**
 * @brief Creates an audio capturer instance.
 * <br>The created audio capturer uses all the configured audio parameters and callbacks. The valid ranges and
 * permission requirements of relevant parameters are validated at this time.
 *
 * In API version 26.1.0 and later, your application can create ultra-low-latency audio streams. To create such an audio
 * stream,
 * your application must hold the `ohos.permission.USE_ULTRA_FAST_AUDIO_STREAM` permission.
 * If the permission is not granted, the function returns {@link AUDIOSTREAM_RESULT_ERROR_PERMISSION_DENIED}.
 * If the current hardware does not support the ultra-low-latency mode, {@link AUDIOSTREAM_ERROR_UNSUPPORTED_ABILITY} is
 * returned.
 *
 * @param builder [in] Pointer to the builder instance created by calling {@link OH_AudioStreamBuilder_Create}.
 * @param audioCapturer [out] Pointer to a variable that receives the created audio capturer instance.
 * @return <ul>
 *     <li>{@link AUDIOSTREAM_SUCCESS}: The function is executed successfully. </li>
 *     <li>{@link AUDIOSTREAM_ERROR_INVALID_PARAM}:
 *     1. The **builder** parameter is a null pointer. 2. The stream created by **builder** is not of the capturer type.
 *     3. The **OHAudioCapturer** instance fails to be created. The possible cause is that the audio service is
 *     abnormal, the system resources are insufficient, or the required permission is not granted. </li>
 *     <li>{@link AUDIOSTREAM_RESULT_ERROR_PERMISSION_DENIED}: The required permission is not granted. [since 26.1.0]
 *     </li>
 *     <li>{@link AUDIOSTREAM_ERROR_UNSUPPORTED_ABILITY}: The current hardware does not support the ultra-low-latency
 *     mode. [since 26.1.0]</li>
 *     </ul>
 * @since 10
 */
OH_AudioStream_Result OH_AudioStreamBuilder_GenerateCapturer(OH_AudioStreamBuilder* builder,
    OH_AudioCapturer** audioCapturer);

/**
 * Set the data frame size for each callback, use this function if the application requires a specific number
 * of frames for processing.
 * The frame size should be at least the size device process at one time, and less than half the internal
 * buffer capacity.
 *
 * @since 11
 *
 * @param builder Reference provided by OH_AudioStreamBuilder_Create()
 * @param frameSize  The data frame size for each callback.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of builder is nullptr.
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetFrameSizeInCallback(OH_AudioStreamBuilder* builder,
    int32_t frameSize);

/**
 * @brief Set the callback of writing metadata to the renderer client
 *
 * @since 12
 *
 * @param builder Reference provided by OH_AudioStreamBuilder_Create()
 * @param callback Callback to the functions that will write audio data with metadata to the renderer.
 * @param userData Pointer to an application data structure that will be passed to the callback functions.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM}:
 *                                                 1.The param of builder is nullptr;
 *                                                 2.StreamType invalid.
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetWriteDataWithMetadataCallback(OH_AudioStreamBuilder* builder,
    OH_AudioRenderer_WriteDataWithMetadataCallback callback, void* userData);

/**
 * @brief Set the interrupt mode of the stream client
 *
 * @since 12
 *
 * @param builder Reference provided by OH_AudioStreamBuilder_Create()
 * @param mode The audio interrupt mode
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM}:
 *                                                 1.The param of builder is nullptr;
 *                                                 2.The param of mode invalid;
 *                                                 3.StreamType invalid.
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetRendererInterruptMode(OH_AudioStreamBuilder* builder,
    OH_AudioInterrupt_Mode mode);

/**
 * @brief Set the callback of writing data to renderer client.
 *
 * This function is similar with {@link OH_AudioStreamBuilder_SetRendererCallback}. Only the last callback set by
 * OH_AudioStreamBuilder_SetRendererCallback or this function will become effective.
 *
 * @param builder Builder provided by OH_AudioStreamBuilder_Create()
 * @param callback Callback to functions that will write audio data to renderer client.
 * @param userData Pointer to an application data structure that will be passed to the callback functions.
 * @return Result code.
 *     {@link AUDIOSTREAM_SUCCESS} Success.
 *     {@link AUDIOSTREAM_ERROR_INVALID_PARAM} Parameter is invalid, e.g. builder is nullptr, e.t.c.
 * @since 12
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetRendererWriteDataCallback(OH_AudioStreamBuilder* builder,
    OH_AudioRenderer_OnWriteDataCallback callback, void* userData);

/**
 * @brief Set the callback of writing data to renderer client.
 *
 * This function is similar with {@link OH_AudioStreamBuilder_SetRendererWriteDataCallback}. Only the last callback set
 * by OH_AudioStreamBuilder_SetRendererWriteDataCallback or this function will become effective. Different with
 * OH_AudioStreamBuilder_SetRendererWriteDataCallback, the callback in this function can return audio data of any
 * length.
 *
 * @param builder Builder provided by OH_AudioStreamBuilder_Create()
 * @param callback Callback to functions that will write audio data to renderer client.
 * @param userData Pointer to an application data structure that will be passed to the callback functions.
 * @return Result code.
 *     {@link AUDIOSTREAM_SUCCESS} Success.
 *     {@link AUDIOSTREAM_ERROR_INVALID_PARAM} Parameter is invalid, e.g. builder is nullptr, e.t.c.
 * @since 20
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetRendererWriteDataCallbackAdvanced(OH_AudioStreamBuilder* builder,
    OH_AudioRenderer_OnWriteDataCallbackAdvanced callback, void* userData);

/**
 * Set the renderer volume mode of the stream client
 *
 * @param builder Reference provided by OH_AudioStreamBuilder_Create()
 * @param volumeMode Set the volume mode for the renderer client.
 * @return Function result code:
 *         {@link AUDIOSTREAM_SUCCESS} If the execution is successful.
 *         {@link AUDIOSTREAM_ERROR_INVALID_PARAM}:
 *                                                 1.The param of builder is nullptr;
 *                                                 2.The param of volumeMode invalid.
 * @since 19
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetVolumeMode(OH_AudioStreamBuilder* builder,
    OH_AudioStream_VolumeMode volumeMode);

/**
 * @brief Sets a callback to handle interrupt events for an AudioRenderer instance. This function is similar to
 * {@link OH_AudioStreamBuilder_SetRendererCallback}. If both OH_AudioStreamBuilder_SetRendererCallback and this
 * function are called, the most recently set callback takes effect.
 *
 * @param builder Builder instance, which is generated by OH_AudioStreamBuilder_Create().
 * @param callback Callback used to handle the interrupt events.
 * @param userData Pointer to user-defined data, which will be passed back to the application in the callback.
 * @return Result code.
 *     {@link AUDIOSTREAM_SUCCESS} is returned if the operation is successful.
 *     {@link AUDIOSTREAM_ERROR_INVALID_PARAM} is returned if a parameter is invalid, for example, if builder
 * is nullptr.
 * @since 20
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetRendererInterruptCallback(OH_AudioStreamBuilder* builder,
    OH_AudioRenderer_OnInterruptCallback callback, void* userData);

/**
 * @brief Sets a callback to handle error events for an AudioRenderer instance.
 * This function is similar to {@link OH_AudioStreamBuilder_SetRendererCallback}. If both
 * OH_AudioStreamBuilder_SetRendererCallback and this function are called, the most recently set callback takes
 * effect.
 *
 * @param builder Builder instance, which is generated by OH_AudioStreamBuilder_Create().
 * @param callback Callback used to handle the error events.
 * @param userData Pointer to user-defined data, which will be passed back to the application in the callback.
 * @return Result code.
 *     {@link AUDIOSTREAM_SUCCESS} is returned if the operation is successful.
 *     {@link AUDIOSTREAM_ERROR_INVALID_PARAM} is returned if a parameter is invalid, for example, if builder
 * is nullptr.
 * @since 20
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetRendererErrorCallback(OH_AudioStreamBuilder* builder,
    OH_AudioRenderer_OnErrorCallback callback, void* userData);

/**
 * @brief Sets a callback to handle audio data read events for an AudioCapturer instance. This function is
 * similar to {@link OH_AudioStreamBuilder_SetCapturerCallback}. If both {@link
 * OH_AudioStreamBuilder_SetCapturerCallback} and this function are called, the most recently set callback takes
 * effect.
 *
 * @param builder Builder instance, which is generated by OH_AudioStreamBuilder_Create().
 * @param callback Callback used to handle incoming audio data.
 * @param userData Pointer to user-defined data, which will be passed back to the application in the callback.
 * @return Result code.
 *     {@link AUDIOSTREAM_SUCCESS} is returned if the operation is successful.
 *     {@link AUDIOSTREAM_ERROR_INVALID_PARAM} is returned if a parameter is invalid, for example, if builder
 * is nullptr.
 * @since 20
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetCapturerReadDataCallback(OH_AudioStreamBuilder* builder,
    OH_AudioCapturer_OnReadDataCallback callback, void* userData);

/**
 * @brief Sets a callback to handle device change events for an AudioCapturer instance. This function is
 * similar to {@link OH_AudioStreamBuilder_SetCapturerCallback}. If both OH_AudioStreamBuilder_SetCapturerCallback
 * and this function are called, the most recently set callback takes effect.
 *
 * @param builder Builder instance, which is generated by OH_AudioStreamBuilder_Create().
 * @param callback Callback used to handle the device change events.
 * @param userData Pointer to user-defined data, which will be passed back to the application in the callback.
 * @return Result code.
 *     {@link AUDIOSTREAM_SUCCESS} is returned if the operation is successful.
 *     {@link AUDIOSTREAM_ERROR_INVALID_PARAM} is returned if a parameter is invalid, for example, if builder
 * is nullptr.
 * @since 20
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetCapturerDeviceChangeCallback(OH_AudioStreamBuilder* builder,
    OH_AudioCapturer_OnDeviceChangeCallback callback, void* userData);

/**
 * @brief Sets a callback to handle interrupt events for an AudioCapturer instance.
 * This function is similar to {@link OH_AudioStreamBuilder_SetCapturerCallback}. If both
 * OH_AudioStreamBuilder_SetCapturerCallback and this function are called, the most recently set callback takes
 * effect.
 *
 * @param builder Builder instance, which is generated by OH_AudioStreamBuilder_Create().
 * @param callback Callback used to handle the interrupt events.
 * @param userData Pointer to user-defined data, which will be passed back to the application in the callback.
 * @return Result code.
 *     {@link AUDIOSTREAM_SUCCESS} is returned if the operation is successful.
 *     {@link AUDIOSTREAM_ERROR_INVALID_PARAM} is returned if a parameter is invalid, for example, if builder
 * is nullptr.
 * @since 20
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetCapturerInterruptCallback(OH_AudioStreamBuilder* builder,
    OH_AudioCapturer_OnInterruptCallback callback, void* userData);

/**
 * @brief Sets a callback to handle error events for an AudioCapturer instance. This function is similar to
 * {@link OH_AudioStreamBuilder_SetCapturerCallback}. If both OH_AudioStreamBuilder_SetCapturerCallback and this
 * function are called, the most recently set callback takes effect.
 *
 * @param builder Builder instance, which is generated by OH_AudioStreamBuilder_Create().
 * @param callback Callback used to handle the error events.
 * @param userData Pointer to user-defined data, which will be passed back to the application in the callback.
 * @return Result code.
 *     {@link AUDIOSTREAM_SUCCESS} is returned if the operation is successful.
 *     {@link AUDIOSTREAM_ERROR_INVALID_PARAM} is returned if a parameter is invalid, for example, if builder
 * is nullptr.
 * @since 20
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetCapturerErrorCallback(OH_AudioStreamBuilder* builder,
    OH_AudioCapturer_OnErrorCallback callback, void* userData);

/**
 * @brief Set audio capturer configuration, if app want its recorder only to be muted instead of interrupted.
 *
 * @param builder reference provided by OH_AudioStreamBuilder_Create()
 * @param muteWhenInterrupted use {@code true} if application want to be muted instead of interrupted.
 * @return function result code:
 *     {@link AUDIOSTREAM_SUCCESS} if the execution is successful.
 *     {@link AUDIOSTREAM_ERROR_INVALID_PARAM} the param of builder is nullptr.
 * @since 20
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetCapturerWillMuteWhenInterrupted(OH_AudioStreamBuilder* builder,
    bool muteWhenInterrupted);

/**
 * @brief Set the callback of fast status change event for audio renderer.
 *
 * @param builder Builder provided by OH_AudioStreamBuilder_Create()
 * @param callback Callback function that will recevie the fast status change event.
 * @param userData Pointer to an application data structure that will be passed to the callback functions.
 * @return
 *     {@link AUDIOSTREAM_SUCCESS} if the execution is successful.
 *     {@link AUDIOSTREAM_ERROR_INVALID_PARAM} the param of builder or callback is nullptr.
 * @since 20
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetRendererFastStatusChangeCallback(OH_AudioStreamBuilder* builder,
    OH_AudioRenderer_OnFastStatusChange callback, void* userData);

/**
 * @brief Set the callback of fast status change event for audio capturer.
 *
 * @param builder Builder provided by OH_AudioStreamBuilder_Create()
 * @param callback Callback function that will recevie the fast status change event.
 * @param userData Pointer to an application data structure that will be passed to the callback functions.
 * @return
 *     {@link AUDIOSTREAM_SUCCESS} if the execution is successful.
 *     {@link AUDIOSTREAM_ERROR_INVALID_PARAM} the param of builder or callback is nullptr.
 * @since 20
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetCapturerFastStatusChangeCallback(OH_AudioStreamBuilder* builder,
    OH_AudioCapturer_OnFastStatusChange callback, void* userData);

/**
 * @brief Sets if the audio capturer can capture the audio data affected by loopback effect.
 * When the same process enables reverb effect for audio loopback in hardware mode, and the
 * target audio capturer is in {@link AUDIOSTREAM_LATENCY_MODE_FAST} mode, this function
 * will take effect.
 *
 * @param builder reference provided by OH_AudioStreamBuilder_Create().
 * @param enabled Whether application want to get audio data affected by loopback effect.
 * @return function result code:
 *     {@link AUDIOSTREAM_SUCCESS} if the execution is successful.
 *     {@link AUDIOSTREAM_ERROR_INVALID_PARAM} the param of builder is nullptr.
 * @since 26.0.0
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetCapturerLoopbackEffectEnabled(
    OH_AudioStreamBuilder* builder, bool enabled);

/**
 * Sets target mode when using playback capture. Mode will decide what kind of streams to capture.
 * This function is only available for {@link #AUDIOSTREAM_TYPE_CAPTURER} type.
 * After setting playback capture mode, the {@link #OH_AudioStream_SourceType} will be ignored, so
 * caller do not need to use {@link #OH_AudioStreamBuilder_SetCapturerInfo} if you only want to capture
 * playback streams.
 *
 * Note that playback capture is only available for specific system applications at first, others do
 * not have authorization. But since API version 26.0.0, this function supports the use of any application.
 *
 * @param builder Reference provided by OH_AudioStreamBuilder_Create().
 * @param mode The playback capture mode to set. This can be a combination of the available
 * {@link #OH_AudioStream_PlaybackCaptureMode}.
 * @return <ul>
 *     <li>{@link #AUDIOSTREAM_SUCCESS} If the execution is successful.</li>
 *     <li>{@link #AUDIOSTREAM_ERROR_INVALID_PARAM} 1.The param of builder is nullptr;
 *                        2.The param of mode is invalid.</li>
 *     </ul>
 * @since 23
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetPlaybackCaptureMode(OH_AudioStreamBuilder* builder,
    uint32_t mode);

/**
 * @brief Sets the callback to receive when the sensitive warning message playback is finished for
 * voice downlink capturer stream.
 * This function is only needed when using {@link AUDIOSTREAM_SOURCE_TYPE_VOICE_DOWNLINK} to record.
 * This callback must be successfully set, otherwise the capturer can not be created.
 * The sensitive warning message will be automatically added to the voice data sent to the other
 * end of the call right after the audio capturer is created.
 * The application should wait for the callback result before starting the capturer, otherwise an
 * error will be returned by {@link OH_AudioCapturer_Start}.
 * Make sure the audio capturer is created after the voice call started, otherwise an
 * error will be returned by {@link OH_AudioStreamBuilder_GenerateCapturer}.
 *
 * @param builder The pointer to the {@link OH_AudioStreamBuilder} object created
 *     by {@link OH_AudioStreamBuilder_Create}.
 * @param callback Callback to the functions that will process capturer stream, NULL value is not allowed.
 * @param userData The pointer to user data, which will be passed back to the application in the callback.
 *     If application does not need to pass any data, NULL value is also allowed. But if data is not NULL, the
 *        caller should check whether the data is still valid when receive the callback.
 * @return <ul>
 *         <li>{@link AUDIOSTREAM_SUCCESS} If the execution is successful.</li>
 *         <li>{@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of builder or callback is nullptr.</li>
 *         </ul>
 * @since 26.0.0
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetSensitiveRecordPermitCallback(
    OH_AudioStreamBuilder* builder,
    OH_AudioCapturer_SensitiveRecordPermitCallback callback,
    void* userData);

/**
 * @brief Sets phone number and token for voice downlink capturer stream.
 * This function is only needed when using {@link AUDIOSTREAM_SOURCE_TYPE_VOICE_DOWNLINK} to record.
 * The phone number and token must be successfully set, otherwise the capturer can not be created. They
 * will be used to check whether the voice downlink capturer matches the cellular call.
 *
 * @param builder The pointer to the {@link OH_AudioStreamBuilder} object created
 *     by {@link OH_AudioStreamBuilder_Create}.
 * @param cellularRecordPhoneNum The phone number for the target cellular call, which is used in makeCallWithToken(),
 *     NULL value is not allowed.
 * @param cellularRecordToken The token for the target cellular call, which can be obtained by makeCallWithToken()
 *     function from call management, NULL value is not allowed.
 * @return <ul>
 *         <li>{@link AUDIOSTREAM_SUCCESS} If the execution is successful.</li>
 *         <li>{@link AUDIOSTREAM_ERROR_INVALID_PARAM} The param of builder,
 *              cellularRecordPhoneNum or cellularRecordToken is nullptr.</li>
 *         </ul>
 * @since 26.0.0
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetCellularRecordSecurityParams(
    OH_AudioStreamBuilder* builder, const char* cellularRecordPhoneNum, const char* cellularRecordToken);

/**
 * @brief Sets whether the low-power mode is allowed for the audio playback stream. This interface can only be used by
 * the audio playback stream constructor. When the audio playback scenario is music or book listening, the system plays
 * the audio in low-power mode by default, which reduces power consumption when the audio is played in the background.
 * However, in low-power mode, a large amount of data is buffered in the audio system. Therefore, this mode is not
 * applicable to scenarios where audio data is generated in real time. In this case, developers can set this mode not to
 * be used.
 * @param builder [in] Point to the constructor instance created by {@link OH_AudioStreamBuilder_Create}.
 * @param allowed [in] Indicates whether to enable the low-power mode. The default value is true.
 * @return <ul>
 *     <li>{@link #AUDIOSTREAM_SUCCESS}Interface invoking succeeded</li>
 *     <li>{@link #AUDIOSTREAM_ERROR_INVALID_PARAM} 1. The builder parameter is a null pointer. 2. The builder is not a
 *     playback stream type. </li>
 *     </ul>
 * @since 26.1.0
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetOffloadAllowed(OH_AudioStreamBuilder* builder, bool allowed);

/**
 * @brief Indicates whether to keep the audio channel running when the audio is muted. The default value is false. By
 * default, mute data is played, including volume 0 and input mute data. After detecting the mute data, the system stops
 * the audio channel and hardware to save power consumption. When the audio data is restored, the system is restored
 * immediately. However, the recovery takes a short period of time. If the application needs to keep the channel running
 * when playing mute data to ensure that the data output time is fixed, you can disable this function by calling this
 * API. The close effect is valid only during the running phase of the audio playback stream.
 * @param builder [in] Point to the constructor instance created by {@link OH_AudioStreamBuilder_Create}.
 * @param keepActive [in] Indicates whether to keep the audio channel running when the audio is muted. The value
 *     true indicates that the audio channel is kept. The value false indicates that the audio channel is not kept. The
 *     default value is false.
 * @return <ul>
 *     <li>{@link #AUDIOSTREAM_SUCCESS}The interface is successfully invoked. </li>
 *     <li>{@link #AUDIOSTREAM_ERROR_INVALID_PARAM}
 *     1. The builder parameter is a null pointer.
 *     2. The builder is not a playback stream type. </li>
 *     </ul>
 * @since 26.1.0
 */
OH_AudioStream_Result OH_AudioStreamBuilder_SetKeepActiveOnSilence(OH_AudioStreamBuilder* builder, bool keepActive);

#ifdef __cplusplus
}
#endif

#endif // NATIVE_AUDIOSTREAM_BUILDER_H
/** @} */
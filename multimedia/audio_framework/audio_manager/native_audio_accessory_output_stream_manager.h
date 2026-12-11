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
 * @brief Provide audio accessory output stream manager C interface.
 *
 * @since 26.1.0
 */

/**
 * @file native_audio_accessory_output_stream_manager.h
 *
 * @brief Declare audio accessory output stream manager related interfaces.
 *
 * The output stream represents a virtual audio render sink. When an application
 * plays audio routed to a connected virtual output accessory, the framework
 * opens an output stream. The accessory reads playback audio data through
 * the Read interface and manages the stream lifecycle through the callbacks
 * declared in this file. The capability set includes lifecycle control
 * (start/stop/flush), data reading (Read), latency and frame position query.
 *
 * @library libohaudio.so
 * @syscap SystemCapability.Multimedia.Audio.Core
 * @kit AudioKit
 * @since 26.1.0
 */

#ifndef NATIVE_AUDIO_ACCESSORY_OUTPUT_STREAM_MANAGER_H
#define NATIVE_AUDIO_ACCESSORY_OUTPUT_STREAM_MANAGER_H

#include <stdbool.h>
#include <stdint.h>
#include "native_audio_accessory_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Callback invoked when an audio accessory opens an output stream.
 *
 * <b>Triggering condition:</b> When an app plays audio routed to the virtual output accessory, the audio framework
 * calls this callback.
 * The framework passes the information about the audio stream that is being opened so that the accessory can prepare
 * the corresponding rendering data channel.
 *
 * <b>Usage requirements:</b> In this callback, you must call
 * {@link OH_AudioAccessoryOutputStreamManager_RegisterStartCallback},
 * {@link OH_AudioAccessoryOutputStreamManager_RegisterStopCallback},
 * {@link OH_AudioAccessoryOutputStreamManager_RegisterReleaseCallback},
 * {@link OH_AudioAccessoryOutputStreamManager_RegisterLatencyCallback},
 * {@link OH_AudioAccessoryOutputStreamManager_RegisterFramePositionCallback},
 * and {@link OH_AudioAccessoryOutputStreamManager_RegisterFlushCallback}
 * to register the required stream callbacks. These callbacks can be registered only when this callback is invoked.
 * @param accessory [in] Audio accessory that opens the stream.
 * @param stream [in] Reference to the newly created output stream. Use this handle to register a callback by
 *     calling *Register...Callback*.
 * @param streamInfo [in] Pointer to the information of the audio stream that is being opened. This parameter
 *     describes the requested stream format.
 *     The accessory can use this information to configure its rendering data path.
 * @return <ul>
 *     <li>**true**: Accept the stream. </li>
 *     <li>**false**: Reject the stream. </li>
 *     </ul>
 * @see OH_Audio_AccessoryOutputStreamManager_RegisterStartCallback
 * @since 26.1.0
 */
typedef bool (*OH_Audio_Accessory_OpenOutputStreamCallback)(
    OH_AudioAccessory *accessory,
    OH_Audio_AccessoryOutputStream *stream,
    OH_AudioStreamInfo *streamInfo);

/**
 * @brief Enumerates the user authorization statuses for connecting a virtual speaker (output accessory).
 * @since 26.1.0
 */
typedef enum {
    /**
     * @brief The user has authorized the virtual speaker. The caller can call
     * {@link OH_AudioAccessoryManager_Connected} to connect the accessory.
     * @since 26.1.0
     */
    OH_AUDIO_ACCESSORY_OUTPUT_AUTHORIZATION_STATE_AUTHORIZED = 0,

    /**
     * @brief The user rejects to grant authorization. The accessory cannot be connected. The caller can request
     * authorization again.
     * @since 26.1.0
     */
    OH_AUDIO_ACCESSORY_OUTPUT_AUTHORIZATION_STATE_DENIED = 1,

    /**
     * @brief Authorization fails due to an internal system error(for example, an audio service error). The caller can
     * retry.
     * @since 26.1.0
     */
    OH_AUDIO_ACCESSORY_OUTPUT_AUTHORIZATION_STATE_FAILED = 2
} OH_Audio_AccessoryOutputAuthorizationState;

/**
 * @brief Callback used to return the user authorization result for a virtual speaker (output accessory).
 *
 * <b>Triggering condition:</b> After the caller calls {@link OH_AudioAccessoryManager_RequestOutputAuthorization},
 * the system asynchronously processes the user authorization. When the user grants or rejects to grant the
 * authorization, or a system error occurs, the framework uses this callback to return the final state.
 * @param accessory [in] Audio accessory that is being authorized.
 * @param userData [in] User data pointer passed through {@link OH_AudioAccessoryManager_RequestOutputAuthorization}
 *     during request of authorization.
 * @param state [in] Final authorization state. Only when the state is
 *     {@link AUDIO_ACCESSORY_OUTPUT_AUTHORIZATION_STATE_AUTHORIZED},
 * the caller is allowed to call {@link OH_AudioAccessoryManager_Connected}.
 * @since 26.1.0
 */
typedef void (*OH_Audio_Accessory_OnOutputAuthorizationCallback)(
    OH_AudioAccessory *accessory,
    void *userData,
    OH_Audio_AccessoryOutputAuthorizationState state);

/**
 * @brief Callback for the output stream start event.
 *
 * <b>Triggering condition:</b> This callback is triggered when the stream is successfully started and the playback
 * audio data is ready to be read.
 * After a result is returned using this callback, you can call {@link OH_Audio_AccessoryOutputStreamManager_Read} to
 * read the playback audio data.
 * @param accessory [in] Audio accessory that owns the stream.
 * @param stream [in] Reference to the started output stream.
 * @return <ul>
 *     <li>**true**: The start event is successfully processed. </li>
 *     <li>**false**: The start event fails to be processed. </li>
 *     </ul>
 * @since 26.1.0
 */
typedef bool (*OH_Audio_AccessoryOutputStream_StartCallback)(
    OH_AudioAccessory *accessory, OH_Audio_AccessoryOutputStream *stream);

/**
 * @brief Callback invoked when the output stream is stopped.
 *
 * <b>Triggering condition:</b> This callback is triggered when the stream is stopped.
 * After a result is returned using this callback, you must stop calling
 * {@link OH_Audio_AccessoryOutputStreamManager_Read}. The stream handle is still valid and can be started again.
 * @param accessory [in] Audio accessory that owns the stream.
 * @param stream [in] Reference to the stopped output stream.
 * @return <ul>
 *     <li>**true**: The stop event is successfully processed. </li>
 *     <li>**false**: The stop event fails to be processed. </li>
 *     </ul>
 * @since 26.1.0
 */
typedef bool (*OH_Audio_AccessoryOutputStream_StopCallback)(
    OH_AudioAccessory *accessory, OH_Audio_AccessoryOutputStream *stream);

/**
 * @brief Callback invoked when the output stream is released.
 *
 * <b>Triggering condition:</b> This callback is triggered when the stream is being released. This is the last callback
 * for the stream.
 * After a result is returned using this callback, the stream handle becomes invalid and cannot be used anymore.
 * @param accessory [in] Audio accessory that owns the stream.
 * @param stream [in] Reference to the released output stream.
 * @return <ul>
 *     <li>**true**: The release event is successfully processed. </li>
 *     <li>**false**: The release event fails to be processed. </li>
 *     </ul>
 * @since 26.1.0
 */
typedef bool (*OH_Audio_AccessoryOutputStream_ReleaseCallback)(
    OH_AudioAccessory *accessory, OH_Audio_AccessoryOutputStream *stream);

/**
 * @brief Callback used to query the current latency of an output stream.
 *
 * <b>Triggering condition:</b> This callback is triggered when the framework needs to obtain the current latency
 * reported by the accessory stream.
 * @param accessory [in] Audio accessory that owns the stream.
 * @param stream [in] Reference to the output stream.
 * @param latency [out] Latency, in milliseconds.
 * @return <ul>
 *     <li>**true**: The latency is successfully obtained. </li>
 *     <li>**false**: The latency fails to be obtained. </li>
 *     </ul>
 * @since 26.1.0
 */
typedef bool (*OH_Audio_AccessoryOutputStream_GetLatencyCallback)(
    OH_AudioAccessory *accessory, OH_Audio_AccessoryOutputStream *stream,
    uint32_t *latency);

/**
 * @brief Callback used to query the current frame position of an output stream.
 *
 * <b>Triggering condition:</b> This callback is triggered when the framework needs to obtain the current playback
 * position reported by the accessory stream.
 * @param accessory [in] Audio accessory that owns the stream.
 * @param stream [in] Reference to the output stream.
 * @param frames [out] Number of audio frames that have been played since the output stream was successfully started
 *     last time.
 * @param timestamp [out] Timestamp corresponding to {@p frames}.
 *     The timestamp must be based on the {@link CLOCK_MONOTONIC} time base, in nanoseconds.
 *     It indicates the time when the frame identified by {@p frames} was played.
 * @return <ul>
 *     <li>**true**: The position is successfully obtained. </li>
 *     <li>**false**: The position fails to be obtained. </li>
 *     </ul>
 * @since 26.1.0
 */
typedef bool (*OH_Audio_AccessoryOutputStream_GetFramePositionCallback)(
    OH_AudioAccessory *accessory, OH_Audio_AccessoryOutputStream *stream,
    uint64_t *frames, int64_t *timestamp);

/**
 * @brief Callback used to refresh an output stream. The buffered playback data is discarded.
 * @param accessory [in] Audio accessory that owns the stream.
 * @param stream [in] Reference to the output stream.
 * @return **true**: the operation is successful; **false**: the operation fails.
 * @since 26.1.0
 */
typedef bool (*OH_Audio_AccessoryOutputStream_FlushCallback)(
    OH_AudioAccessory *accessory, OH_Audio_AccessoryOutputStream *stream);

/**
 * @brief Registers a callback for the output stream start event.
 *
 * <b>Key constraints: registration timing</b>
 *
 * This function must be called during the execution of {@link OH_Audio_Accessory_OpenOutputStreamCallback}.
 * If this function is called at any other time, {@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE} will be returned.
 *
 * <b>Requirement:</b> This callback must be registered. If this callback is not registered, the audio framework will
 * refuse to create the stream and trigger cleanup.
 * @param stream [in] Handle to the output stream.
 * @param callback [in] Pointer to the callback function. This parameter cannot be null.
 * @return <ul>
 *     <li>{@link AUDIOCOMMON_RESULT_SUCCESS}: The function is executed successfully. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}: The parameter is null. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}: It is
 *     called outside of {@link OH_Audio_Accessory_OpenOutputStreamCallback} or the stream has been released. </li>
 *     </ul>
 * @since 26.1.0
 */
OH_AudioCommon_Result OH_Audio_AccessoryOutputStreamManager_RegisterStartCallback(
    OH_Audio_AccessoryOutputStream *stream,
    OH_Audio_AccessoryOutputStream_StartCallback callback);

/**
 * @brief Registers a callback for the output stream stop event.
 *
 * <b>Key constraints: registration timing</b>
 *
 * This function must be called during the execution of {@link OH_Audio_Accessory_OpenOutputStreamCallback}.
 * If this function is called at any other time, {@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE} will be returned.
 *
 * <b>Requirement:</b> This callback must be registered. If this callback is not registered, the audio framework will
 * refuse to create the stream and trigger cleanup.
 * @param stream [in] Handle to the output stream.
 * @param callback [in] Pointer to the callback function. This parameter cannot be null.
 * @return <ul>
 *     <li>{@link AUDIOCOMMON_RESULT_SUCCESS}: The function is executed successfully. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}: The parameter is null. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}: It is
 *     called outside of {@link OH_Audio_Accessory_OpenOutputStreamCallback} or the stream has been released. </li>
 *     </ul>
 * @since 26.1.0
 */
OH_AudioCommon_Result OH_Audio_AccessoryOutputStreamManager_RegisterStopCallback(
    OH_Audio_AccessoryOutputStream *stream,
    OH_Audio_AccessoryOutputStream_StopCallback callback);

/**
 * @brief Registers a callback for the output stream release event.
 *
 * <b>Key constraints: registration timing</b>
 *
 * This function must be called during the execution of {@link OH_Audio_Accessory_OpenOutputStreamCallback}.
 * If this function is called at any other time, {@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE} will be returned.
 *
 * <b>Requirement:</b> This callback must be registered. If this callback is not registered, the audio framework will
 * refuse to create the stream and trigger cleanup.
 * @param stream [in] Handle to the output stream.
 * @param callback [in] Pointer to the callback function. This parameter cannot be null.
 * @return <ul>
 *     <li>{@link AUDIOCOMMON_RESULT_SUCCESS}: The function is executed successfully. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}: The parameter is null. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}: It is
 *     called outside of {@link OH_Audio_Accessory_OpenOutputStreamCallback} or the stream has been released. </li>
 *     </ul>
 * @since 26.1.0
 */
OH_AudioCommon_Result OH_Audio_AccessoryOutputStreamManager_RegisterReleaseCallback(
    OH_Audio_AccessoryOutputStream *stream,
    OH_Audio_AccessoryOutputStream_ReleaseCallback callback);

/**
 * @brief Registers a callback for querying the output stream latency.
 *
 * <b>Key constraints: registration timing</b>
 *
 * This function must be called during the execution of {@link OH_Audio_Accessory_OpenOutputStreamCallback}.
 * If this function is called at any other time, {@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE} will be returned.
 *
 * <b>Requirement:</b> This callback must be registered. If this callback is not registered, the audio framework will
 * refuse to create the stream and trigger cleanup.
 * @param stream [in] Handle to the output stream.
 * @param callback [in] Pointer to the callback function. This parameter cannot be null.
 * @return <ul>
 *     <li>{@link AUDIOCOMMON_RESULT_SUCCESS}: The function is executed successfully. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}: The parameter is null. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}: It is
 *     called outside of {@link OH_Audio_Accessory_OpenOutputStreamCallback} or the stream has been released. </li>
 *     </ul>
 * @since 26.1.0
 */
OH_AudioCommon_Result OH_Audio_AccessoryOutputStreamManager_RegisterLatencyCallback(
    OH_Audio_AccessoryOutputStream *stream,
    OH_Audio_AccessoryOutputStream_GetLatencyCallback callback);

/**
 * @brief Registers a callback for querying the frame position of an output stream.
 *
 * <b>Key constraints: registration timing</b>
 *
 * This function must be called during the execution of {@link OH_Audio_Accessory_OpenOutputStreamCallback}.
 * If this function is called at any other time, {@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE} will be returned.
 *
 * <b>Requirement:</b> This callback must be registered. If this callback is not registered, the audio framework will
 * refuse to create the stream and trigger cleanup.
 * @param stream [in] Handle to the output stream.
 * @param callback [in] Pointer to the callback function. This parameter cannot be null.
 * @return <ul>
 *     <li>{@link AUDIOCOMMON_RESULT_SUCCESS}: The function is executed successfully. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}: The parameter is null. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}: It is
 *     called outside of {@link OH_Audio_Accessory_OpenOutputStreamCallback} or the stream has been released. </li>
 *     </ul>
 * @since 26.1.0
 */
OH_AudioCommon_Result OH_Audio_AccessoryOutputStreamManager_RegisterFramePositionCallback(
    OH_Audio_AccessoryOutputStream *stream,
    OH_Audio_AccessoryOutputStream_GetFramePositionCallback callback);

/**
 * @brief Registers a callback for the output stream refresh event.
 *
 * <b>Key constraints: registration timing</b>
 *
 * This function must be called during the execution of {@link OH_Audio_Accessory_OpenOutputStreamCallback}.
 * If this function is called at any other time, {@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE} will be returned.
 *
 * <b>Requirement:</b> This callback must be registered. If this callback is not registered, the audio framework will
 * refuse to create the stream and trigger cleanup.
 * @param stream [in] Handle to the output stream.
 * @param callback [in] Pointer to the callback function. This parameter cannot be null.
 * @return <ul>
 *     <li>{@link AUDIOCOMMON_RESULT_SUCCESS}: The function is executed successfully. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}: The parameter is null. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}: It is
 *     called outside of {@link OH_Audio_Accessory_OpenOutputStreamCallback} or the stream has been released. </li>
 *     </ul>
 * @since 26.1.0
 */
OH_AudioCommon_Result OH_Audio_AccessoryOutputStreamManager_RegisterFlushCallback(
    OH_Audio_AccessoryOutputStream *stream,
    OH_Audio_AccessoryOutputStream_FlushCallback callback);

/**
 * @brief Reads audio data from the output stream of an audio accessory.
 *
 * This API is blocking. After this API is called, the function will be blocked until the entire frame of data is
 * successfully read or an error occurs.
 * Upon each call, 20 ms of audio data must be read. The caller must ensure that **dataSize** contains the same number
 * of bytes
 * as the 20 ms audio data in the current stream configuration. If not,
 * this function returns {@link AUDIOCOMMON_RESULT_ERROR_FRAME_LENGTH_MISMATCH}.
 * The caller must call this function to read 20 ms of audio data on each call.
 * The interval between two consecutive calls must also be 20 ms.
 * If the stream buffer does not contain enough readable data to fill an entire frame, this function is blocked until
 * sufficient data is available or an error occurs.
 * This API does not support partial frame reading. If the last frame contains less than 20 ms of audio data,
 * the caller can pad the data with zeros to 20 ms after reading it.
 *
 * <b>Call context and concurrency:</b>
 *
 * This function is non-reentrant for the same stream. It is recommended that the caller use only one thread to read
 * audio data from the same stream in serial mode.
 * If this function is called concurrently with the stop or release callback for the same stream, and the stop or
 * release operation is completed before a lock is acquired for this function,
 * this function returns {@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}.
 * @param stream [in] Handle to the output stream.
 * @param data [out] Pointer to the audio data buffer. This parameter cannot be null.
 * @param dataSize [in] Size of the audio data buffer, in bytes. The value must be greater than 0.
 * @return <ul>
 *     <li>{@link AUDIOCOMMON_RESULT_SUCCESS}: The function is executed successfully. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}: The parameter is null. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_FRAME_LENGTH_MISMATCH}:
 *     **dataSize** does not contain the same number of bytes as the 20 ms audio data in the current stream
 *     configuration. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}: The stream is not started or not all required stream
 *     callbacks are registered. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_SYSTEM}: The audio service process is dead. </li>
 *     </ul>
 * @since 26.1.0
 */
OH_AudioCommon_Result OH_Audio_AccessoryOutputStreamManager_Read(
    OH_Audio_AccessoryOutputStream *stream,
    uint8_t *data,
    uint32_t dataSize);

#ifdef __cplusplus
}
#endif

/** @} */
#endif // NATIVE_AUDIO_ACCESSORY_OUTPUT_STREAM_MANAGER_H
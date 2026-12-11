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
 * @brief 音频配件打开输出流的回调函数。
 *
 * <b>触发时机：</b>当应用播放路由到该虚拟输出配件的音频时，音频框架调用此回调。
 * 框架传递正在打开的音频流信息，以便配件准备相应的渲染数据通路。
 *
 * <b>使用要求：</b>在此回调中，必须调用
 * {@link OH_AudioAccessoryOutputStreamManager_RegisterStartCallback}、
 * {@link OH_AudioAccessoryOutputStreamManager_RegisterStopCallback}、
 * {@link OH_AudioAccessoryOutputStreamManager_RegisterReleaseCallback}、
 * {@link OH_AudioAccessoryOutputStreamManager_RegisterLatencyCallback}、
 * {@link OH_AudioAccessoryOutputStreamManager_RegisterFramePositionCallback}
 * 和{@link OH_AudioAccessoryOutputStreamManager_RegisterFlushCallback}
 * 注册必需的流回调。此回调是唯一允许注册回调的时机。
 * @param accessory [in] 打开流的音频配件。
 * @param stream [in] 新创建的输出流引用。使用此句柄通过Register...Callback注册回调。
 * @param streamInfo [in] 正在打开的流的音频流信息指针。此参数描述请求的流格式，
 *     配件可使用此信息配置其渲染数据通路。
 * @return <ul>
 *         <li>true：接受该流。</li>
 *         <li>false：不接受。</li>
 *         </ul>
 * @see OH_Audio_AccessoryOutputStreamManager_RegisterStartCallback
 * @since 26.1.0
 */
typedef bool (*OH_Audio_Accessory_OpenOutputStreamCallback)(
    OH_AudioAccessory *accessory,
    OH_Audio_AccessoryOutputStream *stream,
    OH_AudioStreamInfo *streamInfo);

/**
 * @brief 枚举虚拟扬声器（输出配件）上线的用户授权状态。
 * @since 26.1.0
 */
typedef enum {
    /**
     * @brief 用户已授权虚拟扬声器。调用方可调用{@link OH_AudioAccessoryManager_Connected}使配件上线。
     * @since 26.1.0
     */
    OH_AUDIO_ACCESSORY_OUTPUT_AUTHORIZATION_STATE_AUTHORIZED = 0,

    /**
     * @brief 用户拒绝授权。配件不得上线。调用方可再次请求授权。
     * @since 26.1.0
     */
    OH_AUDIO_ACCESSORY_OUTPUT_AUTHORIZATION_STATE_DENIED = 1,

    /**
     * @brief 因系统内部错误（如音频服务错误）导致授权失败。调用方可重试。
     * @since 26.1.0
     */
    OH_AUDIO_ACCESSORY_OUTPUT_AUTHORIZATION_STATE_FAILED = 2
} OH_Audio_AccessoryOutputAuthorizationState;

/**
 * @brief 接收虚拟扬声器（输出配件）用户授权结果的回调函数。
 *
 * <b>触发时机：</b>调用方调用{@link OH_AudioAccessoryManager_RequestOutputAuthorization}后，
 * 系统异步处理用户授权。当用户授权或拒绝，或发生系统错误时，框架通过此回调返回最终状态。
 * @param accessory [in] 正在授权的音频配件。
 * @param userData [in] 请求授权时通过{@link OH_AudioAccessoryManager_RequestOutputAuthorization}传入的用户数据指针。
 * @param state [in] 最终授权状态。仅当状态为{@link AUDIO_ACCESSORY_OUTPUT_AUTHORIZATION_STATE_AUTHORIZED}时，
 * 调用方才被允许调用{@link OH_AudioAccessoryManager_Connected}。
 * @since 26.1.0
 */
typedef void (*OH_Audio_Accessory_OnOutputAuthorizationCallback)(
    OH_AudioAccessory *accessory,
    void *userData,
    OH_Audio_AccessoryOutputAuthorizationState state);

/**
 * @brief 输出流启动事件回调函数。
 *
 * <b>触发时机：</b>流成功启动并准备好读取播放音频数据后触发。
 * 此回调返回后，可以调用{@link OH_Audio_AccessoryOutputStreamManager_Read}读取播放音频数据。
 * @param accessory [in] 拥有该流的音频配件。
 * @param stream [in] 已启动的输出流引用。
 * @return <ul>
 *          <li>true：启动事件处理成功。</li>
 *          <li>false：启动事件处理失败。</li>
 *          </ul>
 * @since 26.1.0
 */
typedef bool (*OH_Audio_AccessoryOutputStream_StartCallback)(
    OH_AudioAccessory *accessory, OH_Audio_AccessoryOutputStream *stream);

/**
 * @brief 输出流停止事件回调函数。
 *
 * 触发时机：</b>流停止后触发。
 * 此回调返回后，必须停止调用{@link OH_Audio_AccessoryOutputStreamManager_Read}。流句柄仍然有效，可以再次启动。
 * @param accessory [in] 拥有该流的音频配件。
 * @param stream [in] 已停止的输出流引用。
 * @return <ul>
 *          <li>true：停止事件处理成功。</li>
 *          <li>false：停止事件处理失败。</li>
 *          </ul>
 * @since 26.1.0
 */
typedef bool (*OH_Audio_AccessoryOutputStream_StopCallback)(
    OH_AudioAccessory *accessory, OH_Audio_AccessoryOutputStream *stream);

/**
 * @brief 输出流释放事件回调函数。
 *
 * <b>触发时机：</b>流正在被释放时触发。这是流的最后一个回调。
 * 此回调返回后，流句柄不再有效，不得继续使用。
 * @param accessory [in] 拥有该流的音频配件。
 * @param stream [in] 已释放的输出流引用。
 * @return <ul>
 *          <li>true：释放事件处理成功。</li>
 *          <li>false：释放事件处理失败。</li>
 *          </ul>
 * @since 26.1.0
 */
typedef bool (*OH_Audio_AccessoryOutputStream_ReleaseCallback)(
    OH_AudioAccessory *accessory, OH_Audio_AccessoryOutputStream *stream);

/**
 * @brief 查询输出流当前时延的回调函数。
 *
 * <b>触发时机：</b>当框架需要获取配件流上报的当前时延值时触发。
 * @param accessory [in] 拥有该流的音频配件。
 * @param stream [in] 输出流引用。
 * @param latency [out] 输出参数，返回时延值，单位为毫秒。
 * @return <ul>
 *          <li>true：获取时延成功。</li>
 *          <li>false：获取时延失败。</li>
 *          </ul>
 * @since 26.1.0
 */
typedef bool (*OH_Audio_AccessoryOutputStream_GetLatencyCallback)(
    OH_AudioAccessory *accessory, OH_Audio_AccessoryOutputStream *stream,
    uint32_t *latency);

/**
 * @brief 查询输出流当前帧位置的回调函数。
 *
 * <b>触发时机：</b>当框架需要获取配件流上报的当前呈现位置时触发。
 * @param accessory [in] 拥有该流的音频配件。
 * @param stream [in] 输出流引用。
 * @param frames [out] 输出参数，返回自该输出流最近一次成功启动以来累计呈现（播完）的音频帧数。
 * @param timestamp [out] 输出参数，返回与{@p frames}对应的时间戳。
 *      时间戳必须使用{@link CLOCK_MONOTONIC}时间基准，以纳秒为单位，
 *      表示{@p frames}所标识帧被呈现时的单调时钟时间。
 * @return <ul>
 *          <li>true：获取位置成功。</li>
 *          <li>false：获取位置失败。</li>
 *          </ul>
 * @since 26.1.0
 */
typedef bool (*OH_Audio_AccessoryOutputStream_GetFramePositionCallback)(
    OH_AudioAccessory *accessory, OH_Audio_AccessoryOutputStream *stream,
    uint64_t *frames, int64_t *timestamp);

/**
 * @brief 刷新输出流的回调函数。丢弃已缓冲的播放数据。
 * @param accessory [in] 拥有该流的音频配件。
 * @param stream [in] 输出流引用。
 * @return true：处理成功；false：处理失败。
 * @since 26.1.0
 */
typedef bool (*OH_Audio_AccessoryOutputStream_FlushCallback)(
    OH_AudioAccessory *accessory, OH_Audio_AccessoryOutputStream *stream);

/**
 * @brief 注册输出流启动事件回调函数。
 *
 * <b>关键约束：注册时机限制</b>
 *
 * 此函数必须在{@link OH_Audio_Accessory_OpenOutputStreamCallback}执行期间调用。
 * 在其他任何时间调用此函数将返回{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}。
 *
 * <b>要求：</b>此回调必须注册。如果未注册，音频框架将拒绝流创建并触发清理。
 * @param stream [in] 输出流句柄指针。
 * @param callback [in] 回调函数指针，不可为空。
 * @return <ul>
 *          <li>{@link AUDIOCOMMON_RESULT_SUCCESS}：函数执行成功。</li>
 *          <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}：参数为空。</li>
 *          <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}：在
 *              {@link OH_Audio_Accessory_OpenOutputStreamCallback}外部调用或流已释放。</li>
 *          </ul>
 * @since 26.1.0
 */
OH_AudioCommon_Result OH_Audio_AccessoryOutputStreamManager_RegisterStartCallback(
    OH_Audio_AccessoryOutputStream *stream,
    OH_Audio_AccessoryOutputStream_StartCallback callback);

/**
 * @brief 注册输出流停止事件回调函数。
 *
 * <b>关键约束：注册时机限制</b>
 *
 * 此函数必须在{@link OH_Audio_Accessory_OpenOutputStreamCallback}执行期间调用。
 * 在其他任何时间调用此函数将返回{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}。
 *
 * <b>要求：</b>此回调必须注册。如果未注册，音频框架将拒绝流创建并触发清理。
 * @param stream [in] 输出流句柄指针。
 * @param callback [in] 回调函数指针，不可为空。
 * @return <ul>
 *          <li>{@link AUDIOCOMMON_RESULT_SUCCESS}：函数执行成功。</li>
 *          <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}：参数为空。</li>
 *          <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}：在
 *              {@link OH_Audio_Accessory_OpenOutputStreamCallback}外部调用或流已释放。</li>
 *          </ul>
 * @since 26.1.0
 */
OH_AudioCommon_Result OH_Audio_AccessoryOutputStreamManager_RegisterStopCallback(
    OH_Audio_AccessoryOutputStream *stream,
    OH_Audio_AccessoryOutputStream_StopCallback callback);

/**
 * @brief 注册输出流释放事件回调函数。
 *
 * <b>关键约束：注册时机限制</b>
 *
 * 此函数必须在{@link OH_Audio_Accessory_OpenOutputStreamCallback}执行期间调用。
 * 在其他任何时间调用此函数将返回{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}。
 *
 * <b>要求：</b>此回调必须注册。如果未注册，音频框架将拒绝流创建并触发清理。
 * @param stream [in] 输出流句柄指针。
 * @param callback [in] 回调函数指针，不可为空。
 * @return <ul>
 *          <li>{@link AUDIOCOMMON_RESULT_SUCCESS}：函数执行成功。</li>
 *          <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}：参数为空。</li>
 *          <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}：在
 *              {@link OH_Audio_Accessory_OpenOutputStreamCallback}外部调用或流已释放。</li>
 *          </ul>
 * @since 26.1.0
 */
OH_AudioCommon_Result OH_Audio_AccessoryOutputStreamManager_RegisterReleaseCallback(
    OH_Audio_AccessoryOutputStream *stream,
    OH_Audio_AccessoryOutputStream_ReleaseCallback callback);

/**
 * @brief 注册输出流时延查询回调函数。
 *
 * <b>关键约束：注册时机限制</b>
 *
 * 此函数必须在{@link OH_Audio_Accessory_OpenOutputStreamCallback}执行期间调用。
 * 在其他任何时间调用此函数将返回{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}。
 *
 * <b>要求：</b>此回调必须注册。如果未注册，音频框架将拒绝流创建并触发清理。
 * @param stream [in] 输出流句柄指针。
 * @param callback [in] 回调函数指针，不可为空。
 * @return <ul>
 *          <li>{@link AUDIOCOMMON_RESULT_SUCCESS}：函数执行成功。</li>
 *          <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}：参数为空。</li>
 *          <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}：在
 *              {@link OH_Audio_Accessory_OpenOutputStreamCallback}外部调用或流已释放。</li>
 *          </ul>
 * @since 26.1.0
 */
OH_AudioCommon_Result OH_Audio_AccessoryOutputStreamManager_RegisterLatencyCallback(
    OH_Audio_AccessoryOutputStream *stream,
    OH_Audio_AccessoryOutputStream_GetLatencyCallback callback);

/**
 * @brief 注册输出流帧位置查询回调函数。
 *
 * <b>关键约束：注册时机限制</b>
 *
 * 此函数必须在{@link OH_Audio_Accessory_OpenOutputStreamCallback}执行期间调用。
 * 在其他任何时间调用此函数将返回{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}。
 *
 * <b>要求：</b>此回调必须注册。如果未注册，音频框架将拒绝流创建并触发清理。
 * @param stream [in] 输出流句柄指针。
 * @param callback [in] 回调函数指针，不可为空。
 * @return <ul>
 *          <li>{@link AUDIOCOMMON_RESULT_SUCCESS}：函数执行成功。</li>
 *          <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}：参数为空。</li>
 *          <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}：在
 *              {@link OH_Audio_Accessory_OpenOutputStreamCallback}外部调用或流已释放。</li>
 *          </ul>
 * @since 26.1.0
 */
OH_AudioCommon_Result OH_Audio_AccessoryOutputStreamManager_RegisterFramePositionCallback(
    OH_Audio_AccessoryOutputStream *stream,
    OH_Audio_AccessoryOutputStream_GetFramePositionCallback callback);

/**
 * @brief 注册输出流刷新事件回调函数。
 *
 * <b>关键约束：注册时机限制</b>
 *
 * 此函数必须在{@link OH_Audio_Accessory_OpenOutputStreamCallback}执行期间调用。
 * 在其他任何时间调用此函数将返回{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}。
 *
 * <b>要求：</b>此回调必须注册。如果未注册，音频框架将拒绝流创建并触发清理。
 * @param stream [in] 输出流句柄指针。
 * @param callback [in] 回调函数指针，不可为空。
 * @return <ul>
 *          <li>{@link AUDIOCOMMON_RESULT_SUCCESS}：函数执行成功。</li>
 *          <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}：参数为空。</li>
 *          <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}：在
 *              {@link OH_Audio_Accessory_OpenOutputStreamCallback}外部调用或流已释放。</li>
 *          </ul>
 * @since 26.1.0
 */
OH_AudioCommon_Result OH_Audio_AccessoryOutputStreamManager_RegisterFlushCallback(
    OH_Audio_AccessoryOutputStream *stream,
    OH_Audio_AccessoryOutputStream_FlushCallback callback);

/**
 * @brief 从音频配件输出流读取播放音频数据。
 *
 * 此接口为阻塞接口。调用后，函数将阻塞直到整帧数据读取成功或发生错误。
 * 每次调用必须读取完整20ms的音频数据。调用方必须确保dataSize与当前流配置下
 * 20ms对应的字节数一致。如果dataSize不匹配20ms的音频数据，
 * 本函数返回{@link AUDIOCOMMON_RESULT_ERROR_FRAME_LENGTH_MISMATCH}。
 * 调用方必须以20ms的节奏调用此函数，即每次调用读取20ms音频数据，
 * 连续两次调用之间的间隔也必须为20ms。
 * 如果流缓冲区当前没有足够的可读数据容纳整帧数据，本函数将阻塞直到有足够数据或发生错误。
 * 此接口不支持部分帧读取。如果最后一帧不足20ms的音频数据，
 * 调用方可以在读取后用零填充至20ms。
 *
 * <b>调用上下文与并发：</b>
 *
 * 本函数对同一流不可重入。建议调用方仅使用一个线程串行地从同一流读取音频数据。
 * 如果本函数与同一流的停止或释放回调并发调用，当停止或释放操作先于本函数获取锁完成时，
 * 本函数返回{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}。
 * @param stream [in] 输出流句柄指针。
 * @param data [out] 音频数据缓冲区指针，不可为空。
 * @param dataSize [in] 音频数据缓冲区大小，单位为字节，必须大于0。
 * @return <ul>
 *          <li>{@link AUDIOCOMMON_RESULT_SUCCESS}：函数执行成功。</li>
 *          <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}：参数为空。</li>
 *          <li>{@link AUDIOCOMMON_RESULT_ERROR_FRAME_LENGTH_MISMATCH}：
 *              dataSize与当前流配置下20ms音频数据不对应。</li>
 *          <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}：流未启动或必须注册的流回调未全部注册。</li>
 *          <li>{@link AUDIOCOMMON_RESULT_ERROR_SYSTEM}：音频服务进程死亡。</li>
 *          </ul>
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
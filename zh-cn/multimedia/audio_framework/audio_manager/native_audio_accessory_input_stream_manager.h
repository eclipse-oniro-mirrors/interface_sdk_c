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
 * @brief Provide audio accessory input stream manager C interface.
 *
 * @since 26.0.0
 */
/**
 * @file native_audio_accessory_input_stream_manager.h
 *
 * @brief 声明音频配件输入流管理器相关接口。
 * <br>本文件提供的接口用于管理音频配件的输入音频流，包括回调注册、音频数据写入和缓冲区查询等功能。
 *
 * @library libohaudio.so
 * @syscap SystemCapability.Multimedia.Audio.Core
 * @kit AudioKit
 * @since 26.0.0
 */

#ifndef NATIVE_AUDIO_ACCESSORY_INPUT_STREAM_MANAGER_H
#define NATIVE_AUDIO_ACCESSORY_INPUT_STREAM_MANAGER_H

#include <stdbool.h>
#include "native_audio_accessory_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 在音频附件上打开输入流的回调。
 *
 * <b>When Called:</b>音频框架在
 * 应用程序从该音频附件请求音频捕获。
 * 框架将流的音频流信息传递给
 * 打开，这样附件就可以准备相应的数据路径了。
 *
 * <b>Usage Requirements:</b>在此回调中，您必须调用
 * {@链接OH_AudioAccessoryInputStreamManager_RegisterStartCallback}，
 * {@链接OH_AudioAccessoryInputStreamManager_RegisterStopCallback}，
 * {@链接OH_AudioAccessoryInputStreamManager_RegisterReleaseCallback}，
 * {@链接OH_AudioAccessoryInputStreamManager_RegisterLatencyCallback}，以及
 * {@链接OH_AudioAccessoryInputStreamManager_RegisterFramePositionCallback}注册必需的流回调。此回调是唯一允许注册回调的时机。在此回调中还可调用{@link OH_AudioAccessoryInputStreamManager_RegisterSetMuteCallback}注册可选的静音通知回调；
 * 如果未注册，配件侧将无法收到静音状态通知，可能导致静音状态不同步
 * （例如界面显示的静音状态与实际不一致）。
 * @param accessory 打开流的音频附件。
 * @param stream 对新创建的输入流的引用。
 * 使用此句柄通过Register...Callback注册回调。
 * @param streamInfo 码流的音频码流信息指针。
 * 正在打开。该参数用于描述请求的码流格式。
 * 可以由附件用于配置其数据路径。
 * @return <ul>
 * <li>`true`如果接受流。</li>
 * <li>`false`否则。</li>
 * </ul>
 * @see OH_AudioAccessoryInputStreamManager_RegisterStartCallback
 * @since 26.0.0
 */
typedef bool (*OH_AudioAccessory_OpenInputStreamCallback)(
    OH_AudioAccessory *accessory,
    OH_AudioAccessoryInputStream *stream,
    OH_AudioStreamInfo *streamInfo);

/**
 * @brief 流开始事件的回调。
 *
 * <b>When Called:</b>流成功启动并就绪后
 * 来接收音频数据。在此回调返回后，您可以调用Write()
 * 来发送音频数据。
 *
 * @param accessory 拥有此流的音频配件。
 * @param stream 对启动的输入流的引用。
 * @return <ul>
 * <li>`true`如果成功处理开始事件</li>
 * <li>`false`否则。</li>
 * </ul>
 * @since 26.0.0
 */
typedef bool (*OH_AudioAccessoryInputStream_StartCallback)(
    OH_AudioAccessory *accessory, OH_AudioAccessoryInputStream *stream);

/**
 * @brief 流停止事件的回调。
 *
 * <b>When Called:</b>停止流后。在此回调之后
 * 返回，则必须停止调用Write()。流句柄仍然存在
 * 有效，可以再次启动。
 *
 * @param accessory 拥有此流的音频配件。
 * @param stream 对已停止的输入流的引用。
 * @return <ul>
 * <li>`true`如果停止事件处理成功</li>
 * <li>`false`否则。</li>
 * </ul>
 * @since 26.0.0
 */
typedef bool (*OH_AudioAccessoryInputStream_StopCallback)(
    OH_AudioAccessory *accessory, OH_AudioAccessoryInputStream *stream);

/**
 * @brief 流释放事件回调。
 *
 * <b>When Called:</b>流释放时。这一直都是
 * 流的最后一个回调。此回调返回后，流
 * 句柄不再有效，不得使用。
 *
 * @param accessory 拥有此流的音频配件。
 * @param stream 对被释放的输入流的引用。
 * @return <ul>
 * <li>`true`如果释放事件处理成功</li>
 * <li>`false`否则。</li>
 * </ul>
 * @since 26.0.0
 */
typedef bool (*OH_AudioAccessoryInputStream_ReleaseCallback)(
    OH_AudioAccessory *accessory, OH_AudioAccessoryInputStream *stream);

/**
 * @brief 查询流的当前时延回调。
 *
 * <b>When Called:</b>框架何时需要当前延迟值
 * 由辅助流报告。
 *
 * @param accessory 拥有此流的音频配件。
 * @param stream 对输入流的引用。
 * @param latency 输出参数。返回延迟（以毫秒为单位）。
 * @return <ul>
 * <li>`true`如果成功获取延迟</li>
 * <li>`false`否则。</li>
 * </ul>
 * @since 26.0.0
 */
typedef bool (*OH_AudioAccessoryInputStream_GetLatencyCallback)(
    OH_AudioAccessory *accessory,
    OH_AudioAccessoryInputStream *stream,
    int32_t *latency);

/**
 * @brief 查询码流当前帧位置回调。
 *
 * <b>When Called:</b>框架何时需要当前捕获位置
 * 由辅助流报告。
 *
 * @param accessory 拥有此流的音频配件。
 * @param stream 对输入流的引用。
 * @param framePosition 输出参数。返回音频的累计数量
 * 自该输入最近一次成功启动以来捕获的帧
 * 流。
 * @param timestamp 输出参数。返回捕获时间戳
 * 对应{@p framePosition}上报的帧位置。
 * 时间戳必须使用{@link CLOCK_MONOTONIC}时基，并且是
 * 以纳秒表示。它表示单调时钟时间在
 * 捕获了{@p framePosition}所标识的帧。
 * @return <ul>
 * <li>`true`如果成功获取帧位置</li>
 * <li>`false`否则。</li>
 * </ul>
 * @since 26.0.0
 */
typedef bool (*OH_AudioAccessoryInputStream_GetFramePositionCallback)(
    OH_AudioAccessory *accessory, OH_AudioAccessoryInputStream *stream,
    int64_t *framePosition, int64_t *timestamp);

/**
 * @brief 设置音频配件输入流静音状态的回调函数，用于通知配件侧。
 *
 * <b>触发时机：</b>当系统请求对输入流静音或取消静音时触发此回调。
 * 配件收到此回调后应应用该静音状态。配件仍应该继续以正常20ms节奏调用
 * {@link OH_AudioAccessoryInputStreamManager_Write}写入静音（零填充）音频数据，
 * 而非停止写入数据。这样可以维持流的时序节奏，避免潜在的时序问题。
 * @param accessory [in] 拥有该流的音频配件。
 * @param stream [in] 输入流引用。
 * @param mute [in] true表示将输入流静音；false表示取消静音。
 * @return <ul>
 *         <li>true：静音状态处理成功。</li>
 *         <li>false：处理失败。</li>
 *         </ul>
 * @since 26.1.0
 */
typedef bool (*OH_AudioAccessoryInputStream_SetMuteCallback)(
    OH_AudioAccessory *accessory, OH_AudioAccessoryInputStream *stream, bool mute);

/**
 * @brief 注册输入流启动事件回调函数。应用需要通过音频配件输入流采集音频时，需注册此回调。如果未注册，音频系统将拒绝创建输入流并清理相关资源。
 *
 * @param stream 输入流句柄指针。
 * @param callback 回调函数指针，不可为空。
 * @return AUDIOCOMMON_RESULT_SUCCESS：函数执行成功。
 *     <br>AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM：参数为空。
 *     <br>AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE：未在OH_AudioAccessory_OpenInputStreamCallback执行期间调用，或输入流已经释放。
 * @since 26.0.0
 */
OH_AudioCommon_Result OH_AudioAccessoryInputStreamManager_RegisterStartCallback(
    OH_AudioAccessoryInputStream *stream,
    OH_AudioAccessoryInputStream_StartCallback callback);

/**
 * @brief 注册输入流停止事件回调函数。应用需要通过音频配件输入流采集音频时，需注册此回调。如果未注册，音频系统将拒绝创建输入流并清理相关资源。
 *
 * @param stream 输入流句柄指针。
 * @param callback 回调函数指针，不可为空。
 * @return AUDIOCOMMON_RESULT_SUCCESS：函数执行成功。
 *     <br>AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM：参数为空。
 *     <br>AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE：未在OH_AudioAccessory_OpenInputStreamCallback执行期间调用，或输入流已经释放。
 * @since 26.0.0
 */
OH_AudioCommon_Result OH_AudioAccessoryInputStreamManager_RegisterStopCallback(
    OH_AudioAccessoryInputStream *stream,
    OH_AudioAccessoryInputStream_StopCallback callback);

/**
 * @brief 注册输入流释放事件回调函数。应用需要通过音频配件输入流采集音频时，需注册此回调。如果未注册，音频系统将拒绝创建输入流并清理相关资源。
 *
 * @param stream 输入流句柄指针。
 * @param callback 回调函数指针，不可为空。
 * @return AUDIOCOMMON_RESULT_SUCCESS：函数执行成功。
 *     <br>AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM：参数为空。
 *     <br>AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE：未在OH_AudioAccessory_OpenInputStreamCallback执行期间调用，或输入流已经释放。
 * @since 26.0.0
 */
OH_AudioCommon_Result OH_AudioAccessoryInputStreamManager_RegisterReleaseCallback(
    OH_AudioAccessoryInputStream *stream,
    OH_AudioAccessoryInputStream_ReleaseCallback callback);

/**
 * @brief 注册输入流时延查询回调函数。应用需要通过音频配件输入流采集音频时，需注册此回调。如果未注册，音频系统将拒绝创建输入流并清理相关资源。
 *
 * @param stream 输入流句柄指针。
 * @param callback 回调函数指针，不可为空。
 * @return AUDIOCOMMON_RESULT_SUCCESS：函数执行成功。
 *     <br>AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM：参数为空。
 *     <br>AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE：未在OH_AudioAccessory_OpenInputStreamCallback执行期间调用，或输入流已经释放。
 * @since 26.0.0
 */
OH_AudioCommon_Result OH_AudioAccessoryInputStreamManager_RegisterLatencyCallback(
    OH_AudioAccessoryInputStream *stream,
    OH_AudioAccessoryInputStream_GetLatencyCallback callback);

/**
 * @brief 注册输入流帧位置查询回调函数，用于查询输入流当前采集位置。应用需要通过音频配件输入流采集音频时，需注册此回调。如果未注册，音频系统将拒绝创建输入流并清理相关资源。
 *
 * @param stream 输入流句柄指针。
 * @param callback 回调函数指针，不可为空。
 * @return AUDIOCOMMON_RESULT_SUCCESS：函数执行成功。
 *     <br>AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM：参数为空。
 *     <br>AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE：未在OH_AudioAccessory_OpenInputStreamCallback执行期间调用，或输入流已经释放。
 * @since 26.0.0
 */
OH_AudioCommon_Result OH_AudioAccessoryInputStreamManager_RegisterFramePositionCallback(
    OH_AudioAccessoryInputStream *stream,
    OH_AudioAccessoryInputStream_GetFramePositionCallback callback);

/**
 * @brief 注册输入流静音状态通知回调函数。
 *
 * <b>关键约束：注册时机限制</b>
 *
 * 此函数必须在{@link OH_AudioAccessory_OpenInputStreamCallback}执行期间调用。
 * 在其他任何时间调用此函数将返回{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}。
 *
 * <b>要求：</b>此回调为可选。如果未注册，配件侧将无法收到静音状态通知，可能导致静音状态不同步。
 * @param stream [in] 输入流句柄指针。
 * @param callback [in] 回调函数指针，不可为空。
 * @return <ul>
 *         <li>{@link AUDIOCOMMON_RESULT_SUCCESS}：函数执行成功。</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}：参数为空。</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}：在
 *             {@link OH_AudioAccessory_OpenInputStreamCallback}外部调用或流已释放。</li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioCommon_Result OH_AudioAccessoryInputStreamManager_RegisterSetMuteCallback(
    OH_AudioAccessoryInputStream *stream,
    OH_AudioAccessoryInputStream_SetMuteCallback callback);

/**
 * @brief 向音频配件输入流写入音频数据。
 * <br>并发限制：
 * <br>同一输入流不支持并发调用本函数。建议调用方仅使用一个线程串行地向同一输入流写入音频数据。如果本函数与同一输入流的停止或释放回调并发调用，当停止或释放操作先完成时，
 * 本函数返回AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE。
 *
 * @param stream 输入流句柄指针。
 * @param data 音频数据缓冲区指针，不可为空。
 * @param dataSize 音频数据大小，单位为字节（Byte），需大于0。
 * @return AUDIOCOMMON_RESULT_SUCCESS：函数执行成功。
 *     <br>AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM：参数为空。
 *     <br>AUDIOCOMMON_RESULT_ERROR_FRAME_LENGTH_MISMATCH：音频数据帧长度与当前输入流配置不匹配。
 *     <br>AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE：输入流未启动或需注册的流回调未全部注册。
 *     <br>AUDIOCOMMON_RESULT_ERROR_SYSTEM：音频服务进程死亡。
 * @since 26.0.0
 */
OH_AudioCommon_Result OH_AudioAccessoryInputStreamManager_Write(
    OH_AudioAccessoryInputStream *stream,
    const uint8_t *data,
    uint32_t dataSize);

/**
 * @brief 获取音频配件输入流缓冲区的可写大小。
 *
 * @param stream 输入流句柄指针。
 * @param writableSize 输出参数，返回可写入大小，单位为字节（Byte）。
 * @return AUDIOCOMMON_RESULT_SUCCESS：函数执行成功。
 *     <br>AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM：参数为空。
 *     <br>AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE：输入流已经释放。
 * @since 26.0.0
 */
OH_AudioCommon_Result OH_AudioAccessoryInputStreamManager_GetWritableSize(
    OH_AudioAccessoryInputStream *stream,
    uint32_t *writableSize);

#ifdef __cplusplus
}
#endif

/** @} */
#endif // NATIVE_AUDIO_ACCESSORY_INPUT_STREAM_MANAGER_H
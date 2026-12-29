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
 * @brief Provide audio accessory manager C interface.
 *
 * @since 26.0.0
 */
/**
 * @file native_audio_accessory_manager.h
 *
 * @brief 声明音频配件管理相关的接口。
 * <br>该文件接口用于管理音频配件的创建、连接、断开和销毁等功能。
 *
 * @library libohaudio.so
 * @syscap SystemCapability.Multimedia.Audio.Core
 * @kit AudioKit
 * @since 26.0.0
 */

#ifndef NATIVE_AUDIO_ACCESSORY_MANAGER_H
#define NATIVE_AUDIO_ACCESSORY_MANAGER_H

#include <stdbool.h>
#include "native_audio_accessory_input_stream_manager.h"
#include "native_audio_accessory_output_stream_manager.h"

#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief 音频配件降噪模式变更回调函数。
 * 触发时机：当配件的降噪模式发生变更时触发，此回调可以在配件连接后的任意时间触发。
 *
 * @param accessory [in] 指向{@link OH_AudioAccessoryManager_CreateInput}创建的音频配件实例。
 * @param mode [in] 配件当前的降噪模式。
 * @return 返回降噪模式变更事件是否处理成功，true表示降噪模式变更事件处理成功，false表示降噪模式变更事件处理失败。
 * @since 26.0.0
 */
typedef bool (*OH_AudioAccessory_SetNoiseReductionCallback)(
    OH_AudioAccessory *accessory, OH_AudioNoiseReductionMode mode);

/**
 * @brief 获取音频配件管理器实例。
 *
 * @param outManager 指向OH_AudioAccessoryManager指针的地址。该指针地址由系统管理，调用方不得释放，否则可能导致使用异常。
 * @return AUDIOCOMMON_RESULT_SUCCESS：函数执行成功。
 *     <br>AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM：参数outManager为NULL。
 * @since 26.0.0
 */
OH_AudioCommon_Result OH_AudioManager_GetAccessoryManager(
    OH_AudioAccessoryManager **outManager);

/**
 * @brief 创建音频配件实例并注册其能力。
 *
 * 此函数仅用于创建音频配件实例，不会创建任何输入流。
 * 函数执行成功时，系统通过outOwnedAccessory指针返回创建好的{@link OH_AudioAccessory}句柄。
 * 当应用请求从该音频配件采集音频时，系统会触发openInputStream回调函数。
 * 在一个音频配件的生命周期内，输入流可能被创建和释放多次。
 * 如果需要释放outOwnedAccessory，请先调用
 * {@link OH_AudioAccessoryManager_Disconnected}断开已连接的音频配件，
 * 然后调用{@link OH_AudioAccessoryManager_Destroy}销毁音频配件句柄。
 * 销毁成功后，音频配件句柄失效，不可再继续使用。
 *
 * @param manager [in] 指向通过{@link OH_AudioManager_GetAccessoryManager}获取的音频配件管理器实例。
 * @param info [in] 指向配件基本信息的指针，不可为NULL。
 * @param capabilities [in] 指向配件能力的指针，不可为NULL。
 * @param openInputStream [in] 音频配件打开输入流的回调函数，不可为NULL。
 *     此回调仅在应用请求从该音频配件采集音频时调用，而非在调用此函数时调用。
 * @param outOwnedAccessory [out] 指向OH_AudioAccessory指针的地址，用于接收创建好的音频配件实例。
 * @return <ul>
 *         <li>{@link AUDIOCOMMON_RESULT_SUCCESS}：函数执行成功。</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}：入参错误，包括info、capabilities、openInputStream为NULL、
 *             outOwnedAccessory为NULL；info、capabilities信息未全部填写；outOwnedAccessory已通过
 *             {@link OH_AudioAccessoryManager_CreateInput}创建；info的structSize字段值小于{@link OH_AudioAccessoryInfo}
 *             结构体实际大小；capabilities的structSize字段值小于{@link OH_AudioAccessoryCapabilities}结构体实际大小。</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}：参数manager未通过
 *             {@link OH_AudioManager_GetAccessoryManager}进行初始化。</li>
 *         </ul>
 * @release OH_AudioAccessoryManager_Destroy {outOwnedAccessory}
 * @since 26.0.0
 */
OH_AudioCommon_Result OH_AudioAccessoryManager_CreateInput(
    OH_AudioAccessoryManager *manager,
    const OH_AudioAccessoryInfo *info,
    const OH_AudioAccessoryCapabilities *capabilities,
    OH_AudioAccessory_OpenInputStreamCallback openInputStream,
    OH_AudioAccessory **outOwnedAccessory);

/**
 * @brief 创建音频配件输出实例并注册其能力。
 *
 * 此函数仅用于创建输出（渲染 sink）方向的音频配件实例，不会立即创建任何输出流。
 * 函数执行成功时，系统通过outOwnedAccessory指针返回创建好的{@link OH_AudioAccessory}句柄。
 * 当应用播放路由到该虚拟输出配件的音频时，系统会触发openOutputStream回调函数，
 * 创建新的{@link OH_AudioAccessoryOutputStream}句柄并打开输出流。
 * 回调接收新建流句柄与请求的流信息，调用方必须在此注册必需的流回调。
 * 流句柄由框架管理，调用方不得释放。流在框架调用
 * {@link OH_AudioAccessoryOutputStreamManager_RegisterReleaseCallback}之前保持有效。
 * 该回调返回后，流句柄失效，不得继续使用。在一个配件句柄的生命周期内，输出流可能被创建和释放多次。
 * 对于同时支持输入和输出的双向配件，分别通过{@link OH_AudioAccessoryManager_CreateInput}
 * 和本函数各创建一个实例，两个实例相互独立，分别连接和断开。
 * @param manager [in] 指向通过{@link OH_AudioManager_GetAccessoryManager}获取的音频配件管理器实例。
 * @param info [in] 指向配件基本信息的指针，不可为NULL。
 * @param capabilities [in] 指向配件能力的指针，不可为NULL。
 * @param openOutputStream [in] 框架打开输出流时调用的回调函数，不可为NULL。
 *     此回调仅在框架为该配件创建流时调用，而非在调用此函数时调用。
 * @param outOwnedAccessory [out] 指向OH_AudioAccessory指针的地址，用于接收创建好的音频配件实例。
 * @return <ul>
 *         <li>{@link AUDIOCOMMON_RESULT_SUCCESS}：函数执行成功。</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}：入参错误，包括info、capabilities、openOutputStream、
 *             outOwnedAccessory为NULL；info或capabilities的信息未全部填写；outOwnedAccessory已通过
 *             {@link OH_AudioAccessoryManager_CreateInput}创建； info的structSize字段值小于{@link OH_AudioAccessoryInfo}
 *             结构体的实际大小；capabilities的structSize字段值小于{@link OH_AudioAccessoryCapabilities}结构体的实际大小。</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}：参数manager未通过
 *             {@link OH_AudioManager_GetAccessoryManager}进行初始化。</li>
 *         </ul>
 * @release OH_AudioAccessoryManager_Destroy {outOwnedAccessory}
 * @since 26.1.0
 */
OH_AudioCommon_Result OH_AudioAccessoryManager_CreateOutput(
    OH_AudioAccessoryManager *manager,
    const OH_AudioAccessoryInfo *info,
    const OH_AudioAccessoryCapabilities *capabilities,
    OH_AudioAccessory_OpenOutputStreamCallback openOutputStream,
    OH_AudioAccessory **outOwnedAccessory);

/**
 * @brief 设置与主音频配件组合使用的副配件MAC地址列表。
 *
 * @param manager 指向通过OH_AudioManager_GetAccessoryManager获取的音频配件管理器实例。
 * @param accessory 指向主配件句柄的指针。
 * @param macAddresses 副配件MAC地址数组。
 *     <br>当count为0时可以为空，表示清除副配件MAC列表，适用于所有副配件断开连接的场景。
 *     <br>每个元素需符合以下规则：
 *     <br>- 格式为以冒号分隔的十六进制表示的NUL终止ASCII字符串。
 *     <br>接受大写和小写十六进制数字（A-F / a-f）。
 *     <br>- 需为非空、非零长度字符串。
 *     <br>- 同一数组中的重复地址将被忽略，仅每个唯一地址的首次出现生效。
 * @param count MAC地址数组中的元素数量。
 * @return AUDIOCOMMON_RESULT_SUCCESS：函数执行成功。
 *     <br>AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM：参数无效，包括manager为NULL、
 *     manager未通过OH_AudioManager_GetAccessoryManager进行初始化、accessory为NULL，或macAddresses传入的个数与count不一致。
 *     <br>AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE：参数accessory未通过OH_AudioAccessoryManager_CreateInput创建。
 * @since 26.0.0
 */
OH_AudioCommon_Result OH_AudioAccessoryManager_SetAssociatedMacAddresses(
    OH_AudioAccessoryManager *manager,
    OH_AudioAccessory *accessory,
    const char **macAddresses,
    uint32_t count);

/**
 * @brief 设置音频配件的分布式设备类型，具体值见{@link OH_Audio_AccessoryDmDeviceType}。
 *
 * 只有在音频配件的{@link OH_AudioAccessoryInfo}中的type字段为{@link OH_AUDIO_ACCESSORY_TYPE_WLAN}时，才允许调用此函数。
 * 只允许在调用{@link OH_AudioAccessoryManager_Connected}之前，或调用{@link OH_AudioAccessoryManager_Disconnected}之后的
 * 时机调用此函数更新分布式设备类型，其他时机调用此函数更新分布式设备类型将失败。
 *
 * @param manager [in] 指向通过{@link OH_AudioManager_GetAccessoryManager}获取的音频配件管理器实例。
 * @param accessory [in] 指向音频配件句柄的指针。
 * @param dmDeviceType [in] 需要设置的分布式设备类型。必须是{@link OH_Audio_AccessoryDmDeviceType}中定义的有效类型。
 * @return <ul>
 *         <li>{@link AUDIOCOMMON_RESULT_SUCCESS}：函数执行成功。</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}：参数无效，包括manager为NULL、
 *             manager未通过{@link OH_AudioManager_GetAccessoryManager}进行初始化、
 *             accessory为NULL，或dmDeviceType为无效值。</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}：未通过
 *             {@link OH_AudioAccessoryManager_CreateInput}或
 *             {@link OH_Audio_AccessoryManager_CreateOutput}创建accessory。</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_UNSUPPORTED}：不支持该分布式设备类型。</li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioCommon_Result OH_AudioAccessoryManager_SetDmDeviceType(
    OH_AudioAccessoryManager *manager,
    OH_AudioAccessory *accessory,
    OH_Audio_AccessoryDmDeviceType dmDeviceType);

/**
 * @brief 注册音频配件的降噪能力。
 *
 * @param manager 指向通过OH_AudioManager_GetAccessoryManager获取的音频配件管理器实例。
 * @param accessory 指向通过OH_AudioAccessoryManager_CreateInput获取的音频配件实例。
 * @param capability 指向降噪能力的指针，不可为NULL。
 * @param onNoiseReduction 音频配件的降噪模式发生变更时调用的回调函数。
 *     <br>如果配件不支持动态模式切换，可以为NULL。
 * @return AUDIOCOMMON_RESULT_SUCCESS：函数执行成功。
 *     <br>AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM：参数无效，包括manager为NULL、
 *     manager未通过OH_AudioManager_GetAccessoryManager进行初始化、accessory为NULL、capability为NULL，
 *     或capability中的supportedModes为NULL或supportedModeCount为0。
 *     <br>AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE：参数accessory未通过OH_AudioAccessoryManager_CreateInput创建。
 * @since 26.0.0
 */
OH_AudioCommon_Result OH_AudioAccessoryManager_RegisterNoiseReductionCapability(
    OH_AudioAccessoryManager *manager,
    OH_AudioAccessory *accessory,
    const OH_AudioAccessoryNoiseReductionCapability *capability,
    OH_AudioAccessory_SetNoiseReductionCallback onNoiseReduction);

/**
 * @brief 设置音频配件的降噪模式。
 *
 * @param manager 指向通过OH_AudioManager_GetAccessoryManager获取的音频配件管理器实例。
 * @param accessory 指向通过OH_AudioAccessoryManager_CreateInput获取的音频配件实例。
 * @param mode 要设置的降噪模式。应为通过RegisterNoiseReductionCapability注册的模式之一。
 * @return AUDIOCOMMON_RESULT_SUCCESS：函数执行成功。
 *     <br>AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM：参数accessory为NULL。
 *     <br>AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE：参数accessory未通过OH_AudioAccessoryManager_CreateInput创建，
 *     或未通过OH_AudioAccessoryManager_Connected连接。
 *     <br>AUDIOCOMMON_RESULT_ERROR_UNSUPPORTED：设置的降噪模式未通过OH_AudioAccessoryManager_RegisterNoiseReductionCapability注册。
 * @since 26.0.0
 */
OH_AudioCommon_Result OH_AudioAccessoryManager_SetNoiseReductionMode(
    OH_AudioAccessoryManager *manager,
    OH_AudioAccessory *accessory,
    OH_AudioNoiseReductionMode mode);

/**
 * @brief 异步请求用户授权，以使虚拟扬声器（输出配件）上线。
 *
 * 本函数为非阻塞接口。系统收到请求后异步处理用户授权，最终授权结果通过
 * {@link OH_AudioAccessory_OnOutputAuthorizationCallback}回调返回。仅当回调上报
 * {@link AUDIO_ACCESSORY_OUTPUT_AUTHORIZATION_STATE_AUTHORIZED}时，调用方才可调用
 * {@link OH_AudioAccessoryManager_Connected}使虚拟扬声器上线。对未授权的输出配件调用Connected
 * 将返回{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}。
 * 仅通过{@link OH_AudioAccessoryManager_CreateOutput}创建的输出配件需要此授权，输入配件不需要。
 * 对输入配件请求授权返回{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}。
 * @param manager [in] 指向通过{@link OH_AudioManager_GetAccessoryManager}获取的音频配件管理器实例。
 * @param accessory [in] 指向通过{@link OH_AudioAccessoryManager_CreateOutput}创建的输出配件实例。
 * @param callback [in] 用户授权结果可用时调用的回调函数，不可为NULL。
 * @param userData [in] 传递给回调的应用数据指针，可以为NULL。
 * @return <ul>
 *         <li>{@link AUDIOCOMMON_RESULT_SUCCESS}：请求被接受。</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM}：参数为空或accessory不是输出配件。</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE}：accessory未创建、已连接或已授权。</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_SYSTEM}：音频服务进程死亡。</li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioCommon_Result OH_AudioAccessoryManager_RequestOutputAuthorization(
    OH_AudioAccessoryManager *manager,
    OH_AudioAccessory *accessory,
    OH_AudioAccessory_OnOutputAuthorizationCallback callback,
    void *userData);

/**
 * @brief 将音频配件连接到音频系统。
 * 调用此函数前，必须通过{@link OH_AudioManager_GetAccessoryManager}获取的音频配件管理器实例，并通过{@link OH_AudioAccessoryManager_CreateInput}创建accessory实例。
 * 对于通过{@link OH_AudioAccessoryManager_CreateOutput}创建的输出（虚拟扬声器）配件，调用本函数前必须已通过{@link OH_AudioAccessoryManager_RequestOutputAuthorization}获得用户授权
 * （{@link OH_AudioAccessory_OnOutputAuthorizationCallback}回调上报
 * {@link AUDIO_ACCESSORY_OUTPUT_AUTHORIZATION_STATE_AUTHORIZED}）。
 *
 * <b>建议：</b>建议音频配件管理程序优先接入智慧生活应用，为用户提供设备发现与连接体验的一致性；
 * 若以独立音频配件管理应用方式，需要申请ACL权限ohos.permission.MANAGE_AUDIO_ACCESSORY
 * @permission ohos.permission.MANAGE_AUDIO_ACCESSORY
 * @param manager 指向通过OH_AudioManager_GetAccessoryManager获取的音频配件管理器实例。
 * @param accessory 指向通过OH_AudioAccessoryManager_CreateInput获取的音频配件实例。
 * @return AUDIOCOMMON_RESULT_SUCCESS：函数执行成功。
 *     <br>AUDIOCOMMON_RESULT_ERROR_PERMISSION_DENIED：调用方没有ohos.permission.MANAGE_AUDIO_ACCESSORY权限。
 *     <br>AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM：参数无效，包括manager为NULL、
 *     manager未通过OH_AudioManager_GetAccessoryManager进行初始化，或accessory为NULL。
 *     <br>AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE：参数accessory未通过OH_AudioAccessoryManager_CreateInput或OH_AudioAccessoryManager_CreateOutput创建，
 *     或accessory已通过OH_AudioAccessoryManager_Connected连接,或（输出配件）未获得用户授权。
 *     <br>AUDIOCOMMON_RESULT_ERROR_SYSTEM：音频服务进程死亡。
 * @since 26.0.0
 */
OH_AudioCommon_Result OH_AudioAccessoryManager_Connected(
    OH_AudioAccessoryManager *manager,
    OH_AudioAccessory *accessory);

/**
 * @brief 断开音频配件连接。
 *
 * @permission ohos.permission.MANAGE_AUDIO_ACCESSORY
 * @param manager 指向通过OH_AudioManager_GetAccessoryManager获取的音频配件管理器实例。
 * @param accessory 指向通过OH_AudioAccessoryManager_CreateInput获取的音频配件实例。
 * @return AUDIOCOMMON_RESULT_SUCCESS：函数执行成功。
 *     <br>AUDIOCOMMON_RESULT_ERROR_PERMISSION_DENIED：调用方没有ohos.permission.MANAGE_AUDIO_ACCESSORY权限。
 *     <br>AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM：参数accessory为NULL。
 *     <br>AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE：参数accessory未通过OH_AudioAccessoryManager_Connected连接。
 *     <br>AUDIOCOMMON_RESULT_ERROR_SYSTEM：音频服务进程死亡。
 * @since 26.0.0
 */
OH_AudioCommon_Result OH_AudioAccessoryManager_Disconnected(
    OH_AudioAccessoryManager *manager,
    OH_AudioAccessory *accessory);

/**
 * @brief 销毁音频配件实例。
 *
 * @param manager 指向通过OH_AudioManager_GetAccessoryManager获取的音频配件管理器实例。
 * @param accessory 指向通过OH_AudioAccessoryManager_CreateInput获取的音频配件实例。
 * @return AUDIOCOMMON_RESULT_SUCCESS：函数执行成功。
 *     <br>AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM：参数无效，包括manager为NULL、
 *     manager未通过OH_AudioManager_GetAccessoryManager进行初始化，或accessory为NULL。
 *     <br>AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE：参数accessory未通过OH_AudioAccessoryManager_Disconnected断开连接。
 * @since 26.0.0
 */
OH_AudioCommon_Result OH_AudioAccessoryManager_Destroy(
    OH_AudioAccessoryManager *manager,
    OH_AudioAccessory *accessory);

#ifdef __cplusplus
}
#endif

/** @} */
#endif // NATIVE_AUDIO_ACCESSORY_MANAGER_H
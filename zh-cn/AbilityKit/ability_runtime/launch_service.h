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
 * @addtogroup AbilityRuntime
 * @{
 *
 * @brief 提供一组C接口，供二进制进程向系统发布LaunchService，使系统能够将连接请求路由至该二进制进程。
 *
 * @since 26.1.0
 */

/**
 * @file launch_service.h
 *
 * @brief 声明独立二进制进程使用的LaunchService API，用于发布服务并接收系统下发的连接与断开连接生命周期回调。
 *
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @include <AbilityKit/ability_runtime/launch_service.h>
 * @library libability_runtime.so
 * @kit AbilityKit
 * @since 26.1.0
 */

#ifndef ABILITY_RUNTIME_LAUNCH_SERVICE_H
#define ABILITY_RUNTIME_LAUNCH_SERVICE_H

#include "ability_runtime_common.h"
#include "IPCKit/ipc_cparcel.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 定义LaunchService结构体。
 *
 * 该结构体由 {@link OH_AbilityRuntime_LaunchService_Create} 返回，表示一个可发布至系统的服务端实例。
 *
 * @since 26.1.0
 */
typedef struct OH_AbilityRuntime_LaunchService OH_AbilityRuntime_LaunchService;

/**
 * @brief 定义指向{@link OH_AbilityRuntime_LaunchService}的句柄指针类型。
 *
 * @since 26.1.0
 */
typedef OH_AbilityRuntime_LaunchService *OH_AbilityRuntime_LaunchServiceHandle;

/**
 * @brief 客户端连接到已发布的LaunchService时触发的回调。
 *
 * 系统持有回调返回的{@link OHIPCRemoteStub}所对应的{@link OHIPCRemoteProxy}对象，直至所有客户端断开连接。
 *
 * @param service [in] 指向已发布的{@link OH_AbilityRuntime_LaunchService}实例。
 * @return 返回指向{@link OHIPCRemoteStub}的指针，供与客户端通信使用；返回NULL表示连接失败。
 *
 * @since 26.1.0
 */
typedef OHIPCRemoteStub *(*OH_AbilityRuntime_LaunchService_OnConnectFunc)(
    OH_AbilityRuntime_LaunchServiceHandle service);

/**
 * @brief 所有客户端与LaunchService的连接均断开时触发的回调。
 *
 * @param service [in] 指向已发布的{@link OH_AbilityRuntime_LaunchService}实例。
 *
 * @since 26.1.0
 */
typedef void (*OH_AbilityRuntime_LaunchService_OnDisconnectFunc)(
    OH_AbilityRuntime_LaunchServiceHandle service);

/**
 * @brief 创建LaunchService句柄。
 *
 * 返回的句柄初始状态为未发布，且未注册任何回调。
 * 请先通过{@link OH_AbilityRuntime_LaunchService_RegisterOnConnectFunc}和
 * {@link OH_AbilityRuntime_LaunchService_RegisterOnDisconnectFunc}注册
 * 生命周期回调，再调用{@link OH_AbilityRuntime_LaunchService_Publish}发布该服务。
 *
 * LaunchService 应在进程初始化阶段创建并发布一次，并在进程整个生命周期内保持有效，因此不提供显式释放接口。
 *
 * @return 若操作成功，返回指向新创建的{@link OH_AbilityRuntime_LaunchService}实例的指针；
 *     否则返回NULL（例如内存不足时）。
 * @since 26.1.0
 */
OH_AbilityRuntime_LaunchServiceHandle OH_AbilityRuntime_LaunchService_Create(void);

/**
 * @brief 向LaunchService注册{@link OH_AbilityRuntime_LaunchService_OnConnectFunc}回调。
 *
 * 须在调用{@link OH_AbilityRuntime_LaunchService_Publish}之前注册该回调；
 * 否则服务无法向已连接的客户端返回远程对象。重复注册将覆盖此前注册的回调。
 *
 * @param service [in] 指向一个{@link OH_AbilityRuntime_LaunchService}实例。
 * @param onConnectFunc [in] onConnect回调函数，不能为NULL。
 * @return <ul>
 *      <li>{@link ABILITY_RUNTIME_ERROR_CODE_NO_ERROR} success.</li>
 *      <li>{@link ABILITY_RUNTIME_ERROR_CODE_PARAM_INVALID} if service or onConnectFunc is NULL.</li>
 *      </ul>
 * @since 26.1.0
 */
AbilityRuntime_ErrorCode OH_AbilityRuntime_LaunchService_RegisterOnConnectFunc(
    OH_AbilityRuntime_LaunchServiceHandle service,
    OH_AbilityRuntime_LaunchService_OnConnectFunc onConnectFunc);

/**
 * @brief 向LaunchService注册{@link OH_AbilityRuntime_LaunchService_OnDisconnectFunc}回调。
 *
 * 须在调用{@link OH_AbilityRuntime_LaunchService_Publish}之前注册该回调。重复注册将覆盖此前注册的回调。
 *
 * @param service [in] 指向一个{@link OH_AbilityRuntime_LaunchService}实例。
 * @param onDisconnectFunc [in] onDisconnect回调函数，不能为NULL。
 * @return <ul>
 *      <li>{@link ABILITY_RUNTIME_ERROR_CODE_NO_ERROR} success.</li>
 *      <li>{@link ABILITY_RUNTIME_ERROR_CODE_PARAM_INVALID} if service or onDisconnectFunc is NULL.</li>
 *      </ul>
 * @since 26.1.0
 */
AbilityRuntime_ErrorCode OH_AbilityRuntime_LaunchService_RegisterOnDisconnectFunc(
    OH_AbilityRuntime_LaunchServiceHandle service,
    OH_AbilityRuntime_LaunchService_OnDisconnectFunc onDisconnectFunc);

/**
 * @brief 将LaunchService发布至系统，使客户端能够将连接请求路由至该服务。
 *
 * 调用本接口的进程必须为LaunchService进程，且该进程module.json5中声明的服务必须将provideIpcService配置为true。
 *
 * 调用前，必须通过{@link OH_AbilityRuntime_LaunchService_RegisterOnConnectFunc}
 * 和{@link OH_AbilityRuntime_LaunchService_RegisterOnDisconnectFunc}注册连接和断开回调；
 * 若未注册onConnect回调，客户端连接将失败。
 *
 * 发布成功后，当客户端首次连接该服务时，系统将触发已注册的{@link OH_AbilityRuntime_LaunchService_OnConnectFunc}回调，
 * 并将回调返回的{@link OHIPCRemoteStub}所对应的{@link OHIPCRemoteProxy}对象返回给客户端。
 * 系统会缓存该{@link OHIPCRemoteProxy}对象，后续客户端连接时将直接返回缓存对象，不再触发OnConnect回调。
 * 当所有客户端均断开连接时，系统将触发{@link OH_AbilityRuntime_LaunchService_OnDisconnectFunc}回调。
 *
 * LaunchService通常仅在进程初始化阶段发布一次。
 *
 * @param service [in] 指向一个{@link OH_AbilityRuntime_LaunchService}实例。
 * @return <ul>
 *      <li>{@link ABILITY_RUNTIME_ERROR_CODE_NO_ERROR} if the call is successful.</li>
 *      <li>{@link ABILITY_RUNTIME_ERROR_CODE_PARAM_INVALID} if service is NULL.</li>
 *      <li>{@link ABILITY_RUNTIME_ERROR_CODE_INTERNAL} if connecting to the system service fails.</li>
 *      <li>{@link ABILITY_RUNTIME_ERROR_CODE_ALREADY_PUBLISHED} if the service is already published.</li>
 *      <li>{@link ABILITY_RUNTIME_ERROR_CODE_INVALID_SERVICE} if the service is invalid.</li>
 *      </ul>
 * @since 26.1.0
 */
AbilityRuntime_ErrorCode OH_AbilityRuntime_LaunchService_Publish(
    OH_AbilityRuntime_LaunchServiceHandle service);

#ifdef __cplusplus
}
#endif

/** @} */
#endif // ABILITY_RUNTIME_LAUNCH_SERVICE_H

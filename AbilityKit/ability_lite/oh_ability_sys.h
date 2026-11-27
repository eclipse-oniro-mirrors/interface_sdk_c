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
 * @file oh_ability_sys.h
 * @brief Declares the ability framework system C API for service connection.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @systemapi This is a system API header.
 * @since 6.0
 */

#ifndef OH_ABILITY_SYS_H
#define OH_ABILITY_SYS_H

#include "oh_ability.h"
#include "oh_want.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Borrowed IPC remote object for a service connection. Do not free it or use it after disconnection.
 *
 * @since 6.0
 */
typedef struct OH_AbilityRemoteObject OH_AbilityRemoteObject;

/**
 * @brief Callbacks for ability connection lifecycle.
 *
 * @since 6.0
 */
typedef struct {
    /** Called when a connection is established, with the userData supplied to OH_Ability_Connect. */
    void (*OnConnect)(OH_AbilityRemoteObject *remote, void *userData);
    /** Called when a connection is disconnected, with the userData supplied to OH_Ability_Connect. */
    void (*OnDisconnect)(OH_AbilityRemoteObject *remote, void *userData);
    /** Called when the connection fails, with the userData supplied to OH_Ability_Connect. */
    void (*OnFailed)(int32_t errCode, void *userData);
} OH_AbilityConnectCallback;

/**
 * @brief Connects to a Service Ability.
 *
 * @param ctx The ability context of the caller.
 * @param want Pointer to the Want describing the target service ability.
 * @param callback Connection callbacks. The framework copies the table.
 * @param userData Optional caller-owned pointer passed unchanged to each callback. Keep any pointed-to
 *         data valid until the last callback returns. The framework does not free it.
 * @return {@link OH_ABILITY_ERR_OK} when the request is accepted, {@link OH_ABILITY_ERR_INVALID_PARAM}
 *         for invalid arguments or an existing connection on ctx, or {@link OH_ABILITY_ERR_INTERNAL}
 *         if the connection cannot be created or submitted.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @systemapi This is a system API.
 * @since 6.0
 */
OH_AbilityErrCode OH_Ability_Connect(OH_AbilityContext *ctx, const OH_Want *want,
    const OH_AbilityConnectCallback *callback, void *userData);

/**
 * @brief Disconnects from a Service Ability.
 *
 * @param ctx The ability context of the caller.
 * @param callback Reserved; the connection is identified by ctx, not by this pointer.
 * @return {@link OH_ABILITY_ERR_OK} on success, {@link OH_ABILITY_ERR_NOT_FOUND} for no connection,
 *         {@link OH_ABILITY_ERR_INVALID_PARAM} for a NULL context or a connection not ready to disconnect,
 *         or {@link OH_ABILITY_ERR_INTERNAL} if the framework rejects the request.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @systemapi This is a system API.
 * @since 6.0
 */
OH_AbilityErrCode OH_Ability_Disconnect(OH_AbilityContext *ctx,
    const OH_AbilityConnectCallback *callback);

#ifdef __cplusplus
}
#endif

#endif /* OH_ABILITY_SYS_H */

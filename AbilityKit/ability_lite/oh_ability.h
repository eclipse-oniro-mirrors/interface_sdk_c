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
 * @file oh_ability.h
 * @brief Declares the ability framework public C API for Lite systems.
 * @syscap SystemCapability.Ability.AbilityRuntime.Lite
 * @since 26.1.0
 */

#ifndef OH_ABILITY_H
#define OH_ABILITY_H

#include <stddef.h>
#include "oh_want.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Ability error codes.
 *
 * @since 26.1.0
 */
typedef enum {
    /** Operation successful. */
    OH_ABILITY_RUNTIME_ERROR_CODE_NO_ERROR = 0,
    /** Invalid parameter. */
    OH_ABILITY_RUNTIME_ERROR_CODE_PARAM_INVALID = 401,
    /** Operation not supported. */
    OH_ABILITY_RUNTIME_ERROR_CODE_NOT_SUPPORTED = 801,
    /** Ability context does not exist. */
    OH_ABILITY_RUNTIME_ERROR_CODE_CONTEXT_NOT_EXIST = 16000011,
    /** Internal error. */
    OH_ABILITY_RUNTIME_ERROR_CODE_INTERNAL = 16000050,
    /** Failed to obtain application information. */
    OH_ABILITY_RUNTIME_ERROR_CODE_GET_APPLICATION_INFO_FAILED = 16000081,
} OH_AbilityRuntime_ErrorCode;

/**
 * @brief Ability lifecycle states.
 *
 * @since 26.1.0
 */
typedef enum {
    OH_ABILITY_STATE_CREATE = 0,
    OH_ABILITY_STATE_FOREGROUND = 1,
    OH_ABILITY_STATE_BACKGROUND = 2,
    OH_ABILITY_STATE_DESTROY = 3,
} OH_AbilityState;

/**
 * @brief Opaque ability context.
 *
 * @since 26.1.0
 */
typedef struct OH_AbilityContext OH_AbilityContext;


/**
 * @brief Callbacks for ability lifecycle events.
 *
 * @since 26.1.0
 */
typedef struct {
    /** Called when the ability is created. */
    void (*OnCreate)(OH_AbilityContext *ctx);
    /** Called when the ability enters the foreground. */
    void (*OnForeground)(OH_AbilityContext *ctx);
    /** Called when the ability enters the background. */
    void (*OnBackground)(OH_AbilityContext *ctx);
    /** Called when the ability is destroyed. */
    void (*OnDestroy)(OH_AbilityContext *ctx);
} OH_AbilityCallbacks;

/**
 * @brief Initializes a Native UI ability and registers its lifecycle callbacks.
 *
 * Call once from main on Small or Mini to run until shutdown. A Small shared
 * library loaded by the ability framework calls this in its constructor and
 * returns immediately after registration. The framework owns the event loop.
 * The framework copies the callback table and passes the borrowed context to
 * each callback. Do not use the context after OnDestroy returns.
 * @param callbacks Pointer to the lifecycle callbacks.
 * @return 0 on normal shutdown or successful registration, or an OH_AbilityRuntime_ErrorCode on failure.
 * @syscap SystemCapability.Ability.AbilityRuntime.Lite
 * @since 26.1.0
 */
int OH_Ability_InitUIAbility(const OH_AbilityCallbacks *callbacks);

/**
 * @brief Starts an ability with the specified Want.
 *
 * Lite forwards the Want to the system ability manager, including launcher requests for other bundles.
 * @param want Pointer to the Want object describing the target ability.
 * @return {@link OH_ABILITY_RUNTIME_ERROR_CODE_NO_ERROR} on success; error code on failure.
 * @syscap SystemCapability.Ability.AbilityRuntime.Lite
 * @since 26.1.0
 */
OH_AbilityRuntime_ErrorCode OH_AbilityRuntime_StartSelfUIAbility(AbilityBase_Want *want);

#ifdef __cplusplus
}
#endif

#endif /* OH_ABILITY_H */

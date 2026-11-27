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
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @since 6.0
 */

#ifndef OH_ABILITY_H
#define OH_ABILITY_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Ability error codes.
 *
 * Values 401 and 801 follow the common OpenHarmony meanings for invalid parameters
 * and unsupported capabilities. Other nonzero values are Lite API results and must not
 * be interpreted using the standard-system JS API error table.
 *
 * @since 6.0
 */
typedef enum {
    /** The operation completed successfully. */
    OH_ABILITY_ERR_OK = 0,
    /** A required argument is missing or invalid. */
    OH_ABILITY_ERR_INVALID_PARAM = 401,
    /** The operation is unavailable on this Lite target. */
    OH_ABILITY_ERR_NOT_SUPPORTED = 801,
    /** The requested Lite object or connection does not exist. */
    OH_ABILITY_ERR_NOT_FOUND = 16000050,
    /** The caller is not authorized to perform the operation. */
    OH_ABILITY_ERR_PERMISSION_DENIED = 16000010,
    /** The Lite framework could not complete the operation. */
    OH_ABILITY_ERR_INTERNAL = 16000001,
} OH_AbilityErrCode;

/**
 * @brief Ability lifecycle states.
 *
 * @since 6.0
 */
typedef enum {
    OH_ABILITY_STATE_CREATE = 0,
    OH_ABILITY_STATE_FOREGROUND = 1,
    OH_ABILITY_STATE_BACKGROUND = 2,
    OH_ABILITY_STATE_DESTROY = 3,
    OH_ABILITY_STATE_INACTIVE = 4,
    OH_ABILITY_STATE_STOP = 5,
} OH_AbilityState;

/**
 * @brief Opaque ability context.
 *
 * @since 6.0
 */
typedef struct OH_AbilityContext OH_AbilityContext;

/**
 * @brief Opaque Want object for ability invocation.
 *
 * @since 6.0
 */
typedef struct OH_Want OH_Want;

/**
 * @brief Optional callbacks for ability lifecycle events; set unused entries to NULL.
 *
 * Small systems dispatch OnCreate, OnForeground, OnInactive, OnBackground,
 * OnStop and OnDestroy. During shutdown OnStop precedes OnDestroy.
 * LiteOS-M dispatches only OnCreate, OnForeground, OnBackground and OnDestroy.
 * The callback context belongs to the framework and must not be freed.
 *
 * @since 6.0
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
    /** Called when the ability becomes inactive. */
    void (*OnInactive)(OH_AbilityContext *ctx);
    /** Called when the ability is stopped. */
    void (*OnStop)(OH_AbilityContext *ctx);
} OH_AbilityCallbacks;

/**
 * @brief Registers a Native UI application's callbacks and runs until its lifecycle ends.
 *
 * Call once from main. The framework copies the callback table before dispatch.
 * @param callbacks Pointer to the lifecycle callbacks.
 * @return {@link OH_ABILITY_ERR_OK} after normal shutdown; an ability error code otherwise.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @since 7.1
 */
OH_AbilityErrCode OH_Ability_InitUIAbility(const OH_AbilityCallbacks *callbacks);


/**
 * @brief Macro to declare the ability entry point.
 *
 * Expand once in the application's entry source file. On LiteOS-M, main
 * forwards the command-line arguments. On small systems, loading the
 * application library calls the entry with argc = 0 and argv = NULL.
 *
 * @since 6.0
 */
#ifdef __LITEOS_M__
#define OH_ABILITY_MAIN \
    int OH_Ability_Main(int argc, char *argv[]); \
    int main(int argc, char *argv[]) { return OH_Ability_Main(argc, argv); } \
    int OH_Ability_Main(int argc, char *argv[])
#else
#define OH_ABILITY_MAIN \
    int OH_Ability_Main(int argc, char *argv[]); \
    static void OH_Ability_AppEntry(void) __attribute__((constructor)); \
    static void OH_Ability_AppEntry(void) \
    { \
        (void)OH_Ability_Main(0, NULL); \
    } \
    int OH_Ability_Main(int argc, char *argv[])
#endif

/**
 * @brief Registers ability lifecycle callbacks.
 *
 * @param want Optional Want naming the ability on small systems; ignored on LiteOS-M.
 * @param callbacks Non-NULL callback table copied during registration.
 * @param ctx Optional output for the framework-owned context.
 * @return {@link OH_ABILITY_ERR_OK} on success, {@link OH_ABILITY_ERR_INVALID_PARAM} for NULL callbacks,
 *         or {@link OH_ABILITY_ERR_INTERNAL} if context allocation fails.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @since 6.0
 */
OH_AbilityErrCode OH_Ability_Register(const OH_Want *want,
    const OH_AbilityCallbacks *callbacks, OH_AbilityContext **ctx);

/**
 * @brief Starts an ability with the specified Want.
 *
 * @param ctx Reserved; may be NULL.
 * @param want Pointer to the Want object describing the target ability.
 * @return {@link OH_ABILITY_ERR_OK} when the request is accepted, {@link OH_ABILITY_ERR_INVALID_PARAM}
 *         for an invalid Want, or {@link OH_ABILITY_ERR_INTERNAL} if the framework request fails.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @since 6.0
 */
OH_AbilityErrCode OH_Ability_Start(OH_AbilityContext *ctx, const OH_Want *want);

/**
 * @brief Requests termination of the current ability.
 *
 * On LiteOS-M a non-NULL context returns success without issuing a termination request.
 * @param ctx Pointer to the ability context.
 * @param want Reserved; may be NULL.
 * @return {@link OH_ABILITY_ERR_OK} on success, {@link OH_ABILITY_ERR_INVALID_PARAM} for an invalid
 *         context, or {@link OH_ABILITY_ERR_INTERNAL} if the framework request fails.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @since 6.0
 */
OH_AbilityErrCode OH_Ability_Terminate(OH_AbilityContext *ctx, const OH_Want *want);

/**
 * @brief Gets the bundle name of the current ability.
 *
 * @param context Pointer to the ability context.
 * @param bundleName Output pointer for the bundle name string (caller must not free).
 * @return {@link OH_ABILITY_ERR_OK} on success (empty string if unavailable),
 *         or {@link OH_ABILITY_ERR_INVALID_PARAM} if either argument is NULL.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @since 6.0
 */
OH_AbilityErrCode OH_Ability_GetBundleName(const OH_AbilityContext *context, const char **bundleName);

/**
 * @brief Gets the source path of the current ability.
 *
 * @param context Pointer to the ability context.
 * @param sourcePath Output pointer for the source path string (caller must not free).
 * @return {@link OH_ABILITY_ERR_OK} on success (empty string if unavailable),
 *         or {@link OH_ABILITY_ERR_INVALID_PARAM} if either argument is NULL.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @since 6.0
 */
OH_AbilityErrCode OH_Ability_GetSourcePath(const OH_AbilityContext *context, const char **sourcePath);

/**
 * @brief Gets the data path of the current ability.
 *
 * @param context Pointer to the ability context.
 * @param dataPath Output pointer for the data path string (caller must not free).
 * @return {@link OH_ABILITY_ERR_OK} on success (empty string if unavailable),
 *         or {@link OH_ABILITY_ERR_INVALID_PARAM} if either argument is NULL.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @since 6.0
 */
OH_AbilityErrCode OH_Ability_GetDataPath(const OH_AbilityContext *context, const char **dataPath);

/**
 * @brief Requests a stop for the named target, or termination of the caller if want is NULL.
 *
 * On LiteOS-M this implementation returns success without issuing a stop request.
 * @param ctx Ability context of the caller.
 * @param want Target Want with bundle and ability names, or NULL for the caller.
 * @return {@link OH_ABILITY_ERR_OK} on success, {@link OH_ABILITY_ERR_INVALID_PARAM} for an invalid
 *         context or incomplete target, or {@link OH_ABILITY_ERR_INTERNAL} if the framework request fails.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @systemapi This is a system API.
 * @since 6.0
 */
OH_AbilityErrCode OH_Ability_Stop(OH_AbilityContext *ctx, const OH_Want *want);

#ifdef __cplusplus
}
#endif

#endif /* OH_ABILITY_H */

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
 * @file oh_resource.h
 * @brief Declares the resource manager C API for Lite systems.
 * @syscap SystemCapability.Global.ResourceManager.Lite
 * @kit LocalizationKit
 * @library liboh_resource_capi.so
 * @since 26.1.0
 */

#ifndef OH_RESOURCE_MANAGER_H
#define OH_RESOURCE_MANAGER_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

struct OH_AbilityContext;

/**
 * @brief Resource manager handle (opaque pointer).
 *
 * Release each handle with OH_ResourceManager_ReleaseNativeResourceManager.
 * The framework owns the implementation details. Do not allocate the handle directly.
 * @syscap SystemCapability.Global.ResourceManager.Lite
 * @since 26.1.0
 */
typedef struct NativeResourceManager NativeResourceManager;

/**
 * @brief Result codes for OH_ResourceManager C API.
 * @syscap SystemCapability.Global.ResourceManager.Lite
 * @since 26.1.0
 */
typedef enum ResourceManager_ErrorCode {
    OH_SUCCESS = 0,
    OH_ERROR_CODE_INVALID_INPUT_PARAMETER = 401,  ///< Invalid parameter (NULL handle/name)
    /** No resource entry matches the requested name and type. */
    OH_ERROR_CODE_RES_NAME_NOT_FOUND = 9001003,
    /** The resource value could not be read or resolved. */
    OH_ERROR_CODE_RES_NOT_FOUND_BY_NAME = 9001004,
    OH_ERROR_CODE_OUT_OF_MEMORY = 9001100,   ///< Memory allocation failed
    OH_ERROR_CODE_NOT_SUPPORTED = 801,   ///< Capability not supported on this platform
    /** Failed to access system resources, including Small system language parameters. */
    OH_ERROR_CODE_SYSTEM_RES_MANAGER_GET_FAILED = 9001009,
} ResourceManager_ErrorCode;

/**
 * @brief Obtains a handle to the resources prepared for the current native ability.
 *
 * Lite uses the native ability context instead of a JavaScript resource manager.
 * @param context Context supplied to a lifecycle callback of the native ability.
 * @return A resource manager handle on success, or NULL if the context or its resource index is unavailable.
 * @note Release the handle with OH_ResourceManager_ReleaseNativeResourceManager.
 * @syscap SystemCapability.Global.ResourceManager.Lite
 * @since 26.1.0
 */
NativeResourceManager *OH_ResourceManager_InitNativeResourceManager(const struct OH_AbilityContext *context);

/**
 * @brief Releases a resource manager handle.
 *
 * Passing NULL is safe and has no effect. The release operation cannot fail
 * for a valid handle, so the API follows L2 and returns void; there is no
 * success status or failure query interface. After this call the handle must
 * not be used again.
 *
 * @param resMgr Handle returned by OH_ResourceManager_InitNativeResourceManager.
 *     NULL is safe.
 * @syscap SystemCapability.Global.ResourceManager.Lite
 * @since 26.1.0
 */
void OH_ResourceManager_ReleaseNativeResourceManager(NativeResourceManager *resMgr);

/**
 * @brief Get string resource by name.
 *
 * @param mgr Resource manager handle.
 * @param resName Resource name (e.g. "app_name", not "$string:app_name").
 * @param resultValue Receives a malloc-allocated string. Release it with free().
 * @return OH_SUCCESS on success, error code on failure.
 * @syscap SystemCapability.Global.ResourceManager.Lite
 * @since 26.1.0
 */
ResourceManager_ErrorCode OH_ResourceManager_GetStringByName(const NativeResourceManager *mgr,
    const char *resName, char **resultValue);

/**
 * @brief Reads the bytes of a named media resource.
 * @param mgr Resource manager handle.
 * @param resName Resource name.
 * @param resultValue Receives a malloc-allocated buffer. Release it with free().
 * @param resultLen Receives the number of bytes in the buffer.
 * @param density Screen density (0 for current configuration, or 120, 160, 240, 320, 480, 640 dpi).
 * @return OH_SUCCESS on success, error code on failure.
 * @syscap SystemCapability.Global.ResourceManager.Lite
 * @since 26.1.0
 */
ResourceManager_ErrorCode OH_ResourceManager_GetMediaDataByName(const NativeResourceManager *mgr,
    const char *resName, uint8_t **resultValue, uint64_t *resultLen, uint32_t density);

/**
 * @brief Get integer resource by name.
 *
 * @param mgr Resource manager handle.
 * @param resName Resource name (e.g. "font_size", not "$integer:font_size").
 * @param resultValue Output integer value.
 * @return OH_SUCCESS on success, error code on failure.
 * @syscap SystemCapability.Global.ResourceManager.Lite
 * @since 26.1.0
 */
ResourceManager_ErrorCode OH_ResourceManager_GetIntByName(const NativeResourceManager *mgr,
    const char *resName, int *resultValue);

/**
 * @brief Get float resource by name.
 *
 * @param mgr Resource manager handle.
 * @param resName Resource name (e.g. "margin_ratio", not "$float:margin_ratio").
 * @param resultValue Output float value.
 * @return OH_SUCCESS on success, error code on failure.
 * @syscap SystemCapability.Global.ResourceManager.Lite
 * @since 26.1.0
 */
ResourceManager_ErrorCode OH_ResourceManager_GetFloatByName(const NativeResourceManager *mgr,
    const char *resName, float *resultValue);

/**
 * @brief Get boolean resource by name.
 *
 * @param mgr Resource manager handle.
 * @param resName Resource name (e.g. "enable_feature", not "$boolean:enable_feature").
 * @param resultValue Output boolean value (1=true, 0=false).
 * @return OH_SUCCESS on success, error code on failure.
 * @syscap SystemCapability.Global.ResourceManager.Lite
 * @since 26.1.0
 */
ResourceManager_ErrorCode OH_ResourceManager_GetBoolByName(const NativeResourceManager *mgr,
    const char *resName, bool *resultValue);

/**
 * @brief Get color resource by name.
 *
 * @param mgr Resource manager handle.
 * @param resName Resource name (e.g. "bg_color", not "$color:bg_color").
 * @param resultValue Output color value as uint32_t (ARGB format, e.g. 0xFFFF0000 for red).
 * @return OH_SUCCESS on success, error code on failure.
 * @syscap SystemCapability.Global.ResourceManager.Lite
 * @since 26.1.0
 */
ResourceManager_ErrorCode OH_ResourceManager_GetColorByName(const NativeResourceManager *mgr,
    const char *resName, uint32_t *resultValue);

/**
 * @brief Get string array resource by name.
 *
 * Only supported on small system (linux/liteos_a). Returns
 * OH_ERROR_CODE_NOT_SUPPORTED on mini system (liteos_m).
 *
 * @param mgr Resource manager handle.
 * @param resName Resource name (e.g. "size", not "$stringarray:size").
 * @param resultValue Output pointer to string array (char**). Caller must free with
 *                    OH_ResourceManager_ReleaseStringArray.
 * @param resultLen Output number of strings in the array.
 * @return OH_SUCCESS on success, error code on failure.
 * @syscap SystemCapability.Global.ResourceManager.Lite
 * @since 26.1.0
 */
ResourceManager_ErrorCode OH_ResourceManager_GetStringArrayByName(const NativeResourceManager *mgr,
    const char *resName, char ***resultValue, uint32_t *resultLen);

/**
 * @brief Release string array returned by OH_ResourceManager_GetStringArrayByName.
 *
 * @param resValue Address of the returned array pointer. The pointer is set to NULL on success.
 * @param len Number of strings returned by OH_ResourceManager_GetStringArrayByName.
 * @return OH_SUCCESS on success, or OH_ERROR_CODE_INVALID_INPUT_PARAMETER if resValue or *resValue is NULL.
 * @syscap SystemCapability.Global.ResourceManager.Lite
 * @since 26.1.0
 */
ResourceManager_ErrorCode OH_ResourceManager_ReleaseStringArray(char ***resValue, uint32_t len);

#ifdef __cplusplus
}
#endif

#endif // OH_RESOURCE_MANAGER_H

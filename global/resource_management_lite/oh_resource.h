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
 *
 * @brief Declares the resource management C APIs for mini and small systems.
 *
 * @syscap SystemCapability.Global.ResourceManager
 */
#ifndef OH_RESOURCE_H
#define OH_RESOURCE_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Resource manager handle (opaque pointer).
 *
 * Obtained by OH_ResourceManager_Init, must be released by OH_ResourceManager_Release.
 * Internally holds the resources.index file path.
 */
typedef struct OH_ResourceManagerHandle OH_ResourceManagerHandle;

/**
 * @brief Result codes for OH_ResourceManager C API.
 *
 * OH_RESOURCE_MANAGER_OK indicates success.
 * OH_RESOURCE_MANAGER_ERR_INVALID_PARAM indicates an invalid parameter, such as a NULL handle or name.
 * OH_RESOURCE_MANAGER_ERR_NOT_FOUND indicates that the resource was not found.
 * OH_RESOURCE_MANAGER_ERR_OUT_OF_MEMORY indicates a memory allocation failure.
 * OH_RESOURCE_MANAGER_ERR_NOT_SUPPORTED indicates that the platform does not support the capability.
 */
typedef enum {
    OH_RESOURCE_MANAGER_OK = 0,
    OH_RESOURCE_MANAGER_ERR_INVALID_PARAM = -1,
    OH_RESOURCE_MANAGER_ERR_NOT_FOUND = -2,
    OH_RESOURCE_MANAGER_ERR_OUT_OF_MEMORY = -3,
    OH_RESOURCE_MANAGER_ERR_NOT_SUPPORTED = -4,
} OH_ResourceManagerResult;
/**
 * @brief Initialize resource manager handle.
 *
 * @param resIndexPath Path to resources.index file.
 * @return Non-NULL handle on success, NULL on failure (invalid path or OOM).
 * @syscap SystemCapability.Global.ResourceManager
 * @since 1.0
 */
OH_ResourceManagerHandle *OH_ResourceManager_Init(const char *resIndexPath);

/**
 * @brief Release resource manager handle.
 *
 * @param handle Handle obtained by OH_ResourceManager_Init. NULL is safe.
 * @syscap SystemCapability.Global.ResourceManager
 * @since 1.0
 */
void OH_ResourceManager_Release(OH_ResourceManagerHandle *handle);

/**
 * @brief Get string resource by name.
 *
 * @param handle Resource manager handle.
 * @param name Resource name (e.g. "app_name", not "$string:app_name").
 * @param value Output pointer to string. Caller must free with OH_ResourceManager_FreeString.
 * @return OH_RESOURCE_MANAGER_OK on success, error code on failure.
 * @syscap SystemCapability.Global.ResourceManager
 * @since 1.0
 */
int32_t OH_ResourceManager_GetStringByName(OH_ResourceManagerHandle *handle, const char *name, char **value);

/**
 * @brief Get media resource path by name.
 *
 * @param handle Resource manager handle.
 * @param name Resource name (e.g. "icon", not "$media:icon").
 * @param path Output pointer to relative path. Caller must free with OH_ResourceManager_FreeMedia.
 * @return OH_RESOURCE_MANAGER_OK on success, error code on failure.
 * @syscap SystemCapability.Global.ResourceManager
 * @since 1.0
 */
int32_t OH_ResourceManager_GetMediaByName(OH_ResourceManagerHandle *handle, const char *name, char **path);

/**
 * @brief Free string returned by OH_ResourceManager_GetStringByName.
 *
 * @param value String to free. NULL is safe.
 * @syscap SystemCapability.Global.ResourceManager
 * @since 1.0
 */
void OH_ResourceManager_FreeString(char *value);

/**
 * @brief Free media path returned by OH_ResourceManager_GetMediaByName.
 *
 * @param path Path to free. NULL is safe.
 * @syscap SystemCapability.Global.ResourceManager
 * @since 1.0
 */
void OH_ResourceManager_FreeMedia(char *path);

/**
 * @brief Get integer resource by name.
 *
 * @param handle Resource manager handle.
 * @param name Resource name (e.g. "font_size", not "$integer:font_size").
 * @param value Output integer value.
 * @return OH_RESOURCE_MANAGER_OK on success, error code on failure.
 * @syscap SystemCapability.Global.ResourceManager
 * @since 1.0
 */
int32_t OH_ResourceManager_GetIntByName(OH_ResourceManagerHandle *handle, const char *name, int32_t *value);

/**
 * @brief Get float resource by name.
 *
 * @param handle Resource manager handle.
 * @param name Resource name (e.g. "margin_ratio", not "$float:margin_ratio").
 * @param value Output float value.
 * @return OH_RESOURCE_MANAGER_OK on success, error code on failure.
 * @syscap SystemCapability.Global.ResourceManager
 * @since 1.0
 */
int32_t OH_ResourceManager_GetFloatByName(OH_ResourceManagerHandle *handle, const char *name, float *value);

/**
 * @brief Get boolean resource by name.
 *
 * @param handle Resource manager handle.
 * @param name Resource name (e.g. "enable_feature", not "$boolean:enable_feature").
 * @param value Output boolean value (1=true, 0=false).
 * @return OH_RESOURCE_MANAGER_OK on success, error code on failure.
 * @syscap SystemCapability.Global.ResourceManager
 * @since 1.0
 */
int32_t OH_ResourceManager_GetBoolByName(OH_ResourceManagerHandle *handle, const char *name, bool *value);

/**
 * @brief Get color resource by name.
 *
 * @param handle Resource manager handle.
 * @param name Resource name (e.g. "bg_color", not "$color:bg_color").
 * @param value Output color value as uint32_t (ARGB format, e.g. 0xFFFF0000 for red).
 * @return OH_RESOURCE_MANAGER_OK on success, error code on failure.
 * @syscap SystemCapability.Global.ResourceManager
 * @since 1.0
 */
int32_t OH_ResourceManager_GetColorByName(OH_ResourceManagerHandle *handle, const char *name, uint32_t *value);

/**
 * @brief Get string array resource by name.
 *
 * Only supported on small system (linux/liteos_a). Returns
 * OH_RESOURCE_MANAGER_ERR_NOT_SUPPORTED on mini system (liteos_m).
 *
 * @param handle Resource manager handle.
 * @param name Resource name (e.g. "size", not "$stringarray:size").
 * @param resultValue Output pointer to string array (char**). Caller must free with
 *                    OH_ResourceManager_ReleaseStringArray.
 * @param resultLen Output number of strings in the array.
 * @return OH_RESOURCE_MANAGER_OK on success, error code on failure.
 * @syscap SystemCapability.Global.ResourceManager
 * @since 1.0
 */
int32_t OH_ResourceManager_GetStringArrayByName(OH_ResourceManagerHandle *handle, const char *name,
                                                char ***resultValue, uint32_t *resultLen);

/**
 * @brief Release string array returned by OH_ResourceManager_GetStringArrayByName.
 *
 * @param resultValue Pointer to the string array to release. NULL is safe.
 * @param len Number of strings in the array (as returned by GetStringArrayByName).
 * @syscap SystemCapability.Global.ResourceManager
 * @since 1.0
 */
void OH_ResourceManager_ReleaseStringArray(char **resultValue, uint32_t len);

/**
 * @brief Configure language for resource queries.
 *
 * @param language Language tag (e.g. "zh-CN", "en-US"). NULL returns error.
 * @return OH_RESOURCE_MANAGER_OK on success, error code on failure.
 * @syscap SystemCapability.Global.ResourceManager
 * @since 1.0
 */
int32_t OH_ResourceManager_ConfigLanguage(const char *language);

/**
 * @brief Get the language of the current resource configuration.
 *
 * @param language Buffer used to store the language code, such as "en" or "zh".
 * @param len Size of the language buffer.
 * @return OH_RESOURCE_MANAGER_OK on success, error code on failure.
 * @syscap SystemCapability.Global.ResourceManager
 * @since 1.0
 */
int32_t OH_ResourceManager_GetLanguage(char *language, uint8_t len);

/**
 * @brief Get the region of the current resource configuration.
 *
 * @param region Buffer used to store the region code, such as "US" or "CN".
 * @param len Size of the region buffer.
 * @return OH_RESOURCE_MANAGER_OK on success, error code on failure.
 * @syscap SystemCapability.Global.ResourceManager
 * @since 1.0
 */
int32_t OH_ResourceManager_GetRegion(char *region, uint8_t len);

#ifdef __cplusplus
}
#endif

#endif // OH_RESOURCE_H

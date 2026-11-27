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
 * @file oh_bundle.h
 * @brief Declares the bundle manager C API for Lite systems.
 * @syscap SystemCapability.BundleManager.BundleFramework.Core
 * @since 6.0
 */

#ifndef OH_BUNDLE_H
#define OH_BUNDLE_H

#include <stdbool.h>
#include <stdint.h>

struct OH_Want;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Bundle manager error codes.
 *
 * Values 401 and 801 follow the common OpenHarmony meanings for invalid parameters
 * and unsupported capabilities. Other nonzero values are Lite API results and must not
 * be interpreted using the standard-system JS API error table.
 *
 * @since 6.0
 */
typedef enum {
    /** The operation completed successfully or the asynchronous request was accepted. */
    OH_BUNDLE_ERR_OK = 0,
    /** A required argument is missing or invalid. */
    OH_BUNDLE_ERR_INVALID_PARAM = 401,
    /** The operation is not supported in this Lite environment. */
    OH_BUNDLE_ERR_NOT_SUPPORTED = 801,
    /** The requested bundle was not found. */
    OH_BUNDLE_ERR_BUNDLE_NOT_FOUND = 17700001,
    /** The Lite ability query did not return an ability. */
    OH_BUNDLE_ERR_ABILITY_NOT_FOUND = 17700003,
    /** The caller is not authorized to perform the operation. */
    OH_BUNDLE_ERR_PERMISSION_DENIED = 17700015,
    /** The install request could not be submitted. */
    OH_BUNDLE_ERR_INSTALL_FAILED = 17700010,
    /** The uninstall request could not be submitted. */
    OH_BUNDLE_ERR_UNINSTALL_FAILED = 17700020,
} OH_BundleErrCode;

/**
 * @brief Flags for querying bundle information.
 *
 * @since 6.0
 */
typedef enum {
    OH_BUNDLE_FLAG_DEFAULT = 0x00000000,
    OH_BUNDLE_FLAG_WITH_ABILITIES = 0x00000001,
    OH_BUNDLE_FLAG_WITH_PERMISSIONS = 0x00000002,
} OH_BundleFlag;

/**
 * @brief Describes an element name (device + bundle + ability).
 *
 * @since 6.0
 */
typedef struct OH_ElementName {
    char *deviceId;
    char *bundleName;
    char *abilityName;
} OH_ElementName;

/**
 * @brief Bundle information.
 *
 * @since 6.0
 */
typedef struct OH_BundleInfo {
    char *name;
    int32_t versionCode;
    char *versionName;
    char *dataPath;
    int32_t compatibleApi;
    int32_t targetApi;
    bool isSystemApp;
} OH_BundleInfo;

/**
 * @brief Ability information within a bundle.
 *
 * @since 6.0
 */
typedef struct OH_AbilityInfo {
    char *bundleName;
    char *name;
    char *type;
    bool visible;
} OH_AbilityInfo;

/**
 * @brief Parameters for bundle install/uninstall.
 *
 * @since 6.0
 */
typedef struct OH_InstallParam {
    int32_t userId;
    bool keepData;
} OH_InstallParam;

/**
 * @brief Callback for install/uninstall result.
 *
 * @param resultCode Result error code (0 on success).
 * @param resultMsg Human-readable result message.
 * @since 6.0
 */
typedef void (*OH_InstallerCallback)(int32_t resultCode, const char *resultMsg);

/**
 * @brief Gets bundle information by bundle name.
 *
 * @permission ohos.permission.GET_BUNDLE_INFO
 * @param bundleName Name of the target bundle.
 * @param flags Use OH_BUNDLE_FLAG_DEFAULT or OH_BUNDLE_FLAG_WITH_ABILITIES.
 * @param info On success, free name, versionName and dataPath with free().
 * @return {@link OH_BUNDLE_ERR_OK} on success, {@link OH_BUNDLE_ERR_INVALID_PARAM} for NULL arguments,
 *         or {@link OH_BUNDLE_ERR_BUNDLE_NOT_FOUND} for any underlying query failure, including denial.
 * @syscap SystemCapability.BundleManager.BundleFramework.Core
 * @since 6.0
 */
OH_BundleErrCode OH_Bundle_GetInfo(const char *bundleName, int32_t flags,
    OH_BundleInfo *info);

/**
 * @brief Gets information for the calling bundle and optionally returns a module's resource index path.
 *
 * @param flags Use OH_BUNDLE_FLAG_DEFAULT or OH_BUNDLE_FLAG_WITH_ABILITIES.
 * @param info On success, free name, versionName and dataPath with free().
 * @param moduleName Name of an installed module in the calling bundle.
 * @param resourceIndexPath Caller-allocated buffer for the null-terminated resources.index file path.
 * @param pathSize Size of resourceIndexPath in bytes, including space for the null terminator.
 * @note To query only bundle information, pass NULL, NULL, and 0 for the last three arguments.
 *       The path is derived from installation metadata. Opening the index is the caller's responsibility.
 * @permission ohos.permission.GET_BUNDLE_INFO
 * @return {@link OH_BUNDLE_ERR_OK} on success, {@link OH_BUNDLE_ERR_INVALID_PARAM} for invalid arguments
 *         or an insufficient path buffer, {@link OH_BUNDLE_ERR_BUNDLE_NOT_FOUND} if enumeration fails,
 *         is empty, or the module metadata is unavailable, or {@link OH_BUNDLE_ERR_NOT_SUPPORTED}
 *         when no enumerated bundle can be matched to the caller's UID.
 * @syscap SystemCapability.BundleManager.BundleFramework.Core
 * @since 6.0
 */
OH_BundleErrCode OH_Bundle_GetSelfInfo(int32_t flags, OH_BundleInfo *info, const char *moduleName,
    char *resourceIndexPath, uint32_t pathSize);

/**
 * @brief Queries ability information by Want.
 *
 * @permission ohos.permission.GET_BUNDLE_INFO
 * @param want Pointer to the Want describing the target ability.
 * @param info On success, free bundleName, name and type with free().
 * @return {@link OH_BUNDLE_ERR_OK} on success, {@link OH_BUNDLE_ERR_INVALID_PARAM} for a missing Want or output,
 *         or {@link OH_BUNDLE_ERR_ABILITY_NOT_FOUND} for any underlying query failure, including denial.
 * @syscap SystemCapability.BundleManager.BundleFramework.Core
 * @systemapi This is a system API.
 * @since 6.0
 */
OH_BundleErrCode OH_Bundle_QueryAbilityInfo(const struct OH_Want *want,
    OH_AbilityInfo *info);

/**
 * @brief Installs a bundle from the specified path.
 *
 * @permission ohos.permission.INSTALL_BUNDLE
 * @param hapPath Path to the HAP/APP file to install.
 * @param param Install parameters.
 * @param callback Non-NULL callback receiving the installer result.
 * @return {@link OH_BUNDLE_ERR_OK} when submitted, not when installed; {@link OH_BUNDLE_ERR_INVALID_PARAM}
 *         for NULL arguments, or {@link OH_BUNDLE_ERR_INSTALL_FAILED} if another install/uninstall is pending
 *         or the installer rejects the request.
 * @syscap SystemCapability.BundleManager.BundleFramework.Core
 * @systemapi This is a system API.
 * @since 6.0
 */
OH_BundleErrCode OH_Bundle_Install(const char *hapPath, const OH_InstallParam *param,
    OH_InstallerCallback callback);

/**
 * @brief Uninstalls a bundle by bundle name.
 *
 * @permission ohos.permission.INSTALL_BUNDLE
 * @param bundleName Name of the bundle to uninstall.
 * @param param Uninstall parameters.
 * @param callback Non-NULL callback receiving the installer result.
 * @return {@link OH_BUNDLE_ERR_OK} when submitted, not when uninstalled; {@link OH_BUNDLE_ERR_INVALID_PARAM}
 *         for NULL arguments, or {@link OH_BUNDLE_ERR_UNINSTALL_FAILED} if another install/uninstall is pending
 *         or the installer rejects the request.
 * @syscap SystemCapability.BundleManager.BundleFramework.Core
 * @systemapi This is a system API.
 * @since 6.0
 */
OH_BundleErrCode OH_Bundle_Uninstall(const char *bundleName, const OH_InstallParam *param,
    OH_InstallerCallback callback);

#ifdef __cplusplus
}
#endif

#endif /* OH_BUNDLE_H */

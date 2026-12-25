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
 * @brief Declares the bundle manager C API for Lite systems.
 * @syscap SystemCapability.BundleManager.BundleFramework.Lite
 * @since 26.1.0
 */

#ifndef OH_BUNDLE_H
#define OH_BUNDLE_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Bundle manager error codes.
 *
 * @since 26.1.0
 */
typedef enum {
    /** Operation successful. */
    OH_BUNDLE_MANAGER_ERROR_CODE_NO_ERROR = 0,
    /** Permission denied. */
    OH_BUNDLE_MANAGER_ERROR_CODE_PERMISSION_DENIED = 201,
    /** Invalid parameter. */
    OH_BUNDLE_MANAGER_ERROR_CODE_PARAM_INVALID = 401,
    /** Bundle does not exist. */
    OH_BUNDLE_MANAGER_ERROR_CODE_BUNDLE_NOT_FOUND = 17700001,
    /** Bundle service exception, including result allocation or request submission failure. */
    OH_BUNDLE_MANAGER_ERROR_CODE_SERVICE_EXCEPTION = 17700101
} OH_BundleManager_ErrorCode;

/**
 * @brief Flags for querying bundle information.
 *
 * @since 26.1.0
 */
typedef enum {
    OH_BUNDLE_FLAG_DEFAULT = 0x00000000,
} OH_BundleFlag;

/**
 * @brief Bundle information.
 *
 * @since 26.1.0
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

/** Current application name returned by OH_NativeBundle_GetCurrentApplicationInfo. */
struct OH_NativeBundle_ApplicationInfo {
    char* bundleName;
};

typedef struct OH_NativeBundle_ApplicationInfo OH_NativeBundle_ApplicationInfo;

/**
 * @brief Gets bundle information by bundle name.
 *
 * An application can query its own bundle without a permission. For another bundle, the
 * caller must have ohos.permission.GET_BUNDLE_INFO_PRIVILEGED, or be a system application
 * with ohos.permission.GET_BUNDLE_INFO. A build without permission support allows self queries only.
 *
 * @param bundleName Name of the target bundle.
 * @param flags Only OH_BUNDLE_FLAG_DEFAULT (0) is supported.
 * @param info Output pointer for basic bundle information. On success, release name, versionName
 *     and dataPath separately with free().
 * @return {@link OH_BUNDLE_MANAGER_ERROR_CODE_NO_ERROR} on success,
 *     {@link OH_BUNDLE_MANAGER_ERROR_CODE_PARAM_INVALID} for invalid arguments including nonzero flags,
 *     or {@link OH_BUNDLE_MANAGER_ERROR_CODE_PERMISSION_DENIED} for denied queries.
 *     Other errors include a missing bundle or service failure.
 * @syscap SystemCapability.BundleManager.BundleFramework.Lite
 * @since 26.1.0
 */
OH_BundleManager_ErrorCode OH_NativeBundle_GetBundleInfo(const char *bundleName, int32_t flags,
    OH_BundleInfo *info);

/**
 * @brief Gets the current application's bundle name.
 *
 * @return On success, the caller must release bundleName with free().
 *         If the caller cannot be identified or allocation fails, bundleName is NULL.
 * @syscap SystemCapability.BundleManager.BundleFramework.Lite
 * @since 26.1.0
 */
OH_NativeBundle_ApplicationInfo OH_NativeBundle_GetCurrentApplicationInfo();

#ifdef __cplusplus
}
#endif

#endif /* OH_BUNDLE_H */

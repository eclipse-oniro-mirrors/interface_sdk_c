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
 * @addtogroup VolumeManager
 * @{
 *
 * @brief 定义卷管理模块的API。该模块提供卷设备、磁盘设备查询和管理的相关功能：包括查询卷设备信息、磁盘设备信息及光驱设备的刻录和擦出功能。
 *
 * @since 26.1.0
 */

/**
 * @file volume_manager_error_code.h
 *
 * @brief 提供卷管理模块的错误码定义。
 *
 * @syscap SystemCapability.FileManagement.StorageService.Volume
 * @include <filemanagement/volumemanager/volume_manager_error_code.h>
 * @library libohvolumemanager.so
 * @kit CoreFileKit
 * @since 26.1.0
 */

#ifndef FILEMANAGEMENT_KIT_VOLUME_MANAGER_ERROR_CODE_H
#define FILEMANAGEMENT_KIT_VOLUME_MANAGER_ERROR_CODE_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 卷管理模块的错误码。
 *
 * @since 26.1.0
 */
typedef enum OH_VolumeManager_ErrorCode {
    /**
     * @brief 操作成功。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_OK = 0,
    /**
     * @brief 权限校验失败。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_PERMISSION_DENIED = 201,
    /**
     * @brief 输入参数无效。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_INVALID_ARG = 401,
    /**
     * @brief 当前设备不支持该功能。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_DEVICE_NOT_SUPPORT = 801,
    /**
     * @brief IPC失败。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_IPC_FAILED = 13600001,
    /**
     * @brief 不支持的文件系统。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_NOT_SUPPORTED = 13600002,
    /**
     * @brief 输入参数非法。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_INVALID_INPUT = 13600010,
    /**
     * @brief 擦除操作失败。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_ERASE_FAILED = 13600026,
    /**
     * @brief 刻录操作失败。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_BURN_FAILED = 13600028,
    /**
     * @brief 不支持的光盘类型。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_UNSUPPORTED_DISC_TYPE = 13600035,
    /**
     * @brief 光盘类型不支持首次刻录封盘或增量刻录封盘。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_DISC_CLOSE_NOT_SUPPORTED = 13600036,
    /**
     * @brief 光盘的文件系统不支持增量刻录。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_INCREMENTAL_BURN_NOT_SUPPORTED = 13600037,
    /**
     * @brief 光驱设备繁忙。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_OPTICAL_DRIVE_BUSY = 13600038,
    /**
     * @brief ISO9660文件系统的光盘刻录时不支持单文件大小超过4GB。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_FILE_TOO_LARGE = 13600039,
    /**
     * @brief 光盘的剩余空间不足。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_INSUFFICIENT_SPACE = 13600040,
    /**
     * @brief 刻录成功但数据一致性校验失败。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_DATA_CONSISTENCY_VERIFY_FAILED = 13600041,
} OH_VolumeManager_ErrorCode;

#ifdef __cplusplus
}
#endif
/** @} */
#endif // FILEMANAGEMENT_KIT_VOLUME_MANAGER_ERROR_CODE_H

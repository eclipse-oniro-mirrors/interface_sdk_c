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
 * @since 26.1.0
 */

/**
 * @file oh_volume_manager.h
 *
 * @brief 定义卷管理模块的API。该模块提供卷设备、磁盘设备查询和管理的相关功能：包括查询卷设备信息、磁盘设备信息及光驱设备的刻录和擦出功能。
 *
 * @syscap SystemCapability.FileManagement.StorageService.Volume
 * @include <filemanagement/volumemanager/oh_volume_manager.h>
 * @library libohvolumemanager.so
 * @kit CoreFileKit
 * @since 26.1.0
 */

#ifndef FILEMANAGEMENT_KIT_OH_VOLUME_MANAGER_H
#define FILEMANAGEMENT_KIT_OH_VOLUME_MANAGER_H

#include <stdbool.h>
#include <stdint.h>

#include "volume_manager_error_code.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 磁盘类型枚举。
 *
 * @since 26.1.0
 */
typedef enum OH_VolumeManager_DiskType {
    /**
     * @brief SD卡。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_SD_CARD = 1,
    /**
     * @brief USB闪存盘。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_USB_FLASH = 2,
    /**
     * @brief CD/DVD/BD光驱。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_CD_DVD_BD = 3,
    /**
     * @brief 未知磁盘类型。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_UNKNOWN_DISK_TYPE = 255,
} OH_VolumeManager_DiskType;

/**
 * @brief 卷挂载状态枚举。
 *
 * @since 26.1.0
 */
typedef enum OH_VolumeManager_State {
    /**
     * @brief 卷已卸载。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_UNMOUNTED = 0,
    /**
     * @brief 卷正在检查中。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_CHECKING = 1,
    /**
     * @brief 卷已挂载。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_MOUNTED = 2,
    /**
     * @brief 卷正在弹出。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_EJECTING = 3,
    /**
     * @brief 卷处于繁忙状态。
     *
     * @since 26.1.0
     */
    OH_VOLUME_MANAGER_BUSY = 4,
} OH_VolumeManager_State;

/**
 * @brief 定义磁盘信息。
 *
 * @since 26.1.0
 */
typedef struct OH_VolumeManager_Disk {
    /**
     * @brief 磁盘ID，格式为disk-{主设备ID}-{从设备ID}，如**disk-11-0**。
     *
     * @since 26.1.0
     */
    char *diskId;
    /**
     * @brief 磁盘类型。具体可见{@link OH_VolumeManager_DiskType}。
     *
     * @since 26.1.0
     */
    OH_VolumeManager_DiskType type;
    /**
     * @brief 该磁盘下的卷ID列表。格式为vol-{主设备ID}-{从设备ID}，如**vol-11-0**。
     *
     * @since 26.1.0
     */
    const char **volumeIds;
    /**
     * @brief 卷ID列表中的元素个数。
     *
     * @since 26.1.0
     */
    uint32_t volumeIdsCount;
    /**
     * @brief USB总线编号。
     *
     * @since 26.1.0
     */
    uint32_t busNum;
    /**
     * @brief 设备地址。
     *
     * @since 26.1.0
     */
    uint32_t devAddress;
    /**
     * @brief JSON格式的光驱信息。
     * 示例：{"MaxBurnSpeed":"64X", "DriveType":"external"}
     *
     * @since 26.1.0
     */
    char *opticalDriveInfo;
} OH_VolumeManager_Disk;

/**
 * @brief 定义卷信息。
 *
 * @since 26.1.0
 */
typedef struct OH_VolumeManager_Volume {
    /**
     * @brief 卷ID，格式为vol-{主设备ID}-{从设备ID}，如**vol-11-0**。
     *
     * @since 26.1.0
     */
    char *volumeId;
    /**
     * @brief 卷所属的磁盘ID。一个磁盘可以有一个或多个卷。格式为disk-{主设备ID}-{从设备ID}格式，如**disk-11-0**。
     *
     * @since 26.1.0
     */
    char *diskId;
    /**
     * @brief 卷的描述信息。格式化卷会重置其描述，例如**"MyUSB"**。
     *
     * @since 26.1.0
     */
    char *description;
    /**
     * @brief 卷挂载状态。具体可见{@link OH_VolumeManager_State}。
     *
     * @since 26.1.0
     */
    OH_VolumeManager_State state;
    /**
     * @brief 文件系统类型，如"udf"或"ISO9660"。
     *
     * @since 26.1.0
     */
    char *fsType;
    /**
     * @brief 卷的挂载路径。一般路径为**\/mnt/data/external/{uuid}**。格式化卷会更改其挂载路径。
     *
     * @since 26.1.0
     */
    char *path;
    /**
     * @brief 卷的总容量，单位：Byte。
     *
     * @since 26.1.0
     */
    uint64_t totalSize;
    /**
     * @brief 卷的可用容量，单位：Byte。
     *
     * @since 26.1.0
     */
    uint64_t freeSize;
    /**
     * @brief JSON格式的光盘信息。
     * 示例：{"DiscType":"CD-R", "SupportSpeed":["8","16","24"],
     * "IsEmptyDisc":true, "DiscCloseStatus":1, "FsVersion":"udf1.02"}
     *
     * @since 26.1.0
     */
    char *opticalDiscInfo;
} OH_VolumeManager_Volume;

/**
 * @brief 定义刻录选项。
 *
 * @since 26.1.0
 */
typedef struct OH_VolumeManager_BurnOption {
    /**
     * @brief 待刻录目录的URI或者待刻录ISO文件的URI。
     *
     * @since 26.1.0
     */
    char *dirUri;
    /**
     * @brief 目标文件系统类型，如"udf"或"ISO9660"。
     *
     * @since 26.1.0
     */
    char *fsType;
    /**
     * @brief 刻录速度，如“2.4”或“4”，代表刻录速率倍数。
     *
     * @since 26.1.0
     */
    char *burnSpeed;
    /**
     * @brief 是否使用ISO镜像进行刻录。true：表示是ISO镜像进行刻录；false：表示不是ISO镜像进行刻录。
     *
     * @since 26.1.0
     */
    bool isIsoImage;
    /**
     * @brief 刻录后是否封盘。true：表示刻录后进行封盘；false：表示刻录后不进行封盘。
     *
     * @since 26.1.0
     */
    bool isCloseDisc;
    /**
     * @brief 刻录后是否校验内容一致性。true：表示刻录后校验内容一致性；false：表示刻录后不校验内容一致性。
     *
     * @since 26.1.0
     */
    bool isVerifyBurn;
    /**
     * @brief 卷的描述，最大长度为32字节。
     *
     * @since 26.1.0
     */
    char *description;
} OH_VolumeManager_BurnOption;

/**
 * @brief 获取所有外置磁盘设备信息。
 *
 * @permission ohos.permission.GET_STORAGE_VOLUME_INFO
 * @param disk [out] 输出参数。返回磁盘数组。
 *     该内存由API分配，必须调用{@link OH_VolumeManager_FreeDisks}释放。
 * @param count [out] 输出参数。返回磁盘数量。
 * @return <ul><li>{@link OH_VOLUME_MANAGER_OK} - 操作成功。</li>
 *     <li>{@link OH_VOLUME_MANAGER_PERMISSION_DENIED} - 权限校验失败。</li>
 *     <li>{@link OH_VOLUME_MANAGER_INVALID_ARG} - 输入参数无效。</li>
 *     <li>{@link OH_VOLUME_MANAGER_IPC_FAILED} - IPC失败。</li>
 *     </ul>
 * @since 26.1.0
 */
OH_VolumeManager_ErrorCode OH_VolumeManager_GetAllDisks(OH_VolumeManager_Disk **disk, uint32_t *count);

/**
 * @brief 获取所有外置存储的卷信息。
 *
 * @permission ohos.permission.GET_STORAGE_VOLUME_INFO
 * @param volume [out] 输出参数。返回卷数组。
 *     该内存由API分配，必须调用{@link OH_VolumeManager_FreeVolumes}释放。
 * @param count [out] 输出参数。返回卷数量。
 * @return <ul><li>{@link OH_VOLUME_MANAGER_OK} - 操作成功。</li>
 *     <li>{@link OH_VOLUME_MANAGER_PERMISSION_DENIED} - 权限校验失败。</li>
 *     <li>{@link OH_VOLUME_MANAGER_INVALID_ARG} - 输入参数无效。</li>
 *     <li>{@link OH_VOLUME_MANAGER_IPC_FAILED} - IPC失败。</li>
 *     </ul>
 * @since 26.1.0
 */
OH_VolumeManager_ErrorCode OH_VolumeManager_GetAllVolumes(OH_VolumeManager_Volume **volume, uint32_t *count);

/**
 * @brief 向指定光盘卷设备刻录数据。
 *
 * @permission ohos.permission.GET_STORAGE_VOLUME_INFO
 * @param volumeId [in] 目标光盘的卷ID。
 * @param option [in] 刻录选项。具体可见{@link OH_VolumeManager_BurnOption}。
 * @param callback [in] 进度回调函数。在刻录过程中以进度百分比（0-100）调用。
 * @return <ul><li>{@link OH_VOLUME_MANAGER_OK} - 操作成功。</li>
 *     <li>{@link OH_VOLUME_MANAGER_PERMISSION_DENIED} - 权限校验失败。</li>
 *     <li>{@link OH_VOLUME_MANAGER_INVALID_ARG} - 输入参数无效。</li>
 *     <li>{@link OH_VOLUME_MANAGER_DEVICE_NOT_SUPPORT} - 当前设备不支持该功能。</li>
 *     <li>{@link OH_VOLUME_MANAGER_IPC_FAILED} - IPC失败。</li>
 *     <li>{@link OH_VOLUME_MANAGER_NOT_SUPPORTED} - 不支持的文件系统。</li>
 *     <li>{@link OH_VOLUME_MANAGER_INVALID_INPUT} - 输入参数非法。</li>
 *     <li>{@link OH_VOLUME_MANAGER_BURN_FAILED} - 刻录操作失败。</li>
 *     <li>{@link OH_VOLUME_MANAGER_UNSUPPORTED_DISC_TYPE} - 不支持的光盘类型。</li>
 *     <li>{@link OH_VOLUME_MANAGER_DISC_CLOSE_NOT_SUPPORTED} - 光盘类型不支持首次刻录封盘或增量刻录封盘。</li>
 *     <li>{@link OH_VOLUME_MANAGER_INCREMENTAL_BURN_NOT_SUPPORTED} - 光盘的文件系统不支持增量刻录。</li>
 *     <li>{@link OH_VOLUME_MANAGER_OPTICAL_DRIVE_BUSY} - 光驱设备繁忙。</li>
 *     <li>{@link OH_VOLUME_MANAGER_FILE_TOO_LARGE} - ISO9660文件系统的光盘刻录时不支持单文件大小超过4GB。</li>
 *     <li>{@link OH_VOLUME_MANAGER_INSUFFICIENT_SPACE} - 光盘的剩余空间不足。</li>
 *     <li>{@link OH_VOLUME_MANAGER_DATA_CONSISTENCY_VERIFY_FAILED} - 刻录成功但数据一致性校验失败。</li>
 *     </ul>
 * @since 26.1.0
 */
OH_VolumeManager_ErrorCode OH_VolumeManager_Burn(const char *volumeId,
    const OH_VolumeManager_BurnOption option, void (*callback)(uint32_t burnProcess));

/**
 * @brief 擦除可重写光盘。
 *
 * @permission ohos.permission.GET_STORAGE_VOLUME_INFO
 * @param volumeId [in] 目标光盘的卷ID。
 * @return <ul><li>{@link OH_VOLUME_MANAGER_OK} - 操作成功。</li>
 *     <li>{@link OH_VOLUME_MANAGER_PERMISSION_DENIED} - 权限校验失败。</li>
 *     <li>{@link OH_VOLUME_MANAGER_INVALID_ARG} - 输入参数无效。</li>
 *     <li>{@link OH_VOLUME_MANAGER_DEVICE_NOT_SUPPORT} - 当前设备不支持该功能。</li>
 *     <li>{@link OH_VOLUME_MANAGER_IPC_FAILED} - IPC失败。</li>
 *     <li>{@link OH_VOLUME_MANAGER_INVALID_INPUT} - 输入参数非法。</li>
 *     <li>{@link OH_VOLUME_MANAGER_ERASE_FAILED} - 擦除操作失败。</li>
 *     <li>{@link OH_VOLUME_MANAGER_OPTICAL_DRIVE_BUSY} - 光驱设备繁忙。</li>
 *     <li>{@link OH_VOLUME_MANAGER_UNSUPPORTED_DISC_TYPE} - 不支持的光盘类型。</li>
 *     </ul>
 * @since 26.1.0
 */
OH_VolumeManager_ErrorCode OH_VolumeManager_Erase(const char *volumeId);

/**
 * @brief 释放{@link OH_VolumeManager_GetAllDisks}分配的磁盘数组内存。
 *
 * @param disk [in] 待释放的磁盘数组指针。
 * @param count [in] 数组中的元素个数。必须为{@link OH_VolumeManager_GetAllDisks}返回的数量。
 * @return <ul><li>{@link OH_VOLUME_MANAGER_OK} - 操作成功。</li>
 *     <li>{@link OH_VOLUME_MANAGER_INVALID_ARG} - 输入参数无效。</li>
 *     </ul>
 * @since 26.1.0
 */
OH_VolumeManager_ErrorCode OH_VolumeManager_FreeDisks(OH_VolumeManager_Disk *disk, uint32_t count);

/**
 * @brief 释放{@link OH_VolumeManager_GetAllVolumes}分配的卷数组内存。
 *
 * @param volume [in] 待释放的卷数组指针。
 * @param count [in] 数组中的元素个数。必须为{@link OH_VolumeManager_GetAllVolumes}返回的数量。
 * @return <ul><li>{@link OH_VOLUME_MANAGER_OK} - 操作成功。</li>
 *     <li>{@link OH_VOLUME_MANAGER_INVALID_ARG} - 输入参数无效。</li>
 *     </ul>
 * @since 26.1.0
 */
OH_VolumeManager_ErrorCode OH_VolumeManager_FreeVolumes(OH_VolumeManager_Volume *volume, uint32_t count);

#ifdef __cplusplus
}
#endif
/** @} */
#endif // FILEMANAGEMENT_KIT_OH_VOLUME_MANAGER_H

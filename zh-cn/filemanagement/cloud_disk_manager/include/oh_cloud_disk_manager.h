/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
/**
 * @addtogroup CloudDisk
 * @{
 *
 * @brief 提供网盘管理的API和错误码。
 *
 * @since 21
 * @version 1.0
 */
/**
 * @file oh_cloud_disk_manager.h
 *
 * @brief 网盘管理模块的接口定义。
 *
 * @library libohclouddiskmanager.so
 * @kit CoreFileKit
 * @syscap SystemCapability.FileManagement.CloudDiskManager
 * @since 21
 * @version 1.0
 */

#ifndef FILEMANAGEMENT_KIT_OH_CLOUD_DISK_MANAGER_NDK_H
#define FILEMANAGEMENT_KIT_OH_CLOUD_DISK_MANAGER_NDK_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "cloud_disk_error_code.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 表示OH_CloudDisk_SyncFolderEx的版本1。读取方应先校验version字段再访问对应字段，避免访问未定义内存。
 * 当结构体被扩展时，将定义新的版本宏。
 * 运行时使用版本字段确定哪些字段有效。
 *
 * @since 26.0.1
 */
#define OH_CLOUD_DISK_SYNC_FOLDER_EX_VERSION_1 1

/**
 * @brief 文件同步状态的枚举值。
 *
 * @since 21
 *
 */
typedef enum CloudDisk_SyncState {
    /**
     * @brief 目前处于空闲状态，未执行任何同步操作。
     *
     * @since 21
     */
    IDLE = 0,
    /**
     * @brief 文件正在同步。
     *
     * @since 21
     */
    SYNCING = 1,
    /**
     * @brief 文件同步成功。
     *
     * @since 21
     */
    SYNC_SUCCEEDED = 2,
    /**
     * @brief 文件同步失败。
     *
     * @since 21
     */
    SYNC_FAILED = 3,
    /**
     * @brief 文件同步取消。
     *
     * @since 21
     */
    SYNC_CANCELED = 4,
    /**
     * @brief 文件同步冲突。
     *
     * @since 21
     */
    SYNC_CONFLICTED = 5,
} CloudDisk_SyncState;

/**
 * @brief 文件变更类型枚举值。
 *
 * @since 21
 */
typedef enum CloudDisk_OperationType {
    /**
     * @brief 创建文件或目录。
     *
     * @since 21
     */
    CREATE = 0,
    /**
     * @brief 删除文件或目录。
     *
     * @since 21
     */
    DELETE = 1,
    /**
     * @brief 移动此文件或目录。
     *
     * @since 21
     */
    MOVE_FROM = 2,
    /**
     * @brief 移动到此文件或目录。
     *
     * @since 21
     */
    MOVE_TO = 3,
    /**
     * @brief 在写入操作后关闭文件。
     *
     * @since 21
     */
    CLOSE_WRITE = 4,
    /**
     * @brief 同步根路径无效。
     *
     * @since 21
     */
    SYNC_FOLDER_INVALID = 5,
    /**
     * @brief 修改内容后关闭文件。
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_CLOSE_MODIFY = 6,
    /**
     * @brief 打开文件。
     *
     * @since 26.1.0
     */
    OH_CLOUD_DISK_FILE_OPEN = 7
} CloudDisk_OperationType;

/**
 * @brief 存放文件变更类型枚举的数组。
 * @since 26.1.0
 */
typedef struct OH_CloudDisk_OperationTypeArray {
    /**
     * @brief 指向元素类型为{@link CloudDisk_OperationType}数组的指针。
     *
     * @since 26.1.0
     */
    const CloudDisk_OperationType *data;
    /**
     * 数组的长度，范围是[1, 8]。
     *
     * @since 26.1.0
     */
    int64_t length;
} OH_CloudDisk_OperationTypeArray;

/**
 * @brief 文件同步失败原因的枚举值。
 *
 * @since 21
 */
typedef enum CloudDisk_ErrorReason {
    /**
     * @brief 输入的参数无效。
     *
     * @since 21
     */
    INVALID_ARGUMENT = 0,
    /**
     * @brief 操作的文件或目录不存在。
     *
     * @since 21
     */
    NO_SUCH_FILE = 1,
    /**
     * @brief 设备上的剩余空间不足。
     *
     * @since 21
     */
    NO_SPACE_LEFT = 2,
    /**
     * @brief 超出有效范围。
     *
     * @since 21
     */
    OUT_OF_RANGE = 3,
    /**
     * @brief 同步状态未设置。
     *
     * @since 21
     */
    NO_SYNC_STATE = 4,
} CloudDisk_ErrorReason;

/**
 * @brief 文件路径信息。
 *
 * @since 21
 */
typedef struct CloudDisk_PathInfo {
    /**
     * @brief 文件的路径，以'\0'字符结尾。
     *
     * @since 21
     */
    char *value;
    /**
     * @brief 文件路径的长度，不包括结尾的'\0'字符。
     *
     * @since 21
     */
    size_t length;
} CloudDisk_PathInfo;

/**
 * @brief 定义的文件ID。
 *
 * @since 21
 */
typedef CloudDisk_PathInfo CloudDisk_FileIdInfo;

/**
 * @brief 定义的同步根路径。
 *
 * @since 21
 */
typedef CloudDisk_PathInfo CloudDisk_SyncFolderPath;

/**
 * @brief 文件的同步状态。
 *
 * @since 21
 */
typedef struct CloudDisk_FileSyncState {
    /**
     * @brief 文件的路径信息。
     *
     * @since 21
     */
    CloudDisk_PathInfo filePathInfo;
    /**
     * @brief 文件的同步状态。
     *
     * @since 21
     */
    CloudDisk_SyncState syncState;
} CloudDisk_FileSyncState;

/**
 * @brief 定义了同步根路径下单个文件变更事件的数据结构体。该结构体包含有关文件变更的详细信息，包括唯一ID、父目录的唯一ID、相对路径、变更类型、文件大小和时间戳。
 *
 * @since 21
 */
typedef struct CloudDisk_ChangeData {
    /**
     * @brief 变更事件的更新序列号。每次文件更改时单调递增加1，用于增量变更查询。范围：[0, 2^64 - 1]。
     *
     * @since 21
     */
    uint64_t updateSequenceNumber{0};
    /**
     * @brief 全局唯一的文件ID。在文件的生命周期内保持不变。
     *
     * @since 21
     */
    CloudDisk_FileIdInfo fileId;
    /**
     * @brief 文件或目录所属父目录的唯一ID。
     *
     * @since 21
     */
    CloudDisk_FileIdInfo parentFileId;
    /**
     * @brief 同步根路径下的文件，相对于同步根路径的相对路径。
     *
     * @since 21
     */
    CloudDisk_PathInfo relativePathInfo;
    /**
     * @brief 此文件的变更操作类型（如：创建、删除、移动等）。
     *
     * @since 21
     */
    CloudDisk_OperationType operationType;
    /**
     * @brief 文件大小，单位：Byte。
     *
     * @since 21
     */
    uint64_t size{0};
    /**
     * @brief 文件修改时间，单位：ms。
     *
     * @since 21
     */
    uint64_t mtime{0};
    /**
     * @brief 变更事件发生时间，单位：ms。
     *
     * @since 21
     */
    uint64_t timeStamp{0};
} CloudDisk_ChangeData;

/**
 * @brief 查询同步根路径中文件变更的结果。该结构体包含同步根路径中文件的变更数据，包括下一个更新序列号、结尾标志以及变更数据项数组。
 *
 * @since 21
 */
typedef struct CloudDisk_ChangesResult {
    /**
     * @brief 下一次可查询的有效起始变更序列号。
     *
     * @since 21
     */
    uint64_t nextUsn{0};
    /**
     * @brief 本次变更是否为同步根路径中记录的最后的修改记录。true：表示是最后的修改记录；false：表示不是最后的修改记录。
     *
     * @since 21
     */
    bool isEof{false};
    /**
     * @brief 历史变更记录数组中的元素数量。
     *
     * @since 21
     */
    size_t bufferLength{0};
    /**
     * @brief 历史变更记录数组。
     *
     * @since 21
     */
    CloudDisk_ChangeData changeDatas[];
} CloudDisk_ChangesResult;

/**
 * @brief 同步操作中失败的文件列表信息。该结构体包含文件路径信息以及失败的具体错误原因。
 *
 * @since 21
 */
typedef struct CloudDisk_FailedList {
    /**
     * @brief 失败文件的绝对路径信息。
     *
     * @since 21
     */
    CloudDisk_PathInfo pathInfo;
    /**
     * @brief 文件同步失败的原因。
     *
     * @since 21
     */
    CloudDisk_ErrorReason errorReason;
} CloudDisk_FailedList;

/**
 * @brief 表示一个文件同步操作的结果。该结构体包含文件的绝对路径、同步结果，以及同步状态或失败原因。
 *
 * @since 21
 */
typedef struct CloudDisk_ResultList {
    /**
     * @brief 文件的绝对路径信息。
     *
     * @since 21
     */
    CloudDisk_PathInfo pathInfo;
    /**
     * @brief 表示操作是否成功。true：表示操作成功；false：表示操作失败。默认值为false。
     *
     * @since 21
     */
    bool isSuccess{false};
    /**
     * @brief 文件的同步状态。当isSuccess为true时才生效。
     *
     * @since 21
     */
    CloudDisk_SyncState syncState;
    /**
     * @brief 文件同步状态获取失败的原因。当isSuccess为false时才生效。
     *
     * @since 21
     */
    CloudDisk_ErrorReason errorReason;
} CloudDisk_ResultList;

/**
 * @brief 同步根路径状态的枚举值。
 *
 * @since 21
 */
typedef enum CloudDisk_SyncFolderState {
    /**
     * @brief 表示同步根路径的状态是未激活的。
     *
     * @since 21
     */
    INACTIVE = 0,
    /**
     * @brief 表示同步根路径的状态是激活的。
     *
     * @since 21
     */
    ACTIVE = 1,
} CloudDisk_SyncFolderState;

/**
 * @brief 定义同步根路径的显示名称信息。
 *
 * @since 21
 */
typedef struct CloudDisk_DisplayNameInfo {
    /**
     * @brief 应用同步根路径显示名称对应的静态资源ID。
     *
     * @since 21
     */
    uint32_t displayNameResId;
    /**
     * @brief 自定义的别名，不能包含字符：\/*?<>|:"，以及不能以"."、".."和纯空格作为完整名称。
     *
     * @since 21
     */
    char *customAlias;
    /**
     * @brief 自定义别名的长度，范围：[0, 255]。
     *
     * @since 21
     */
    size_t customAliasLength;
} CloudDisk_DisplayNameInfo;

/**
 * @brief 同步根属性信息。
 *
 * @since 21
 */
typedef struct CloudDisk_SyncFolder {
    /**
     * @brief 同步根路径
     *
     * @since 21
     */
    CloudDisk_SyncFolderPath path;
    /**
     * @brief 同步根路径状态。
     *
     * @since 21
     */
    CloudDisk_SyncFolderState state;
    /**
     * @brief 同步根路径别名信息，用于设置同步根路径的显示名称。
     *
     * @since 21
     */
    CloudDisk_DisplayNameInfo displayNameInfo;
} CloudDisk_SyncFolder;

/**
 * @brief 定义带占位符支持的网盘同步根。
 * 必须将版本字段设置为有效的版本宏(例如{@link OH_CLOUD_DISK_SYNC_FOLDER_EX_VERSION_1})，然后才能传递结构体到任何API。
 * 运行时使用版本来确定字段有效；当指定低版本时，在较高版本中引入的字段将被忽略。
 *
 * @since 26.0.1
 */
typedef struct OH_CloudDisk_SyncFolderEx {
    /**
     * @brief 指示此结构体的版本。必须初始化为有效的版本宏，例如 {@link OH_CLOUD_DISK_SYNC_FOLDER_EX_VERSION_1}。
     *
     * @since 26.0.1
     */
    uint32_t version;
    /**
     * @brief 同步根路径。
     *
     * @since 26.0.1
     */
    CloudDisk_SyncFolderPath path;
    /**
     * @brief 同步根路径状态。
     *
     * @since 26.0.1
     */
    CloudDisk_SyncFolderState state;
    /**
     * @brief 同步根路径别名信息，用于设置同步根路径的显示名称。
     *
     * @since 26.0.1
     */
    CloudDisk_DisplayNameInfo displayNameInfo;
    /**
     * @brief 同步根是否支持占位符。
     *
     * @since 26.0.1
     */
    bool isSupportPlaceHolder;
} OH_CloudDisk_SyncFolderEx;

/**
 * @brief 占位符文件的元数据信息。
 * @since 26.0.1
 */
typedef struct OH_CloudDisk_PlaceholderInfo {
    /**
     * @brief 占位符文件的逻辑大小，以字节为单位，反映云侧文件的实际大小。
     * @since 26.0.1
     */
    uint64_t logicalSize;
    /**
     * @brief 占位符文件的创建时间，以毫秒为单位，对应云侧文件的创建时间。
     * @since 26.0.1
     */
    uint64_t atimeMs;
    /**
     * @brief 占位符文件的最后修改时间，以毫秒为单位，对应云侧文件的最后修改时间。
     * @since 26.0.1
     */
    uint64_t mtimeMs;
} OH_CloudDisk_PlaceholderInfo;

/**
 * @brief 与占位符关联的不透明自定义信息。
 *
 * @since 26.0.1
 */
typedef struct OH_CloudDisk_PlaceholderCustomInfo {
    /**
     * @brief 自定义信息的长度，以字节为单位。
     *
     * @since 26.0.1
     */
    size_t dataLength;
    /**
     * @brief 指向自定义信息的指针。
     *
     * @since 26.0.1
     */
    const uint8_t *data;
} OH_CloudDisk_PlaceholderCustomInfo;

/**
 * @brief 占位符状态。
 *
 * @since 26.0.1
 */
typedef enum OH_CloudDisk_PlaceholderState {
    /**
     * @brief 文件不是占位符。
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_PLACEHOLDER_STATE_NONE = 0,
    /**
     * @brief 占位符处于未水合状态，没有本地数据。
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_PLACEHOLDER_STATE_UNHYDRATED = 1,
    /**
     * @brief 占位符处于部分水合状态，有部分本地数据。
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_PLACEHOLDER_STATE_PARTIALLY_HYDRATED = 2,
    /**
     * @brief 占位符处于完全水合状态，有完整的本地数据。
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_PLACEHOLDER_STATE_FULLY_HYDRATED = 3
} OH_CloudDisk_PlaceholderState;

/**
 * @brief 网盘数据缓冲区信息。
 *
 * @since 26.0.1
 */
typedef struct OH_CloudDisk_DataBuf {
    /**
     * @brief 数据缓冲区指针。
     *
     * @since 26.0.1
     */
    uint8_t *data;
    /**
     * @brief 数据缓冲区大小，以字节为单位。
     *
     * @since 26.0.1
     */
    uint64_t dataSize;
} OH_CloudDisk_DataBuf;

/**
 * @brief 网盘回调类型枚举值。
 *
 * @since 26.0.1
 */
typedef enum OH_CloudDisk_CallbackType {
    /**
     * @brief 从云侧取数，用于水合。
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_CALLBACK_TYPE_FETCH_DATA = 0,
    /**
     * @brief 取消从云侧取数。
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_CALLBACK_TYPE_CANCEL_FETCH_DATA = 1,
    /**
     * @brief 请求脱水授权。
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_CALLBACK_TYPE_DEHYDRATE = 2
} OH_CloudDisk_CallbackType;

/**
 * @brief 水合优先级枚举值。
 *
 * @since 26.0.1
 */
typedef enum OH_CloudDisk_HydratePriority {
    /**
     * @brief 低优先级。
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_HYDRATE_PRIORITY_LOW = 0,
    /**
     * @brief 常规优先级。
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_HYDRATE_PRIORITY_NORMAL = 1,
    /**
     * @brief 高优先级。
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_HYDRATE_PRIORITY_HIGH = 2
} OH_CloudDisk_HydratePriority;

/**
 * @brief 网盘回调请求头信息。
 *
 * @since 26.0.1
 */
typedef struct OH_CloudDisk_CallbackReqHead {
    /**
     * @brief 回调请求所属同步根路径。
     *
     * @since 26.0.1
     */
    CloudDisk_SyncFolderPath syncFolderPath;
    /**
     * @brief 回调请求类型。
     *
     * @since 26.0.1
     */
    OH_CloudDisk_CallbackType callbackType;
    /**
     * @brief 回调请求标识。
     *
     * @since 26.0.1
     */
    OH_CloudDisk_DataBuf reqKey;
} OH_CloudDisk_CallbackReqHead;

/**
 * @brief 脱水授权信息。
 *
 * @since 26.0.1
 */
typedef struct OH_CloudDisk_DehydrateInfo {
    /**
     * @brief 同步根内相对文件路径。
     *
     * @since 26.0.1
     */
    CloudDisk_PathInfo filePath;
    /**
     * @brief 是否允许脱水。
     *
     * @since 26.0.1
     */
    bool allow;
} OH_CloudDisk_DehydrateInfo;

/**
 * @brief 取数请求信息。
 *
 * @since 26.0.1
 */
typedef struct OH_CloudDisk_FetchDataRequest {
    /**
     * @brief 同步根内相对文件路径。
     *
     * @since 26.0.1
     */
    CloudDisk_PathInfo filePath;
    /**
     * @brief 水合优先级。
     *
     * @since 26.0.1
     */
    OH_CloudDisk_HydratePriority priority;
} OH_CloudDisk_FetchDataRequest;

/**
 * @brief 回调请求上下文信息联合体。
 *
 * @since 26.0.1
 */
typedef union OH_CloudDisk_CallbackContext {
    /**
     * @brief 取数请求。当callbackType为{@link OH_CLOUD_DISK_CALLBACK_TYPE_FETCH_DATA}时生效。
     *
     * @since 26.0.1
     */
    OH_CloudDisk_FetchDataRequest *fetchData;
    /**
     * @brief 取消取数请求。当callbackType为{@link OH_CLOUD_DISK_CALLBACK_TYPE_CANCEL_FETCH_DATA}时生效。
     *
     * @since 26.0.1
     */
    CloudDisk_PathInfo *cancelFetchData;
    /**
     * @brief 脱水授权请求。当callbackType为{@link OH_CLOUD_DISK_CALLBACK_TYPE_DEHYDRATE}时生效。
     *
     * @since 26.0.1
     */
    OH_CloudDisk_DehydrateInfo *dehydrateData;
} OH_CloudDisk_CallbackContext;

/**
 * @brief 云侧文件取数结果。
 *
 * @since 26.0.1
 */
typedef struct OH_CloudDisk_FetchData {
    /**
     * @brief 本次数据在文件中的起始偏移，以字节为单位。
     *
     * @since 26.0.1
     */
    uint64_t offset;
    /**
     * @brief 本次取数数据长度，以字节为单位。
     *
     * @since 26.0.1
     */
    uint64_t size;
    /**
     * @brief 云侧文件总大小，以字节为单位。由首次调用OH_CloudDisk_Execute()回传时决定，
     * 后续回传需保持一致。
     *
     * @since 26.0.1
     */
    uint64_t totalSize;
    /**
     * @brief 文件数据缓冲区。
     *
     * @since 26.0.1
     */
    OH_CloudDisk_DataBuf data;
    /**
     * @brief 是否是最后一块数据。
     *
     * @since 26.0.1
     */
    bool isComplete;
} OH_CloudDisk_FetchData;

/**
 * @brief 回调响应信息联合体。
 *
 * @since 26.0.1
 */
typedef union OH_CloudDisk_CallbackResponse {
    /**
     * @brief 取数响应。当callbackType为{@link OH_CLOUD_DISK_CALLBACK_TYPE_FETCH_DATA}时生效。
     *
     * @since 26.0.1
     */
    OH_CloudDisk_FetchData *fetchData;
} OH_CloudDisk_CallbackResponse;

/**
 * @brief 应用注册一个回调函数，用于获取同步根路径下文件的变更。
 *
 * @param syncFolderPath 表示同步根路径，参考：{@link CloudDisk_PathInfo}。
 * @param callback 注册的回调函数。当同步根路径下文件发生变更时触发。回调数据（syncFolderPath.value、
 *     <br> changeDatas数组及其内部字符串）由系统内部分配且回调返回后不再回收，需在回调函数内使用完毕后
 *     <br> 自行释放（字符串与数组使用delete[]）。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} syncFolderPath非法或callback为空。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册或调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link CLOUD_DISK_LISTENER_ALREADY_REGISTERED} 该同步根已注册变更监听。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_RegisterSyncFolderChanges(const CloudDisk_SyncFolderPath syncFolderPath,
    void (*callback)(const CloudDisk_SyncFolderPath syncFolderPath,
                     const CloudDisk_ChangeData changeDatas[],
                     size_t bufferLength));

/**
 * @brief 应用取消注册同步根路径下文件变更的回调。
 *
 * @param syncFolderPath 表示同步根路径，参考：{@link CloudDisk_PathInfo}。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} syncFolderPath非法。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册或调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link CLOUD_DISK_LISTENER_NOT_REGISTERED} 该同步根未注册变更监听。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_UnregisterSyncFolderChanges(const CloudDisk_SyncFolderPath syncFolderPath);

/**
 * @brief 获取同步根路径下的历史操作记录。
 *
 * @param syncFolderPath 查询的同步根路径，参考：{@link CloudDisk_PathInfo}。
 * @param startUsn 查询起始的变更序列，范围：[0, 2^64 - 1]。
 * @param count 查询文件变更的数量，范围：[1, 100]。
 * @param changesResult 表示查询文件变更的结果。详情请参阅{@link CloudDisk_ChangesResult}。该结构体由系统内部分配，
 *     <br> 使用完毕后需自行释放：先逐条delete[]释放changeDatas[i]中的fileId.value、parentFileId.value、
 *     <br> relativePathInfo.value，再free()释放changesResult本体。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} 参数非法或count超过100。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册或调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link CLOUD_DISK_INVALID_CHANGE_SEQUENCE} startUsn无效。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_GetSyncFolderChanges(const CloudDisk_SyncFolderPath syncFolderPath,
                                                      uint64_t startUsn,
                                                      size_t count,
                                                      CloudDisk_ChangesResult **changesResult);

/**
 * @brief 注册用于监听同步根变更的回调函数，并按指定的操作类型筛选事件。
 *
 * @param syncFolderPath [in] 表示同步根路径，参考：{@link CloudDisk_PathInfo}。
 * @param operationTypes [in] 表示用于筛选文件变更的数组，参考：{@link OH_CloudDisk_OperationTypeArray}。
 * @param callback [in] 注册的回调函数。回调数据（syncFolderPath.value、changeDatas数组及其内部字符串）由系统内部分配且回调返回后
 *     <br> 不再回收，需在回调函数内使用完毕后自行释放（字符串与数组使用delete[]）。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} syncFolderPath、operationTypes或callback等参数非法。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册或调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link CLOUD_DISK_LISTENER_ALREADY_REGISTERED} 该同步根已注册变更监听。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 26.1.0
 */
CloudDisk_ErrorCode OH_CloudDisk_RegisterSyncFolderChangesWithEvents(
    const CloudDisk_SyncFolderPath syncFolderPath,
    const OH_CloudDisk_OperationTypeArray *operationTypes,
    void (*callback)(const CloudDisk_SyncFolderPath syncFolderPath,
                     const CloudDisk_ChangeData changeDatas[],
                     size_t bufferLength));

/**
 * @brief 获取同步根路径下按操作类型筛选的变更数据。
 *
 * @param syncFolderPath [in] 表示同步根路径，参考：{@link CloudDisk_PathInfo}。
 * @param startUsn [in] 表示起始更新序列号。
 * @param count [in] 表示文件数量，范围：[1, 100]。
 * @param operationTypes [in] 表示用于筛选文件变更的数组，参考：{@link OH_CloudDisk_OperationTypeArray}。
 * @param changesResult [in] 表示文件变更的查询结果，参考：{@link CloudDisk_ChangesResult}。该结构体由系统内部分配，
 *     <br> 使用完毕后需自行释放：先逐条delete[]释放changeDatas[i]中的fileId.value、parentFileId.value、
 *     <br> relativePathInfo.value，再free()释放changesResult本体。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} 参数非法或count超过100。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册或调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link CLOUD_DISK_INVALID_CHANGE_SEQUENCE} startUsn无效。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 26.1.0
 */
CloudDisk_ErrorCode OH_CloudDisk_GetSyncFolderChangesWithEvents(const CloudDisk_SyncFolderPath syncFolderPath,
    int64_t startUsn,
    int64_t count,
    const OH_CloudDisk_OperationTypeArray *operationTypes,
    CloudDisk_ChangesResult **changesResult);

/**
 * @brief 应用设置同步根路径下文件的同步状态。
 *
 * @param syncFolderPath 待设置的同步根路径，参考：{@link CloudDisk_PathInfo}。
 * @param fileSyncStates 指定文件路径及其目标同步状态的{@link CloudDisk_FileSyncState}数组。
 * @param bufferLength 待设置同步状态数组的长度，范围：[1, 100]。
 * @param failedLists 输出参数。返回一个指向{@link CloudDisk_FailedList}数组的指针，该数组包含设置失败的文件。
 *     <br> 设置失败数量大于0时返回有效指针，由系统内部分配，使用完毕后需先逐元素delete[]释放pathInfo.value，
 *     <br> 再delete[]释放数组本身；失败数量为0时返回nullptr。
 * @param failedCount 输出参数。设置同步状态失败的文件列表数组长度。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} 参数非法、文件列表为空或长度超过100。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册或调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_SetFileSyncStates(const CloudDisk_SyncFolderPath syncFolderPath,
                                                   const CloudDisk_FileSyncState fileSyncStates[],
                                                   size_t bufferLength,
                                                   CloudDisk_FailedList **failedLists,
                                                   size_t *failedCount);

/**
 * @brief 应用查询同步根路径下文件同步状态。
 *
 * @param syncFolderPath 待查询的同步根路径，参考：{@link CloudDisk_PathInfo}。
 * @param paths 待查询的文件路径数组。
 * @param bufferLength 待查询的文件路径数组的长度，范围：[1, 100]。
 * @param resultLists 输出参数。返回一个查询到的文件同步操作结果，详情可参考：{@link CloudDisk_ResultList}。
 *     <br> 查询结果数量大于0时返回有效指针，由系统内部分配，使用完毕后需先逐元素delete[]释放pathInfo.value，
 *     <br> 再delete[]释放数组本身；结果数量为0时返回nullptr。
 * @param resultCount 输出参数。返回查询结果的数量。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} 参数非法、文件列表为空或长度超过100。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册或调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_GetFileSyncStates(const CloudDisk_SyncFolderPath syncFolderPath,
                                                   const CloudDisk_PathInfo paths[],
                                                   size_t bufferLength,
                                                   CloudDisk_ResultList **resultLists,
                                                   size_t *resultCount);

/**
 * @brief 应用注册同步根。入参syncFolder及其内部字符串由调用方构造与管理，本接口仅拷贝其内容，不接管其所有权。
 *
 * @param syncFolder 待注册的同步根路径，参考：{@link CloudDisk_SyncFolder}。
 * @return 如果接口调用成功，返回{@link CLOUD_DISK_OK}；否则返回网盘管理模块的错误码{@link CloudDisk_ErrorCode}。
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_RegisterSyncFolder(const CloudDisk_SyncFolder *syncFolder);

/**
 * @brief 应用取消注册同步根。取消注册时自动批量清理同步根下的占位符文件：未水合/部分水合的占位符被删除，完全水合的文件保留（移除占位符标记）。
 * 若同步根路径来自OH_CloudDisk_GetSyncFolders()的输出，取消注册完成后仍需释放该查询结果。
 *
 * @param syncFolderPath 需要取消注册的同步根路径，参考：{@link CloudDisk_PathInfo}。
 * @return 如果接口调用成功，返回{@link CLOUD_DISK_OK}；否则返回网盘管理模块的错误码{@link CloudDisk_ErrorCode}。
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_UnregisterSyncFolder(const CloudDisk_SyncFolderPath syncFolderPath);

/**
 * @brief 应用激活同步根。
 *
 * @param syncFolderPath 需要激活监听的同步根路径，参考：{@link CloudDisk_PathInfo}。
 * @return 如果接口调用成功，返回{@link CLOUD_DISK_OK}；否则返回网盘管理模块的错误码{@link CloudDisk_ErrorCode}。
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_ActiveSyncFolder(const CloudDisk_SyncFolderPath syncFolderPath);

/**
 * @brief 应用取消激活同步根。
 *
 * @param syncFolderPath 取消激活监听的同步根路径，参考：{@link CloudDisk_PathInfo}。
 * @return 如果接口调用成功，返回{@link CLOUD_DISK_OK}；否则返回网盘管理模块的错误码{@link CloudDisk_ErrorCode}。
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_DeactiveSyncFolder(const CloudDisk_SyncFolderPath syncFolderPath);

/**
 * @brief 应用获取所有同步根。
 *
 * @param syncFolders 输出参数。返回同步根路径数组{@link CloudDisk_SyncFolder}。该数组及其内部字符串由系统内部分配，
 *     <br> 使用完毕后需自行释放：先逐元素delete[]释放path.value与displayNameInfo.customAlias，再delete[]释放数组本身。
 * @param count 输出参数。当前应用注册的所有同步根的数量。当没有同步根时为0，此时返回的数组指针仍需释放。
 * @return 如果接口调用成功，返回{@link CLOUD_DISK_OK}；否则返回网盘管理模块的错误码{@link CloudDisk_ErrorCode}。
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_GetSyncFolders(CloudDisk_SyncFolder **syncFolders, size_t *count);

/**
 * @brief 应用更新同步根别名。
 *
 * @param syncFolderPath 待更新别名的同步根路径，参考：{@link CloudDisk_PathInfo}。
 * @param customAlias 用户定义的别名，不能包含字符：\\\/\*\?\<\>\|\:\"，以及不能以"."、".."和纯空格作为完整名称。
 * @param customAliasLength 用户定义的别名长度，范围：[0, 255]。
 * @return 如果接口调用成功，返回{@link CLOUD_DISK_OK}；否则返回网盘管理模块的错误码{@link CloudDisk_ErrorCode}。
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_UpdateCustomAlias(
    const CloudDisk_SyncFolderPath syncFolderPath, const char *customAlias, size_t customAliasLength);

/**
 * @brief 在已注册的同步根路径下创建占位符文件。创建时系统将本地文件大小设置为placeholderInfo中
 * 预设的logicalSize，系统不保障本地占位符文件与云侧文件大小的一致性，应用需通过
 * OH_CloudDisk_UpdatePlaceholder()接口保障本地占位符文件的元数据与云侧文件元数据的一致性。
 *
 * @param syncFolderPath 已注册同步根路径。
 * @param relativePathInfo 同步根内相对路径。路径不能为空，不能以"/"开头或结尾，且不能包含"./"、"../"路径段。
 * @param placeholderInfo 占位符文件元数据信息。
 * @param customInfo 可选的不透明自定义信息。传NULL表示不提供。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} syncFolderPath或relativePathInfo非法，或customInfo非法或自定义信息长度超过1024字节。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册或调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径或父目录不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_FILE_ALREADY_EXISTS} 目标文件已存在。</li>
 *     <li>{@link OH_CLOUD_DISK_NOT_A_DIRECTORY} 父路径中存在非目录路径段。</li>
 *     <li>{@link OH_CLOUD_DISK_FILE_TOO_LARGE} logicalSize超过支持的最大文件大小。</li>
 *     <li>{@link OH_CLOUD_DISK_NAME_TOO_LONG} 文件名或路径过长。</li>
 *     <li>{@link OH_CLOUD_DISK_NO_SPACE_LEFT} 可用空间不足。</li>
 *     <li>{@link CLOUD_DISK_PERMISSION_DENIED} 因权限不足操作被拒绝。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_CreatePlaceholder(const CloudDisk_SyncFolderPath syncFolderPath,
                                                   const CloudDisk_PathInfo relativePathInfo,
                                                   const OH_CloudDisk_PlaceholderInfo placeholderInfo,
                                                   const OH_CloudDisk_PlaceholderCustomInfo *customInfo);

/**
 * @brief 检查同步根中的文件是否为占位符文件。
 *
 * @param syncFolderPath 已注册同步根路径。
 * @param relativePathInfo 同步根内相对路径。
 * @param isPlaceholder 输出参数。仅当返回值为{@link CLOUD_DISK_OK}时有效。
 * 如果文件是占位符文件，则返回true；否则返回false；返回{@link CLOUD_DISK_NOT_SUPPORTED}时该值保持不变，返回其他错误码时置false。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} 参数非法或目标是目录。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册或调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_FILE_NOT_EXIST} 目标文件不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_INVALID_PLACEHOLDER_STATE} 占位符状态无效。</li>
 *     <li>{@link OH_CLOUD_DISK_NOT_A_DIRECTORY} 父路径中存在非目录路径段。</li>
 *     <li>{@link OH_CLOUD_DISK_NAME_TOO_LONG} 文件名或路径过长。</li>
 *     <li>{@link CLOUD_DISK_PERMISSION_DENIED} 因权限不足操作被拒绝。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_IsPlaceholderFile(const CloudDisk_SyncFolderPath syncFolderPath,
                                                   const CloudDisk_PathInfo relativePathInfo,
                                                   bool *isPlaceholder);

/**
 * @brief 获取已注册同步根中文件的占位符状态。
 *
 * @param syncFolderPath [in] 已注册同步根路径。
 * @param relativePathInfo [in] 同步根内相对路径。
 * @param state [out] 输出参数。占位符状态。错误时设置为{@link OH_CLOUD_DISK_PLACEHOLDER_STATE_NONE}。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} 参数非法或目标是目录。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册或调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_FILE_NOT_EXIST} 目标文件不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_INVALID_PLACEHOLDER_STATE} 占位符状态无效。</li>
 *     <li>{@link OH_CLOUD_DISK_NOT_A_DIRECTORY} 父路径中存在非目录路径段。</li>
 *     <li>{@link OH_CLOUD_DISK_NAME_TOO_LONG} 文件名或路径过长。</li>
 *     <li>{@link CLOUD_DISK_PERMISSION_DENIED} 因权限不足操作被拒绝。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_GetPlaceholderState(const CloudDisk_SyncFolderPath syncFolderPath,
    const CloudDisk_PathInfo relativePathInfo, OH_CloudDisk_PlaceholderState *state);

/**
 * @brief 将占位符文件转换为0字节普通文件，转换后原占位符内容将被丢弃。若目标文件存在未上传的本地修改，
 * 转换将导致修改丢失，调用前应确认本地修改已上传。
 *
 * @param syncFolderPath 已注册同步根路径。
 * @param relativePathInfo 同步根内相对路径。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} 参数非法或目标是目录。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_UNAUTHORIZED} 调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_FILE_NOT_EXIST} 目标文件不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_NOT_A_PLACEHOLDER} 目标文件不是占位符。</li>
 *     <li>{@link OH_CLOUD_DISK_HYDRATE_IN_PROGRESS} 存在进行中的水合任务。</li>
 *     <li>{@link OH_CLOUD_DISK_INVALID_PLACEHOLDER_STATE} 占位符状态无效。</li>
 *     <li>{@link OH_CLOUD_DISK_NOT_A_DIRECTORY} 父路径中存在非目录路径段。</li>
 *     <li>{@link OH_CLOUD_DISK_NAME_TOO_LONG} 文件名或路径过长。</li>
 *     <li>{@link OH_CLOUD_DISK_NO_SPACE_LEFT} 可用空间不足。</li>
 *     <li>{@link CLOUD_DISK_PERMISSION_DENIED} 因权限不足操作被拒绝。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_ConvertPlaceholderToFile(const CloudDisk_SyncFolderPath syncFolderPath,
    const CloudDisk_PathInfo relativePathInfo);

/**
 * @brief 将普通文件标记为完全水合的占位符文件，不改变其数据或元数据。
 *
 * @param syncFolderPath [in] 已注册同步根路径。
 * @param relativePathInfo [in] 同步根内相对路径。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} 参数非法或目标是目录。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_UNAUTHORIZED} 调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_FILE_NOT_EXIST} 目标文件不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_IS_A_PLACEHOLDER} 目标文件已是占位符。</li>
 *     <li>{@link OH_CLOUD_DISK_HYDRATE_IN_PROGRESS} 存在进行中的水合任务。</li>
 *     <li>{@link OH_CLOUD_DISK_INVALID_PLACEHOLDER_STATE} 占位符状态无效。</li>
 *     <li>{@link OH_CLOUD_DISK_NOT_A_DIRECTORY} 父路径中存在非目录路径段。</li>
 *     <li>{@link OH_CLOUD_DISK_NAME_TOO_LONG} 文件名或路径过长。</li>
 *     <li>{@link OH_CLOUD_DISK_NO_SPACE_LEFT} 可用空间不足。</li>
 *     <li>{@link CLOUD_DISK_PERMISSION_DENIED} 因权限不足操作被拒绝。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_MarkFileAsPlaceholder(const CloudDisk_SyncFolderPath syncFolderPath,
                                                       const CloudDisk_PathInfo relativePathInfo);

/**
 * @brief 将完全水合的占位符文件转换为普通文件，不改变其数据或元数据。
 *
 * @param syncFolderPath [in] 已注册同步根路径。
 * @param relativePathInfo [in] 同步根内相对路径。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} 参数非法或目标是目录。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_UNAUTHORIZED} 调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_FILE_NOT_EXIST} 目标文件不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_NOT_A_PLACEHOLDER} 目标文件不是占位符。</li>
 *     <li>{@link OH_CLOUD_DISK_PLACEHOLDER_NOT_FULLY_HYDRATED} 目标文件未完全水合。</li>
 *     <li>{@link OH_CLOUD_DISK_HYDRATE_IN_PROGRESS} 存在进行中的水合任务。</li>
 *     <li>{@link OH_CLOUD_DISK_INVALID_PLACEHOLDER_STATE} 占位符状态无效。</li>
 *     <li>{@link OH_CLOUD_DISK_NOT_A_DIRECTORY} 父路径中存在非目录路径段。</li>
 *     <li>{@link OH_CLOUD_DISK_NAME_TOO_LONG} 文件名或路径过长。</li>
 *     <li>{@link OH_CLOUD_DISK_NO_SPACE_LEFT} 可用空间不足。</li>
 *     <li>{@link CLOUD_DISK_PERMISSION_DENIED} 因权限不足操作被拒绝。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_UnmarkPlaceholderFile(const CloudDisk_SyncFolderPath syncFolderPath,
                                                       const CloudDisk_PathInfo relativePathInfo);

/**
 * @brief 更新同步根路径下文件的元数据，仅支持占位符文件（不支持普通文件）。更新会清空本地已水合数据，
 * 占位符回到未水合状态。若已水合数据中存在未上传的本地修改，清空将导致修改丢失，调用前应确认本地修改已上传。
 *
 * @param syncFolderPath [in] 已注册同步根路径。
 * @param relativePathInfo [in] 同步根内相对路径。
 * @param placeholderInfo [in] 待更新的占位符文件元数据信息。
 * @param customInfo [in] 可选的不透明自定义信息。传NULL表示保留现有值。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} 参数非法或目标是目录。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_UNAUTHORIZED} 调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_FILE_NOT_EXIST} 目标文件不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_NOT_A_PLACEHOLDER} 目标不是占位符。</li>
 *     <li>{@link OH_CLOUD_DISK_HYDRATE_IN_PROGRESS} 存在进行中的水合任务。</li>
 *     <li>{@link OH_CLOUD_DISK_INVALID_PLACEHOLDER_STATE} 占位符状态无效。</li>
 *     <li>{@link OH_CLOUD_DISK_FILE_TOO_LARGE} logicalSize超过支持的最大文件大小。</li>
 *     <li>{@link OH_CLOUD_DISK_NOT_A_DIRECTORY} 父路径中存在非目录路径段。</li>
 *     <li>{@link OH_CLOUD_DISK_NAME_TOO_LONG} 文件名或路径过长。</li>
 *     <li>{@link OH_CLOUD_DISK_NO_SPACE_LEFT} 可用空间不足。</li>
 *     <li>{@link CLOUD_DISK_PERMISSION_DENIED} 因权限不足操作被拒绝。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_UpdatePlaceholder(const CloudDisk_SyncFolderPath syncFolderPath,
    const CloudDisk_PathInfo relativePathInfo, const OH_CloudDisk_PlaceholderInfo placeholderInfo,
    const OH_CloudDisk_PlaceholderCustomInfo *customInfo);

/**
 * @brief 获取与占位符关联的不透明自定义信息。
 *
 * @param syncFolderPath [in] 已注册同步根路径。
 * @param relativePathInfo [in] 同步根内相对路径。
 * @param dataBuf [out] 调用方分配的输出缓冲区。
 * @param inOutDataLength [out] 输入为预分配的缓冲区容量，输出为实际数据长度。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} 路径非法、输出参数非法或自定义信息缓冲区不足。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_UNAUTHORIZED} 调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_FILE_NOT_EXIST} 目标文件不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_NOT_A_PLACEHOLDER} 目标不是占位符。</li>
 *     <li>{@link OH_CLOUD_DISK_INVALID_PLACEHOLDER_STATE} 占位符状态无效。</li>
 *     <li>{@link OH_CLOUD_DISK_PLACEHOLDER_CUSTOM_INFO_NOT_FOUND} 占位符不存在自定义信息。</li>
 *     <li>{@link OH_CLOUD_DISK_NOT_A_DIRECTORY} 父路径中存在非目录路径段。</li>
 *     <li>{@link OH_CLOUD_DISK_NAME_TOO_LONG} 文件名或路径过长。</li>
 *     <li>{@link CLOUD_DISK_PERMISSION_DENIED} 因权限不足操作被拒绝。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 自定义信息超长、读取期间长度变化或发生其他可重试情况，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_GetPlaceholderCustomInfo(const CloudDisk_SyncFolderPath syncFolderPath,
                                                          const CloudDisk_PathInfo relativePathInfo,
                                                          uint8_t *dataBuf,
                                                          size_t *inOutDataLength);

/**
 * @brief 注册用于水合和脱水请求的回调表。不同回调类型的处理方式如下：
 * - FETCH_DATA：异步通知，应用必须在回调返回前深拷贝请求，并在稍后调用OH_CloudDisk_Execute响应。
 * - CANCEL_FETCH_DATA：异步通知，应用可停止对应的取数任务，或调用OH_CloudDisk_Execute取消（无需携带响应数据）。
 * - DEHYDRATE：同步通知，在回调返回前完成处理。
 * 回调请求中的所有指针均为借用指针，仅在回调返回前有效。
 *
 * @param syncFolderPath [in] 已注册同步根路径。
 * @param callback [in] 注册的回调函数。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} syncFolderPath非法或callback为空。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_UNAUTHORIZED} 调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_CALLBACK_ALREADY_REGISTERED} 该同步根已注册回调表。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @see OH_CloudDisk_UnregisterCallbackTable
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_RegisterCallbackTable(
    const CloudDisk_SyncFolderPath syncFolderPath,
    void (*callback)(const OH_CloudDisk_CallbackReqHead reqHead, OH_CloudDisk_CallbackContext reqContext));

/**
 * @brief 取消注册用于水合和脱水请求的回调表。
 *
 * @param syncFolderPath [in] 已注册同步根路径。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} syncFolderPath非法。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_UNAUTHORIZED} 调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_CALLBACK_NOT_REGISTERED} 该同步根未注册回调表。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_UnregisterCallbackTable(const CloudDisk_SyncFolderPath syncFolderPath);

/**
 * @brief 响应回调请求，将获取的数据块写入活跃的占位符水合任务。单个数据块不能超过128KiB。
 * 函数在返回前会拷贝所有输入字段和数据。水合总量以首次回传的fetchData.totalSize为准，
 * 后续回传需保持一致。取消取数回调类型调用本接口时无需在rsp中携带响应数据，本接口将直接取消对应的水合任务。
 *
 * @param reqHead [in] 回调请求头。
 * @param reqContext [in] 回调请求上下文。
 * @param rsp [in] 应用回传的数据块（取数响应）。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} 参数、分片边界、totalSize或请求路径与任务不匹配。</li>
 *     <li>{@link OH_CLOUD_DISK_CALLBACK_NOT_REGISTERED} 同步根解析失败、回调表未注册或回调提供方与任务不匹配。</li>
 *     <li>{@link OH_CLOUD_DISK_NO_HYDRATION_IN_PROGRESS} reqKey对应的水合任务不存在或已完成。</li>
 *     <li>{@link OH_CLOUD_DISK_CANCELLED} 任务已取消或取消后仍回传数据。</li>
 *     <li>{@link OH_CLOUD_DISK_FILE_NOT_EXIST} 完成任务时目标文件不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_INVALID_PLACEHOLDER_STATE} 完成任务时占位符状态无效。</li>
 *     <li>{@link OH_CLOUD_DISK_NO_SPACE_LEFT} 写入或回拷数据时空间不足。</li>
 *     <li>{@link OH_CLOUD_DISK_FILE_TOO_LARGE} 写入或回拷数据时文件过大。</li>
 *     <li>{@link CLOUD_DISK_PERMISSION_DENIED} 写入或回拷数据时权限不足。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 任务仍在排队、写入无进展、传输中目标被删除或发生其他可重试情况，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_Execute(const OH_CloudDisk_CallbackReqHead reqHead,
                                         OH_CloudDisk_CallbackContext reqContext,
                                         OH_CloudDisk_CallbackResponse rsp);

/**
 * @brief 主动水合占位符文件或取消水合。取消水合时，已收到的部分数据保留在文件中，
 * 文件处于部分水合状态，后续可再次调用本接口重新发起水合。
 * 该函数在任务提交后返回，不等待回调或文件水合完成。
 *
 * @param syncFolderPath [in] 已注册同步根路径。
 * @param filePath [in] 同步根内相对路径。
 * @param type [in] 水合或取消水合的回调类型。
 * @param priority [in] 水合优先级。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 任务已排队或取消。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} 路径非法、type不是FETCH_DATA或CANCEL_FETCH_DATA、priority不在[0, 2]，或FETCH_DATA时目标为目录。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_UNAUTHORIZED} 调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_FILE_NOT_EXIST} FETCH_DATA时目标文件不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_NOT_A_PLACEHOLDER} FETCH_DATA时目标不是占位符。</li>
 *     <li>{@link OH_CLOUD_DISK_ALREADY_HYDRATED} FETCH_DATA时目标已完全水合。</li>
 *     <li>{@link OH_CLOUD_DISK_HYDRATE_IN_PROGRESS} FETCH_DATA时存在进行中的水合任务。</li>
 *     <li>{@link OH_CLOUD_DISK_INVALID_PLACEHOLDER_STATE} FETCH_DATA时占位符状态无效。</li>
 *     <li>{@link OH_CLOUD_DISK_CALLBACK_NOT_REGISTERED} FETCH_DATA时该同步根未注册回调表。</li>
 *     <li>{@link OH_CLOUD_DISK_NO_HYDRATION_IN_PROGRESS} CANCEL_FETCH_DATA时不存在进行中的水合任务。</li>
 *     <li>{@link OH_CLOUD_DISK_NOT_A_DIRECTORY} 父路径中存在非目录路径段。</li>
 *     <li>{@link OH_CLOUD_DISK_NAME_TOO_LONG} 文件名或路径过长。</li>
 *     <li>{@link CLOUD_DISK_PERMISSION_DENIED} 因权限不足操作被拒绝。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_HydratePlaceholder(const CloudDisk_SyncFolderPath *syncFolderPath,
                                                    const CloudDisk_PathInfo *filePath,
                                                    OH_CloudDisk_CallbackType type,
                                                    OH_CloudDisk_HydratePriority priority);

/**
 * @brief 在应用授权后对完全或部分水合的占位符文件执行脱水操作。对于部分水合的占位符，已水合的数据将被丢弃；
 * 对未水合的占位符调用直接返回成功，无实际动作。目标不能处于水合进行中。
 * 若目标文件存在未上传的本地修改，脱水将导致修改丢失，应用应在确认本地修改已上传后再允许脱水。
 *
 * @param syncFolderPath [in] 已注册同步根路径。
 * @param filePath [in] 同步根内相对路径。
 * @return <ul>
 *     <li>{@link CLOUD_DISK_OK} 接口调用成功。</li>
 *     <li>{@link CLOUD_DISK_INVALID_ARG} 参数非法或目标是目录。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_NOT_REGISTERED} 同步根未注册。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_UNAUTHORIZED} 调用方不是同步根属主。</li>
 *     <li>{@link CLOUD_DISK_SYNC_FOLDER_PATH_NOT_EXIST} 同步根路径不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_FILE_NOT_EXIST} 目标文件不存在。</li>
 *     <li>{@link OH_CLOUD_DISK_NOT_A_PLACEHOLDER} 目标不是占位符。</li>
 *     <li>{@link OH_CLOUD_DISK_HYDRATE_IN_PROGRESS} 存在进行中的水合任务。</li>
 *     <li>{@link OH_CLOUD_DISK_INVALID_PLACEHOLDER_STATE} 占位符状态无效。</li>
 *     <li>{@link OH_CLOUD_DISK_CALLBACK_NOT_REGISTERED} 状态为2或3且该同步根未注册回调表。</li>
 *     <li>{@link OH_CLOUD_DISK_DEHYDRATE_DENIED} 应用在DEHYDRATE回调中拒绝脱水。</li>
 *     <li>{@link OH_CLOUD_DISK_NOT_A_DIRECTORY} 父路径中存在非目录路径段。</li>
 *     <li>{@link OH_CLOUD_DISK_NAME_TOO_LONG} 文件名或路径过长。</li>
 *     <li>{@link OH_CLOUD_DISK_NO_SPACE_LEFT} 可用空间不足。</li>
 *     <li>{@link CLOUD_DISK_PERMISSION_DENIED} 因权限不足操作被拒绝。</li>
 *     <li>{@link CLOUD_DISK_NOT_SUPPORTED} 当前设备不支持此功能。</li>
 *     <li>{@link CLOUD_DISK_IPC_FAILED} 云盘服务不可用或IPC通信失败。</li>
 *     <li>{@link CLOUD_DISK_TRY_AGAIN} 操作临时失败，可稍后重试。</li>
 *     <li>其他错误码见{@link CloudDisk_ErrorCode}。</li>
 *     </ul>
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_DehydrateFile(const CloudDisk_SyncFolderPath *syncFolderPath,
                                               const CloudDisk_PathInfo *filePath);

/**
 * @brief 使用占位符支持信息注册同步根。
 *
 * @param syncFolder 指示具有占位符支持的同步根。
 * @return 如果操作成功，则返回{@link CLOUD_DISK_OK}；
 *     <br> 否则返回{@link CloudDisk_ErrorCode}中定义的错误代码。
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_RegisterSyncFolderEx(const OH_CloudDisk_SyncFolderEx *syncFolder);

/**
 * @brief 获取具有占位符支持信息的同步根。
 *
 * @param syncFolders 输出参数。
 *     <br> 返回{@link OH_CloudDisk_SyncFolderEx}的数组，用于存储同步根。该数组及其内部字符串由系统内部分配，
 *     <br> 使用完毕后需自行释放：先逐元素delete[]释放path.value与displayNameInfo.customAlias，再delete[]释放数组本身。
 * @param count 输出参数。返回同步根的数量。当没有同步根时为0，此时返回的数组指针仍需释放。
 * @return 如果操作成功，则返回{@link CLOUD_DISK_OK}；
 *     <br> 否则返回{@link CloudDisk_ErrorCode}中定义的错误代码。
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_GetSyncFoldersEx(OH_CloudDisk_SyncFolderEx **syncFolders, size_t *count);
#ifdef __cplusplus
};
#endif
/** @} */
#endif // FILEMANAGEMENT_KIT_OH_CLOUD_DISK_MANAGER_NDK_H

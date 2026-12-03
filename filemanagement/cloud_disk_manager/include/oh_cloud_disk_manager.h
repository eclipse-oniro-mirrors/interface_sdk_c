/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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
 * @brief Provides APIs and error code for managing cloud disks.
 *
 * @since 21
 * @version 1.0
 */
/**
 * @file oh_cloud_disk_manager.h
 *
 * @brief This file defines the APIs for the cloud disk management module.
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
 * @brief Indicates the version 1 of OH_CloudDisk_SyncFolderEx.
 *
 * When the structure is extended, a new version macro will be defined.
 * The runtime uses the version field to determine which fields are valid.
 *
 * @since 26.0.1
 */
#define OH_CLOUD_DISK_SYNC_FOLDER_EX_VERSION_1 1

/**
 * @brief Enumerates the file sync states.
 *
 * @since 21
 *
 */
typedef enum CloudDisk_SyncState {
    /**
     * @brief The file is idle, and no sync operation is performed.
     *
     * @since 21
     */
    IDLE = 0,
    /**
     * @brief The file is being synced.
     *
     * @since 21
     */
    SYNCING = 1,
    /**
     * @brief The file is synced successfully.
     *
     * @since 21
     */
    SYNC_SUCCEEDED = 2,
    /**
     * @brief The file fails to be synced.
     *
     * @since 21
     */
    SYNC_FAILED = 3,
    /**
     * @brief The file sync is canceled.
     *
     * @since 21
     */
    SYNC_CANCELED = 4,
    /**
     * @brief The file sync conflicts.
     *
     * @since 21
     */
    SYNC_CONFLICTED = 5,
} CloudDisk_SyncState;

/**
 * @brief Enumerates the file change types.
 *
 * @since 21
 */
typedef enum CloudDisk_OperationType {
    /**
     * @brief Create a file or directory.
     *
     * @since 21
     */
    CREATE = 0,
    /**
     * @brief Delete a file or directory.
     *
     * @since 21
     */
    DELETE = 1,
    /**
     * @brief Move this file or directory.
     *
     * @since 21
     */
    MOVE_FROM = 2,
    /**
     * @brief Move to this file or directory.
     *
     * @since 21
     */
    MOVE_TO = 3,
    /**
     * @brief Close the file after the write operation.
     *
     * @since 21
     */
    CLOSE_WRITE = 4,
    /**
     * @brief Invalid sync root path.
     *
     * @since 21
     */
    SYNC_FOLDER_INVALID = 5,
    /**
     * @brief Close a file after modifying content.
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_CLOSE_MODIFY = 6,
    /**
     * @brief Open the file.
     *
     * @since 26.1.0
     */
    OH_CLOUD_DISK_FILE_OPEN = 7
} CloudDisk_OperationType;

/**
 * @brief Array that stores the enumeration of file change types.
 * @since 26.1.0
 */
typedef struct OH_CloudDisk_OperationTypeArray {
    /**
     * Pointer to an array of element type {@link CloudDisk_OperationType}.
     *
     * @since 26.1.0
     */
    const CloudDisk_OperationType *data;
    /**
     * Length of an array. The value ranges from 1 to 8.
     *
     * @since 26.1.0
     */
    int64_t length;
} OH_CloudDisk_OperationTypeArray;

/**
 * @brief Enumerates the file sync failure causes.
 *
 * @since 21
 */
typedef enum CloudDisk_ErrorReason {
    /**
     * @brief The input parameter is invalid.
     *
     * @since 21
     */
    INVALID_ARGUMENT = 0,
    /**
     * @brief The file or directory does not exist.
     *
     * @since 21
     */
    NO_SUCH_FILE = 1,
    /**
     * @brief The remaining space on the device is insufficient.
     *
     * @since 21
     */
    NO_SPACE_LEFT = 2,
    /**
     * @brief The file is not in the sync root path.
     *
     * @since 21
     */
    OUT_OF_RANGE = 3,
    /**
     * @brief The sync state is not set.
     *
     * @since 21
     */
    NO_SYNC_STATE = 4,
} CloudDisk_ErrorReason;

/**
 * @brief A struct that encapsulates the file path information.
 *
 * @since 21
 */
typedef struct CloudDisk_PathInfo {
    /**
     * @brief Pointer to the file path, which ends with '\0'.
     *
     * @since 21
     */
    char *value;
    /**
     * @brief Length of the file path, excluding the '\0' character at the end.
     *
     * @since 21
     */
    size_t length;
} CloudDisk_PathInfo;

/**
 * @brief a struct that encapsulates the file ID.
 * @since 21
 */
typedef CloudDisk_PathInfo CloudDisk_FileIdInfo;

/**
 * @brief a struct that encapsulates the sync root path.
 * @since 21
 */
typedef CloudDisk_PathInfo CloudDisk_SyncFolderPath;

/**
 * @brief A struct that encapsulates the file sync state.
 *
 * @since 21
 */
typedef struct CloudDisk_FileSyncState {
    /**
     * @brief File path information.
     *
     * @since 21
     */
    CloudDisk_PathInfo filePathInfo;
    /**
     * @brief File sync state.
     *
     * @since 21
     */
    CloudDisk_SyncState syncState;
} CloudDisk_FileSyncState;

/**
 * @brief A struct that encapsulates the event data generated when a single file under the sync root path is changed.
 * It includes the file's unique ID, the parent directory's unique ID, relative path, change type, file size, and
 * timestamp.
 *
 * @since 21
 */
typedef struct CloudDisk_ChangeData {
    /**
     * @brief Update sequence number of the change event.
     * It is incremented by 1 monotonically each time a file is changed,
     * and is used for incremental change query. Value range: [0, 2^64 – 1]
     *
     * @since 21
     */
    uint64_t updateSequenceNumber{0};
    /**
     * @brief Globally unique file ID. It remains unchanged within the lifecycle of the file.
     *
     * @since 21
     */
    CloudDisk_FileIdInfo fileId;
    /**
     * @brief Unique ID of the parent directory to which the file or directory belongs.
     *
     * @since 21
     */
    CloudDisk_FileIdInfo parentFileId;
    /**
     * @brief Relative path of the file under the sync root path.
     *
     * @since 21
     */
    CloudDisk_PathInfo relativePathInfo;
    /**
     * @brief Change operation type of the file (for example, create, delete, and move).
     *
     * @since 21
     */
    CloudDisk_OperationType operationType;
    /**
     * @brief File size, in bytes.
     *
     * @since 21
     */
    uint64_t size{0};
    /**
     * @brief File modification time, in milliseconds.
     *
     * @since 21
     */
    uint64_t mtime{0};
    /**
     * @brief Time when a change event occurs, in milliseconds.
     *
     * @since 21
     */
    uint64_t timeStamp{0};
} CloudDisk_ChangeData;

/**
 * @brief A struct that encapsulates the file change result under the sync root path. It includes the next change
 * sequence number, end flag, and an array of change data items.
 *
 * @since 21
 */
typedef struct CloudDisk_ChangesResult {
    /**
     * @brief Valid start change sequence number that can be queried next time.
     *
     * @since 21
     */
    uint64_t nextUsn{0};
    /**
     * @brief Whether the change is the last entry in the sync root path's change history.
     * The value true means it is the last one; the value false means it is not.
     *
     * @since 21
     */
    bool isEof{false};
    /**
     * @brief Number of elements in the change history array.
     *
     * @since 21
     */
    size_t bufferLength{0};
    /**
     * @brief Change history array.
     *
     * @since 21
     */
    CloudDisk_ChangeData changeDatas[];
} CloudDisk_ChangesResult;

/**
 * @brief A struct that encapsulates the list of files that failed to synchronize. It includes the file path
 * information and the specific failure cause.
 *
 * @since 21
 */
typedef struct CloudDisk_FailedList {
    /**
     * @brief Absolute path information of the file that failed to synchronize.
     *
     * @since 21
     */
    CloudDisk_PathInfo pathInfo;
    /**
     * @brief Reason why the file fails to be synchronized.
     *
     * @since 21
     */
    CloudDisk_ErrorReason errorReason;
} CloudDisk_FailedList;

/**
 * @brief A struct that encapsulates the file sync result. It includes the absolute path of the file, sync result, and
 * sync state or failure cause.
 *
 * @since 21
 */
typedef struct CloudDisk_ResultList {
    /**
     * @brief Absolute path information of the file.
     *
     * @since 21
     */
    CloudDisk_PathInfo pathInfo;
    /**
     * @brief Whether the operation is successful. The value true indicates the operation is successful;
     * the value false (default) indicates the opposite.
     *
     * @since 21
     */
    bool isSuccess{false};
    /**
     * @brief File sync state. It takes effect only when **isSuccess** is set to true.
     *
     * @since 21
     */
    CloudDisk_SyncState syncState;
    /**
     * @brief Reason why the file sync state fails to be obtained.
     * It takes effect only when **isSuccess** is set to **false**.
     *
     * @since 21
     */
    CloudDisk_ErrorReason errorReason;
} CloudDisk_ResultList;

/**
 * @brief Enumerates the sync root path states.
 *
 * @since 21
 */
typedef enum CloudDisk_SyncFolderState {
    /**
     * @brief The sync root path is inactive.
     *
     * @since 21
     */
    INACTIVE = 0,
    /**
     * @brief The sync root path is active.
     *
     * @since 21
     */
    ACTIVE = 1,
} CloudDisk_SyncFolderState;

/**
 * @brief A struct that encapsulates the display name of the sync root path.
 *
 * @since 21
 */
typedef struct CloudDisk_DisplayNameInfo {
    /**
     * @brief Static resource ID corresponding to the display name of the application's sync root path.
     *
     * @since 21
     */
    uint32_t displayNameResId;
    /**
     * @brief Pointer to the custom alias, which cannot contain the following characters: \/*?<>|:".
     * Additionally, the full name cannot be composed solely of spaces, a single dot (.), or two consecutive dots (..).
	 *
     * @since 21
     */
    char *customAlias;
    /**
     * @brief Length of the custom alias. Value range: [0, 255].
     *
     * @since 21
     */
    size_t customAliasLength;
} CloudDisk_DisplayNameInfo;

/**
 * @brief A struct that encapsulates the sync root property information.
 *
 * @since 21
 */
typedef struct CloudDisk_SyncFolder {
    /**
     * @brief Sync root path.
     *
     * @since 21
     */
    CloudDisk_SyncFolderPath path;
    /**
     * @brief State of the sync root path.
     *
     * @since 21
     */
    CloudDisk_SyncFolderState state;
    /**
     * @brief Alias of the sync root path.
     *
     * @since 21
     */
    CloudDisk_DisplayNameInfo displayNameInfo;
} CloudDisk_SyncFolder;

/**
 * @brief Defines the sync folder of cloud disk with placeholder support.
 *
 * The version field must be set to a valid version macro (e.g.
 * {@link OH_CLOUD_DISK_SYNC_FOLDER_EX_VERSION_1}) before passing this
 * structure to any API. The runtime uses version to determine which
 * fields are valid; fields introduced in a later version are ignored
 * when a lower version is specified.
 * @since 26.0.1
 */
typedef struct OH_CloudDisk_SyncFolderEx {
    /**
     * @brief Indicates the version of this structure.
     * Must be initialized to a valid version macro such as
     * {@link OH_CLOUD_DISK_SYNC_FOLDER_EX_VERSION_1}.
     *
     * @since 26.0.1
     */
    uint32_t version;
    /**
     * @brief Indicates the path of sync folder.
     *
     * @since 26.0.1
     */
    CloudDisk_SyncFolderPath path;
    /**
     * @brief Indicates the state of sync folder.
     *
     * @since 26.0.1
     */
    CloudDisk_SyncFolderState state;
    /**
     * @brief Indicates the displayName info of sync folder.
     *
     * @since 26.0.1
     */
    CloudDisk_DisplayNameInfo displayNameInfo;
    /**
     * @brief Indicates whether the sync folder supports placeholder.
     *
     * @since 26.0.1
     */
    bool isSupportPlaceHolder;
} OH_CloudDisk_SyncFolderEx;

/**
 * @brief Metadata information for the placeholder file.
 * @since 26.0.1
 */
typedef struct OH_CloudDisk_PlaceholderInfo {
    /**
     * @brief Logical size of the placeholder file, in bytes, which reflects the actual size of the cloud file.
     * @since 26.0.1
     */
    uint64_t logicalSize;
    /**
     * @brief Time when the placeholder file is created,
     * which maps the actual time when the file is created on the cloud.
     * @since 26.0.1
     */
    uint64_t atimeMs;
    /**
     * @brief Modification time of the placeholder file, which maps the actual modification time of the cloud file.
     * @since 26.0.1
     */
    uint64_t mtimeMs;
} OH_CloudDisk_PlaceholderInfo;

/**
 * @brief Opaque custom information associated with a placeholder.
 *
 * @since 26.0.1
 */
typedef struct OH_CloudDisk_PlaceholderCustomInfo {
    /**
     * @brief Length of the custom information, in bytes.
     *
     * @since 26.0.1
     */
    size_t dataLength;
    /**
     * @brief Pointer to the custom information.
     *
     * @since 26.0.1
     */
    const uint8_t *data;
} OH_CloudDisk_PlaceholderCustomInfo;

/**
 * @brief Enumerates the placeholder states.
 *
 * @since 26.0.1
 */
typedef enum OH_CloudDisk_PlaceholderState {
    /**
     * @brief The file is not a placeholder.
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_PLACEHOLDER_STATE_NONE = 0,
    /**
     * @brief The placeholder has no local data.
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_PLACEHOLDER_STATE_UNHYDRATED = 1,
    /**
     * @brief The placeholder has partial local data.
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_PLACEHOLDER_STATE_PARTIALLY_HYDRATED = 2,
    /**
     * @brief The placeholder has complete local data.
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_PLACEHOLDER_STATE_FULLY_HYDRATED = 3
} OH_CloudDisk_PlaceholderState;

/**
 * @brief A struct that encapsulates the cloud disk data buffer.
 *
 * @since 26.0.1
 */
typedef struct OH_CloudDisk_DataBuf {
    /**
     * @brief Pointer to the data buffer.
     *
     * @since 26.0.1
     */
    uint8_t *data;
    /**
     * @brief Data buffer size, in bytes.
     *
     * @since 26.0.1
     */
    uint64_t dataSize;
} OH_CloudDisk_DataBuf;

/**
 * @brief Enumerates the cloud disk callback types.
 *
 * @since 26.0.1
 */
typedef enum OH_CloudDisk_CallbackType {
    /**
     * @brief Fetch cloud file data for hydration.
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_CALLBACK_TYPE_FETCH_DATA = 0,
    /**
     * @brief Cancel fetching cloud file data.
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_CALLBACK_TYPE_CANCEL_FETCH_DATA = 1,
    /**
     * @brief Request authorization for dehydrate.
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_CALLBACK_TYPE_DEHYDRATE = 2
} OH_CloudDisk_CallbackType;

/**
 * @brief Enumerates the hydrate priorities.
 *
 * @since 26.0.1
 */
typedef enum OH_CloudDisk_HydratePriority {
    /**
     * @brief Low priority.
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_HYDRATE_PRIORITY_LOW = 0,
    /**
     * @brief Normal priority.
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_HYDRATE_PRIORITY_NORMAL = 1,
    /**
     * @brief High priority.
     *
     * @since 26.0.1
     */
    OH_CLOUD_DISK_HYDRATE_PRIORITY_HIGH = 2
} OH_CloudDisk_HydratePriority;

/**
 * @brief A struct that encapsulates the cloud disk callback request header.
 *
 * @since 26.0.1
 */
typedef struct OH_CloudDisk_CallbackReqHead {
    /**
     * @brief Sync root path of the callback request.
     *
     * @since 26.0.1
     */
    CloudDisk_SyncFolderPath syncFolderPath;
    /**
     * @brief Callback request type.
     *
     * @since 26.0.1
     */
    OH_CloudDisk_CallbackType callbackType;
    /**
     * @brief Opaque request key.
     *
     * @since 26.0.1
     */
    OH_CloudDisk_DataBuf reqKey;
} OH_CloudDisk_CallbackReqHead;

/**
 * @brief A struct that encapsulates the dehydrate authorization information.
 *
 * @since 26.0.1
 */
typedef struct OH_CloudDisk_DehydrateInfo {
    /**
     * @brief Relative file path in the sync root path.
     *
     * @since 26.0.1
     */
    CloudDisk_PathInfo filePath;
    /**
     * @brief Whether the dehydrate operation is allowed.
     *
     * @since 26.0.1
     */
    bool allow;
} OH_CloudDisk_DehydrateInfo;

/**
 * @brief A struct that encapsulates the fetch data request information.
 *
 * @since 26.0.1
 */
typedef struct OH_CloudDisk_FetchDataRequest {
    /**
     * @brief Relative file path in the sync root path.
     *
     * @since 26.0.1
     */
    CloudDisk_PathInfo filePath;
    /**
     * @brief Hydrate priority.
     *
     * @since 26.0.1
     */
    OH_CloudDisk_HydratePriority priority;
} OH_CloudDisk_FetchDataRequest;

/**
 * @brief A union that encapsulates callback request context information.
 *
 * @since 26.0.1
 */
typedef union OH_CloudDisk_CallbackContext {
    /**
     * @brief Fetch data request. It takes effect when callbackType is
     * {@link OH_CLOUD_DISK_CALLBACK_TYPE_FETCH_DATA}.
     *
     * @since 26.0.1
     */
    OH_CloudDisk_FetchDataRequest *fetchData;
    /**
     * @brief Cancel fetch data request. It takes effect when callbackType is
     * {@link OH_CLOUD_DISK_CALLBACK_TYPE_CANCEL_FETCH_DATA}.
     *
     * @since 26.0.1
     */
    CloudDisk_PathInfo *cancelFetchData;
    /**
     * @brief Dehydrate authorization request. It takes effect when callbackType is
     * {@link OH_CLOUD_DISK_CALLBACK_TYPE_DEHYDRATE}.
     *
     * @since 26.0.1
     */
    OH_CloudDisk_DehydrateInfo *dehydrateData;
} OH_CloudDisk_CallbackContext;

/**
 * @brief A struct that encapsulates fetched cloud file data.
 *
 * @since 26.0.1
 */
typedef struct OH_CloudDisk_FetchData {
    /**
     * @brief Start offset of the fetched data, in bytes.
     *
     * @since 26.0.1
     */
    uint64_t offset;
    /**
     * @brief Size of the fetched data, in bytes.
     *
     * @since 26.0.1
     */
    uint64_t size;
    /**
     * @brief Total size of the cloud file, in bytes. It is determined when **OH_CloudDisk_Execute()** is called for the
     * first time.
     * The size must be the same for subsequent calls.
     *
     * @since 26.0.1
     */
    uint64_t totalSize;
    /**
     * @brief File data buffer.
     *
     * @since 26.0.1
     */
    OH_CloudDisk_DataBuf data;
    /**
     * @brief Whether the fetched data is the last data block.
     *
     * @since 26.0.1
     */
    bool isComplete;
} OH_CloudDisk_FetchData;

/**
 * @brief A union that encapsulates callback response information.
 *
 * @since 26.0.1
 */
typedef union OH_CloudDisk_CallbackResponse {
    /**
     * @brief Fetch data response. It takes effect when callbackType is
     * {@link OH_CLOUD_DISK_CALLBACK_TYPE_FETCH_DATA}.
     *
     * @since 26.0.1
     */
    OH_CloudDisk_FetchData *fetchData;
} OH_CloudDisk_CallbackResponse;

/**
 * @brief Registers a callback to obtain file changes in the sync root path.
 *
 * @param syncFolderPath Sync root path. For details, see {@link CloudDisk_PathInfo}.
 * @param callback Registered callback.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully; returns {@link CloudDisk_ErrorCode}
 *     otherwise.
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_RegisterSyncFolderChanges(const CloudDisk_SyncFolderPath syncFolderPath,
    void (*callback)(const CloudDisk_SyncFolderPath syncFolderPath,
                     const CloudDisk_ChangeData changeDatas[],
                     size_t bufferLength));

/**
 * @brief Unregisters the callback for file changes in the sync root path.
 *
 * @param syncFolderPath Sync root path. For details, see {@link CloudDisk_PathInfo}.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully; returns {@link CloudDisk_ErrorCode}
 *     otherwise.
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_UnregisterSyncFolderChanges(const CloudDisk_SyncFolderPath syncFolderPath);

/**
 * @brief Obtains the change history in the sync root path.
 *
 * @param syncFolderPath Sync root path. For details, see {@link CloudDisk_PathInfo}.
 * @param startUsn Start change sequence number. The value range is [0, 2^64 – 1].
 * @param count Number of file changes. The value range is [1, 100].
 * @param changesResult File change result. For details, see {@link CloudDisk_ChangesResult}.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully; returns {@link CloudDisk_ErrorCode}
 *     otherwise.
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_GetSyncFolderChanges(const CloudDisk_SyncFolderPath syncFolderPath,
                                                      uint64_t startUsn,
                                                      size_t count,
                                                      CloudDisk_ChangesResult **changesResult);

/**
 * @brief Registers a callback function for listening for synchronization folder changes and filters events by the
 * specified operation type.
 *
 * @param syncFolderPath [in] indicates the synchronization root path. For details, see {@link CloudDisk_PathInfo}.
 * @param operationTypes [in] indicates the array used to filter file changes. For details, see
 *     {@link OH_CloudDisk_OperationTypeArray}.
 * @param callback [in] Registered callback function.
 * @return If the callback function is successfully registered, {@link CLOUD_DISK_OK} is returned.
 *     <br>Otherwise, the error code defined in {@link cloud_disk_error_code.h} is returned.
 * @since 26.1.0
 */
CloudDisk_ErrorCode OH_CloudDisk_RegisterSyncFolderChangesWithEvents(
    const CloudDisk_SyncFolderPath syncFolderPath,
    const OH_CloudDisk_OperationTypeArray *operationTypes,
    void (*callback)(const CloudDisk_SyncFolderPath syncFolderPath,
                     const CloudDisk_ChangeData changeDatas[],
                     size_t bufferLength));

/**
 * @brief This interface is used to obtain the change data filtered by operation type in a specified folder.
 *
 * @param syncFolderPath [in] indicates the synchronization root path. For details, see {@link CloudDisk_PathInfo}.
 * @param startUsn [in] indicates the start update sequence number.
 * @param count [in] indicates the number of files. The value ranges from 1 to 100.
 * @param operationTypes [in] indicates the array used to filter file changes. For details, see
 *     {@link OH_CloudDisk_OperationTypeArray}.
 * @param changesResult [in] indicates the file change query result. For details, see {@link CloudDisk_ChangesResult}.
 * @return If the function is successfully executed, {@link CLOUD_DISK_OK} is returned.
 *     <br>Otherwise, the error code defined in {@link cloud_disk_error_code.h} is returned.
 * @since 26.1.0
 */
CloudDisk_ErrorCode OH_CloudDisk_GetSyncFolderChangesWithEvents(const CloudDisk_SyncFolderPath syncFolderPath,
    int64_t startUsn,
    int64_t count,
    const OH_CloudDisk_OperationTypeArray *operationTypes,
    CloudDisk_ChangesResult **changesResult);

/**
 * @brief Sets the file sync state in the sync root path.
 *
 * @param syncFolderPath Sync root path. For details, see {@link CloudDisk_PathInfo}.
 * @param fileSyncStates The array of {@link CloudDisk_FileSyncState} specifying the file paths and their target sync
 *     states.
 * @param bufferLength Length of the sync state array to be set. The value range is [1, 100].
 * @param failedLists Double pointer to the {@link CloudDisk_FailedList} array that contains files whose sync states
 *     failed to be set.
 * @param failedCount Pointer to the length of the file list array whose sync states failed to be set.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully; returns {@link CloudDisk_ErrorCode}
 *     otherwise.
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_SetFileSyncStates(const CloudDisk_SyncFolderPath syncFolderPath,
                                                   const CloudDisk_FileSyncState fileSyncStates[],
                                                   size_t bufferLength,
                                                   CloudDisk_FailedList **failedLists,
                                                   size_t *failedCount);

/**
 * @brief Obtains the file sync state in the sync root path.
 *
 * @param syncFolderPath Sync root path. For details, see {@link CloudDisk_PathInfo}.
 * @param paths The array of file paths to query.
 * @param bufferLength Length of the sync state array. The value range is [1, 100].
 * @param resultLists Double pointer to the file sync result. For details, see {@link CloudDisk_ResultList}.
 * @param resultCount Pointer to the number of files that fail to be synchronized.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully; returns {@link CloudDisk_ErrorCode}
 *     otherwise.
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_GetFileSyncStates(const CloudDisk_SyncFolderPath syncFolderPath,
                                                   const CloudDisk_PathInfo paths[],
                                                   size_t bufferLength,
                                                   CloudDisk_ResultList **resultLists,
                                                   size_t *resultCount);

/**
 * @brief Registers a sync root.
 *
 * @param syncFolder Sync root path to be registered. For details, see {@link CloudDisk_SyncFolder}.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully; returns {@link CloudDisk_ErrorCode}
 *     otherwise.
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_RegisterSyncFolder(const CloudDisk_SyncFolder *syncFolder);

/**
 * @brief Unregisters the sync root.
 *
 * @param syncFolderPath Sync root path. For details, see {@link CloudDisk_PathInfo}.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully; returns {@link CloudDisk_ErrorCode}
 *     otherwise.
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_UnregisterSyncFolder(const CloudDisk_SyncFolderPath syncFolderPath);

/**
 * @brief Activates the sync root.
 *
 * @param syncFolderPath Sync root path. For details, see {@link CloudDisk_PathInfo}.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully; returns {@link CloudDisk_ErrorCode}
 *     otherwise.
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_ActiveSyncFolder(const CloudDisk_SyncFolderPath syncFolderPath);

/**
 * @brief Deactivates the sync root.
 *
 * @param syncFolderPath Sync root path. For details, see {@link CloudDisk_PathInfo}.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully; returns {@link CloudDisk_ErrorCode}
 *     otherwise.
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_DeactiveSyncFolder(const CloudDisk_SyncFolderPath syncFolderPath);

/**
 * @brief Obtains all sync roots.
 *
 * @param syncFolders Double pointer to the sync root path array {@link CloudDisk_SyncFolder}.
 * @param count Pointer to the number of sync roots registered by the current cloud disk.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully; returns {@link CloudDisk_ErrorCode}
 *     otherwise.
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_GetSyncFolders(CloudDisk_SyncFolder **syncFolders, size_t *count);

/**
 * @brief Updates the sync root alias.
 *
 * @param syncFolderPath Sync root path. For details, see {@link CloudDisk_PathInfo}.
 * @param customAlias Indicates the user-defined alias.
 * @param customAliasLength Length of the custom alias. Value range: [0, 255].
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully; returns {@link CloudDisk_ErrorCode}
 *     otherwise.
 * @since 21
 */
CloudDisk_ErrorCode OH_CloudDisk_UpdateCustomAlias(
    const CloudDisk_SyncFolderPath syncFolderPath, const char *customAlias, size_t customAliasLength);

/**
 * @brief Creates a placeholder file in the registered sync root path. When the placeholder file is created, the system
 * sets the local file size to the value of **logicalSize** in **placeholderInfo**.
 * The system does not guarantee the consistency between the size of the local placeholder file and that of the cloud
 * file. The app needs to
 * ensure the consistency between the metadata of the local placeholder file and that of the cloud file using
 * **OH_CloudDisk_UpdatePlaceholder()**.
 *
 * @param syncFolderPath Registered sync root path.
 * @param relativePathInfo Relative path in the sync root.
 * @param placeholderInfo Placeholder metadata information.
 * @param customInfo Optional opaque custom information. **NULL** indicates that the information is not provided.
 * @return {@link_DISK_OK} is returned if the operation is successful.
 *     <br>{@link CloudDisk_ErrorCode} is returned otherwise.
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_CreatePlaceholder(const CloudDisk_SyncFolderPath syncFolderPath,
                                                   const CloudDisk_PathInfo relativePathInfo,
                                                   const OH_CloudDisk_PlaceholderInfo placeholderInfo,
                                                   const OH_CloudDisk_PlaceholderCustomInfo *customInfo);

/**
 * @brief Checks whether a file in a sync folder is a placeholder file.
 *
 * @param syncFolderPath [in] Indicates the registered sync folder path.
 * @param relativePathInfo [in] Indicates the relative path in the sync folder.
 * @param isPlaceholder [out] Output parameter. The value is valid only when the return value is {@link CLOUD_DISK_OK}.
 *     Returns true if the file is a placeholder file; returns false otherwise. The value is set to false on error.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully;
 *     <br>returns {@link CloudDisk_ErrorCode} otherwise.
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_IsPlaceholderFile(const CloudDisk_SyncFolderPath syncFolderPath,
                                                   const CloudDisk_PathInfo relativePathInfo,
                                                   bool *isPlaceholder);

/**
 * @brief Gets the placeholder state of a file in a registered sync folder.
 *
 * @param syncFolderPath [in] Indicates the registered sync folder path.
 * @param relativePathInfo [in] Indicates the relative path in the sync folder.
 * @param state [out] Output parameter. The placeholder state.
 *     The value is set to {@link OH_CLOUD_DISK_PLACEHOLDER_STATE_NONE} on error.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully;
 *     <br>returns {@link OH_CLOUD_DISK_INVALID_PLACEHOLDER_STATE} if the stored state is invalid;
 *     <br>returns {@link CloudDisk_ErrorCode} otherwise.
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_GetPlaceholderState(const CloudDisk_SyncFolderPath syncFolderPath,
    const CloudDisk_PathInfo relativePathInfo, OH_CloudDisk_PlaceholderState *state);

/**
 * @brief Converts a placeholder file to a 0-byte normal file.
 *
 * @param syncFolderPath [in] Indicates the registered sync folder path.
 * @param relativePathInfo [in] Indicates the relative path in the sync folder.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully;
 *     <br>returns {@link CloudDisk_ErrorCode} otherwise.
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_ConvertPlaceholderToFile(const CloudDisk_SyncFolderPath syncFolderPath,
    const CloudDisk_PathInfo relativePathInfo);

/**
 * @brief Marks a normal file as a fully hydrated placeholder without changing its data or metadata.
 *
 * @param syncFolderPath [in] Indicates the registered sync folder path.
 * @param relativePathInfo [in] Indicates the relative path in the sync folder.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully;
 *     <br>returns {@link OH_CLOUD_DISK_IS_A_PLACEHOLDER} if the file is already a placeholder;
 *     <br>returns {@link CloudDisk_ErrorCode} otherwise.
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_MarkFileAsPlaceholder(const CloudDisk_SyncFolderPath syncFolderPath,
                                                       const CloudDisk_PathInfo relativePathInfo);

/**
 * @brief Converts a fully hydrated placeholder to a normal file without changing its data or metadata.
 *
 * @param syncFolderPath [in] Indicates the registered sync folder path.
 * @param relativePathInfo [in] Indicates the relative path in the sync folder.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully;
 *     <br>returns {@link OH_CLOUD_DISK_NOT_A_PLACEHOLDER} if the file is not a placeholder;
 *     <br>returns {@link OH_CLOUD_DISK_PLACEHOLDER_NOT_FULLY_HYDRATED} if it is not fully hydrated;
 *     <br>returns {@link CloudDisk_ErrorCode} otherwise.
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_UnmarkPlaceholderFile(const CloudDisk_SyncFolderPath syncFolderPath,
                                                       const CloudDisk_PathInfo relativePathInfo);

/**
 * @brief Updates file metadata (supports placeholder and normal files).
 *
 * @param syncFolderPath [in] Indicates the registered sync folder path.
 * @param relativePathInfo [in] Indicates the relative path in the sync folder.
 * @param placeholderInfo [in] Indicates the placeholder metadata.
 * @param customInfo [in] Optional opaque custom information. NULL means the existing value is preserved.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully;
 *     <br>returns {@link CloudDisk_ErrorCode} otherwise.
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_UpdatePlaceholder(const CloudDisk_SyncFolderPath syncFolderPath,
    const CloudDisk_PathInfo relativePathInfo, const OH_CloudDisk_PlaceholderInfo placeholderInfo,
    const OH_CloudDisk_PlaceholderCustomInfo *customInfo);

/**
 * @brief Gets opaque custom information associated with a placeholder.
 *
 * @param syncFolderPath [in] Indicates the registered sync folder path.
 * @param relativePathInfo [in] Indicates the relative path in the sync folder.
 * @param dataBuf [out] Caller-allocated output buffer.
 * @param inOutDataLength [out] Input buffer capacity and output actual data length.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully;
 *     <br>returns {@link CloudDisk_ErrorCode} otherwise.
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_GetPlaceholderCustomInfo(const CloudDisk_SyncFolderPath syncFolderPath,
                                                          const CloudDisk_PathInfo relativePathInfo,
                                                          uint8_t *dataBuf,
                                                          size_t *inOutDataLength);

/**
 * @brief Registers a callback table for hydration and dehydrate requests.
 *
 * @param syncFolderPath [in] Indicates the registered sync folder path.
 * @param callback [in] Registered callback.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully;
 *     <br>returns {@link CloudDisk_ErrorCode} otherwise.
 * @see OH_CloudDisk_UnregisterCallbackTable
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_RegisterCallbackTable(
    const CloudDisk_SyncFolderPath syncFolderPath,
    void (*callback)(const OH_CloudDisk_CallbackReqHead reqHead, OH_CloudDisk_CallbackContext reqContext));

/**
 * @brief Unregisters the callback table for hydration and dehydrate requests.
 *
 * @param syncFolderPath [in] Indicates the registered sync folder path.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully;
 *     <br>returns {@link CloudDisk_ErrorCode} otherwise.
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_UnregisterCallbackTable(const CloudDisk_SyncFolderPath syncFolderPath);

/**
 * @brief Responds to a callback request and writes the obtained data block to the active placeholder hydration task.
 * The size of a single data block cannot exceed 128 KiB.
 * Before returning a result, the function copies all input fields and data. The total amount of data to be hydrated is
 * subject to the **fetchData.totalSize** returned for the first time.
 * The size must be the same for subsequent calls.
 *
 * @param reqHead Callback request header.
 * @param reqContext Callback request context.
 * @param rsp Callback response.
 * @return {@link_DISK_OK} is returned if the operation is successful.
 *     <br>{@link CloudDisk_ErrorCode} is returned otherwise.
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_Execute(const OH_CloudDisk_CallbackReqHead reqHead,
                                         OH_CloudDisk_CallbackContext reqContext,
                                         OH_CloudDisk_CallbackResponse rsp);

/**
 * @brief Actively hydrates a placeholder file or cancels hydration.
 *
 * @param syncFolderPath [in] Indicates the registered sync folder path.
 * @param filePath [in] Indicates the relative path in the sync folder.
 * @param type [in] Indicates the callback type for hydration or cancellation.
 * @param priority [in] Indicates the hydrate priority.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully;
 *     <br>returns {@link CloudDisk_ErrorCode} otherwise.
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_HydratePlaceholder(const CloudDisk_SyncFolderPath *syncFolderPath,
                                                    const CloudDisk_PathInfo *filePath,
                                                    OH_CloudDisk_CallbackType type,
                                                    OH_CloudDisk_HydratePriority priority);

/**
 * @brief Dehydrates a fully or partially hydrated placeholder file. For a partially hydrated
 * placeholder file, the hydrated data will be discarded; for an unhydrated placeholder file,
 * the API returns success directly without any action. The target must not be hydrating.
 *
 * @param syncFolderPath [in] Indicates the registered sync folder path.
 * @param filePath [in] Indicates the relative path in the sync folder.
 * @return Returns {@link CLOUD_DISK_OK} if the API is called successfully;
 *     <br>returns {@link CloudDisk_ErrorCode} otherwise.
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_DehydrateFile(const CloudDisk_SyncFolderPath *syncFolderPath,
                                               const CloudDisk_PathInfo *filePath);

/**
 * @brief Registers a sync folder with placeholder support info.
 *
 * @param syncFolder [in] Indicates the sync folder with placeholder support.
 * @return Returns {@link CLOUD_DISK_OK} if the operation is successful;
 *     <br> returns an error code defined in {@link CloudDisk_ErrorCode} otherwise.
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_RegisterSyncFolderEx(const OH_CloudDisk_SyncFolderEx *syncFolder);

/**
 * @brief Gets the sync folders with placeholder support info.
 *
 * @param syncFolders [out] Output parameter.
 *      <br> Returns the array of {@link OH_CloudDisk_SyncFolderEx} to store the sync folders.
 * @param count [out] Output parameter. Returns the number of sync folders.
 * @return Returns {@link CLOUD_DISK_OK} if the operation is successful;
 *     <br> returns an error code defined in {@link CloudDisk_ErrorCode} otherwise.
 * @since 26.0.1
 */
CloudDisk_ErrorCode OH_CloudDisk_GetSyncFoldersEx(OH_CloudDisk_SyncFolderEx **syncFolders, size_t *count);
#ifdef __cplusplus
};
#endif
/** @} */
#endif // FILEMANAGEMENT_KIT_OH_CLOUD_DISK_MANAGER_NDK_H

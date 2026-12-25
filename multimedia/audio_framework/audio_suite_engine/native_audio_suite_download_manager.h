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
 * @addtogroup OHAudioSuite
 * @{
 *
 * @brief Provide the definition of the C interface for the audio download manager module.
 *
 * @since 26.0.0
 */
/**
 * @file native_audio_suite_download_manager.h
 * @brief Declare audio download manager related interfaces.
 * @syscap SystemCapability.Multimedia.Audio.SuiteEngine
 * @library libohaudiosuite.so
 * @kit AudioKit
 * @since 26.0.0
 */
#ifndef NATIVE_AUDIO_SUITE_DOWNLOAD_MANAGER_H
#define NATIVE_AUDIO_SUITE_DOWNLOAD_MANAGER_H
#include <stdint.h>
#include <stdbool.h>
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Define download status information structure.
 * @systemapi
 * @since 26.0.0
 */
typedef struct OH_AudioSuite_DownloadStatusInfo {
    /**
     * @brief feature name.
     *
     * @since 26.0.0
     */
    char featureName[256];
    /**
     * @brief Download status.
     *
     * @since 26.0.0
     */
    int32_t downloadStatus;
    /**
     * @brief feature size.
     *
     * @since 26.0.0
     */
    int64_t size;
    /**
     * @brief Installation path.
     *
     * @since 26.0.0
     */
    char installPath[256];
    /**
     * @brief Download progress, in the range of [0, 100].
     *
     * @since 26.0.0
     */
    int32_t progress;
    /**
     * @brief Error code.
     *
     * @since 26.0.0
     */
    int32_t errorCode;
} OH_AudioSuite_DownloadStatusInfo;

/**
 * @brief Define download status information array structure.
 * @systemapi
 * @since 26.0.0
 */
typedef struct OH_AudioSuite_DownloadStatusInfoArray {
    /**
     * @brief Download status Info Array size.
     *
     * @since 26.0.0
     */
    uint32_t size;
    /**
     * @brief Array of download status info pointers.
     *
     * @since 26.0.0
     */
    OH_AudioSuite_DownloadStatusInfo **downloadStatusInfo;
} OH_AudioSuite_DownloadStatusInfoArray;

/**
 * @brief Define feature version information structure.
 * @systemapi
 * @since 26.0.1
 */
typedef struct OH_AudioSuite_FeatureVersionInfo {
    /**
     * @brief Feature name.
     *
     * @since 26.0.1
     */
    char featureName[256];
    /**
     * @brief Current status of the feature.
     *
     * @since 26.0.1
     */
    int32_t downloadStatus;
    /**
     * @brief Feature version.
     *
     * @since 26.0.1
     */
    char version[128];
    /**
     * @brief Size of the space occupied by the feature module, in bytes.
     *
     * @since 26.0.1
     */
    int64_t size;
    /**
     * @brief Error code.
     *
     * @since 26.0.1
     */
    int32_t errorCode;
} OH_AudioSuite_FeatureVersionInfo;

/**
 * @brief Declare the audio download manager.
 * The handle of audio download manager is used for download related functions.
 * @systemapi
 * @since 26.0.0
 */
typedef struct OH_AudioSuite_DownloadManagerStruct OH_AudioSuite_DownloadManager;

/**
 * @brief Callback function for download status update.
 * @systemapi
 * @param downloadStatusInfoArray Pointer to array of download status information.
 * @since 26.0.0
 */
typedef void (*OH_AudioSuite_DownloadCallback)(OH_AudioSuite_DownloadStatusInfoArray *downloadStatusInfoArray);

/**
 * @brief Get the audio download manager handle.
 * @systemapi
 * @param downloadManager Pointer to receive the download manager handle.
 * @return <ul>
 *         <li>{@link AUDIOCOMMON_RESULT_SUCCESS} If the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM} If downloadManager is nullptr.</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuite_GetDownloadManager(OH_AudioSuite_DownloadManager **downloadManager);

/**
 * @brief Register download status callback.
 * @systemapi
 * @param downloadManager Download manager handle.
 * @param callback Callback function to receive download status updates.
 * @return <ul>
 *         <li>{@link AUDIOCOMMON_RESULT_SUCCESS} If the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM} If downloadManager or callback is nullptr.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_SYSTEM} If IPC communication fails or the operation fails.</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuite_RegisterDownloadCallback(
    OH_AudioSuite_DownloadManager *downloadManager, const OH_AudioSuite_DownloadCallback *callback);

/**
 * @brief Unregister download status callback.
 * @systemapi
 * @param downloadManager Download manager handle.
 * @param callback Callback function to unregister.
 * @return <ul>
 *         <li>{@link AUDIOCOMMON_RESULT_SUCCESS} If the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM} If downloadManager or callback is nullptr.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_SYSTEM} If IPC communication fails or the operation fails.</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuite_UnregisterDownloadCallback(
    OH_AudioSuite_DownloadManager *downloadManager, const OH_AudioSuite_DownloadCallback *callback);

/**
 * @brief Start downloading a feature.
 * @systemapi
 * @param downloadManager Download manager handle.
 * @param featureName Name of the feature to download.
 * @return <ul>
 *         <li>{@link AUDIOCOMMON_RESULT_SUCCESS} If the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM} If downloadManager or featureName is nullptr.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_SYSTEM} If IPC communication fails or the operation fails.</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuite_StartDownload(
    OH_AudioSuite_DownloadManager *downloadManager, const char *featureName);

/**
 * @brief Pause downloading a feature.
 * @systemapi
 * @param downloadManager Download manager handle.
 * @param featureName Name of the feature to pause.
 * @return <ul>
 *         <li>{@link AUDIOCOMMON_RESULT_SUCCESS} If the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM} If downloadManager or featureName is nullptr.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_SYSTEM} If IPC communication fails or the operation fails.</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuite_PauseDownload(
    OH_AudioSuite_DownloadManager *downloadManager, const char *featureName);

/**
 * @brief Cancel downloading a feature.
 * @systemapi
 * @param downloadManager Download manager handle.
 * @param featureName Name of the feature to cancel.
 * @return <ul>
 *         <li>{@link AUDIOCOMMON_RESULT_SUCCESS} If the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM} If downloadManager or featureName is nullptr.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_SYSTEM} If IPC communication fails or the operation fails.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_ILLEGAL_STATE} If the current state does not allow cancellation.</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuite_CancelDownload(
    OH_AudioSuite_DownloadManager *downloadManager, const char *featureName);

/**
 * @brief Start background downloading a feature.
 * @systemapi
 * @param downloadManager Download manager handle.
 * @param featureName Name of the feature to download.
 * @return <ul>
 *         <li>{@link AUDIOCOMMON_RESULT_SUCCESS} If the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM} If downloadManager or featureName is nullptr.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_SYSTEM} If IPC communication fails or the operation fails.</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuite_StartBackgroundDownload(
    OH_AudioSuite_DownloadManager *downloadManager, const char *featureName);

/**
 * @brief Get download status of a feature.
 * @systemapi
 * @param downloadManager Download manager handle.
 * @param featureName Name of the feature.
 * @param status Pointer to receive download status information.
 * @return <ul>
 *         <li>{@link AUDIOCOMMON_RESULT_SUCCESS} If the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM} If downloadManager, featureName or status is nullptr.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_SYSTEM} If IPC communication fails or the operation fails.</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuite_GetDownloadStatus(
    OH_AudioSuite_DownloadManager *downloadManager, const char *featureName,
    OH_AudioSuite_DownloadStatusInfo *status);

/**
 * @brief Uninstall a downloaded feature.
 * @systemapi
 * @param downloadManager Download manager handle.
 * @param featureName Name of the feature to uninstall.
 * @return <ul>
 *         <li>{@link AUDIOCOMMON_RESULT_SUCCESS} If the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM} If downloadManager or featureName is nullptr.</li>
 *         <li>{@link AUDIOCOMMON_RESULT_ERROR_SYSTEM} If IPC communication fails or the operation fails.</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuite_UninstallCloudRom(
    OH_AudioSuite_DownloadManager *downloadManager, const char *featureName);

/**
 * @brief Obtains the feature installation statuses.
 * If the operation is successful, the valid number of **installStatus** is **count**. If the operation fails, the valid
 * number of **installStatus** is **0**.
 * @systemapi
 * @param downloadManager [in] Handle to the download manager.
 * @param featureNames [in] Array of feature names.
 * @param count [in] Number of feature names in the **featureNames** array. The value range is [1, 5].
 * @param installStatus [out] Array of the installation statuses allocated by the caller. The value is of the
 *     Boolean type. The value is **true** indicates that the feature corresponding to the index of **featureNames** has
 *     been installed. The value **false** indicates that the feature has not been installed.
 * @param installStatusSize [in] Size of the **installStatus** array allocated by the caller. The value must be
 *     greater than or equal to that of **count**.
 * @return <ul>
 *     <li>{@link AUDIOCOMMON_RESULT_SUCCESS} if the operation is successful. </li>
 *     <li>202 if the permission verification fails. A non-system application calls a system API. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM} if a parameter is nullptr or invalid. Possible causes are as
 *     follows:
 *     <br>1. The **downloadManager** parameter is a null pointer.
 *     <br>2. The **featureNames** parameter is a null pointer.
 *     <br>3. The value of the **featureNames** parameter is a null pointer.
 *     <br>4. The **installStatus** parameter is a null pointer.
 *     <br>5. The value of the **count** parameter is **0** or greater than 5.
 *     <br>6. The value of **installStatusSize** is less than that of **count**. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_SERVICE_DIED} if IPC failed. </li>
 *     </ul>
 * @since 26.0.1
 */
int32_t OH_AudioSuite_IsFeatureInstalled(OH_AudioSuite_DownloadManager *downloadManager,
    const char **featureNames, uint32_t count,
    bool *installStatus, uint32_t installStatusSize);

/**
 * @brief Obtains the current statuses of features.
 * If the operation is successful, the valid number of **statusInfos** is **count**. If the operation fails, the valid
 * number of **statusInfos** is **0**.
 * @systemapi
 * @param downloadManager [in] Handle to the download manager.
 * @param featureNames [in] Array of feature names.
 * @param count [in] Number of feature names in the **featureNames** array. The value range is [1, 5].
 * @param statusInfos [out] Array of feature statuses allocated by the caller.
 * @param statusInfosSize [in] Size of the **statusInfos** array allocated by the caller. The value must be greater
 *     than or equal to that of **count**.
 * @return <ul>
 *     <li>{@link AUDIOCOMMON_RESULT_SUCCESS} if the operation is successful. </li>
 *     <li>202 if the permission verification fails. A non-system application calls a system API. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM} if a parameter is nullptr or invalid. Possible causes are as
 *     follows:
 *     <br>1. The **downloadManager** parameter is a null pointer.
 *     <br>2. The **featureNames** parameter is a null pointer.
 *     <br>3. The value of the **featureNames** parameter is a null pointer.
 *     <br>4. The **statusInfos** parameter is a null pointer.
 *     <br>5. The value of the **count** parameter is **0** or greater than 5.
 *     <br>6. The value of **statusInfosSize** is less than that of **count**. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_SERVICE_DIED} if IPC failed. </li>
 *     </ul>
 * @since 26.0.1
 */
int32_t OH_AudioSuite_GetFeatureStatus(
    OH_AudioSuite_DownloadManager *downloadManager,
    const char **featureNames, uint32_t count,
    OH_AudioSuite_DownloadStatusInfo *statusInfos, uint32_t statusInfosSize);

/**
 * @brief Obtains the new version information of features.
 * If the operation is successful, the valid number of **versionInfos** is **count**. If the operation fails, the valid
 * number of **versionInfos** is **0**.
 * @systemapi
 * @param downloadManager [in] Handle to the download manager.
 * @param featureNames [in] Array of feature names.
 * @param count [in] Number of feature names in the **featureNames** array. The value range is [1, 5].
 * @param versionInfos [out] Array of version information allocated by the caller.
 * @param versionInfosSize [in] Size of the version information allocated by the caller. The value must be greater
 *     than or equal to that of **count**.
 * @return <ul>
 *     <li>{@link AUDIOCOMMON_RESULT_SUCCESS} if the operation is successful. </li>
 *     <li>202 if the permission verification fails. A non-system application calls a system API. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM} if a parameter is nullptr or invalid. Possible causes are as
 *     follows:
 *     <br>1. The **downloadManager** parameter is a null pointer.
 *     <br>2. The **featureNames** parameter is a null pointer.
 *     <br>3. The value of the **featureNames** parameter is a null pointer.
 *     <br>4. The **versionInfos** parameter is a null pointer.
 *     <br>5. The value of the **count** parameter is **0** or greater than 5.
 *     <br>6. The value of **versionInfosSize** is less than that of **count**. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_SERVICE_DIED} if IPC failed. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_NETWORK_CONDITION_NOT_MET} if the current network status is unavailable.
 *     </li>
 *     </ul>
 * @since 26.0.1
 */
int32_t OH_AudioSuite_GetNewVersionInfo(
    OH_AudioSuite_DownloadManager *downloadManager,
    const char **featureNames, uint32_t count,
    OH_AudioSuite_FeatureVersionInfo *versionInfos, uint32_t versionInfosSize);

#ifdef __cplusplus
}
#endif
/** @} */
#endif // NATIVE_AUDIO_SUITE_DOWNLOAD_MANAGER_H
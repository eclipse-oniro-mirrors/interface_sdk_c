/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License"),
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
 * @addtogroup CertManager
 * @{
 *
 * @brief Provides certificate management capabilities, including querying and importing certificates and credentials
 * for applications.
 *
 * @since 26.1.0
 */
/**
 * @file cm_dialog_api.h
 *
 * @brief Declares the APIs for opening the certificate management dialog box.
 * 
 * @include <device_certificate/certmanager/cm_dialog_api.h>
 * @library libohcert_manager.z.so
 * @kit DeviceCertificateKit
 * @syscap SystemCapability.Security.CertificateManagerDialog
 * @since 26.1.0
 */

#ifndef CM_DIALOG_API_H
#define CM_DIALOG_API_H

#include "cm_dialog_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Opens the USB key PIN authentication dialog box. This API can be called only by the USB key driver
 * application. It can implement a custom dialog box in scenarios such as payment and certificate update.
 * The USB key authentication dialog box needs to be implemented by the USB key driver application. This API uses the
 * asynchronous callback **OH_CertManager_UkeyAuthDialogResultCallback()**
 * to return the result.
 * 
 * @permission ohos.permission.CRYPTO_EXTENSION_REGISTER
 * @param dialogInfo [in] Information about the USB key PIN authentication dialog box to be opened.
 * @param ukeyAuthRequest [in] USB key PIN authentication request.
 * @param callback [in] Callback used to return the result.
 * @param callerContext [in] Caller context, which will be returned to the caller through the callback function.
 * @return Certificate management error codes, including the return value of the function and the result code in the
 *     callback. <ul>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_SUCCESS} if the operation is successful. </li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_HAS_NO_PERMISSION} if permission verification
 *     failed. </li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_CAPABILITY_NOT_SUPPORTED} if the system
 *     capability is not supported on the device. </li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_INNER_FAILURE} if an internal error occurred.
 *     Try again. Possible causes:
 *     <br>1. IPC failed.
 *     <br>2. An error occurs during memory manipulation.
 *     <br>3. The file operation is incorrect. </li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_OPERATION_CANCELED} if the user cancels the
 *     operation in the USB key authentication dialog box.
 *     </li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_OPERATION_FAILED} if the USB key PIN
 *     authentication fails. The possible causes are as follows:
 *     <br>1. The specified key URI does not exist.
 *     <br>2. The USB key status is abnormal. Prompt the user to check the USB key status. </li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_NOT_COMPLY_SECURITY_POLICY} if the operation
 *     does not comply with the device security policy.
 *     Only PCs and 2-in-1 devices can start dialog boxes of the **UkeyAuthExtensionAbility** type. </li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_PARAMETER_VALIDATION_FAILED} if input parameter
 *     verification failed. Possible causes:
 *     <br>1. The parameter format is incorrect.
 *     <br>2. The parameter value range is invalid. </li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_OPERATION_TIMEOUT} if the user operation in the
 *     USB key authentication dialog box times out.
 *     </li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_NOT_CONCURRENT_SUPPORT} if the APIs cannot be
 *     called concurrently. </li>
 *     </ul>
 * @since 26.1.0
 */
int32_t OH_CertManager_OpenAuthDialogForUkeyProvider(const OH_CertManager_UkeyAuthDialogInfo *dialogInfo,
    const OH_CertManager_UkeyAuthRequest *ukeyAuthRequest, OH_CertManager_UkeyAuthDialogResultCallback callback,
    const void *callerContext);

#ifdef __cplusplus
}
#endif

/** @} */
#endif /* CM_DIALOG_API_H */
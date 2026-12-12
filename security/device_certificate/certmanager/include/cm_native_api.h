/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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
 * @since 22
 */
/**
 * @file cm_native_api.h
 *
 * @brief Defines APIs for querying the list and details of different types of certificates and credentials and
 * importing USB key certificates.
 * @include <device_certificate/certmanager/cm_native_api.h>
 * @library libohcert_manager.z.so
 * @kit DeviceCertificateKit
 * @syscap SystemCapability.Security.CertificateManager
 * @since 22
 */

#ifndef CM_NATIVE_API_H
#define CM_NATIVE_API_H

#include "cm_native_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief This interface is used to obtain details about the specified USB key certificate based on keyUri. After the
 * call is complete, call OH_CertManager_FreeUkeyCertificate to release the certificateList memory.
 *
 * @permission ohos.permission.ACCESS_CERT_MANAGER
 * @param keyUri Unique identifier (in character string format) for storing the USB key certificate credential.
 * @param ukeyInfo Indicates the attribute information of the USB key certificate.
 * @param certificateList List of obtained USB key certificate credential details.
 * @return <ul>
 *     <li>{@link OH_CM_ErrorCode}: </li>
 *     <li>**OH_CM_SUCCESS = 0**: Operation succeeded. </li>
 *     <li>**OH_CM_HAS_NO_PERMIT = 201**: Permission verification failed. </li>
 *     <li>**OH_CM_CAPABLE_NOT_SUPPORTED = 801**: The device does not support this function. </li>
 *     <li>**OH_CM_PARAMETER_VALIDATION_FAILED = 17500011**: Input parameter validation failed. Possible causes:
 *     1. The parameter format is incorrect.
 *     2. Invalid parameter range. </li>
 *     <li>**OH_CM_INNER_FAILURE = 17500001**: Internal error. Possible causes:
 *     1. IPC communication fails.
 *     2. Memory operation error.
 *     3. File operation error. </li>
 *     <li>**OH_CM_NOT_FOUND = 17500002**: The certificate does not exist. </li>
 *     <li>**OH_CM_ACCESS_UKEY_SERVICE_FAILED = 17500010**: Failed to access the USB key certificate. </li>
 *     </ul>
 * @since 22
 */
int32_t OH_CertManager_GetUkeyCertificate(const OH_CM_Blob *keyUri,
    const OH_CM_UkeyInfo *ukeyInfo, OH_CM_CredentialDetailList *certificateList);

/**
 * @brief Obtains the details of a private certificate credential of a specific application.
 * After the call is complete, call OH_CertManager_FreeCredential to release the certificate memory.
 *
 * @permission ohos.permission.ACCESS_CERT_MANAGER
 * @param keyUri Pointer to the URI that stores the application's private certificate credentials, in string format.
 * @param certificate Pointer to the details of the application's private credentials obtained.
 * @return {@link OH_CM_ErrorCode}: OH_CM_SUCCESS = 0: The operation is successful. OH_CM_HAS_NO_PERMIT = 201: The
 *     permission fails to be verified. OH_CM_PARAMETER_VALIDATION_FAILED = 17500011: indicates that the input parameter
 *     fails to be verified. Possible causes: 1. The parameter format is incorrect. 2. The parameter range is invalid.
 *     OH_CM_INNER_FAILURE = 17500001: indicates an internal error. Possible causes: 1. IPC communication fails. 2.
 *     Memory operation error. 3. File operation error. OH_CM_NOT_FOUND = 17500002: The certificate does not exist.
 * @since 22
 */
int32_t OH_CertManager_GetPrivateCertificate(const OH_CM_Blob *keyUri, OH_CM_Credential *certificate);

/**
 * @brief Obtains the details of a public certificate credential of a specific user.
 * After the call is complete, call OH_CertManager_FreeCredential to release the certificate memory.
 *
 * @permission ohos.permission.ACCESS_CERT_MANAGER
 * @param keyUri Pointer to the URI that stores the user's public certificate credentials, in string format.
 * @param certificate Pointer to the details of the user's public certificate credential obtained.
 * @return <ul>
 *     <li>{@link OH_CM_ErrorCode}: </li>
 *     <li>OH_CM_SUCCESS = 0: The operation is successful. </li>
 *     <li>OH_CM_HAS_NO_PERGENT = 201: The permission verification fails. </li>
 *     <li>OH_CM_PARAMETER_VALIDATION_FAILED = 17500011: Input parameter validation failed. Possible causes:
 *     1. The parameter format is incorrect.
 *     2. Invalid parameter range. </li>
 *     <li>OH_CM_INNER_FAILURE = 17500001: Internal error. Possible causes:
 *     1. The IPC communication fails.
 *     2. Memory operation error.
 *     3. File operation error. </li>
 *     <li>OH_CM_NOT_FOUND = 17500002: The certificate does not exist. </li>
 *     <li>OH_CM_NO_AUTHORIZATION = 17500005: The application is not authorized by the user. </li>
 *     </ul>
 * @since 22
 */
int32_t OH_CertManager_GetPublicCertificate(const OH_CM_Blob *keyUri, OH_CM_Credential *certificate);

/**
 * @brief Destroy certificate credential details list.
 * @param certificateList Pointer to the certificate credential detail list to be destroyed.
 * @since 22
 */
void OH_CertManager_FreeUkeyCertificate(OH_CM_CredentialDetailList *certificateList);

/**
 * @brief Destroy certificate credential details.
 * @param certificate Pointer to the certificate credential details to be destroyed.
 * @since 22
 */
void OH_CertManager_FreeCredential(OH_CM_Credential *certificate);

/**
 * @brief Queries the certificate credential list of the USB key based on ukeyProvider. After the call is complete, call
 * OH_CertManager_FreeUkeyCertificate to release the certificateList memory.
 *
 * @permission ohos.permission.ACCESS_CERT_MANAGER
 * @param ukeyProvider [in] USB key vendor name.
 * @param ukeyInfo [in] USB key certificate credential attribute information.
 * @param certificateList [out] Indicates the obtained USB key certificate credential list.
 * @return Certificate management error code. For details about the error code definition, see
 *     {@link OH_CM_ErrorCode}.<ul>
 *     <li>{@link OH_CM_SUCCESS}: Operation succeeded. </li>
 *     <li>{@link OH_CM_HAS_NO_PERMISSION}: Failed to verify the permission. </li>
 *     <li>{@link OH_CM_CAPABILITY_NOT_SUPPORTED}: The device does not support this function. </li>
 *     <li>{@link OH_CM_INNER_FAILURE}: Internal error. Possible causes:
 *     <br>1. The IPC communication fails.
 *     <br>2. Memory operation error.
 *     <br>3. File operation error. </li>
 *     <li>{@link OH_CM_ACCESS_UKEY_SERVICE_FAILED}: Failed to access the USB key certificate credentials. </li>
 *     <li>{@link OH_CM_PARAMETER_VALIDATION_FAILED}: Input parameter validation failed. Possible causes:
 *     <br>1. The parameter format is incorrect.
 *     <br>2. The parameter range is invalid. </li>
 *     </ul>
 * @since 26.1.0
 */
int32_t OH_CertManager_GetUkeyCertificateList(const OH_CM_Blob *ukeyProvider,
    const OH_CM_UkeyInfo *ukeyInfo, OH_CM_CredentialDetailList *certificateList);

/**
 * @brief Import the certificate to the USB key device.
 *
 * @permission ohos.permission.ACCESS_CERT_MANAGER
 * @param keyUri [in] Unique identifier of the USB key certificate (character string format).
 * @param cert [in] Certificate file to be imported.
 * @param ukeyInfo [in] USB key certificate credential attribute information.
 * @return Certificate management error code. For details about the error code definition, see
 *     {@link OH_CM_ErrorCode}.<ul>
 *     <li>{@link OH_CM_SUCCESS}: Operation succeeded. </li>
 *     <li>{@link OH_CM_HAS_NO_PERMISSION}: Failed to verify the permission. </li>
 *     <li>{@link OH_CM_CAPABILITY_NOT_SUPPORTED}: The device does not support this function. </li>
 *     <li>{@link OH_CM_INNER_FAILURE}: Internal error. Possible causes:
 *     <br>1. The IPC communication fails.
 *     <br>2. Memory operation error.
 *     <br>3. File operation error. </li>
 *     <li>{@link OH_CM_NOT_FOUND}: The certificate credential specified by keyUri does not exist. </li>
 *     <li>{@link OH_CM_ACCESS_UKEY_SERVICE_FAILED}: Failed to access the USB key certificate credentials. </li>
 *     <li>{@link OH_CM_PARAMETER_VALIDATION_FAILED}: Input parameter validation failed. Possible causes:
 *     <br>1. The parameter format is incorrect.
 *     <br>2. The parameter range is invalid. </li>
 *     </ul>
 * @since 26.1.0
 */
int32_t OH_CertManager_ImportUkeyCert(const OH_CM_Blob *keyUri,
    const OH_CM_Blob *cert, const OH_CM_UkeyInfo *ukeyInfo);

#ifdef __cplusplus
}
#endif

/** @} */
#endif /* CM_NATIVE_API_H */
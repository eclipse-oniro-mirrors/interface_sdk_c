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
 * @brief Declares the APIs for querying the list and details of different types of certificates and credentials, and
 * importing USB key certificates.
 * 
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
 * @brief Obtains details about a USB Key certificate credential based on the key URI.
 *
 * @permission ohos.permission.ACCESS_CERT_MANAGER
 * @param keyUri Pointer to the URI that stores the USB key certificate credentials, in string format.
 * @param ukeyInfo Pointer to the property information of the USB key certificate credential.
 * @param certificateList Pointer to the USB key certificate credential detail list obtained.
 * @return <ul>
 *     <li>{@link OH_CM_ErrorCode} : </li>
 *     <li>**OH_CM_SUCCESS = 0** if the operation is successful. </li>
 *     <li>**OH_CM_HAS_NO_PERMISSION = 201** if permission verification failed. </li>
 *     <li>**OH_CM_CAPABILITY_NOT_SUPPORTED = 801** if the device is not supported. </li>
 *     <li>**OH_CM_PARAMETER_VALIDATION_FAILED = 17500011** if input parameter verification failed. Possible causes:
 *     1. The parameter format is incorrect.
 *     2. The parameter value range is invalid. </li>
 *     <li>**OH_CM_INNER_FAILURE = 17500001** if an internal error occurred. Possible causes:
 *     1. IPC failed.
 *     2. An error occurs during memory manipulation.
 *     3. The file operation is incorrect. </li>
 *     <li>**OH_CM_NOT_FOUND = 17500002** if the certificate does not exist. </li>
 *     <li>**OH_CM_ACCESS_UKEY_SERVICE_FAILED = 17500010** if the USB certificate credential fails to be accessed. </li>
 *     </ul>
 * @release OH_CertManager_FreeUkeyCertificate {certificateList}
 * @since 22
 */
int32_t OH_CertManager_GetUkeyCertificate(const OH_CM_Blob *keyUri,
    const OH_CM_UkeyInfo *ukeyInfo, OH_CM_CredentialDetailList *certificateList);

/**
 * @brief Obtains the details of a private certificate credential of a specific application.
 * 
 * @permission ohos.permission.ACCESS_CERT_MANAGER
 * @param keyUri Pointer to the URI that stores the application's private certificate credentials, in string format.
 * @param certificate Pointer to the details of the application's private credentials obtained.
 * @return <ul>
 *     <li>{@link OH_CM_ErrorCode} : </li>
 *     <li>**OH_CM_SUCCESS = 0** if the operation is successful. </li>
 *     <li>**OH_CM_HAS_NO_PERMISSION = 201** if permission verification failed. </li>
 *     <li>**OH_CM_PARAMETER_VALIDATION_FAILED = 17500011** if input parameter verification failed. Possible causes:
 *     1. The parameter format is incorrect.
 *     2. The parameter value range is invalid. </li>
 *     <li>**OH_CM_INNER_FAILURE = 17500001** if an internal error occurred. Possible causes:
 *     1. IPC failed.
 *     2. An error occurs during memory manipulation.
 *     3. The file operation is incorrect. </li>
 *     <li>**OH_CM_NOT_FOUND = 17500002** if the certificate does not exist. </li>
 *     </ul>
 * @release OH_CertManager_FreeCredential {certificate}
 * @since 22
 */
int32_t OH_CertManager_GetPrivateCertificate(const OH_CM_Blob *keyUri, OH_CM_Credential *certificate);

/**
 * @brief Obtains the details of a public certificate credential of a specific user.
 *
 * @permission ohos.permission.ACCESS_CERT_MANAGER
 * @param keyUri Pointer to the URI that stores the user's public certificate credentials, in string format.
 * @param certificate Pointer to the details of the user's public certificate credential obtained.
 * @return <ul>
 *     <li>{@link OH_CM_ErrorCode} : </li>
 *     <li>**OH_CM_SUCCESS = 0** if the operation is successful. </li>
 *     <li>**OH_CM_HAS_NO_PERMISSION = 201** if permission verification failed. </li>
 *     <li>**OH_CM_PARAMETER_VALIDATION_FAILED = 17500011** if input parameter verification failed. Possible causes:
 *     1. The parameter format is incorrect.
 *     2. The parameter value range is invalid. </li>
 *     <li>**OH_CM_INNER_FAILURE = 17500001** if an internal error occurred. Possible causes:
 *     1. IPC failed.
 *     2. An error occurs during memory manipulation.
 *     3. The file operation is incorrect. </li>
 *     <li>**OH_CM_NOT_FOUND = 17500002** if the certificate does not exist. </li>
 *     <li>**OH_CM_NO_AUTHORIZATION = 17500005** if the application is not authorized. </li>
 *     </ul>
 * @release OH_CertManager_FreeCredential {certificate}
 * @since 22
 */
int32_t OH_CertManager_GetPublicCertificate(const OH_CM_Blob *keyUri, OH_CM_Credential *certificate);

/**
 * @brief Destroys the certificate credential detail list.
 * 
 * @param certificateList Pointer to the certificate credential detail list to be destroyed.
 * @since 22
 */
void OH_CertManager_FreeUkeyCertificate(OH_CM_CredentialDetailList *certificateList);

/**
 * @brief Describes details about destroying a certificate credential.
 * 
 * @param certificate Pointer to the certificate credential details to be destroyed.
 * @since 22
 */
void OH_CertManager_FreeCredential(OH_CM_Credential *certificate);

/**
 * @brief Obtains the USB key certificate credential list based on the USB key provider.
 *
 * @permission ohos.permission.ACCESS_CERT_MANAGER
 * @param ukeyProvider [in] USB key provider name.
 * @param ukeyInfo [in] Pointer to the property information of the USB key certificate credential.
 * @param certificateList [out] Pointer to the USB key certificate credential detail list obtained.
 * @return Certificate management error codes. For details about the error codes, see {@link OH_CM_ErrorCode}. <ul>
 *     <li>{@link OH_CM_SUCCESS} if the operation is successful. </li>
 *     <li>{@link OH_CM_HAS_NO_PERMISSION} if permission verification failed. </li>
 *     <li>{@link OH_CM_CAPABILITY_NOT_SUPPORTED} if the device is not supported. </li>
 *     <li>{@link OH_CM_INNER_FAILURE} if an internal error occurred. Possible causes:
 *     <br>1. IPC failed.
 *     <br>2. An error occurs during memory manipulation.
 *     <br>3. The file operation is incorrect. </li>
 *     <li>{@link OH_CM_ACCESS_UKEY_SERVICE_FAILED} if the USB certificate credential fails to be accessed. </li>
 *     <li>{@link OH_CM_PARAMETER_VALIDATION_FAILED} if input parameter verification failed. Possible causes:
 *     <br>1. The parameter format is incorrect.
 *     <br>2. The parameter value range is invalid. </li>
 *     </ul>
 * @release OH_CertManager_FreeUkeyCertificate {certificateList}
 * @since 26.1.0
 */
int32_t OH_CertManager_GetUkeyCertificateList(const OH_CM_Blob *ukeyProvider,
    const OH_CM_UkeyInfo *ukeyInfo, OH_CM_CredentialDetailList *certificateList);

/**
 * @brief Imports a certificate to the USB key.
 *
 * @permission ohos.permission.ACCESS_CERT_MANAGER
 * @param keyUri [in] Pointer to the URI that stores the USB key certificate credentials, in string format.
 * @param cert [in] Pointer to the certificate file to be imported.
 * @param ukeyInfo [in] Pointer to the property information of the USB key certificate credential.
 * @return Certificate management error codes. For details about the error codes, see {@link OH_CM_ErrorCode}. <ul>
 *     <li>{@link OH_CM_SUCCESS} if the operation is successful. </li>
 *     <li>{@link OH_CM_HAS_NO_PERMISSION} if permission verification failed. </li>
 *     <li>{@link OH_CM_CAPABILITY_NOT_SUPPORTED} if the device is not supported. </li>
 *     <li>{@link OH_CM_INNER_FAILURE} if an internal error occurred. Possible causes:
 *     <br>1. IPC failed.
 *     <br>2. An error occurs during memory manipulation.
 *     <br>3. The file operation is incorrect. </li>
 *     <li>{@link OH_CM_NOT_FOUND} if the certificate credential specified by **keyUri** does not exist. </li>
 *     <li>{@link OH_CM_ACCESS_UKEY_SERVICE_FAILED} if the USB certificate credential fails to be accessed. </li>
 *     <li>{@link OH_CM_PARAMETER_VALIDATION_FAILED} if input parameter verification failed. Possible causes:
 *     <br>1. The parameter format is incorrect.
 *     <br>2. The parameter value range is invalid. </li>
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
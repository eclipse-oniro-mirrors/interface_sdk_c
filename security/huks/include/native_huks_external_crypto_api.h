/*
 * Copyright (c) 2022-2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * @addtogroup HuksExternalCryptoApi
 * @{
 *
 * @brief 通用密钥库（HUKS）针对外部密钥管理扩展的能力，包括提供者管理、UKey PIN码管理及其它对应用提供的操作接口。
 *
 * @since 22
 */

/**
 * @file native_huks_external_crypto_api.h
 *
 * @brief Declares the HUKS APIs for external key management extensions.
 *
 * @syscap SystemCapability.Security.Huks.CryptoExtension
 * @include <huks/native_huks_external_crypto_api.h>
 * @library libhuks_external_crypto.z.so
 * @kit UniversalKeystoreKit
 * @since 22
 */

#ifndef NATIVE_HUKS_EXTERNAL_CRYPTO_API_H
#define NATIVE_HUKS_EXTERNAL_CRYPTO_API_H

#include "native_huks_external_crypto_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Registers an external key management extension provider.
 *
 * @permission ohos.permission.CRYPTO_EXTENSION_REGISTER
 * @param providerName [in] Pointer to the provider name. The value cannot be null.
 * @param paramSet [in] Pointer to the registration parameters. The value cannot be null.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: Operation successful. </li>
 *     <li>OH_HUKS_ERR_CODE_PERMISSION_FAIL 201: Permission verification fails. Apply for the required permission first.
 *     </li>
 *     <li>OH_HUKS_ERR_CODE_NOT_SUPPORTED_API 801: The API is not supported. </li>
 *     <li>OH_HUKS_ERR_CODE_MISSING_CRYPTO_ALG_ARGUMENT 12000002: Failed to obtain the provider parameters. </li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005: IPC communication failed. </li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014: Insufficient memory. </li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018: Invalid **providerName** or **paramSet**. </li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_EXISTS 12000019: The provider has been registered. </li>
 *     <li>OH_HUKS_ERR_CODE_EXTERNAL_MODULE 12000020: An error occurs in the dependent module. </li>
 *     <li>OH_HUKS_ERR_CODE_EXCEED_LIMIT 12000025: The number of providers exceeds the upper limit. </li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_RegisterProvider(
    const struct OH_Huks_Blob *providerName, const OH_Huks_ExternalCryptoParamSet *paramSet);

/**
 * @brief Unregisters an external key management extension provider.
 *
 * @permission ohos.permission.CRYPTO_EXTENSION_REGISTER
 * @param providerName [in] Pointer to the provider name. The value cannot be null.
 * @param paramSet [in] Pointer to the unregistration parameters. The value cannot be null.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: Operation successful. </li>
 *     <li>OH_HUKS_ERR_CODE_PERMISSION_FAIL 201: Permission verification fails. Apply for the required permission first.
 *     </li>
 *     <li>OH_HUKS_ERR_CODE_NOT_SUPPORTED_API 801: The API is not supported. </li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005: IPC communication failed. </li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011: The specified provider is not found. </li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012: An internal system error occurs. The key management extension
 *     module is not loaded. </li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014: Insufficient memory. </li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018: Invalid **providerName**. </li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_UnregisterProvider(
    const struct OH_Huks_Blob *providerName, const OH_Huks_ExternalCryptoParamSet *paramSet);

/**
 * @brief Opens a resource based on the specified resource ID.
 * <br>Note: The opened resource must be closed using {@link OH_Huks_CloseResource}.
 *
 * @param resourceId [in] Pointer to the resource ID of the specified provider. The value cannot be null.
 * @param paramSet [in] Pointer to the handle operation parameters. The value cannot be null.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: Operation successful. </li>
 *     <li>OH_HUKS_ERR_CODE_NOT_SUPPORTED_API 801: The API is not supported. </li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005: IPC communication failed. </li>
 *     <li>OH_HUKS_ERR_CODE_CRYPTO_FAIL 12000006: The UKey driver reports an error. </li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011: The cached resource handle is not found. Open the resource based on
 *     the resource ID first. </li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012: An internal system error occurs. The processing function is not
 *     found. </li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014: Insufficient memory. </li>
 *     <li>OH_HUKS_ERR_CODE_KEY_ALREADY_EXIST 12000017: The resource is already open. </li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018: Invalid **resourceId** or **paramSet**. </li>
 *     <li>OH_HUKS_ERR_CODE_EXTERNAL_MODULE 12000020: Provider execution fails. </li>
 *     <li>OH_HUKS_ERR_CODE_BUSY 12000024: The provider or UKey is busy. </li>
 *     <li>OH_HUKS_ERR_CODE_EXCEED_LIMIT 12000025: The number of opened resources exceeds the limit. </li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_OpenResource(
    const struct OH_Huks_Blob *resourceId, const OH_Huks_ExternalCryptoParamSet *paramSet);

/**
 * @brief Closes a resource based on the specified resource ID.
 *
 * @param resourceId [in] Pointer to the resource ID of the specified provider. The value cannot be null.
 * @param paramSet [in] Pointer to the handle operation parameters. The value cannot be null.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: Operation successful. </li>
 *     <li>OH_HUKS_ERR_CODE_NOT_SUPPORTED_API 801: The API is not supported. </li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005: IPC communication failed. </li>
 *     <li>OH_HUKS_ERR_CODE_CRYPTO_FAIL 12000006: The UKey driver reports an error. </li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012: An internal system error occurs. The processing function is not
 *     found. </li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014: Insufficient memory. </li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018: Invalid **resourceId** or **paramSet**. </li>
 *     <li>OH_HUKS_ERR_CODE_EXTERNAL_MODULE 12000020: Provider execution fails. </li>
 *     <li>OH_HUKS_ERR_CODE_BUSY 12000024: The provider or UKey is busy. </li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_CloseResource(
    const struct OH_Huks_Blob *resourceId, const OH_Huks_ExternalCryptoParamSet *paramSet);

/**
 * @brief Obtains the PIN authorization state of the specified UKey resource ID.
 *
 * @param resourceId [in] Pointer to the resource ID of the specified provider. The value cannot be null.
 * @param paramSet [in] Pointer to the PIN authorization parameters. The value cannot be null.
 * @param authState [out] Pointer to whether a specified index is authorized. The value cannot be null.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: Operation successful. </li>
 *     <li>OH_HUKS_ERR_CODE_NOT_SUPPORTED_API 801: The API is not supported. </li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005: IPC communication failed. </li>
 *     <li>OH_HUKS_ERR_CODE_CRYPTO_FAIL 12000006: The UKey driver reports an error. </li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011: The specified resource ID is invalid. </li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012: An internal system error occurs. The processing function is not
 *     found. </li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014: Insufficient memory. </li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018: Invalid **resourceId** or **paramSet**. </li>
 *     <li>OH_HUKS_ERR_CODE_EXTERNAL_MODULE 12000020: Provider execution fails. </li>
 *     <li>OH_HUKS_ERR_CODE_BUSY 12000024: The provider or UKey is busy. </li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_GetUkeyPinAuthState(
    const struct OH_Huks_Blob *resourceId, const OH_Huks_ExternalCryptoParamSet *paramSet,
    OH_Huks_ExternalPinAuthState *authState);

/**
 * @brief Obtains the property information of the external key management capability extension provider.
 *
 * @param resourceId [in] Pointer to the resource ID of the specified provider. The value cannot be null.
 * @param propertyId [in] Pointer to the name of the property function defined by GMT 0016-2023. The value cannot be
 *     null.
 * @param paramSetIn [in] Pointer to the input operation parameters. The value cannot be null.
 * @param paramSetOut [out] Double pointer to the output parameters, which must contain the
 *     **OH_HUKS_EXT_CRYPTO_TAG_EXTRA_DATA** parameter. The value cannot be null.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: Operation successful. </li>
 *     <li>OH_HUKS_ERR_CODE_NOT_SUPPORTED_API 801: The API is not supported. </li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005: IPC communication failed. </li>
 *     <li>OH_HUKS_ERR_CODE_CRYPTO_FAIL 12000006: Driver error. </li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011: The specified handle in the cache is not found. </li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012: An internal system error occurs. The processing function is not
 *     found. </li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014: Insufficient memory. </li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018: The **resourceId**, **propertyId**, **paramSetIn**, or
 *     **paramSetOut** parameter is invalid. </li>
 *     <li>OH_HUKS_ERR_CODE_EXTERNAL_MODULE 12000020: The provider or Ukey internal execution failed. </li>
 *     <li>OH_HUKS_ERR_CODE_PIN_LOCKED 12000021: The PIN is locked. </li>
 *     <li>OH_HUKS_ERR_CODE_PIN_NO_AUTH 12000023: The PIN authentication failed. </li>
 *     <li>OH_HUKS_ERR_CODE_BUSY 12000024: The resources in the provider or Ukey are being used. </li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_GetProperty(const struct OH_Huks_Blob *resourceId,
    const struct OH_Huks_Blob *propertyId, const OH_Huks_ExternalCryptoParamSet *paramSetIn,
    OH_Huks_ExternalCryptoParamSet **paramSetOut);

/**
 * @brief Initializes a parameter set.
 *
 * @param paramSet [out] Double pointer to the parameter set to initialize. The value cannot be null.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: Operation successful. </li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014: Insufficient memory. </li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018: Invalid **paramSet**. </li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_InitExternalCryptoParamSet(OH_Huks_ExternalCryptoParamSet **paramSet);

/**
 * @brief Adds parameters to a parameter set.
 *
 * @param paramSet [in,out] Pointer to the parameter set to which parameters are to be added. The value cannot be null.
 * @param params [in] Pointer to the parameter array to be added. The value cannot be null.
 * @param paramCnt [in] Number of parameters to be added.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: Operation successful. </li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018: **params** is **NULL** or **paramSet** is invalid. </li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_AddExternalCryptoParams(OH_Huks_ExternalCryptoParamSet *paramSet,
    const OH_Huks_ExternalCryptoParam *params, uint32_t paramCnt);

/**
 * @brief Builds a parameter set.
 *
 * @param paramSet [in,out] Double pointer to the parameter set to build. The value cannot be null.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: Operation successful. </li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018: Invalid **paramSet**. </li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014: Insufficient memory. </li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_BuildExternalCryptoParamSet(OH_Huks_ExternalCryptoParamSet **paramSet);

/**
 * @brief Destroys a parameter set and releases related memory.
 *
 * @param paramSet [in,out] Double pointer to the parameter set to destroy. If this parameter is null, no operation
 *     is performed.
 * @since 22
 */
void OH_Huks_FreeExternalCryptoParamSet(OH_Huks_ExternalCryptoParamSet **paramSet);

/**
 * @brief Obtains a specified parameter from a parameter set.
 *
 * @param paramSet [in] Pointer to the target parameter set. The value cannot be null.
 * @param tag [in] Tag of the parameter to obtain.
 * @param param [out] Double pointer to the obtained parameter. The value cannot be null.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: Operation successful. </li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018: The **paramSet** or **param** is invalid, or the parameter does
 *     not exist in the set. </li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_GetExternalCryptoParam(OH_Huks_ExternalCryptoParamSet *paramSet,
    const uint32_t tag, OH_Huks_ExternalCryptoParam **param);
#ifdef __cplusplus
}
#endif

/** @} */
#endif /* NATIVE_HUKS_EXTERNAL_CRYPTO_API_H */
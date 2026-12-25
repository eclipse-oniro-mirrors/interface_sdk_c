/*
 * Copyright (c) 2025-2026 Huawei Device Co., Ltd.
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
 * @addtogroup CryptoMacApi
 * @{
 * @brief Describes the message authentication code (MAC) APIs provided by OpenHarmony.
 * @since 20
 */

/**
 * @file crypto_mac.h
 * @brief Defines the message authentication code (MAC) APIs.
 * @syscap SystemCapability.Security.CryptoFramework
 * @include <CryptoArchitectureKit/crypto_mac.h>
 * @library libohcrypto.so
 * @kit CryptoArchitectureKit
 * @since 20
 */

#ifndef CRYPTO_MAC_H
#define CRYPTO_MAC_H

#include "crypto_common.h"
#include "crypto_sym_key.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Defines a struct for a MAC, which indicates the MAC context.
 * @since 20
 */
typedef struct OH_CryptoMac OH_CryptoMac;

/**
 * @brief Defines the parameter type for the MAC algorithm.
 * @since 20
 */
typedef enum {
    /**
     * @brief Algorithm name of the message digest function for HMAC, set via {@link OH_CryptoMac_SetParam}.
     * Values: "SHA1", "SHA224", "SHA256", "SHA384", "SHA512", "SM3", "MD5".
     * "SHA3-256", "SHA3-384", "SHA3-512" are supported since API version 26.0.0.
     * @since 20
     */
    CRYPTO_MAC_DIGEST_NAME_STR = 0,

    /**
     * @brief Algorithm name of the symmetric cipher function for CMAC, set via
     * {@link OH_CryptoMac_SetParam}.
     * Values: "AES128", "AES256".
     * @since 20
     */
    CRYPTO_MAC_CIPHER_NAME_STR = 1,
} CryptoMac_ParamType;

/**
 * @brief Creates a MAC context based on the given algorithm name.
 * @param algoName [in] MAC algorithm name. Cannot be NULL. Supports "HMAC" and "CMAC".
 * @param ctx [out] Pointer to the MAC context pointer. ctx cannot be NULL, *ctx must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if algoName or ctx is NULL,
 *     algoName is not "HMAC" or "CMAC".</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory operation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @release CryptoArchitectureKit/crypto_mac.h/OH_CryptoMac_Destroy {ctx}
 * @see OH_CryptoMac_SetParam
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoMac_Create(const char *algoName, OH_CryptoMac **ctx);

/**
 * @brief Sets parameters of a MAC context.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same OH_CryptoMac
 * context. This API must be called at least once after OH_CryptoMac_Create and before the first OH_CryptoMac_Init,
 * and can be called multiple times within this window. Do not call this API after the first OH_CryptoMac_Init.
 * Different OH_CryptoMac contexts may be used concurrently.
 * @param ctx [in] MAC context. Cannot be NULL.
 * @param type [in] MAC parameter type.
 * @param value [in] Parameter value. This function performs a deep copy of the data in value. The
 *     caller can release value immediately after the function returns. Cannot be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if ctx, value, or
 *     value->data is NULL, type is not valid for the MAC algorithm,
 *     or the digest/cipher algorithm name is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation for param copy fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @see OH_CryptoMac_Init
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoMac_SetParam(OH_CryptoMac *ctx, CryptoMac_ParamType type, const Crypto_DataBlob *value);

/**
 * @brief Initializes the MAC context using a symmetric key.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same OH_CryptoMac
 * context. Call order: first call OH_CryptoMac_Create to create a MAC context, then call OH_CryptoMac_SetParam to set
 * MAC parameters (1 or more times). After that, perform the following sequence: call OH_CryptoMac_Init to initialize
 * the MAC context (once), call OH_CryptoMac_Update to update MAC data (0 or more times), and call OH_CryptoMac_Final
 * to finalize the MAC operation (once). This sequence can be repeated after OH_CryptoMac_Final to start a new MAC
 * operation. Finally, call OH_CryptoMac_Destroy to destroy the MAC context (once). Different OH_CryptoMac contexts
 * may be used concurrently, provided they do not share key objects.
 * @param ctx [in] MAC context. Cannot be NULL.
 * @param key [in] Symmetric key. Cannot be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if ctx or key is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory operation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if MAC initialization fails.
 *     Possible causes: The key length does not meet the algorithm requirement. For example,
 *     AES-128 used by CMAC requires a 16-byte key.</li>
 *     </ul>
 * @concurrency unsafe
 * @see OH_CryptoMac_Update
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoMac_Init(OH_CryptoMac *ctx, const OH_CryptoSymKey *key);

/**
 * @brief Updates the MAC data.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same OH_CryptoMac
 * context. Call order: first call OH_CryptoMac_Create to create a MAC context, then call OH_CryptoMac_SetParam to set
 * MAC parameters (1 or more times). After that, perform the following sequence: call OH_CryptoMac_Init to initialize
 * the MAC context (once), call OH_CryptoMac_Update to update MAC data (0 or more times), and call OH_CryptoMac_Final
 * to finalize the MAC operation (once). This sequence can be repeated after OH_CryptoMac_Final to start a new MAC
 * operation. Finally, call OH_CryptoMac_Destroy to destroy the MAC context (once). Different OH_CryptoMac contexts
 * may be used concurrently, provided they do not share key objects.
 * @param ctx [in] MAC context. Cannot be NULL.
 * @param in [in] Data to update. Cannot be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if ctx or in is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory operation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if MAC update fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @see OH_CryptoMac_Final
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoMac_Update(OH_CryptoMac *ctx, const Crypto_DataBlob *in);

/**
 * @brief Finalizes the MAC operation.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same OH_CryptoMac
 * context. Call order: first call OH_CryptoMac_Create to create a MAC context, then call OH_CryptoMac_SetParam to set
 * MAC parameters (1 or more times). After that, perform the following sequence: call OH_CryptoMac_Init to initialize
 * the MAC context (once), call OH_CryptoMac_Update to update MAC data (0 or more times), and call OH_CryptoMac_Final
 * to finalize the MAC operation (once). This sequence can be repeated after OH_CryptoMac_Final to start a new MAC
 * operation. Finally, call OH_CryptoMac_Destroy to destroy the MAC context (once). Different OH_CryptoMac contexts
 * may be used concurrently, provided they do not share key objects.
 * @param ctx [in] MAC context. Cannot be NULL.
 * @param out [out] Pointer to the Crypto_DataBlob structure for storing the MAC result. Cannot be NULL.
 *     Initialize out to {0} before calling. Do not pre-allocate out->data.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if ctx or out is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory operation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if MAC final fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_common.h/OH_Crypto_FreeDataBlob {out}
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoMac_Final(OH_CryptoMac *ctx, Crypto_DataBlob *out);

/**
 * @brief Obtains the length of the MAC result.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same OH_CryptoMac
 * context. This API can only be called after OH_CryptoMac_SetParam and before OH_CryptoMac_Destroy. This API can
 * be called 0 or more times while the context is valid. Different OH_CryptoMac contexts may be used concurrently.
 * @param ctx [in] MAC context. Cannot be NULL.
 * @param length [out] Pointer to a uint32_t variable that receives the MAC result length, in bytes.
 *     Cannot be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if ctx or length is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory operation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoMac_GetLength(OH_CryptoMac *ctx, uint32_t *length);

/**
 * @brief Destroys the MAC context.
 * This API is not concurrency-safe for the same context. Call this API to release the context when it is no
 * longer needed. This API can be called only once. After this call, the context is destroyed and must not be used
 * again.
 * @param ctx [in] MAC context.
 * @concurrency unsafe
 * @since 20
 */
void OH_CryptoMac_Destroy(OH_CryptoMac *ctx);

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_MAC_H */
/** @} */

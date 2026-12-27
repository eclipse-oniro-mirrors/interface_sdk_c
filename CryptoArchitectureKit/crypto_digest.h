/*
 * Copyright (c) 2024-2026 Huawei Device Co., Ltd.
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
 * @addtogroup CryptoDigestApi
 * @{
 * @brief Describes the APIs provided by OpenHarmony for message digest (MD) algorithms.
 * @since 12
 */

/**
 * @file crypto_digest.h
 * @brief Defines APIs for MD algorithms.
 * @syscap SystemCapability.Security.CryptoFramework
 * @include <CryptoArchitectureKit/crypto_digest.h>
 * @library libohcrypto.so
 * @kit CryptoArchitectureKit
 * @since 12
 */

#ifndef CRYPTO_DIGEST_H
#define CRYPTO_DIGEST_H

#include "crypto_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Defines a struct, which indicates the digest context.
 * @since 12
 */
typedef struct OH_CryptoDigest OH_CryptoDigest;

/**
 * @brief Creates a digest context based on the given algorithm name.
 * @param algoName [in] Digest algorithm name. Cannot be NULL. Values:
 *     - "SHA1", "SHA224", "SHA256", "SHA384", "SHA512", "MD5", "SM3" supported since API version 12.
 *     - "SHA3-256", "SHA3-384", "SHA3-512" supported since API version 22.
 * @param ctx [out] A pointer to the digest context. ctx cannot be NULL, *ctx must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_INVALID_PARAMS} if ctx is NULL, algoName is NULL,
 *     algoName is not a supported digest algorithm name.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if the digest operation fails.</li>
 *     </ul>
 * @release CryptoArchitectureKit/crypto_digest.h/OH_DigestCrypto_Destroy {ctx}
 * @see OH_CryptoDigest_Update
 * @since 12
 */
OH_Crypto_ErrCode OH_CryptoDigest_Create(const char *algoName, OH_CryptoDigest **ctx);

/**
 * @brief Updates the digest data.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same
 * OH_CryptoDigest context. Call order: first call OH_CryptoDigest_Create to create a digest context, then call
 * OH_CryptoDigest_Update to update the digest data (0 or more times), then call OH_CryptoDigest_Final to finalize the
 * digest operation (once), and finally call OH_DigestCrypto_Destroy to destroy the digest context (once). Different
 * OH_CryptoDigest contexts may be used concurrently.
 * @param ctx [in] Digest context. Cannot be NULL.
 * @param in [in] The data whose digest is to be calculated. The value cannot be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_INVALID_PARAMS} if ctx or in is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory operation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if the digest update fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @see OH_CryptoDigest_Final
 * @since 12
 */
OH_Crypto_ErrCode OH_CryptoDigest_Update(OH_CryptoDigest *ctx, Crypto_DataBlob *in);

/**
 * @brief Finalizes the digest operation and outputs the digest result.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same
 * OH_CryptoDigest context. Call order: first call OH_CryptoDigest_Create to create a digest context, then call
 * OH_CryptoDigest_Update to update the digest data (0 or more times), then call OH_CryptoDigest_Final to finalize the
 * digest operation (once), and finally call OH_DigestCrypto_Destroy to destroy the digest context (once). Different
 * OH_CryptoDigest contexts may be used concurrently.
 * @param ctx [in] Digest context. Cannot be NULL.
 * @param out [out] A pointer to the **Crypto_DataBlob** struct used to store the digest result. The value
 *     cannot be NULL. Before calling this method, initialize the structure pointed to by **out** to {0}.
 *     Do not pre-allocate out->data.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_INVALID_PARAMS} if ctx or out is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory operation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if the digest final operation fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_common.h/OH_Crypto_FreeDataBlob {out}
 * @since 12
 */
OH_Crypto_ErrCode OH_CryptoDigest_Final(OH_CryptoDigest *ctx, Crypto_DataBlob *out);

/**
 * @brief Obtains the length of the digest result.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same
 * OH_CryptoDigest context. This API can only be called after OH_CryptoDigest_Create and before
 * OH_DigestCrypto_Destroy. This API can be called 0 or more times while the context is valid. Different
 * OH_CryptoDigest contexts may be used concurrently.
 * @param ctx [in] Digest context. Cannot be NULL.
 * @return Length of the digest result, in bytes. Returns **401** if the input parameter **ctx** is NULL;
 *     returns **0** in other failure scenarios.
 * @concurrency unsafe
 * @since 12
 */
uint32_t OH_CryptoDigest_GetLength(OH_CryptoDigest *ctx);

/**
 * @brief Obtains the name of the algorithm used for generating the digest context.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same
 * OH_CryptoDigest context. This API can only be called after OH_CryptoDigest_Create and before
 * OH_DigestCrypto_Destroy. This API can be called 0 or more times while the context is valid. Different
 * OH_CryptoDigest contexts may be used concurrently.
 * @param ctx [in] Digest context. Cannot be NULL.
 * @return Name of the digest algorithm, which does not need to be released by the caller. This value cannot
 *     be used after the context is destroyed.
 * @concurrency unsafe
 * @since 12
 */
const char *OH_CryptoDigest_GetAlgoName(OH_CryptoDigest *ctx);

/**
 * @brief Destroys the digest context.
 * This API is not concurrency-safe for the same context. Call this API to release the context when it is no
 * longer needed. This API can be called only once. After this call, the context is destroyed and must not be used
 * again.
 * @param ctx [in] Digest context.
 * @concurrency unsafe
 * @since 12
 */
void OH_DigestCrypto_Destroy(OH_CryptoDigest *ctx);

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_DIGEST_H */
/** @} */

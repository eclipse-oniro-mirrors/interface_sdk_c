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
 * @addtogroup CryptoRandApi
 * @{
 * @brief Describes the APIs provided by OpenHarmony for random number generation.
 * @since 20
 */

/**
 * @file crypto_rand.h
 * @brief Defines APIs for a random number generator.
 * @syscap SystemCapability.Security.CryptoFramework
 * @include <CryptoArchitectureKit/crypto_rand.h>
 * @library libohcrypto.so
 * @kit CryptoArchitectureKit
 * @since 20
 */

#ifndef CRYPTO_RAND_H
#define CRYPTO_RAND_H

#include "crypto_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Defines a struct for a random number generator, which indicates the context of the random number generator.
 * @since 20
 */
typedef struct OH_CryptoRand OH_CryptoRand;

/**
 * @brief Creates a random number generator context.
 * @param ctx [out] A pointer to the random number generator context. ctx cannot be NULL, *ctx must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if ctx is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory operation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @release CryptoArchitectureKit/crypto_rand.h/OH_CryptoRand_Destroy {ctx}
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoRand_Create(OH_CryptoRand **ctx);

/**
 * @brief Generates random numbers.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same
 * OH_CryptoRand context. Call order: first call OH_CryptoRand_Create to create a random number generator context. Then
 * call OH_CryptoRand_SetSeed to set the seed, OH_CryptoRand_EnableHardwareEntropy to enable hardware entropy, and
 * OH_CryptoRand_GenerateRandom to generate random numbers in any order, 0 or more times each. Finally, call
 * OH_CryptoRand_Destroy to destroy the random number generator context (once). Different OH_CryptoRand contexts may be
 * used concurrently.
 * @param ctx [in] Random number generator context. Cannot be NULL.
 * @param len [in] Byte length of the random number.
 * @param out [out] A pointer to the **Crypto_DataBlob** struct used to store the random number. The value
 *     cannot be NULL. Before calling this method, initialize the structure pointed to by **out** to {0}.
 *     Do not pre-allocate out->data.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if ctx or out is NULL, or len is less than
 *     or equal to 0.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory operation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_common.h/OH_Crypto_FreeDataBlob {out}
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoRand_GenerateRandom(OH_CryptoRand *ctx, int len, Crypto_DataBlob *out);

/**
 * @brief Obtains the algorithm name of the random number generator.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same
 * OH_CryptoRand context. This API can only be called after OH_CryptoRand_Create and before OH_CryptoRand_Destroy.
 * This API can be called 0 or more times while the context is valid. Different OH_CryptoRand contexts may be
 * used concurrently.
 * @param ctx [in] Random number generator context. Cannot be NULL.
 * @return Name of the random number generator algorithm, which does not need to be released by the caller.
 *     This value cannot be used after the context is destroyed.
 * @concurrency unsafe
 * @since 20
 */
const char *OH_CryptoRand_GetAlgoName(OH_CryptoRand *ctx);

/**
 * @brief Sets the seed of a random number generator.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same
 * OH_CryptoRand context. This API can only be called after OH_CryptoRand_Create and before OH_CryptoRand_Destroy.
 * This API can be called 0 or more times. OH_CryptoRand_SetSeed modifies the shared process-wide default
 * random number generator used by software-entropy contexts, so random number generation in other
 * OH_CryptoRand contexts may be affected. For a context with hardware entropy enabled, subsequent
 * OH_CryptoRand_GenerateRandom calls use the hardware entropy source and are not affected by this seed.
 * Different OH_CryptoRand contexts may be used concurrently.
 * @param ctx [in] Random number generator context. Cannot be NULL.
 * @param seed [in] The seed data. This API does not retain the pointer in **seed**. The caller can release
 *     **seed** immediately after the API returns a result. The value cannot be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if ctx is NULL, or seed is invalid
 *     (seed is NULL, seed->data is NULL, seed->len is 0, or seed->len exceeds INT_MAX).</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory operation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoRand_SetSeed(OH_CryptoRand *ctx, Crypto_DataBlob *seed);

/**
 * @brief Enables hardware entropy source.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same
 * OH_CryptoRand context. This API can only be called after OH_CryptoRand_Create and before OH_CryptoRand_Destroy.
 * This setting affects subsequent OH_CryptoRand_GenerateRandom calls. This API can be called 0 or more times.
 * Different OH_CryptoRand contexts may be used concurrently.
 * @param ctx [in] Random number generator context. Cannot be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if ctx is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory operation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @since 21
 */
OH_Crypto_ErrCode OH_CryptoRand_EnableHardwareEntropy(OH_CryptoRand *ctx);

/**
 * @brief Destroys the random number generator context.
 * This API is not concurrency-safe for the same context. Call this API to release the context when it is no
 * longer needed. This API can be called only once. After this call, the context is destroyed and must not be used
 * again.
 * @param ctx [in] Random number generator context.
 * @concurrency unsafe
 * @since 20
 */
void OH_CryptoRand_Destroy(OH_CryptoRand *ctx);

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_RAND_H */
/** @} */

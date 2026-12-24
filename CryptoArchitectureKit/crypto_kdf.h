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
 * @addtogroup CryptoKdfApi
 * @{
 * @brief Describes the APIs provided by OpenHarmony for key derivation functions (KDFs).
 * @since 20
 */

/**
 * @file crypto_kdf.h
 * @brief Defines key derivation function (KDF) APIs.
 * @syscap SystemCapability.Security.CryptoFramework
 * @include <CryptoArchitectureKit/crypto_kdf.h>
 * @library libohcrypto.so
 * @kit CryptoArchitectureKit
 * @since 20
 */

#ifndef CRYPTO_KDF_H
#define CRYPTO_KDF_H

#include "crypto_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Defines a KDF struct, which indicates the KDF context.
 * @since 20
 */
typedef struct OH_CryptoKdf OH_CryptoKdf;

/**
 * @brief Defines a KDF parameter struct, which indicates the KDF parameters.
 * @since 20
 */
typedef struct OH_CryptoKdfParams OH_CryptoKdfParams;

/**
 * @brief Enumerates KDF parameter types.
 * @since 20
 */
typedef enum {
    /**
     * @brief Key or password of the KDF.
     * @since 20
     */
    CRYPTO_KDF_KEY_DATABLOB = 0,

    /**
     * @brief Salt value of the KDF.
     * @since 20
     */
    CRYPTO_KDF_SALT_DATABLOB = 1,

    /**
     * @brief Information of the KDF.
     * @since 20
     */
    CRYPTO_KDF_INFO_DATABLOB = 2,

    /**
     * @brief Iteration count of PBKDF2.
     * @since 20
     */
    CRYPTO_KDF_ITER_COUNT_INT = 3,

    /**
     * @brief Parameter **n** of the SCRYPT KDF.
     * @since 20
     */
    CRYPTO_KDF_SCRYPT_N_UINT64 = 4,

    /**
     * @brief Parameter **r** of the SCRYPT KDF.
     * @since 20
     */
    CRYPTO_KDF_SCRYPT_R_UINT64 = 5,

    /**
     * @brief Parameter **p** of the SCRYPT KDF.
     * @since 20
     */
    CRYPTO_KDF_SCRYPT_P_UINT64 = 6,

    /**
     * @brief Maximum memory parameter of the SCRYPT KDF.
     * @since 20
     */
    CRYPTO_KDF_SCRYPT_MAX_MEM_UINT64 = 7,
} CryptoKdf_ParamType;

/**
 * @brief Creates KDF parameters.
 * @param algoName [in] The KDF algorithm name. Cannot be NULL. Values:
 *     - "HKDF", "PBKDF2", "SCRYPT" supported since API version 20.
 *     - "X963KDF" supported since API version 22.
 * @param params [out] A pointer to the KDF parameter. params cannot be NULL, *params must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if algoName or params is NULL,
 *     algoName is not a supported KDF type.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @release CryptoArchitectureKit/crypto_kdf.h/OH_CryptoKdfParams_Destroy {params}
 * @see OH_CryptoKdfParams_SetParam
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoKdfParams_Create(const char *algoName, OH_CryptoKdfParams **params);

/**
 * @brief Sets KDF parameters.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoKdfParams object. This API can only be called after OH_CryptoKdfParams_Create and before
 * OH_CryptoKdfParams_Destroy. This API can be called 0 or more times while the params object is valid,
 * including between OH_CryptoKdf_Derive calls. Different OH_CryptoKdfParams objects may be used
 * concurrently.
 * @param params [in] KDF parameters. Cannot be NULL.
 * @param type [in] KDF parameter type.
 * @param value [in] KDF parameter value. This API performs a deep copy of the data in **value**. The
 *     caller can immediately release **value** after the API returns a result. Cannot be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if params or value is NULL,
 *     value->data is NULL, or type is not valid for the KDF algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation for param copy fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoKdfParams_SetParam(OH_CryptoKdfParams *params, CryptoKdf_ParamType type,
    Crypto_DataBlob *value);

/**
 * @brief Destroys KDF parameters.
 * This API is not concurrency-safe for the same object. Call this API to release the object when it is no longer
 * needed. This API can be called only once. After this call, the object is destroyed and must not be used again.
 * @param params [in] KDF parameters.
 * @concurrency unsafe
 * @since 20
 */
void OH_CryptoKdfParams_Destroy(OH_CryptoKdfParams *params);

/**
 * @brief Creates a KDF context based on the given algorithm name.
 * @param algoName [in] KDF algorithm name. Cannot be NULL. Format: "KDFType|DigestAlgorithm". Values:
 *     - "PBKDF2|SHA1", "PBKDF2|SHA224", "PBKDF2|SHA256", "PBKDF2|SHA384", "PBKDF2|SHA512",
 *     "PBKDF2|SM3" supported since API version 20.
 *     "PBKDF2|SHA3-256", "PBKDF2|SHA3-384", "PBKDF2|SHA3-512" supported since API version 26.0.0.
 *     - "HKDF|SHA1", "HKDF|SHA224", "HKDF|SHA256", "HKDF|SHA384", "HKDF|SHA512", "HKDF|SM3"
 *     supported since API version 20. HKDF supports an optional third parameter to specify the mode:
 *     "EXTRACT_AND_EXPAND" (default), "EXTRACT_ONLY", "EXPAND_ONLY", e.g. "HKDF|SHA256|EXTRACT_ONLY".
 *     "HKDF|SHA3-256", "HKDF|SHA3-384", "HKDF|SHA3-512" supported since API version 26.0.0.
 *     - "SCRYPT" supported since API version 20.
 *     - "X963KDF|SHA1", "X963KDF|SHA224", "X963KDF|SHA256", "X963KDF|SHA384", "X963KDF|SHA512"
 *     supported since API version 22.
 *     "X963KDF|SHA3-256", "X963KDF|SHA3-384", "X963KDF|SHA3-512" supported since API version 26.0.0.
 * @param ctx [out] Pointer to the KDF context pointer. ctx cannot be NULL, *ctx must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if algoName or ctx is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if the algorithm is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @release CryptoArchitectureKit/crypto_kdf.h/OH_CryptoKdf_Destroy {ctx}
 * @see OH_CryptoKdf_Derive
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoKdf_Create(const char *algoName, OH_CryptoKdf **ctx);

/**
 * @brief Derives a key.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same OH_CryptoKdf
 * context. Call order: first call OH_CryptoKdfParams_Create to create a KDF parameter object, then call
 * OH_CryptoKdfParams_SetParam to set KDF parameters (0 or more times), then call OH_CryptoKdf_Create to create a KDF
 * context, then call OH_CryptoKdf_Derive to derive a key (0 or more times), and finally call OH_CryptoKdf_Destroy to
 * destroy the KDF context (once). Calling OH_CryptoKdfParams_SetParam to set KDF parameters may also occur between two
 * OH_CryptoKdf_Derive calls, and OH_CryptoKdfParams_Destroy to destroy the KDF parameter object must be called after
 * the last OH_CryptoKdf_Derive call that uses **params**. Different OH_CryptoKdf contexts may be used concurrently,
 * provided they do not concurrently use or modify the same OH_CryptoKdfParams object.
 * @param ctx [in] KDF context. Cannot be NULL.
 * @param params [in] KDF parameters. Cannot be NULL.
 * @param keyLen [in] Byte length of the derived key.
 * @param key [out] A pointer to the **Crypto_DataBlob** struct used to store the derived key. The value
 *     cannot be NULL. Before calling this method, initialize the structure pointed to by **key** to {0}.
 *     Do not pre-allocate key->data.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if ctx, params, or key is NULL,
 *     or keyLen is less than or equal to 0, or required
 *     parameters are missing (e.g. HKDF key, Scrypt password or salt).</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if the algorithm is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if the key derivation fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_common.h/OH_Crypto_FreeDataBlob {key}
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoKdf_Derive(OH_CryptoKdf *ctx, const OH_CryptoKdfParams *params, int keyLen,
    Crypto_DataBlob *key);

/**
 * @brief Destroys the KDF context.
 * This API is not concurrency-safe for the same context. Call this API to release the context when it is no
 * longer needed. This API can be called only once. After this call, the context is destroyed and must not be used
 * again.
 * @param ctx [in] KDF context.
 * @concurrency unsafe
 * @since 20
 */
void OH_CryptoKdf_Destroy(OH_CryptoKdf *ctx);

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_KDF_H */
/** @} */

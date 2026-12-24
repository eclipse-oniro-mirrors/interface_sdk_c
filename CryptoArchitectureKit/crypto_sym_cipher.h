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
 * @addtogroup CryptoSymCipherApi
 * @{
 * @brief Describes the APIs provided by OpenHarmony for symmetric encryption and decryption.
 * @since 12
 */

/**
 * @file crypto_sym_cipher.h
 * @brief Defines APIs for symmetric encryption and decryption.
 * @syscap SystemCapability.Security.CryptoFramework
 * @include <CryptoArchitectureKit/crypto_sym_cipher.h>
 * @library libohcrypto.so
 * @kit CryptoArchitectureKit
 * @since 12
 */

#ifndef CRYPTO_SYM_CIPHER_H
#define CRYPTO_SYM_CIPHER_H

#include "crypto_common.h"
#include "crypto_sym_key.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Enumerates the types of cipher parameters.
 * @since 12
 */
typedef enum {
    /**
     * @brief Initialization vector (IV) parameter.
     * @since 12
     */
    CRYPTO_IV_DATABLOB = 100,
    /**
     * @brief Additional authentication data (AAD) in AEAD mode, such as GCM and CCM.
     * @since 12
     */
    CRYPTO_AAD_DATABLOB = 101,
    /**
     * @brief Authentication tag in AEAD mode, such as GCM and CCM, used for data integrity check.
     * @since 12
     */
    CRYPTO_TAG_DATABLOB = 102,
} CryptoSymCipher_ParamsType;

/**
 * @brief Defines a symmetric cipher struct, indicating the symmetric cipher context.
 * @since 12
 */
typedef struct OH_CryptoSymCipher OH_CryptoSymCipher;

/**
 * @brief Defines a symmetric cipher parameter struct, indicating the symmetric cipher parameters.
 * @since 12
 */
typedef struct OH_CryptoSymCipherParams OH_CryptoSymCipherParams;

/**
 * @brief Creates symmetric cipher parameters.
 * @param params [out] Pointer to the cipher parameters pointer. params cannot be NULL, *params must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_INVALID_PARAMS} if params is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory operation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @release CryptoArchitectureKit/crypto_sym_cipher.h/OH_CryptoSymCipherParams_Destroy {params}
 * @see OH_CryptoSymCipherParams_SetParam
 * @since 12
 */
OH_Crypto_ErrCode OH_CryptoSymCipherParams_Create(OH_CryptoSymCipherParams **params);

/**
 * @brief Sets cipher parameters.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoSymCipherParams object. This API can only be called after OH_CryptoSymCipherParams_Create and before
 * OH_CryptoSymCipherParams_Destroy. This API can be called 0 or more times while the params object is valid.
 * Different OH_CryptoSymCipherParams objects may be used concurrently.
 * @param params [in] Cipher parameters. Cannot be NULL.
 * @param paramsType [in] Cipher parameter type to set.
 * @param value [in] Parameter value. This API performs a shallow copy and does not copy the data in
 *     **value**. The caller must ensure that the memory to which **value** points remains valid until the
 *     {@link OH_CryptoSymCipher_Init} call completes. Cannot be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_INVALID_PARAMS} if params or value is NULL, or
 *     paramsType is unrecognized.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory operation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @since 12
 */
OH_Crypto_ErrCode OH_CryptoSymCipherParams_SetParam(OH_CryptoSymCipherParams *params,
    CryptoSymCipher_ParamsType paramsType, Crypto_DataBlob *value);

/**
 * @brief Destroys cipher parameters.
 * This API is not concurrency-safe for the same object. Call this API to release the object when it is no longer
 * needed. This API can be called only once. After this call, the object is destroyed and must not be used again.
 * @param params [in] Cipher parameters.
 * @concurrency unsafe
 * @since 12
 */
void OH_CryptoSymCipherParams_Destroy(OH_CryptoSymCipherParams *params);

/**
 * @brief Creates a symmetric key cipher context based on the given algorithm name.
 * @param algoName [in] Symmetric cipher algorithm name. Cannot be NULL. Format: "Algorithm|Mode|Padding",
 *     separated by "|".
 *     Algorithms: AES128, AES192, AES256, AES128_WRAP, AES192_WRAP, AES256_WRAP, SM4_128, 3DES192,
 *     DES64, RC4, ChaCha20, RC2, Blowfish, CAST.
 *     Modes: ECB, CBC, CTR, OFB, CFB, CFB128, GCM, CCM, XTS. Poly1305 is not a standalone mode; it is
 *     only supported as "ChaCha20|Poly1305".
 *     Padding: NoPadding, PKCS5, PKCS7.
 *     Supported combinations:
 *     - AES series since API version 12: AES128, AES192, AES256 algorithms, ECB, CBC, CTR, OFB, CFB,
 *     GCM, CCM modes, NoPadding or PKCS7. Examples: "AES128|GCM", "AES256|CBC|PKCS7".
 *     - 3DES series since API version 12: 3DES192 algorithm, ECB, CBC, OFB, CFB modes, NoPadding,
 *     PKCS5, or PKCS7. Example: "3DES192|CBC|PKCS5".
 *     - SM4 series since API version 12: SM4_128 algorithm, ECB, CBC, CTR, OFB, CFB, CFB128, GCM modes,
 *     NoPadding or PKCS7. Examples: "SM4_128|CBC|PKCS7", "SM4_128|GCM|NoPadding".
 *     - DES series since API version 20: DES64 algorithm, ECB, CBC, OFB, CFB modes, NoPadding,
 *     PKCS5, or PKCS7. Example: "DES64|CBC|PKCS5".
 *     - AES WRAP algorithms since API version 22: AES128-WRAP, AES192-WRAP, AES256-WRAP.
 *     Examples: "AES128-WRAP", "AES192-WRAP", "AES256-WRAP".
 *     - ChaCha20 since API version 22: "ChaCha20", "ChaCha20|Poly1305".
 *     Examples: "ChaCha20|Poly1305", "ChaCha20".
 *     - AES XTS mode since API version 26.0.0: "AES128|XTS", "AES256|XTS". AES192 is not supported.
 *     - RC2 since API version 26.0.0: ECB, CBC, OFB, CFB modes, NoPadding, PKCS5, or PKCS7. Example: "RC2|CBC|PKCS5".
 *     - RC4 since API version 26.0.0: "RC4". Example: "RC4".
 *     - Blowfish since API version 26.0.0: ECB, CBC, OFB, CFB modes, NoPadding, PKCS5, or PKCS7.
 *     Example: "Blowfish|CBC|PKCS5".
 *     - CAST since API version 26.0.0: ECB, CBC, OFB, CFB modes, NoPadding, PKCS5, or PKCS7. Example: "CAST|CBC|PKCS5".
 *     Padding notes:
 *     - ECB and CBC modes require padding: when plaintext length is not a multiple of the algorithm block size,
 *     PKCS5 or PKCS7 must be used; with NoPadding, input length must be a multiple of the
 *     block size (16 bytes for AES/SM4, 8 bytes for DES/3DES/RC2/Blowfish/CAST).
 *     - CTR, OFB, CFB, CFB128, GCM, CCM modes convert block ciphers to stream mode and do not need
 *     padding. Any specified padding is treated as NoPadding.
 *     - XTS mode does not involve padding and does not require a padding field. Any specified padding is treated
 *     as NoPadding.
 *     - ChaCha20 is a stream cipher algorithm and does not require a padding field. Any specified padding is treated
 *     as NoPadding.
 * @param ctx [out] Pointer to the symmetric cipher context pointer. ctx cannot be NULL, *ctx must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_INVALID_PARAMS} if ctx or algoName is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if the algorithm is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if parameters are invalid.
 *     (new in API version 20)</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @release CryptoArchitectureKit/crypto_sym_cipher.h/OH_CryptoSymCipher_Destroy {ctx}
 * @see OH_CryptoSymCipher_Init
 * @since 12
 */
OH_Crypto_ErrCode OH_CryptoSymCipher_Create(const char *algoName, OH_CryptoSymCipher **ctx);

/**
 * @brief Initializes the encryption or decryption operation using the given cipher mode, key, and parameters.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same
 * OH_CryptoSymCipher context. Call order: first call OH_CryptoSymCipher_Create to create a symmetric cipher context.
 * Then perform the following sequence: call OH_CryptoSymCipher_Init to initialize the cipher operation (once), call
 * OH_CryptoSymCipher_Update to update cipher data (0 or more times), and call OH_CryptoSymCipher_Final to finalize
 * the cipher operation (once). This sequence can be repeated after OH_CryptoSymCipher_Final to start a new operation.
 * Finally, call OH_CryptoSymCipher_Destroy to destroy the symmetric cipher context (once). Different
 * OH_CryptoSymCipher contexts may be used concurrently, provided they do not share key or params objects.
 * @param ctx [in] Symmetric cipher context. Cannot be NULL.
 * @param mod [in] Cipher mode, encryption or decryption.
 * @param key [in] Symmetric key. Cannot be NULL.
 * @param params [in] Algorithm parameters, e.g. IV. may be NULL for
 *     AES WRAP algorithms (optional 8-byte IV); cannot be NULL for modes requiring an IV/nonce: CBC,
 *     CTR, OFB, CFB, CFB128, GCM, CCM, XTS, ChaCha20.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_INVALID_PARAMS} if ctx or key is NULL,
 *     or the IV is missing or has an invalid length for modes that require an IV.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if the operation is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if parameters are invalid.
 *     (new in API version 20)</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if cipher init fails. Possible causes:
 *     key length does not match the algorithm.</li>
 *     </ul>
 * @concurrency unsafe
 * @see OH_CryptoSymCipher_Update
 * @see OH_CryptoSymCipher_Final
 * @since 12
 */
OH_Crypto_ErrCode OH_CryptoSymCipher_Init(OH_CryptoSymCipher *ctx, Crypto_CipherMode mod,
    OH_CryptoSymKey *key, OH_CryptoSymCipherParams *params);

/**
 * @brief Updates the encryption or decryption data and outputs the encrypted or decrypted data.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same
 * OH_CryptoSymCipher context. Call order: first call OH_CryptoSymCipher_Create to create a symmetric cipher context.
 * Then perform the following sequence: call OH_CryptoSymCipher_Init to initialize the cipher operation (once), call
 * OH_CryptoSymCipher_Update to update cipher data (0 or more times), and call OH_CryptoSymCipher_Final to finalize
 * the cipher operation (once). This sequence can be repeated after OH_CryptoSymCipher_Final to start a new operation.
 * Finally, call OH_CryptoSymCipher_Destroy to destroy the symmetric cipher context (once). Different
 * OH_CryptoSymCipher contexts may be used concurrently, provided they do not share key or params objects.
 * @param ctx [in] Symmetric cipher context. Cannot be NULL.
 * @param in [in] Data to be encrypted or decrypted. Cannot be NULL.
 * @param out [out] Pointer to the Crypto_DataBlob structure for storing the updated data. Cannot be NULL. Initialize
 *     out to {0} before calling. Do not pre-allocate out->data.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_INVALID_PARAMS} if ctx, in, or out is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory operation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if parameters are invalid.
 *     (new in API version 20)</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if cipher update fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_common.h/OH_Crypto_FreeDataBlob {out}
 * @see OH_CryptoSymCipher_Final
 * @since 12
 */
OH_Crypto_ErrCode OH_CryptoSymCipher_Update(OH_CryptoSymCipher *ctx, Crypto_DataBlob *in, Crypto_DataBlob *out);

/**
 * @brief Finalizes the cipher operation and outputs the final result.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same
 * OH_CryptoSymCipher context. Call order: first call OH_CryptoSymCipher_Create to create a symmetric cipher context.
 * Then perform the following sequence: call OH_CryptoSymCipher_Init to initialize the cipher operation (once), call
 * OH_CryptoSymCipher_Update to update cipher data (0 or more times), and call OH_CryptoSymCipher_Final to finalize
 * the cipher operation (once). This sequence can be repeated after OH_CryptoSymCipher_Final to start a new operation.
 * Finally, call OH_CryptoSymCipher_Destroy to destroy the symmetric cipher context (once). Different
 * OH_CryptoSymCipher contexts may be used concurrently, provided they do not share key or params objects.
 * @param ctx [in] Symmetric cipher context. Cannot be NULL.
 * @param in [in] Data to be encrypted or decrypted. Can be NULL if all data has been updated via
 *     {@link OH_CryptoSymCipher_Update}.
 * @param out [out] Pointer to the Crypto_DataBlob structure for storing the final result. Cannot be NULL. Initialize
 *     out to {0} before calling. Do not pre-allocate out->data.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_INVALID_PARAMS} if ctx or out is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory operation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if parameters are invalid.
 *     (new in API version 20)</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if cipher final fails. Possible causes:
 *     incorrect IV or key during decryption; AEAD (GCM/CCM) authentication tag verification
 *     failure due to incorrect TAG, AAD, ciphertext, or key; block cipher (e.g. AES-CBC/ECB)
 *     decryption where ciphertext length is not a multiple of the block size; block cipher
 *     encryption with NoPadding where plaintext length is not a multiple of the block size.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_common.h/OH_Crypto_FreeDataBlob {out}
 * @since 12
 */
OH_Crypto_ErrCode OH_CryptoSymCipher_Final(OH_CryptoSymCipher *ctx, Crypto_DataBlob *in, Crypto_DataBlob *out);

/**
 * @brief Obtains the symmetric cipher algorithm name.
 * This API is not concurrency-safe for the same context. The caller must serialize calls on the same
 * OH_CryptoSymCipher context. This API can only be called after OH_CryptoSymCipher_Create and before
 * OH_CryptoSymCipher_Destroy. This API can be called 0 or more times while the context is valid. Different
 * OH_CryptoSymCipher contexts may be used concurrently.
 * @param ctx [in] Symmetric cipher context. Cannot be NULL.
 * @return Returns the symmetric cipher algorithm name. No need to free by the caller. Invalid after
 *     the context is destroyed.
 * @concurrency unsafe
 * @since 12
 */
const char *OH_CryptoSymCipher_GetAlgoName(OH_CryptoSymCipher *ctx);

/**
 * @brief Destroys the symmetric cipher context.
 * This API is not concurrency-safe for the same context. Call this API to release the context when it is no
 * longer needed. This API can be called only once. After this call, the context is destroyed and must not be used
 * again.
 * @param ctx [in] Symmetric cipher context.
 * @concurrency unsafe
 * @since 12
 */
void OH_CryptoSymCipher_Destroy(OH_CryptoSymCipher *ctx);

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_SYM_CIPHER_H */
/** @} */

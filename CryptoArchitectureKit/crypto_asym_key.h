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
 * @addtogroup CryptoAsymKeyApi
 * @{
 * @brief Describes the APIs provided by OpenHarmony for managing asymmetric keys.
 * @since 12
 */

/**
 * @file crypto_asym_key.h
 * @brief Defines APIs for asymmetric key operations.
 * @syscap SystemCapability.Security.CryptoFramework
 * @include <CryptoArchitectureKit/crypto_asym_key.h>
 * @library libohcrypto.so
 * @kit CryptoArchitectureKit
 * @since 12
 */

#ifndef CRYPTO_ASYM_KEY_H
#define CRYPTO_ASYM_KEY_H

#include "crypto_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Defines a struct for an asymmetric key pair.
 * @since 12
 */
typedef struct OH_CryptoKeyPair OH_CryptoKeyPair;

/**
 * @brief Defines a struct for a public key.
 * @since 12
 */
typedef struct OH_CryptoPubKey OH_CryptoPubKey;

/**
 * @brief Defines a struct for a private key.
 * @since 20
 */
typedef struct OH_CryptoPrivKey OH_CryptoPrivKey;

/**
 * @brief Enumerates the types of the asymmetric key parameters.
 * @since 12
 */
typedef enum {
    /**
     * @brief Prime modulus **p** in the DSA algorithm.
     * @since 12
     */
    CRYPTO_DSA_P_DATABLOB = 101,
    /**
     * @brief Sub-prime q of the DSA algorithm.
     * @since 12
     */
    CRYPTO_DSA_Q_DATABLOB = 102,
    /**
     * @brief Base g of the DSA algorithm.
     * @since 12
     */
    CRYPTO_DSA_G_DATABLOB = 103,
    /**
     * @brief Private key of the DSA algorithm.
     * @since 12
     */
    CRYPTO_DSA_SK_DATABLOB = 104,
    /**
     * @brief Public key of the DSA algorithm.
     * @since 12
     */
    CRYPTO_DSA_PK_DATABLOB = 105,

    /**
     * @brief Prime modulus **p** in the prime field of an elliptic curve (EC).
     * @since 12
     */
    CRYPTO_ECC_FP_P_DATABLOB = 201,
    /**
     * @brief First coefficient a of the elliptic curve.
     * @since 12
     */
    CRYPTO_ECC_A_DATABLOB = 202,
    /**
     * @brief Second coefficient b of the elliptic curve.
     * @since 12
     */
    CRYPTO_ECC_B_DATABLOB = 203,
    /**
     * @brief Affine x-coordinate of the base point g.
     * @since 12
     */
    CRYPTO_ECC_G_X_DATABLOB = 204,
    /**
     * @brief Affine y-coordinate of the base point g.
     * @since 12
     */
    CRYPTO_ECC_G_Y_DATABLOB = 205,
    /**
     * @brief Order of the base point g.
     * @since 12
     */
    CRYPTO_ECC_N_DATABLOB = 206,
    /**
     * @brief Cofactor of the elliptic curve.
     * @since 12
     */
    CRYPTO_ECC_H_INT = 207,
    /**
     * @brief Private key value in ECC.
     * @since 12
     */
    CRYPTO_ECC_SK_DATABLOB = 208,
    /**
     * @brief Affine x-coordinate of the public key point in the ECC public key.
     * @since 12
     */
    CRYPTO_ECC_PK_X_DATABLOB = 209,
    /**
     * @brief Affine y-coordinate of the public key point in the ECC public key.
     * @since 12
     */
    CRYPTO_ECC_PK_Y_DATABLOB = 210,
    /**
     * @brief Finite field type of the elliptic curve.
     * @since 12
     */
    CRYPTO_ECC_FIELD_TYPE_STR = 211,
    /**
     * @brief Bit length of the finite field.
     * @since 12
     */
    CRYPTO_ECC_FIELD_SIZE_INT = 212,
    /**
     * @brief SECG curve name.
     * @since 12
     */
    CRYPTO_ECC_CURVE_NAME_STR = 213,

    /**
     * @brief Modulus **n** in the RSA algorithm.
     * @since 12
     */
    CRYPTO_RSA_N_DATABLOB = 301,
    /**
     * @brief Private key exponent **d** in the RSA algorithm.
     * @since 12
     */
    CRYPTO_RSA_D_DATABLOB = 302,
    /**
     * @brief Public key exponent **e** in the RSA algorithm.
     * @since 12
     */
    CRYPTO_RSA_E_DATABLOB = 303,

    /**
     * @brief Prime p of the DH algorithm.
     * @since 12
     */
    CRYPTO_DH_P_DATABLOB = 401,
    /**
     * @brief Generator g of the DH algorithm.
     * @since 12
     */
    CRYPTO_DH_G_DATABLOB = 402,
    /**
     * @brief Bit length of the private key in the DH algorithm.
     * @since 12
     */
    CRYPTO_DH_L_INT = 403,
    /**
     * @brief Private key value in DH.
     * @since 12
     */
    CRYPTO_DH_SK_DATABLOB = 404,
    /**
     * @brief Public key value in DH.
     * @since 12
     */
    CRYPTO_DH_PK_DATABLOB = 405,

    /**
     * @brief Private key value in ED25519.
     * @since 12
     */
    CRYPTO_ED25519_SK_DATABLOB = 501,
    /**
     * @brief Public key value in ED25519.
     * @since 12
     */
    CRYPTO_ED25519_PK_DATABLOB = 502,
    /**
     * @brief Private key value in X25519.
     * @since 12
     */
    CRYPTO_X25519_SK_DATABLOB = 601,
    /**
     * @brief Public key value in X25519.
     * @since 12
     */
    CRYPTO_X25519_PK_DATABLOB = 602,
} CryptoAsymKey_ParamType;

/**
 * @brief Defines the encoding types.
 * @since 12
 */
typedef enum {
    /**
     * @brief PEM.
     * @since 12
     */
    CRYPTO_PEM = 0,
    /**
     * @brief DER.
     * @since 12
     */
    CRYPTO_DER = 1,
} Crypto_EncodingType;

/**
 * @brief Defines a struct for an asymmetric key generator.
 * @since 12
 */
typedef struct OH_CryptoAsymKeyGenerator OH_CryptoAsymKeyGenerator;

/**
 * @brief Creates an asymmetric key generator based on the given algorithm name.
 * @param algoName [in] Asymmetric key algorithm name. Cannot be NULL. Values:
 *     - RSA series since API version 12: "RSA512", "RSA768", "RSA1024", "RSA2048", "RSA3072",
 *     "RSA4096", "RSA8192". Multi-prime format is supported, e.g. "RSA1024|PRIMES_3",
 *     "RSA4096|PRIMES_4", "RSA8192|PRIMES_5".
 *     - ECC series since API version 12: "ECC224", "ECC256", "ECC384", "ECC521".
 *     - ECC BrainPool series since API version 12: "ECC_BrainPoolP160r1", "ECC_BrainPoolP160t1",
 *     "ECC_BrainPoolP192r1", "ECC_BrainPoolP192t1", "ECC_BrainPoolP224r1", "ECC_BrainPoolP224t1",
 *     "ECC_BrainPoolP256r1", "ECC_BrainPoolP256t1", "ECC_BrainPoolP320r1", "ECC_BrainPoolP320t1",
 *     "ECC_BrainPoolP384r1", "ECC_BrainPoolP384t1", "ECC_BrainPoolP512r1", "ECC_BrainPoolP512t1".
 *     - "SM2_256", "Ed25519", "X25519" supported since API version 12.
 *     - DSA series since API version 12: "DSA1024", "DSA2048", "DSA3072".
 *     - DH series since API version 12: "DH_modp1536", "DH_modp2048", "DH_modp3072",
 *     "DH_modp4096", "DH_modp6144", "DH_modp8192", "DH_ffdhe2048", "DH_ffdhe3072",
 *     "DH_ffdhe4096", "DH_ffdhe6144", "DH_ffdhe8192".
 *     - "ECC_Secp256k1" supported since API version 14.
 *     - "ECC192" supported since API version 26.0.0.
 * @param ctx [out] Pointer to the asymmetric key generator pointer. ctx cannot be NULL, *ctx must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_INVALID_PARAMS} if ctx or algoName is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if the algorithm is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @release CryptoArchitectureKit/crypto_asym_key.h/OH_CryptoAsymKeyGenerator_Destroy {ctx}
 * @see OH_CryptoAsymKeyGenerator_Generate
 * @see OH_CryptoAsymKeyGenerator_Convert
 * @since 12
 */
OH_Crypto_ErrCode OH_CryptoAsymKeyGenerator_Create(const char *algoName, OH_CryptoAsymKeyGenerator **ctx);

/**
 * @brief Generates an asymmetric key pair.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoAsymKeyGenerator object. This API can only be called after OH_CryptoAsymKeyGenerator_Create and before
 * OH_CryptoAsymKeyGenerator_Destroy. This API can be called 0 or more times while the generator is valid. Different
 * OH_CryptoAsymKeyGenerator objects may be used concurrently.
 * @param ctx [in] Asymmetric key generator. Cannot be NULL.
 * @param keyCtx [out] Pointer to the key pair pointer. keyCtx cannot be NULL, *keyCtx must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_INVALID_PARAMS} if ctx or keyCtx is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory operation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_asym_key.h/OH_CryptoKeyPair_Destroy {keyCtx}
 * @since 12
 */
OH_Crypto_ErrCode OH_CryptoAsymKeyGenerator_Generate(OH_CryptoAsymKeyGenerator *ctx, OH_CryptoKeyPair **keyCtx);

/**
 * @brief Converts asymmetric key data to a key pair.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoAsymKeyGenerator object. This API can only be called after OH_CryptoAsymKeyGenerator_Create and before
 * OH_CryptoAsymKeyGenerator_Destroy. This API can be called 0 or more times while the generator is valid. Different
 * OH_CryptoAsymKeyGenerator objects may be used concurrently.
 * @param ctx [in] Asymmetric key generator. Cannot be NULL.
 * @param type [in] Encoding type.
 * @param pubKeyData [in] Public key data. Cannot be NULL at the same time as priKeyData.
 * @param priKeyData [in] Private key data. Cannot be NULL at the same time as pubKeyData.
 * @param keyCtx [out] Pointer to the key pair pointer. keyCtx cannot be NULL, *keyCtx must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_INVALID_PARAMS} if ctx is NULL, pubKeyData and
 *     priKeyData are both NULL, keyCtx is NULL, or type is not a valid Crypto_EncodingType.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if the key format is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if key conversion fails. Possible causes:
 *     key data is corrupted or not valid PEM/DER format, key data does not match the algorithm,
 *     or the password for an encrypted private key is incorrect.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_asym_key.h/OH_CryptoKeyPair_Destroy {keyCtx}
 * @since 12
 */
OH_Crypto_ErrCode OH_CryptoAsymKeyGenerator_Convert(OH_CryptoAsymKeyGenerator *ctx, Crypto_EncodingType type,
    Crypto_DataBlob *pubKeyData, Crypto_DataBlob *priKeyData, OH_CryptoKeyPair **keyCtx);

/**
 * @brief Obtains the algorithm name of the asymmetric key generator.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoAsymKeyGenerator object. This API can only be called after OH_CryptoAsymKeyGenerator_Create and before
 * OH_CryptoAsymKeyGenerator_Destroy. This API can be called 0 or more times while the object is valid.
 * Different OH_CryptoAsymKeyGenerator objects may be used concurrently.
 * @param ctx [in] Asymmetric key generator. Cannot be NULL.
 * @return <ul>
 *     <li>Returns the asymmetric key algorithm name. No need to free by the caller. Invalid after the generator is
 *     destroyed.</li>
 *     <li>Returns NULL if ctx is NULL.</li>
 *     </ul>
 * @concurrency unsafe
 * @since 12
 */
const char *OH_CryptoAsymKeyGenerator_GetAlgoName(OH_CryptoAsymKeyGenerator *ctx);

/**
 * @brief Destroys the asymmetric key generator instance.
 * This API is not concurrency-safe for the same object. Call this API to release the object when it is no longer
 * needed. This API can be called only once. After this call, the object is destroyed and must not be used again.
 * @param ctx [in] Asymmetric key generator.
 * @concurrency unsafe
 * @since 12
 */
void OH_CryptoAsymKeyGenerator_Destroy(OH_CryptoAsymKeyGenerator *ctx);

/**
 * @brief Destroys the key pair.
 * This API is not concurrency-safe for the same object. Call this API to release the object when it is no longer
 * needed. This API can be called only once. After this call, the object is destroyed and must not be used again.
 * @param keyCtx [in] Key pair.
 * @concurrency unsafe
 * @since 12
 */
void OH_CryptoKeyPair_Destroy(OH_CryptoKeyPair *keyCtx);

/**
 * @brief Obtains the public key from the key pair.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoKeyPair object. This API can only be called after the key pair is created and before
 * OH_CryptoKeyPair_Destroy. This API can be called 0 or more times while the object is valid. Different
 * OH_CryptoKeyPair objects may be used concurrently.
 * @param keyCtx [in] Key pair. Cannot be NULL.
 * @return <ul>
 *     <li>Returns the public key from the key pair. It is an internal reference and does not need to be destroyed
 *     separately. Invalid after the key pair is destroyed.</li>
 *     <li>Returns NULL if keyCtx is NULL or the public key does not exist.</li>
 *     </ul>
 * @concurrency unsafe
 * @since 12
 */
OH_CryptoPubKey *OH_CryptoKeyPair_GetPubKey(OH_CryptoKeyPair *keyCtx);

/**
 * @brief Obtains the private key from the key pair.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoKeyPair object. This API can only be called after the key pair is created and before
 * OH_CryptoKeyPair_Destroy. This API can be called 0 or more times while the object is valid. Different
 * OH_CryptoKeyPair objects may be used concurrently.
 * @param keyCtx [in] Key pair. Cannot be NULL.
 * @return <ul>
 *     <li>Returns the private key from the key pair. It is an internal reference and does not need to be destroyed
 *     separately. Invalid after the key pair is destroyed.</li>
 *     <li>Returns NULL if keyCtx is NULL or the private key does not exist.</li>
 *     </ul>
 * @concurrency unsafe
 * @since 20
 */
OH_CryptoPrivKey *OH_CryptoKeyPair_GetPrivKey(OH_CryptoKeyPair *keyCtx);

/**
 * @brief Encodes the public key.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoPubKey object. This API can be called 0 or more times while the key object obtained from
 * OH_CryptoKeyPair_GetPubKey is valid. Different OH_CryptoPubKey objects may be used concurrently.
 * @param key [in] Public key. Cannot be NULL.
 * @param type [in] Encoding type.
 * @param encodingStandard [in] Encoding standard. Supports "X509" or "PKCS1". "PKCS1" is supported only for
 *     RSA public keys and is available since API version 26.0.0. For the PEM encoding type, this parameter
 *     cannot be NULL. For the DER encoding type, this parameter can be NULL, in which case the default
 *     encoding standard is used. For ECC keys with the DER encoding type, if this parameter is not NULL,
 *     it must be "X509|COMPRESSED" or "X509|UNCOMPRESSED".
 * @param out [out] Pointer to the Crypto_DataBlob structure for storing the encoding result. Cannot be NULL. Initialize
 *     out to {0} before calling. Do not pre-allocate out->data.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_INVALID_PARAMS} if key or out is NULL, type is
 *     not a valid Crypto_EncodingType, the encoding standard is incompatible with the key type,
 *     or the PEM encoding type is used while encodingStandard is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if the encoding format is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if encoding fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_common.h/OH_Crypto_FreeDataBlob {out}
 * @since 12
 */
OH_Crypto_ErrCode OH_CryptoPubKey_Encode(OH_CryptoPubKey *key, Crypto_EncodingType type,
    const char *encodingStandard, Crypto_DataBlob *out);

/**
 * @brief Obtains the specified parameter of the public key.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoPubKey object. This API can be called 0 or more times while the key object obtained from
 * OH_CryptoKeyPair_GetPubKey is valid. Different OH_CryptoPubKey objects may be used concurrently.
 * @param key [in] Public key. Cannot be NULL.
 * @param item [in] Asymmetric key parameter type.
 * @param value [out] Pointer to the Crypto_DataBlob structure for storing the output data. Cannot be NULL.
 *     Initialize value to {0} before calling. Do not pre-allocate value->data.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_INVALID_PARAMS} if key or value is NULL, or the
 *     parameter type is not supported for the key algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if the parameter type is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if getting param fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_common.h/OH_Crypto_FreeDataBlob {value}
 * @since 12
 */
OH_Crypto_ErrCode OH_CryptoPubKey_GetParam(OH_CryptoPubKey *key, CryptoAsymKey_ParamType item,
    Crypto_DataBlob *value);

/**
 * @brief Sets the password of the asymmetric key generator. If you need to use
 * {@link OH_CryptoAsymKeyGenerator_Convert} to convert the encrypted private key data into a key pair,
 * call this method to set the password.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoAsymKeyGenerator object. This API can only be called after OH_CryptoAsymKeyGenerator_Create and before
 * OH_CryptoAsymKeyGenerator_Destroy. This API can be called 0 or more times while the generator is valid,
 * including between OH_CryptoAsymKeyGenerator_Convert calls. Different OH_CryptoAsymKeyGenerator objects may be
 * used concurrently.
 * @param ctx [in] Asymmetric key generator. Cannot be NULL.
 * @param password [in] Password. This API performs a deep copy of the data in **password**. The caller
 *     can immediately release **password** after the API returns a result. Cannot be NULL.
 * @param passwordLen [in] Byte length of the password. Must be greater than 0.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if ctx or password is NULL,
 *     or passwordLen is 0.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoAsymKeyGenerator_SetPassword(OH_CryptoAsymKeyGenerator *ctx, const unsigned char *password,
    uint32_t passwordLen);

/**
 * @brief Defines a struct for private key encoding parameters.
 * @since 20
 */
typedef struct OH_CryptoPrivKeyEncodingParams OH_CryptoPrivKeyEncodingParams;

/**
 * @brief Defines the parameter type for private key encoding.
 * @since 20
 */
typedef enum {
    /**
     * @brief Password string.
     * @since 20
     */
    CRYPTO_PRIVATE_KEY_ENCODING_PASSWORD_STR = 0,

    /**
     * @brief Name of the symmetric encryption algorithm, which is set using
     * {@link OH_CryptoPrivKeyEncodingParams_SetParam}. The options include **DES-EDE3-CBC**,
     * **AES-128-CBC**, **AES-192-CBC**, or **AES-256-CBC**.
     * @since 20
     */
    CRYPTO_PRIVATE_KEY_ENCODING_SYMMETRIC_CIPHER_STR = 1,
} CryptoPrivKeyEncoding_ParamType;

/**
 * @brief Creates private key encoding parameters.
 * @param ctx [out] Pointer to the private key encoding parameters pointer. ctx cannot be NULL, *ctx must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if ctx is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @release CryptoArchitectureKit/crypto_asym_key.h/OH_CryptoPrivKeyEncodingParams_Destroy {ctx}
 * @see OH_CryptoPrivKeyEncodingParams_SetParam
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoPrivKeyEncodingParams_Create(OH_CryptoPrivKeyEncodingParams **ctx);

/**
 * @brief Sets private key encoding parameters.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoPrivKeyEncodingParams object. This API can only be called after OH_CryptoPrivKeyEncodingParams_Create
 * and before OH_CryptoPrivKeyEncodingParams_Destroy. This API can be called 0 or more times while the params
 * object is valid, including between OH_CryptoPrivKey_Encode calls. Different OH_CryptoPrivKeyEncodingParams
 * objects may be used concurrently.
 * @param ctx [in] Private key encoding parameters. Cannot be NULL.
 * @param type [in] Private key encoding parameter type.
 * @param value [in] Private key encoding parameter value. This function performs a deep copy of the data in value.
 *     The caller can release value immediately after the function returns. Cannot be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if ctx or value is NULL,
 *     value->data is NULL, value->len is 0, or type is unrecognized.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation for deep copy fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoPrivKeyEncodingParams_SetParam(OH_CryptoPrivKeyEncodingParams *ctx,
    CryptoPrivKeyEncoding_ParamType type, Crypto_DataBlob *value);

/**
 * @brief Destroys private key encoding parameters.
 * This API is not concurrency-safe for the same object. Call this API to release the object when it is no longer
 * needed. This API can be called only once. After this call, the object is destroyed and must not be used again.
 * @param ctx [in] Private key encoding parameters.
 * @concurrency unsafe
 * @since 20
 */
void OH_CryptoPrivKeyEncodingParams_Destroy(OH_CryptoPrivKeyEncodingParams *ctx);

/**
 * @brief Encodes the private key.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoPrivKey object. This API can be called 0 or more times while the key object obtained from
 * OH_CryptoKeyPair_GetPrivKey is valid. Different OH_CryptoPrivKey objects may be used concurrently, provided
 * they do not share key or encoding params objects.
 * @param key [in] Private key. Cannot be NULL.
 * @param type [in] Encoding type.
 * @param encodingStandard [in] Encoding standard. Supports "PKCS8" and "PKCS1". "PKCS1" is only supported for RSA
 *     private keys. For the PEM encoding type, this parameter cannot be NULL. For the DER encoding type, this
 *     parameter can be NULL, in which case the default encoding standard is used.
 * @param params [in] Private key encoding parameters. Can be NULL. Set this parameter if the private key needs to be
 *     encrypted.
 * @param out [out] Pointer to the Crypto_DataBlob structure for storing the encoding result. Cannot be NULL.
 *     Initialize out to {0} before calling. Do not pre-allocate out->data.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if key or out is NULL, type is
 *     not a valid Crypto_EncodingType, the encoding standard is incompatible with the key type,
 *     or the PEM encoding type is used while encodingStandard is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if the encoding format is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if encoding fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_common.h/OH_Crypto_FreeDataBlob {out}
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoPrivKey_Encode(OH_CryptoPrivKey *key, Crypto_EncodingType type,
    const char *encodingStandard, OH_CryptoPrivKeyEncodingParams *params, Crypto_DataBlob *out);

/**
 * @brief Obtains the specified parameter of the private key.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoPrivKey object. This API can be called 0 or more times while the key object obtained from
 * OH_CryptoKeyPair_GetPrivKey is valid. Different OH_CryptoPrivKey objects may be used concurrently.
 * @param key [in] Private key. Cannot be NULL.
 * @param item [in] Asymmetric key parameter type.
 * @param value [out] Pointer to the Crypto_DataBlob structure for storing the output data. Cannot be NULL.
 *     Initialize value to {0} before calling. Do not pre-allocate value->data.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if key or value is NULL, or
 *     the parameter type is not supported for the key algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if the parameter type is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if getting param fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_common.h/OH_Crypto_FreeDataBlob {value}
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoPrivKey_GetParam(OH_CryptoPrivKey *key, CryptoAsymKey_ParamType item,
    Crypto_DataBlob *value);

/**
 * @brief Defines a struct for asymmetric key specifications.
 * @since 20
 */
typedef struct OH_CryptoAsymKeySpec OH_CryptoAsymKeySpec;

/**
 * @brief Defines the specification type of an asymmetric key.
 * @since 20
 */
typedef enum {
    /**
     * @brief Common parameter specifications.
     * @since 20
     */
    CRYPTO_ASYM_KEY_COMMON_PARAMS_SPEC = 0,
    /**
     * @brief Private key specifications.
     * @since 20
     */
    CRYPTO_ASYM_KEY_PRIVATE_KEY_SPEC = 1,
    /**
     * @brief Public key specifications.
     * @since 20
     */
    CRYPTO_ASYM_KEY_PUBLIC_KEY_SPEC = 2,
    /**
     * @brief Key pair specifications.
     * @since 20
     */
    CRYPTO_ASYM_KEY_KEY_PAIR_SPEC = 3,
} CryptoAsymKeySpec_Type;

/**
 * @brief Generates EC common parameter specifications.
 * @param curveName [in] NID of the ECC curve. Cannot be NULL.
 *     e.g. "NID_X9_62_prime256v1", "NID_secp384r1", "NID_secp521r1", "NID_sm2".
 * @param spec [out] Pointer to the asymmetric key specification pointer. spec cannot be NULL, *spec must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if curveName or spec is NULL,
 *     or the curve name is not a valid elliptic curve.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if the curve is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if generating spec fails.</li>
 *     </ul>
 * @release CryptoArchitectureKit/crypto_asym_key.h/OH_CryptoAsymKeySpec_Destroy {spec}
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoAsymKeySpec_GenEcCommonParamsSpec(const char *curveName, OH_CryptoAsymKeySpec **spec);

/**
 * @brief Generates DH common parameter specifications.
 * @param pLen [in] Bit length of prime p.
 * @param skLen [in] Bit length of the private key.
 * @param spec [out] Pointer to the asymmetric key specification pointer. spec cannot be NULL, *spec must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if spec is NULL,
 *     pLen is negative, skLen is negative, or skLen is greater than pLen.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @release CryptoArchitectureKit/crypto_asym_key.h/OH_CryptoAsymKeySpec_Destroy {spec}
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoAsymKeySpec_GenDhCommonParamsSpec(int pLen, int skLen, OH_CryptoAsymKeySpec **spec);

/**
 * @brief Creates an asymmetric key specification based on the given algorithm name and specification type.
 * @param algoName [in] Asymmetric key specification algorithm name. Cannot be NULL. Values:
 *     - "RSA", "ECC", "DSA", "SM2", "Ed25519", "X25519", "DH" supported since API version 20.
 * @param type [in] Asymmetric key specification type.
 * @param spec [out] Pointer to the asymmetric key specification pointer. spec cannot be NULL, *spec must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if algoName or spec is NULL,
 *     algoName is not a supported algorithm name.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @release CryptoArchitectureKit/crypto_asym_key.h/OH_CryptoAsymKeySpec_Destroy {spec}
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoAsymKeySpec_Create(const char *algoName, CryptoAsymKeySpec_Type type,
    OH_CryptoAsymKeySpec **spec);

/**
 * @brief Sets the specified parameter of the asymmetric key specification.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoAsymKeySpec object. This API can only be called after the OH_CryptoAsymKeySpec object is created
 * (for example, by OH_CryptoAsymKeySpec_Create, OH_CryptoAsymKeySpec_GenEcCommonParamsSpec, or
 * OH_CryptoAsymKeySpec_GenDhCommonParamsSpec) and before OH_CryptoAsymKeySpec_Destroy. This API can be called
 * 0 or more times while the specification is valid; configure the specification before
 * OH_CryptoAsymKeyGeneratorWithSpec_Create for the settings to take effect.
 * Different OH_CryptoAsymKeySpec objects may be used concurrently.
 * @param spec [in] Asymmetric key specification. Cannot be NULL.
 * @param type [in] Asymmetric key parameter type.
 * @param value [in] Input data. This function performs a deep copy of the data in value. The caller can release value
 *     immediately after the function returns. Cannot be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if spec or value is NULL,
 *     value->data is NULL, value->len is 0, or the parameter type is not
 *     supported for the algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation for deep copy fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoAsymKeySpec_SetParam(OH_CryptoAsymKeySpec *spec, CryptoAsymKey_ParamType type,
    Crypto_DataBlob *value);

/**
 * @brief Sets the common parameter specifications into the asymmetric key specifications.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoAsymKeySpec object. This API can only be called after the OH_CryptoAsymKeySpec object is created
 * (for example, by OH_CryptoAsymKeySpec_Create, OH_CryptoAsymKeySpec_GenEcCommonParamsSpec, or
 * OH_CryptoAsymKeySpec_GenDhCommonParamsSpec) and before OH_CryptoAsymKeySpec_Destroy. This API can be called
 * 0 or more times while the specification is valid; configure the specification before
 * OH_CryptoAsymKeyGeneratorWithSpec_Create for the settings to take effect.
 * Different OH_CryptoAsymKeySpec objects may be used concurrently, provided they do not concurrently use or
 * modify the same commonParamsSpec object.
 * @param spec [in] Asymmetric key specification. Cannot be NULL.
 * @param commonParamsSpec [in] Common parameter specification. This function performs a deep copy of the data in
 *     commonParamsSpec. The caller can release commonParamsSpec immediately after the function returns. Cannot be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if spec or commonParamsSpec is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoAsymKeySpec_SetCommonParamsSpec(OH_CryptoAsymKeySpec *spec,
    OH_CryptoAsymKeySpec *commonParamsSpec);

/**
 * @brief Obtains the specified parameter of the asymmetric key specification.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoAsymKeySpec object. This API can only be called after the OH_CryptoAsymKeySpec object is created
 * (for example, by OH_CryptoAsymKeySpec_Create, OH_CryptoAsymKeySpec_GenEcCommonParamsSpec, or
 * OH_CryptoAsymKeySpec_GenDhCommonParamsSpec) and before OH_CryptoAsymKeySpec_Destroy. This API can be called
 * 0 or more times while the object is valid. Different OH_CryptoAsymKeySpec objects may be used concurrently.
 * @param spec [in] Asymmetric key specification. Cannot be NULL.
 * @param type [in] Asymmetric key parameter type.
 * @param value [out] Pointer to the Crypto_DataBlob structure for storing the output data. Cannot be NULL.
 *     Initialize value to {0} before calling. Do not pre-allocate value->data.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if spec or value is NULL, or
 *     the parameter type is not supported for the algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_common.h/OH_Crypto_FreeDataBlob {value}
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoAsymKeySpec_GetParam(OH_CryptoAsymKeySpec *spec, CryptoAsymKey_ParamType type,
    Crypto_DataBlob *value);

/**
 * @brief Destroys the asymmetric key specification.
 * This API is not concurrency-safe for the same object. Call this API to release the object when it is no longer
 * needed. This API can be called only once. After this call, the object is destroyed and must not be used again.
 * @param spec [in] Asymmetric key specification.
 * @concurrency unsafe
 * @since 20
 */
void OH_CryptoAsymKeySpec_Destroy(OH_CryptoAsymKeySpec *spec);

/**
 * @brief Defines a struct for an asymmetric key generator with specifications.
 * @since 20
 */
typedef struct OH_CryptoAsymKeyGeneratorWithSpec OH_CryptoAsymKeyGeneratorWithSpec;

/**
 * @brief Creates a key generator based on the asymmetric key specification.
 * This API is not concurrency-safe for the same key specification object. The caller must serialize calls on
 * the same OH_CryptoAsymKeySpec object. This API can be called 0 or more times while the key specification is
 * valid. Different OH_CryptoAsymKeySpec objects may be used concurrently.
 * @param keySpec [in] Asymmetric key specification. Cannot be NULL.
 * @param generator [out] Pointer to the specification-based asymmetric key generator pointer. generator cannot be NULL,
 *     *generator must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if keySpec or generator is NULL,
 *     or key specification parameters are incomplete or invalid.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if the algorithm is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if creating generator fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_asym_key.h/OH_CryptoAsymKeyGeneratorWithSpec_Destroy {generator}
 * @see OH_CryptoAsymKeyGeneratorWithSpec_GenKeyPair
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoAsymKeyGeneratorWithSpec_Create(OH_CryptoAsymKeySpec *keySpec,
    OH_CryptoAsymKeyGeneratorWithSpec **generator);

/**
 * @brief Generates a key pair based on the asymmetric key specification.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoAsymKeyGeneratorWithSpec object. This API can only be called after
 * OH_CryptoAsymKeyGeneratorWithSpec_Create and before OH_CryptoAsymKeyGeneratorWithSpec_Destroy. This API can be
 * called 0 or more times while the generator is valid. Different OH_CryptoAsymKeyGeneratorWithSpec objects may be
 * used concurrently.
 * @param generator [in] Specification-based asymmetric key generator. Cannot be NULL.
 * @param keyPair [out] Pointer to the key pair pointer. keyPair cannot be NULL, *keyPair must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if generator or keyPair is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if the operation is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if generating key pair fails. Possible causes:
 *     key specification parameters are incomplete or inconsistent.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_asym_key.h/OH_CryptoKeyPair_Destroy {keyPair}
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoAsymKeyGeneratorWithSpec_GenKeyPair(OH_CryptoAsymKeyGeneratorWithSpec *generator,
    OH_CryptoKeyPair **keyPair);

/**
 * @brief Destroys the specification-based asymmetric key generator.
 * This API is not concurrency-safe for the same object. Call this API to release the object when it is no longer
 * needed. This API can be called only once. After this call, the object is destroyed and must not be used again.
 * @param generator [in] Specification-based asymmetric key generator.
 * @concurrency unsafe
 * @since 20
 */
void OH_CryptoAsymKeyGeneratorWithSpec_Destroy(OH_CryptoAsymKeyGeneratorWithSpec *generator);

/**
 * @brief Defines a struct for an EC point.
 * @since 20
 */
typedef struct OH_CryptoEcPoint OH_CryptoEcPoint;

/**
 * @brief Creates an elliptic curve point.
 * @param curveName [in] NID (Name Identifier) string of the elliptic curve. Cannot be NULL.
 *     e.g. "NID_X9_62_prime256v1", "NID_secp384r1", "NID_secp521r1", "NID_sm2".
 * @param ecKeyData [in] Elliptic curve point data. Supports "04 || x || y", "02 || x", or "03 || x" format.
 *     Can be NULL. If ecKeyData is NULL, an empty elliptic curve point specification is created.
 * @param point [out] Pointer to the elliptic curve point pointer. point cannot be NULL, *point must be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if curveName or point is NULL,
 *     or the curve name is invalid.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if the curve is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if creating EC point fails. Possible causes:
 *     the point data format is incorrect.</li>
 *     </ul>
 * @release CryptoArchitectureKit/crypto_asym_key.h/OH_CryptoEcPoint_Destroy {point}
 * @see OH_CryptoEcPoint_GetCoordinate
 * @see OH_CryptoEcPoint_SetCoordinate
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoEcPoint_Create(const char *curveName, Crypto_DataBlob *ecKeyData,
    OH_CryptoEcPoint **point);

/**
 * @brief Obtains the X and Y coordinates of an elliptic curve point.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoEcPoint object. This API can only be called after OH_CryptoEcPoint_Create and before
 * OH_CryptoEcPoint_Destroy. This API can be called 0 or more times while the object is valid. Different
 * OH_CryptoEcPoint objects may be used concurrently.
 * @param point [in] Elliptic curve point. Cannot be NULL.
 * @param x [out] Pointer to the Crypto_DataBlob structure for storing the x-coordinate. Cannot be NULL.
 *     Initialize x to {0} before calling. Do not pre-allocate x->data.
 * @param y [out] Pointer to the Crypto_DataBlob structure for storing the y-coordinate. Cannot be NULL.
 *     Initialize y to {0} before calling. Do not pre-allocate y->data.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if point, x, or y is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_common.h/OH_Crypto_FreeDataBlob {y}
 * @release CryptoArchitectureKit/crypto_common.h/OH_Crypto_FreeDataBlob {x}
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoEcPoint_GetCoordinate(OH_CryptoEcPoint *point, Crypto_DataBlob *x, Crypto_DataBlob *y);

/**
 * @brief Sets the x and y coordinates of the elliptic curve point.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoEcPoint object. This API can only be called after OH_CryptoEcPoint_Create and before
 * OH_CryptoEcPoint_Destroy. This API can be called 0 or more times while the object is valid. Different
 * OH_CryptoEcPoint objects may be used concurrently.
 * @param point [in] Elliptic curve point. Cannot be NULL.
 * @param x [in] x-coordinate of the elliptic curve point. This function performs a deep copy of the
 *     data in x and y. The caller can release x and y immediately after the function returns. Cannot be NULL.
 * @param y [in] y-coordinate of the elliptic curve point. Cannot be NULL.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if point, x, or y is NULL.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if unsupported operation or algorithm.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation for deep copy fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if crypto operation fails.</li>
 *     </ul>
 * @concurrency unsafe
 * @see OH_CryptoEcPoint_Encode
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoEcPoint_SetCoordinate(OH_CryptoEcPoint *point, Crypto_DataBlob *x, Crypto_DataBlob *y);

/**
 * @brief Encodes the elliptic curve point to the specified format.
 * This API is not concurrency-safe for the same object. The caller must serialize calls on the same
 * OH_CryptoEcPoint object. This API can only be called after OH_CryptoEcPoint_Create and before
 * OH_CryptoEcPoint_Destroy. This API can be called 0 or more times while the object is valid. Different
 * OH_CryptoEcPoint objects may be used concurrently.
 * @param point [in] Elliptic curve point. Cannot be NULL.
 * @param format [in] Encoding format. Cannot be NULL. This parameter can be set to **UNCOMPRESSED** or
 *     **COMPRESSED**.
 * @param out [out] Pointer to the Crypto_DataBlob structure for storing the encoded point data. Cannot be NULL.
 *     Initialize out to {0} before calling. Do not pre-allocate out->data.
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} if the operation succeeds.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} if point, format, or out is NULL,
 *     or the format string is not a valid point format.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} if the format is not supported.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} if memory allocation fails.</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} if encoding fails. Possible causes:
 *     the point is not a valid curve point.</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_common.h/OH_Crypto_FreeDataBlob {out}
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoEcPoint_Encode(OH_CryptoEcPoint *point, const char *format, Crypto_DataBlob *out);

/**
 * @brief Destroys the elliptic curve point.
 * This API is not concurrency-safe for the same object. Call this API to release the object when it is no longer
 * needed. This API can be called only once. After this call, the object is destroyed and must not be used again.
 * @param point [in] Elliptic curve point.
 * @concurrency unsafe
 * @since 20
 */
void OH_CryptoEcPoint_Destroy(OH_CryptoEcPoint *point);

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_ASYM_KEY_H */
/** @} */

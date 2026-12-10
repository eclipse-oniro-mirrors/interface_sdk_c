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
 * @addtogroup HuksTypeApi
 * @{
 *
 * @brief 定义通用密钥库（HUKS）类型的头文件，声明各种宏、枚举、数据结构、错误码等。
 *
 * @since 9
 */

/**
 * @file native_huks_type.h
 *
 * @brief Defines enums, structs, macros, and error codes in HUKS.
 *
 * @syscap SystemCapability.Security.Huks.Core
 * @include <huks/native_huks_type.h>
 * @library libhuks_ndk.z.so
 * @kit UniversalKeystoreKit
 * @since 9
 */

#ifndef NATIVE_OH_HUKS_TYPE_H
#define NATIVE_OH_HUKS_TYPE_H

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Length of the AEAD authentication tag, in bytes.
 *
 * @since 9
 */
#define OH_HUKS_AE_TAG_LEN 16

/**
 * @brief Number of bits in each byte.
 *
 * @since 9
 */
#define OH_HUKS_BITS_PER_BYTE 8

/**
 * @brief Maximum key size, in bytes.
 *
 * @since 9
 */
#define OH_HUKS_MAX_KEY_SIZE 2048

/**
 * @brief Length of the AEAD one-time random number, in bytes.
 *
 * @since 9
 */
#define OH_HUKS_AE_NONCE_LEN 12

/**
 * @brief Maximum length of a key alias, in bytes.
 *
 * @since 9
 */
#define OH_HUKS_MAX_KEY_ALIAS_LEN 64

/**
 * @brief Maximum length of a process name, in bytes.
 *
 * @since 9
 */
#define OH_HUKS_MAX_PROCESS_NAME_LEN 50

/**
 * @brief Maximum length of a random number, in bytes.
 *
 * @since 9
 */
#define OH_HUKS_MAX_RANDOM_LEN 1024

/**
 * @brief Minimum length of the signature result, in bytes.
 *
 * @since 9
 */
#define OH_HUKS_SIGNATURE_MIN_SIZE 64

/**
 * @brief Maximum size of the exported data, in bytes.
 *
 * @since 9
 */
#define OH_HUKS_MAX_OUT_BLOB_SIZE (5 * 1024 * 1024)

/**
 * @brief Maximum size of the key to be imported, in bytes.
 *
 * @since 9
 */
#define OH_HUKS_WRAPPED_FORMAT_MAX_SIZE (1024 * 1024)

/**
 * @brief Maximum number of data blocks of the key to be imported, in bytes.
 *
 * @since 9
 */
#define OH_HUKS_IMPORT_WRAPPED_KEY_TOTAL_BLOBS 10

/**
 * @brief Byte length of the challenge value during access control.
 *
 * @since 9
 */
#define TOKEN_CHALLENGE_LEN 32

/**
 * @brief Byte length of the SHA-256 signature.
 *
 * @since 9
 */
#define SHA256_SIGN_LEN 32

/**
 * @brief Byte length of the challenge value during access control.
 *
 * @since 9
 */
#define TOKEN_SIZE 32

/**
 * @brief Maximum user authentication timeout interval, in seconds.
 *
 * @since 9
 */
#define MAX_AUTH_TIMEOUT_SECOND 60

/**
 * @brief Version of the secure signature data.
 *
 * @since 9
 */
#define SECURE_SIGN_VERSION 0x01000001

/**
 * @brief Enumerates the key purposes. Multiple purposes can be combined using bitwise OR (|).
 *
 * @since 9
 */
typedef enum OH_Huks_KeyPurpose {
    /**
     * @brief Used to encrypt the plaintext.
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_ENCRYPT = 1,
    /**
     * @brief Used to decrypt the cipher text.
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_DECRYPT = 2,
    /**
     * @brief Used to sign data.
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_SIGN = 4,
    /**
     * @brief Used to verify the signature.
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_VERIFY = 8,
    /**
     * @brief Used to derive a key.
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_DERIVE = 16,
    /**
     * @brief Used for exporting a key in ciphertext.
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_WRAP = 32,
    /**
     * @brief Used for importing a key in ciphertext.
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_UNWRAP = 64,
    /**
     * @brief Used to generate a message authentication code (MAC).
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_MAC = 128,
    /**
     * @brief Used for key agreement.
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_AGREE = 256,
} OH_Huks_KeyPurpose;

/**
 * @brief Enumerates the digest algorithms.
 *
 * @since 9
 */
typedef enum OH_Huks_KeyDigest {
    /**
     * @brief No digest algorithm.
     *
     * @since 9
     */
    OH_HUKS_DIGEST_NONE = 0,
    /**
     * @brief MD5.
     *
     * @since 9
     */
    OH_HUKS_DIGEST_MD5 = 1,
    /**
     * @brief SM3.
     *
     * @since 9
     */
    OH_HUKS_DIGEST_SM3 = 2,
    /**
     * @brief SHA-1.
     *
     * @since 9
     */
    OH_HUKS_DIGEST_SHA1 = 10,
    /**
     * @brief SHA-224.
     *
     * @since 9
     */
    OH_HUKS_DIGEST_SHA224 = 11,
    /**
     * @brief SHA-256.
     *
     * @since 9
     */
    OH_HUKS_DIGEST_SHA256 = 12,
    /**
     * @brief SHA-384.
     *
     * @since 9
     */
    OH_HUKS_DIGEST_SHA384 = 13,
    /**
     * @brief SHA-512.
     *
     * @since 9
     */
    OH_HUKS_DIGEST_SHA512 = 14,
} OH_Huks_KeyDigest;

/**
 * @brief Enumerates the padding algorithm types.
 *
 * @since 9
 */
typedef enum OH_Huks_KeyPadding {
    /**
     * @brief No padding algorithm.
     *
     * @since 9
     */
    OH_HUKS_PADDING_NONE = 0,
    /**
     * @brief OAEP.
     *
     * @since 9
     */
    OH_HUKS_PADDING_OAEP = 1,
    /**
     * @brief PSS.
     *
     * @since 9
     */
    OH_HUKS_PADDING_PSS = 2,
    /**
     * @brief PKCS1_V1_5.
     *
     * @since 9
     */
    OH_HUKS_PADDING_PKCS1_V1_5 = 3,
    /**
     * @brief PKCS #5.
     *
     * @since 9
     */
    OH_HUKS_PADDING_PKCS5 = 4,
    /**
     * @brief PKCS #7.
     *
     * @since 9
     */
    OH_HUKS_PADDING_PKCS7 = 5,
    /**
     * @brief ISO IEC 9796-2.
     *
     * @since 18
     */
    OH_HUKS_PADDING_ISO_IEC_9796_2 = 6,
    /**
     * @brief ISO IEC 9797-1.
     *
     * @since 18
     */
    OH_HUKS_PADDING_ISO_IEC_9797_1 = 7,
} OH_Huks_KeyPadding;

/**
 * @brief Enumerates the cipher modes.
 *
 * @since 9
 */
typedef enum OH_Huks_CipherMode {
    /**
     * @brief ECB.
     *
     * @since 9
     */
    OH_HUKS_MODE_ECB = 1,
    /**
     * @brief CBC.
     *
     * @since 9
     */
    OH_HUKS_MODE_CBC = 2,
    /**
     * @brief CTR.
     *
     * @since 9
     */
    OH_HUKS_MODE_CTR = 3,
    /**
     * @brief OFB.
     *
     * @since 9
     */
    OH_HUKS_MODE_OFB = 4,
    /**
     * @brief CFB.
     *
     * @since 12
     */
    OH_HUKS_MODE_CFB = 5,
    /**
     * @brief CCM.
     *
     * @since 9
     */
    OH_HUKS_MODE_CCM = 31,
    /**
     * @brief GCM.
     *
     * @since 9
     */
    OH_HUKS_MODE_GCM = 32,
} OH_Huks_CipherMode;

/**
 * @brief Enumerates the key sizes of different algorithms.
 *
 * @since 9
 */
typedef enum OH_Huks_KeySize {
    /**
     * @brief RSA key of 512 bits.
     *
     * @since 9
     */
    OH_HUKS_RSA_KEY_SIZE_512 = 512,
    /**
     * @brief RSA key of 768 bits.
     *
     * @since 9
     */
    OH_HUKS_RSA_KEY_SIZE_768 = 768,
    /**
     * @brief RSA key of 1024 bits.
     *
     * @since 9
     */
    OH_HUKS_RSA_KEY_SIZE_1024 = 1024,
    /**
     * @brief RSA key of 2048 bits.
     *
     * @since 9
     */
    OH_HUKS_RSA_KEY_SIZE_2048 = 2048,
    /**
     * @brief RSA key of 3072 bits.
     *
     * @since 9
     */
    OH_HUKS_RSA_KEY_SIZE_3072 = 3072,
    /**
     * @brief RSA key of 4096 bits.
     *
     * @since 9
     */
    OH_HUKS_RSA_KEY_SIZE_4096 = 4096,

    /**
     * @brief ECC key of 224 bits.
     *
     * @since 9
     */
    OH_HUKS_ECC_KEY_SIZE_224 = 224,
    /**
     * @brief ECC key of 256 bits.
     *
     * @since 9
     */
    OH_HUKS_ECC_KEY_SIZE_256 = 256,
    /**
     * @brief ECC key of 384 bits.
     *
     * @since 9
     */
    OH_HUKS_ECC_KEY_SIZE_384 = 384,
    /**
     * @brief ECC key of 521 bits.
     *
     * @since 9
     */
    OH_HUKS_ECC_KEY_SIZE_521 = 521,

    /**
     * @brief AES key of 128 bits.
     *
     * @since 9
     */
    OH_HUKS_AES_KEY_SIZE_128 = 128,
    /**
     * @brief AES key of 192 bits.
     *
     * @since 9
     */
    OH_HUKS_AES_KEY_SIZE_192 = 192,
    /**
     * @brief AES key of 256 bits.
     *
     * @since 9
     */
    OH_HUKS_AES_KEY_SIZE_256 = 256,
    /**
     * @brief AES key of 512 bits.
     *
     * @since 9
     */
    OH_HUKS_AES_KEY_SIZE_512 = 512,

    /**
     * @brief Curve25519 key of 256 bits.
     *
     * @since 9
     */
    OH_HUKS_CURVE25519_KEY_SIZE_256 = 256,

    /**
     * @brief DH key of 2048 bits.
     *
     * @since 9
     */
    OH_HUKS_DH_KEY_SIZE_2048 = 2048,
    /**
     * @brief DH key of 3072 bits.
     *
     * @since 9
     */
    OH_HUKS_DH_KEY_SIZE_3072 = 3072,
    /**
     * @brief DH key of 4096 bits.
     *
     * @since 9
     */
    OH_HUKS_DH_KEY_SIZE_4096 = 4096,

    /**
     * @brief SM2 key of 256 bits.
     *
     * @since 9
     */
    OH_HUKS_SM2_KEY_SIZE_256 = 256,
    /**
     * @brief SM4 key of 128 bits.
     *
     * @since 9
     */
    OH_HUKS_SM4_KEY_SIZE_128 = 128,

    /**
     * @brief DES key of 64 bits.
     *
     * @since 18
     */
    OH_HUKS_DES_KEY_SIZE_64 = 64,
    /**
     * @brief 3DES key of 128 bits.
     *
     * @since 18
     */
    OH_HUKS_3DES_KEY_SIZE_128 = 128,
    /**
     * @brief 3DES key of 192 bits.
     *
     * @since 18
     */
    OH_HUKS_3DES_KEY_SIZE_192 = 192,
} OH_Huks_KeySize;

/**
 * @brief Enumerates the algorithms for keys.
 *
 * @since 9
 */
typedef enum OH_Huks_KeyAlg {
    /**
     * @brief RSA.
     *
     * @since 9
     */
    OH_HUKS_ALG_RSA = 1,
    /**
     * @brief ECC.
     *
     * @since 9
     */
    OH_HUKS_ALG_ECC = 2,
    /**
     * @brief DSA.
     *
     * @since 9
     */
    OH_HUKS_ALG_DSA = 3,

    /**
     * @brief AES.
     *
     * @since 9
     */
    OH_HUKS_ALG_AES = 20,
    /**
     * @brief HMAC.
     *
     * @since 9
     */
    OH_HUKS_ALG_HMAC = 50,
    /**
     * @brief HKDF.
     *
     * @since 9
     */
    OH_HUKS_ALG_HKDF = 51,
    /**
     * @brief PBKDF2.
     *
     * @since 9
     */
    OH_HUKS_ALG_PBKDF2 = 52,

    /**
     * @brief ECDH.
     *
     * @since 9
     */
    OH_HUKS_ALG_ECDH = 100,
    /**
     * @brief X25519.
     *
     * @since 9
     */
    OH_HUKS_ALG_X25519 = 101,
    /**
     * @brief ED25519.
     *
     * @since 9
     */
    OH_HUKS_ALG_ED25519 = 102,
    /**
     * @brief DH.
     *
     * @since 9
     */
    OH_HUKS_ALG_DH = 103,

    /**
     * @brief ShangMi2 (SM2).
     *
     * @since 9
     */
    OH_HUKS_ALG_SM2 = 150,
    /**
     * @brief SM3.
     *
     * @since 9
     */
    OH_HUKS_ALG_SM3 = 151,
    /**
     * @brief SM4.
     *
     * @since 9
     */
    OH_HUKS_ALG_SM4 = 152,

    /**
     * @brief DES.
     *
     * @since 18
     */
    OH_HUKS_ALG_DES = 160,
    /**
     * @brief 3DES.
     *
     * @since 18
     */
    OH_HUKS_ALG_3DES = 161,
    /**
     * @brief CMAC.
     *
     * @since 18
     */
    OH_HUKS_ALG_CMAC = 162,
} OH_Huks_KeyAlg;

/**
 * @brief Enumerates the algorithm suites that can be used for importing of a key in ciphertext.
 * <br>Key material format for **OH_HUKS_UNWRAP_SUITE_X25519_AES_256_GCM_NOPADDING**.
 * <br>| x25519_plain_pubkey_length  (4 Byte) | x25519_plain_pubkey |  agreekey_aad_length (4 Byte) | agreekey_aad
 * <br>|   agreekey_nonce_length     (4 Byte) |   agreekey_nonce    | agreekey_aead_tag_len(4 Byte) | agreekey_aead_tag
 * <br>|    kek_enc_data_length      (4 Byte) |    kek_enc_data     |    kek_aad_length    (4 Byte) | kek_aad
 * <br>|      kek_nonce_length       (4 Byte) |      kek_nonce      |   kek_aead_tag_len   (4 Byte) | kek_aead_tag
 * <br>|   key_material_size_len     (4 Byte) |  key_material_size  |   key_mat_enc_length (4 Byte) | key_mat_enc_data
 *
 * <br>Key material format for **OH_HUKS_UNWRAP_SUITE_ECDH_AES_256_GCM_NOPADDING**.
 * <br>|  ECC_plain_pubkey_length    (4 Byte) |  ECC_plain_pubkey   |  agreekey_aad_length (4 Byte) | agreekey_aad
 * <br>|   agreekey_nonce_length     (4 Byte) |   agreekey_nonce    | agreekey_aead_tag_len(4 Byte) | agreekey_aead_tag
 * <br>|    kek_enc_data_length      (4 Byte) |    kek_enc_data     |    kek_aad_length    (4 Byte) | kek_aad
 * <br>|      kek_nonce_length       (4 Byte) |      kek_nonce      |   kek_aead_tag_len   (4 Byte) | kek_aead_tag
 * <br>|   key_material_size_len     (4 Byte) |  key_material_size  |   key_mat_enc_length (4 Byte) | key_mat_enc_data
 *
 * <br>Key material format for **OH_HUKS_UNWRAP_SUITE_SM2_SM4_ECB_NOPADDING**.
 * <br>|     kek_SM4_enc_length      (4 Byte) |      EN_SM4_key     | importkey_enc_length (4 Byte) | importkey_enc
 *
 * @since 9
 */
typedef enum OH_Huks_AlgSuite {
    /**
     * @brief Key material in Length-Value format, using X25519 for key agreement and AES-256-GCM for encryption and
     * decryption. For details about the material format, see the preceding description.
     *
     * @since 9
     */
    OH_HUKS_UNWRAP_SUITE_X25519_AES_256_GCM_NOPADDING = 1,

    /**
     * @brief Key material in Length-Value format, using ECDH-p256 for key agreement and AES-256-GCM for encryption and
     * decryption. For details about the material format, see the preceding description.
     *
     * @since 9
     */
    OH_HUKS_UNWRAP_SUITE_ECDH_AES_256_GCM_NOPADDING = 2,
    /**
     * @brief Key material in Length-Value format, using the temporary SM4 key to encrypt the imported key and using
     * the SM2 key that has been imported to HUKS to encrypt the SM4 key. For details about the material format, see
     * the preceding description.
     *
     * @since 23
     */
    OH_HUKS_UNWRAP_SUITE_SM2_SM4_ECB_NOPADDING = 5,
} OH_Huks_AlgSuite;

/**
 * @brief Enumerates the types of the key generated.
 *
 * @since 9
 */
typedef enum OH_Huks_KeyGenerateType {
    /**
     * @brief Key generated by default.
     *
     * @since 9
     */
    OH_HUKS_KEY_GENERATE_TYPE_DEFAULT = 0,
    /**
     * @brief Derived key.
     *
     * @since 9
     */
    OH_HUKS_KEY_GENERATE_TYPE_DERIVE = 1,
    /**
     * @brief Key generated by key agreement.
     *
     * @since 9
     */
    OH_HUKS_KEY_GENERATE_TYPE_AGREE = 2,
} OH_Huks_KeyGenerateType;

/**
 * @brief Enumerates the key generation types.
 *
 * @since 9
 */
typedef enum OH_Huks_KeyFlag {
    /**
     * @brief Import a public key using a function.
     *
     * @since 9
     */
    OH_HUKS_KEY_FLAG_IMPORT_KEY = 1,
    /**
     * @brief Generate a key by using a function.
     *
     * @since 9
     */
    OH_HUKS_KEY_FLAG_GENERATE_KEY = 2,
    /**
     * @brief Generate a key by using a key agreement function.
     *
     * @since 9
     */
    OH_HUKS_KEY_FLAG_AGREE_KEY = 3,
    /**
     * @brief Derive a key by using a function.
     *
     * @since 9
     */
    OH_HUKS_KEY_FLAG_DERIVE_KEY = 4,
} OH_Huks_KeyFlag;

/**
 * @brief Enumerates the key storage types.
 *
 * @since 9
 */
typedef enum OH_Huks_KeyStorageType {
    /**
     * @brief Return the key to the service via the API.
     *
     * @since 9
     */
    OH_HUKS_STORAGE_TEMP = 0,
    /**
     * @brief Store the key in HUKS.
     *
     * @since 9
     */
    OH_HUKS_STORAGE_PERSISTENT = 1,
    /**
     * @brief Store the key generated from key derivation or key agreement in HUKS.
     *
     * @since 9
     */
    OH_HUKS_STORAGE_ONLY_USED_IN_HUKS = 2,
    /**
     * @brief Return the key generated from key derivation or key agreement to the service.
     *
     * @since 9
     */
    OH_HUKS_STORAGE_KEY_EXPORT_ALLOWED = 3,
} OH_Huks_KeyStorageType;

/**
 * @brief Enumerates the types of the key to import. By default, a public key is imported. This field is not required
 * when a symmetric key is imported.
 *
 * @since 9
 */
typedef enum OH_Huks_ImportKeyType {
    /**
     * @brief Public key.
     *
     * @since 9
     */
    OH_HUKS_KEY_TYPE_PUBLIC_KEY = 0,
    /**
     * @brief Private key.
     *
     * @since 9
     */
    OH_HUKS_KEY_TYPE_PRIVATE_KEY = 1,
    /**
     * @brief Public and private key pair.
     *
     * @since 9
     */
    OH_HUKS_KEY_TYPE_KEY_PAIR = 2,
} OH_Huks_ImportKeyType;

/**
 * @brief Enumerates the length types of the salt value in PSS padding mode of the RSA algorithm.
 *
 * @since 10
 */
typedef enum OH_Huks_RsaPssSaltLenType {
    /**
     * @brief The salt length is set to the digest length.
     *
     * @since 10
     */
    OH_HUKS_RSA_PSS_SALT_LEN_DIGEST = 0,
    /**
     * @brief The salt length is set to the maximum length.
     *
     * @since 10
     */
    OH_HUKS_RSA_PSS_SALT_LEN_MAX = 1,
} OH_Huks_RsaPssSaltLenType;

/**
 * @brief Enumerates error codes.
 *
 * @since 9
 */
typedef enum OH_Huks_ErrCode {
    /**
     * @brief Success.
     *
     * @since 9
     */
    OH_HUKS_SUCCESS = 0,
    /**
     * @brief Permission verification failed.
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_PERMISSION_FAIL = 201,
    /**
     * @brief Invalid parameter (universal).
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT = 401,
    /**
     * @brief This API is not supported.
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_NOT_SUPPORTED_API = 801,

    /**
     * @brief The feature is not supported.
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_FEATURE_NOT_SUPPORTED = 12000001,
    /**
     * @brief Key algorithm parameters are missing.
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_MISSING_CRYPTO_ALG_ARGUMENT = 12000002,
    /**
     * @brief Invalid key algorithm parameter.
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_INVALID_CRYPTO_ALG_ARGUMENT = 12000003,
    /**
     * @brief File operation failed.
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_FILE_OPERATION_FAIL = 12000004,
    /**
     * @brief The process communication failed.
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_COMMUNICATION_FAIL = 12000005,
    /**
     * @brief Crypto operation failed.
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_CRYPTO_FAIL = 12000006,
    /**
     * @brief Failed to access the key because the authentication token has expired.
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_KEY_AUTH_PERMANENTLY_INVALIDATED = 12000007,
    /**
     * @brief Failed to access the key because the authentication token verification failed.
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_KEY_AUTH_VERIFY_FAILED = 12000008,
    /**
     * @brief Failed to access the key because the authentication token timed out.
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_KEY_AUTH_TIME_OUT = 12000009,
    /**
     * @brief The number of key operation sessions has reached the limit.
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_SESSION_LIMIT = 12000010,
    /**
     * @brief The specified object does not exist.
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_ITEM_NOT_EXIST = 12000011,
    /**
     * @brief Internal error.
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_INTERNAL_ERROR = 12000012,
    /**
     * @brief The authentication credential does not exist.
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_CREDENTIAL_NOT_EXIST = 12000013,
    /**
     * @brief Insufficient memory.
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY = 12000014,
    /**
     * @brief Failed to invoke the service.
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_CALL_SERVICE_FAILED = 12000015,
    /**
     * @brief The lock screen password required is not set.
     *
     * @since 11
     */
    OH_HUKS_ERR_CODE_DEVICE_PASSWORD_UNSET = 12000016,
    /**
     * @brief A key with the same name already exists.
     *
     * @since 20
     */
    OH_HUKS_ERR_CODE_KEY_ALREADY_EXIST = 12000017,
    /**
     * @brief An input parameter is invalid.
     *
     * @since 20
     */
    OH_HUKS_ERR_CODE_INVALID_ARGUMENT = 12000018,

    /**
     * @brief The specified object already exists.
     *
     * @since 22
     */
    OH_HUKS_ERR_CODE_ITEM_EXISTS = 12000019,

    /**
     * @brief The provider or UKey internal execution fails.
     *
     * @since 22
     */
    OH_HUKS_ERR_CODE_EXTERNAL_MODULE = 12000020,

    /**
     * @brief The PIN is locked.
     *
     * @since 22
     */
    OH_HUKS_ERR_CODE_PIN_LOCKED = 12000021,

    /**
     * @brief Incorrect PIN.
     *
     * @since 22
     */
    OH_HUKS_ERR_CODE_PIN_INCORRECT = 12000022,

    /**
     * @brief PIN authentication failed.
     *
     * @since 22
     */
    OH_HUKS_ERR_CODE_PIN_NO_AUTH = 12000023,

    /**
     * @brief The provider or UKey resources are being used.
     *
     * @since 22
     */
    OH_HUKS_ERR_CODE_BUSY = 12000024,

    /**
     * @brief The resource limit is exceeded.
     *
     * @since 22
     */
    OH_HUKS_ERR_CODE_EXCEED_LIMIT = 12000025,

    /**
     * @brief The network is unavailable.
     * @since 26.1.0
     */
    OH_HUKS_ERR_CODE_NETWORK_UNAVAILABLE = 12000027
} OH_Huks_ErrCode;

/**
 * @brief Enumerates parameter types in a parameter set.
 *
 * @see OH_Huks_Param
 *
 * @since 9
 */
typedef enum OH_Huks_TagType {
    /**
     * @brief Invalid tag type.
     *
     * @since 9
     */
    OH_HUKS_TAG_TYPE_INVALID = 0 << 28,
    /**
     * @brief int32_t.
     *
     * @since 9
     */
    OH_HUKS_TAG_TYPE_INT = 1 << 28,
    /**
     * @brief uint32_t.
     *
     * @since 9
     */
    OH_HUKS_TAG_TYPE_UINT = 2 << 28,
    /**
     * @brief uint64_t.
     *
     * @since 9
     */
    OH_HUKS_TAG_TYPE_ULONG = 3 << 28,
    /**
     * @brief Boolean.
     *
     * @since 9
     */
    OH_HUKS_TAG_TYPE_BOOL = 4 << 28,
    /**
     * @brief {@link OH_Huks_Blob}.
     *
     * @since 9
     */
    OH_HUKS_TAG_TYPE_BYTES = 5 << 28,
} OH_Huks_TagType;

/**
 * @brief Enumerates the user authentication types in key access control.
 *
 * @since 9
 */
typedef enum OH_Huks_UserAuthType {
    /**
     * @brief Fingerprint authentication.
     *
     * @since 9
     */
    OH_HUKS_USER_AUTH_TYPE_FINGERPRINT = 1 << 0,
    /**
     * @brief Facial authentication.
     *
     * @since 9
     */
    OH_HUKS_USER_AUTH_TYPE_FACE = 1 << 1,
    /**
     * @brief PIN authentication.
     *
     * @since 9
     */
    OH_HUKS_USER_AUTH_TYPE_PIN = 1 << 2,
    /**
     * @brief TUI PIN authentication.
     *
     * @since 20
     */
    OH_HUKS_USER_AUTH_TYPE_TUI_PIN = 1 << 5,
} OH_Huks_UserAuthType;

/**
 * @brief Enumerates the rules for invalidating a key.
 *
 * @since 9
 */
typedef enum OH_Huks_AuthAccessType {
    /**
     * @brief The key becomes invalid after the password is cleared.
     *
     * @since 9
     */
    OH_HUKS_AUTH_ACCESS_INVALID_CLEAR_PASSWORD = 1 << 0,
    /**
     * @brief The key becomes invalid after a new biometric feature is enrolled.
     *
     * @since 9
     */
    OH_HUKS_AUTH_ACCESS_INVALID_NEW_BIO_ENROLL = 1 << 1,
    /**
     * @brief The key is always valid.
     *
     * @since 11
     */
    OH_HUKS_AUTH_ACCESS_ALWAYS_VALID = 1 << 2,
} OH_Huks_AuthAccessType;

/**
 * @brief Enumerates the security levels for storing the key generated or imported.
 *
 * @since 11
 */
typedef enum OH_Huks_AuthStorageLevel {
    /**
     * @brief The key can be accessed only after the device is started.
     *
     * @since 11
     */
    OH_HUKS_AUTH_STORAGE_LEVEL_DE = 0,
    /**
     * @brief The key can be accessed only after the first unlock of the device.
     *
     * @since 11
     */
    OH_HUKS_AUTH_STORAGE_LEVEL_CE = 1,
    /**
     * @brief The key can be accessed only when the device is unlocked.
     *
     * @since 11
     */
    OH_HUKS_AUTH_STORAGE_LEVEL_ECE = 2,
} OH_Huks_AuthStorageLevel;

/**
 * @brief Enumerates the user authentication modes in key access control.
 *
 * @since 12
 */
typedef enum OH_Huks_UserAuthMode {
    /**
     * @brief Local authentication.
     *
     * @since 12
     */
    OH_HUKS_USER_AUTH_MODE_LOCAL = 0,
    /**
     * @brief Cross-device collaborative authentication.
     *
     * @since 12
     */
    OH_HUKS_USER_AUTH_MODE_COAUTH = 1,
} OH_Huks_UserAuthMode;

/**
 * @brief Enumerates the types of the challenge generated when a key is used.
 *
 * @see OH_Huks_ChallengePosition
 *
 * @since 9
 */
typedef enum OH_Huks_ChallengeType {
    /**
     * @brief Normal challenge, which is of 32 bytes by default.
     *
     * @since 9
     */
    OH_HUKS_CHALLENGE_TYPE_NORMAL = 0,
    /**
     * @brief Custom challenge, which supports only one authentication for multiple keys. The valid value of a custom
     * challenge is of 8 bytes.
     *
     * @since 9
     */
    OH_HUKS_CHALLENGE_TYPE_CUSTOM = 1,
    /**
     * @brief Challenge is not required.
     *
     * @since 9
     */
    OH_HUKS_CHALLENGE_TYPE_NONE = 2,
} OH_Huks_ChallengeType;

/**
 * @brief Enumerates the positions of the 8-byte valid value in a custom challenge generated. Only four positions are
 * supported.
 *
 * @since 9
 */
typedef enum OH_Huks_ChallengePosition {
    /**
     * @brief Bytes 0 to 7.
     *
     * @since 9
     */
    OH_HUKS_CHALLENGE_POS_0 = 0,
    /**
     * @brief Bytes 8 to 15.
     *
     * @since 9
     */
    OH_HUKS_CHALLENGE_POS_1 = 1,
    /**
     * @brief Bytes 16 to 23.
     *
     * @since 9
     */
    OH_HUKS_CHALLENGE_POS_2 = 2,
    /**
     * @brief Bytes 24 to 31.
     *
     * @since 9
     */
    OH_HUKS_CHALLENGE_POS_3 = 3,
} OH_Huks_ChallengePosition;

/**
 * @brief Enumerates the signature types of the key generated or imported.
 *
 * @since 9
 */
typedef enum OH_Huks_SecureSignType {
    /**
     * @brief The signature carries authentication information. This field is specified when a key is generated or
     * imported. When the key is used for signing, the data will be added with the authentication information and then
     * be signed.
     * Note: The carried authentication information includes identity information. You need to describe the purpose,
     * retention policy, and destruction method of the identity information in the privacy statement.
     *
     * @since 9
     */
    OH_HUKS_SECURE_SIGN_WITH_AUTHINFO = 1,
} OH_Huks_SecureSignType;

/**
 * @brief Key type.
 *
 * @since 22
 */
typedef enum OH_Huks_KeyClassType {
    /**
     * @brief Default type. The key is stored in HUKS.
     *
     * @since 22
     */
    OH_HUKS_KEY_CLASS_DEFAULT = 0,
    /**
     * @brief The key is stored in an external encryption capability provider.
     *
     * @since 22
     */
    OH_HUKS_KEY_CLASS_EXTENSION = 1,
} OH_Huks_KeyClassType;

/**
 * @brief Enumerates the wrap types of the key generated or imported.
 *
 * @since 20
 */
typedef enum OH_Huks_KeyWrapType {
    /**
     * @brief Wrap type of the unique hardware key.
     *
     * @since 20
     */
    OH_HUKS_KEY_WRAP_TYPE_HUK_BASED = 2,
} OH_Huks_KeyWrapType;

/**
 * @brief Enumerates the tags contained in a parameter set.
 * <br>1 to 200: key parameter tag values.
 * <br>301 to 500: tag values related to access control and authentication of key usage.
 * <br>501 to 600: tag values related to key authentication.
 * <br>601 to 1000: reserved values for other types of tag values.
 * <br>1001 to 9999: extended tag values.
 * <br>11000 to 12000: reserved values.
 * <br>20001 to N: reserved tag values.
 *
 * @since 9
 */
typedef enum OH_Huks_Tag {
    /**
     * @brief Algorithm type. For details, see {@link OH_Huks_KeyAlg}.
     *
     * @since 9
     */
    OH_HUKS_TAG_ALGORITHM = OH_HUKS_TAG_TYPE_UINT | 1,
    /**
     * @brief Key purpose. For details, see {@link OH_Huks_KeyPurpose}.
     *
     * @since 9
     */
    OH_HUKS_TAG_PURPOSE = OH_HUKS_TAG_TYPE_UINT | 2,
    /**
     * @brief Key length, in bits. For details, see {@link OH_Huks_KeySize}.
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_SIZE = OH_HUKS_TAG_TYPE_UINT | 3,
    /**
     * @brief Digest algorithm. For details, see {@link OH_Huks_KeyDigest}.
     *
     * @since 9
     */
    OH_HUKS_TAG_DIGEST = OH_HUKS_TAG_TYPE_UINT | 4,
    /**
     * @brief Padding algorithm. For details, see {@link OH_Huks_KeyPadding}.
     *
     * @since 9
     */
    OH_HUKS_TAG_PADDING = OH_HUKS_TAG_TYPE_UINT | 5,
    /**
     * @brief Encryption mode. For details, see {@link OH_Huks_CipherMode}.
     *
     * @since 9
     */
    OH_HUKS_TAG_BLOCK_MODE = OH_HUKS_TAG_TYPE_UINT | 6,
    /**
     * @brief Enumerates key types.
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_TYPE = OH_HUKS_TAG_TYPE_UINT | 7,
    /**
     * @brief Associated authentication data.
     *
     * @since 9
     */
    OH_HUKS_TAG_ASSOCIATED_DATA = OH_HUKS_TAG_TYPE_BYTES | 8,
    /**
     * @brief      **NONCE** field for key encryption and decryption.
     *
     * @since 9
     */
    OH_HUKS_TAG_NONCE = OH_HUKS_TAG_TYPE_BYTES | 9,
    /**
     * @brief Initialized vector (IV).
     *
     * @since 9
     */
    OH_HUKS_TAG_IV = OH_HUKS_TAG_TYPE_BYTES | 10,
    /**
     * @brief Information generated during key derivation.
     *
     * @since 9
     */
    OH_HUKS_TAG_INFO = OH_HUKS_TAG_TYPE_BYTES | 11,
    /**
     * @brief Salt value used for key derivation.
     *
     * @since 9
     */
    OH_HUKS_TAG_SALT = OH_HUKS_TAG_TYPE_BYTES | 12,
    /**
     * @brief Number of iterations for key derivation.
     *
     * @since 9
     */
    OH_HUKS_TAG_ITERATION = OH_HUKS_TAG_TYPE_UINT | 14,

    /**
     * @brief Type of the generated key. For details, see {@link OH_Huks_KeyGenerateType}.
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_GENERATE_TYPE = OH_HUKS_TAG_TYPE_UINT | 15,
    /**
     * @brief Algorithm used in key agreement.
     *
     * @since 9
     */
    OH_HUKS_TAG_AGREE_ALG = OH_HUKS_TAG_TYPE_UINT | 19,
    /**
     * @brief Alias of the public key used for key agreement.
     *
     * @since 9
     */
    OH_HUKS_TAG_AGREE_PUBLIC_KEY_IS_KEY_ALIAS = OH_HUKS_TAG_TYPE_BOOL | 20,
    /**
     * @brief Alias of the private key used for key agreement.
     *
     * @since 9
     */
    OH_HUKS_TAG_AGREE_PRIVATE_KEY_ALIAS = OH_HUKS_TAG_TYPE_BYTES | 21,
    /**
     * @brief Public key used for key agreement.
     *
     * @since 9
     */
    OH_HUKS_TAG_AGREE_PUBLIC_KEY = OH_HUKS_TAG_TYPE_BYTES | 22,
    /**
     * @brief Key alias.
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_ALIAS = OH_HUKS_TAG_TYPE_BYTES | 23,
    /**
     * @brief Size of the derived key, in bytes.
     *
     * @since 9
     */
    OH_HUKS_TAG_DERIVE_KEY_SIZE = OH_HUKS_TAG_TYPE_UINT | 24,
    /**
     * @brief Type of the imported key. For details, see {@link OH_Huks_ImportKeyType}.
     *
     * @since 9
     */
    OH_HUKS_TAG_IMPORT_KEY_TYPE = OH_HUKS_TAG_TYPE_UINT | 25,
    /**
     * @brief Suite of the imported encryption key. For details, see {@link OH_Huks_AlgSuite}.
     *
     * @since 9
     */
    OH_HUKS_TAG_UNWRAP_ALGORITHM_SUITE = OH_HUKS_TAG_TYPE_UINT | 26,
    /**
     * @brief Storage type of the derived key or key produced after key agreement. For details, see
     * {@link OH_Huks_KeyStorageType}.
     *
     * @since 9
     */
    OH_HUKS_TAG_DERIVED_AGREED_KEY_STORAGE_FLAG = OH_HUKS_TAG_TYPE_UINT | 29,
    /**
     * @brief Salt length type when the padding mode of the RSA algorithm is PSS. For details, see
     * {@link OH_Huks_RsaPssSaltLenType}.
     *
     * @since 9
     */
    OH_HUKS_TAG_RSA_PSS_SALT_LEN_TYPE = OH_HUKS_TAG_TYPE_UINT | 30,

    /**
     * @brief All users in the multi-user scenario.
     *
     * @since 9
     */
    OH_HUKS_TAG_ALL_USERS = OH_HUKS_TAG_TYPE_BOOL | 301,
    /**
     * @brief Multi-user ID.
     *
     * @since 9
     */
    OH_HUKS_TAG_USER_ID = OH_HUKS_TAG_TYPE_UINT | 302,
    /**
     * @brief Whether key access control is required.
     *
     * @since 9
     */
    OH_HUKS_TAG_NO_AUTH_REQUIRED = OH_HUKS_TAG_TYPE_BOOL | 303,
    /**
     * @brief User authentication mode in key access control. For details, see {@link OH_Huks_UserAuthType}.
     *
     * @since 9
     */
    OH_HUKS_TAG_USER_AUTH_TYPE = OH_HUKS_TAG_TYPE_UINT | 304,
    /**
     * @brief Timeout duration for key access in key access control, in seconds.
     *
     * @since 9
     */
    OH_HUKS_TAG_AUTH_TIMEOUT = OH_HUKS_TAG_TYPE_UINT | 305,
    /**
     * @brief Authentication token for the key.
     *
     * @since 9
     */
    OH_HUKS_TAG_AUTH_TOKEN = OH_HUKS_TAG_TYPE_BYTES | 306,
    /**
     * @brief Key access control type, which must be set together with the user authentication type. For details, see
     * {@link OH_Huks_AuthAccessType}.
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_AUTH_ACCESS_TYPE = OH_HUKS_TAG_TYPE_UINT | 307,
    /**
     * @brief Signature type for the key to be generated or imported.
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_SECURE_SIGN_TYPE = OH_HUKS_TAG_TYPE_UINT | 308,
    /**
     * @brief Challenge type. For details, see {@link OH_Huks_ChallengeType}.
     *
     * @since 9
     */
    OH_HUKS_TAG_CHALLENGE_TYPE = OH_HUKS_TAG_TYPE_UINT | 309,
    /**
     * @brief Position of the 8-byte valid value in a custom challenge. For details, see
     * {@link OH_Huks_ChallengePosition}.
     *
     * @since 9
     */
    OH_HUKS_TAG_CHALLENGE_POS = OH_HUKS_TAG_TYPE_UINT | 310,

    /**
     * @brief Type of the key authentication purpose.
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_AUTH_PURPOSE = OH_HUKS_TAG_TYPE_UINT | 311,

    /**
     * @brief Security levels for storing the key. For details, see {@link OH_Huks_AuthStorageLevel}.
     *
     * @since 11
     */
    OH_HUKS_TAG_AUTH_STORAGE_LEVEL = OH_HUKS_TAG_TYPE_UINT | 316,

    /**
     * @brief User authentication mode in key access control. For details, see {@link OH_Huks_UserAuthMode}.
     *
     * @since 12
     */
    OH_HUKS_TAG_USER_AUTH_MODE = OH_HUKS_TAG_TYPE_UINT | 319,
    
    /**
     * @brief Challenge value used in the attestation.
     *
     * @since 9
     */
    OH_HUKS_TAG_ATTESTATION_CHALLENGE = OH_HUKS_TAG_TYPE_BYTES | 501,
    /**
     * @brief ID of the application that has the key during key authentication.
     *
     * @since 9
     */
    OH_HUKS_TAG_ATTESTATION_APPLICATION_ID = OH_HUKS_TAG_TYPE_BYTES | 502,
    /**
     * @brief Key alias.
     *
     * @since 9
     */
    OH_HUKS_TAG_ATTESTATION_ID_ALIAS = OH_HUKS_TAG_TYPE_BYTES | 511,
    /**
     * @brief Security level used in the attestation.
     *
     * @since 9
     */
    OH_HUKS_TAG_ATTESTATION_ID_SEC_LEVEL_INFO = OH_HUKS_TAG_TYPE_BYTES | 514,
    /**
     * @brief Version information used in the attestation.
     *
     * @since 9
     */
    OH_HUKS_TAG_ATTESTATION_ID_VERSION_INFO = OH_HUKS_TAG_TYPE_BYTES | 515,
    /**
     * @brief Whether to overwrite the key with the same name.
     *
     * @since 20
     */
    OH_HUKS_TAG_KEY_OVERRIDE = OH_HUKS_TAG_TYPE_BOOL | 520,
    /**
     * @brief Length of the specified AEAD in CCM mode, in bytes.
     *
     * @since 22
     */
    OH_HUKS_TAG_AE_TAG_LEN = OH_HUKS_TAG_TYPE_UINT | 521,
    /**
     * @brief Key type, which is used to distinguish the key managed by HUKS on the device from the key stored in an
     * external device.
     *
     * @since 22
     */
    OH_HUKS_TAG_KEY_CLASS = OH_HUKS_TAG_TYPE_UINT | 522,
    /**
     * @brief Group ID. Keys can be shared among the same group of developers with the same developer ID.
     *
     * @since 23
     */
    OH_HUKS_TAG_KEY_ACCESS_GROUP = OH_HUKS_TAG_TYPE_BYTES | 523,
    /**
     * @brief Asynchronous timeout interval, in seconds. The value can be customized based on the service logic.
     *
     * @since 26.0.1
     */
    OH_HUKS_TAG_TIMEOUT = OH_HUKS_TAG_TYPE_UINT | 529,

    /**
     * @brief Whether it is a key alias.
     *
     * @since 9
     */
    OH_HUKS_TAG_IS_KEY_ALIAS = OH_HUKS_TAG_TYPE_BOOL | 1001,
    /**
     * @brief Key storage type. For details, see {@link OH_Huks_KeyStorageType}.
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_STORAGE_FLAG = OH_HUKS_TAG_TYPE_UINT | 1002,
    /**
     * @brief Whether to allow the key to be wrapped.
     *
     * @since 9
     */
    OH_HUKS_TAG_IS_ALLOWED_WRAP = OH_HUKS_TAG_TYPE_BOOL | 1003,
    /**
     * @brief Key wrap type.
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_WRAP_TYPE = OH_HUKS_TAG_TYPE_UINT | 1004,
    /**
     * @brief Authentication ID.
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_AUTH_ID = OH_HUKS_TAG_TYPE_BYTES | 1005,
    /**
     * @brief Key role.
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_ROLE = OH_HUKS_TAG_TYPE_UINT | 1006,
    /**
     * @brief Key flag. For details, see {@link OH_Huks_KeyFlag}.
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_FLAG = OH_HUKS_TAG_TYPE_UINT | 1007,
    /**
     * @brief Whether the invocation is asynchronous.
     *
     * @since 9
     */
    OH_HUKS_TAG_IS_ASYNCHRONIZED = OH_HUKS_TAG_TYPE_UINT | 1008,
    /**
     * @brief Key domain.
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_DOMAIN = OH_HUKS_TAG_TYPE_UINT | 1011,
    /**
     * @brief Whether the key is accessible only when the user sets a lock screen password.
     * <br> **true** indicates that the key can be generated and used only when a password is set. **false** indicates
     * that the key can be generated and used without setting a password.
     *
     * @since 11
     */
    OH_HUKS_TAG_IS_DEVICE_PASSWORD_SET = OH_HUKS_TAG_TYPE_BOOL | 1012,

    /**
     * @brief AEAD in GCM mode.
     *
     * @since 9
     */
    OH_HUKS_TAG_AE_TAG = OH_HUKS_TAG_TYPE_BYTES | 10009,


    /**
     * @brief Symmetric key data.
     *
     * @since 9
     */
    OH_HUKS_TAG_SYMMETRIC_KEY_DATA = OH_HUKS_TAG_TYPE_BYTES | 20001,
    /**
     * @brief Public key data of the asymmetric key pair.
     *
     * @since 9
     */
    OH_HUKS_TAG_ASYMMETRIC_PUBLIC_KEY_DATA = OH_HUKS_TAG_TYPE_BYTES | 20002,
    /**
     * @brief Private key data of the asymmetric key pair.
     *
     * @since 9
     */
    OH_HUKS_TAG_ASYMMETRIC_PRIVATE_KEY_DATA = OH_HUKS_TAG_TYPE_BYTES | 20003,
} OH_Huks_Tag;

/**
 * @brief Defines the return data, including the result code and message.
 *
 * @since 9
 */
typedef struct OH_Huks_Result {
    /**
     * @brief Status code. For details, see {@link OH_Huks_ErrCode}.
     *
     * @since 9
     */
    int32_t errorCode;
    /**
     * @brief Description of the result code.
     *
     * @since 9
     */
    const char *errorMsg;
    /**
     * @brief Other data.
     *
     * @since 9
     */
    uint8_t *data;
} OH_Huks_Result;

/**
 * @brief Defines the struct of a binary large object (BLOB).
 *
 * @since 9
 */
typedef struct OH_Huks_Blob {
    /**
     * @brief Data size, in bytes.
     *
     * @since 9
     */
    uint32_t size;
    /**
     * @brief Pointer to the data.
     *
     * @since 9
     */
    uint8_t *data;
} OH_Huks_Blob;

/**
 * @brief Defines the types of the parameters in a parameter set.
 *
 * @since 9
 */
typedef struct OH_Huks_Param {
    /**
     * @brief Tag value.
     *
     * @since 9
     */
    uint32_t tag;

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc11-extensions"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
#endif
    /**
     * @brief Tag content.
     *
     * @since 9
     */
    union {
        /**
         * @brief Parameter of the Boolean type.
         *
         * @since 9
         */
        bool boolParam;
        /**
         * @brief Parameter of the int32_t type.
         *
         * @since 9
         */
        int32_t int32Param;
        /**
         * @brief Parameter of the uint32_t type.
         *
         * @since 9
         */
        uint32_t uint32Param;
        /**
         * @brief Parameter of the uint64_t type.
         *
         * @since 9
         */
        uint64_t uint64Param;
        /**
         * @brief Parameter of the OH_Huks_Blob type.
         *
         * @since 9
         */
        struct OH_Huks_Blob blob;
    };
#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
} OH_Huks_Param;

/**
 * @brief Defines the struct of a parameter set.
 *
 * @since 9
 */
typedef struct OH_Huks_ParamSet {
    /**
     * @brief Memory size of the parameter set, in bytes.
     *
     * @since 9
     */
    uint32_t paramSetSize;
    /**
     * @brief Number of parameters.
     *
     * @since 9
     */
    uint32_t paramsCnt;
    /**
     * @brief Parameter array.
     *
     * @since 9
     */
    struct OH_Huks_Param params[];
} OH_Huks_ParamSet;

/**
 * @brief Defines the struct of a certificate chain.
 *
 * @since 9
 */
typedef struct OH_Huks_CertChain {
    /**
     * @brief Pointer to the certificate data.
     *
     * @since 9
     */
    struct OH_Huks_Blob *certs;
    /**
     * @brief Number of certificates.
     *
     * @since 9
     */
    uint32_t certsCount;
} OH_Huks_CertChain;

/**
 * @brief Defines the struct of key information.
 *
 * @since 9
 */
typedef struct OH_Huks_KeyInfo {
    /**
     * @brief Key alias.
     *
     * @since 9
     */
    struct OH_Huks_Blob alias;
    /**
     * @brief Pointer to the key parameter set.
     *
     * @since 9
     */
    struct OH_Huks_ParamSet *paramSet;
} OH_Huks_KeyInfo;

/**
 * @brief Defines the struct of a public key.
 *
 * @since 9
 */
typedef struct OH_Huks_PubKeyInfo {
    /**
     * @brief Algorithm of the public key.
     *
     * @since 9
     */
    enum OH_Huks_KeyAlg keyAlg;
    /**
     * @brief Length of the public key, in bits.
     *
     * @since 9
     */
    uint32_t keySize;
    /**
     * @brief Length of **n** or **X**, in bytes.
     *
     * @since 9
     */
    uint32_t nOrXSize;
    /**
     * @brief Length of **e** or **Y**, in bytes.
     *
     * @since 9
     */
    uint32_t eOrYSize;
    /**
     * @brief Placeholder, intended for memory alignment or reserving space for future algorithmic extensions.
     *
     * @since 9
     */
    uint32_t placeHolder;
} OH_Huks_PubKeyInfo;

/**
 * @brief Defines the struct for an RSA key.
 *
 * @since 9
 */
typedef struct OH_Huks_KeyMaterialRsa {
    /**
     * @brief Algorithm of the key.
     *
     * @since 9
     */
    enum OH_Huks_KeyAlg keyAlg;
    /**
     * @brief Length of the key, in bits.
     *
     * @since 9
     */
    uint32_t keySize;
    /**
     * @brief Length of **n**, in bytes.
     *
     * @since 9
     */
    uint32_t nSize;
    /**
     * @brief Length of **e**, in bytes.
     *
     * @since 9
     */
    uint32_t eSize;
    /**
     * @brief Length of **d**, in bytes.
     *
     * @since 9
     */
    uint32_t dSize;
} OH_Huks_KeyMaterialRsa;

/**
 * @brief Defines the struct for an ECC key.
 *
 * @since 9
 */
typedef struct OH_Huks_KeyMaterialEcc {
    /**
     * @brief Algorithm of the key.
     *
     * @since 9
     */
    enum OH_Huks_KeyAlg keyAlg;
    /**
     * @brief Length of the key, in bits.
     *
     * @since 9
     */
    uint32_t keySize;
    /**
     * @brief Length of **x**, in bytes.
     *
     * @since 9
     */
    uint32_t xSize;
    /**
     * @brief Length of **y**, in bytes.
     *
     * @since 9
     */
    uint32_t ySize;
    /**
     * @brief Length of **z**, in bytes. The value corresponds to the size of the private key d.
     *
     * @since 9
     */
    uint32_t zSize;
} OH_Huks_KeyMaterialEcc;

/**
 * @brief Defines the struct for a DSA key.
 *
 * @since 9
 */
typedef struct OH_Huks_KeyMaterialDsa {
    /**
     * @brief Algorithm of the key.
     *
     * @since 9
     */
    enum OH_Huks_KeyAlg keyAlg;
    /**
     * @brief Length of the key, in bits.
     *
     * @since 9
     */
    uint32_t keySize;
    /**
     * @brief Length of **x**, in bytes.
     *
     * @since 9
     */
    uint32_t xSize;
    /**
     * @brief Length of **y**, in bytes.
     *
     * @since 9
     */
    uint32_t ySize;
    /**
     * @brief Length of **p**, in bytes.
     *
     * @since 9
     */
    uint32_t pSize;
    /**
     * @brief Length of **q**, in bytes.
     *
     * @since 9
     */
    uint32_t qSize;
    /**
     * @brief Length of **g**, in bytes.
     *
     * @since 9
     */
    uint32_t gSize;
} OH_Huks_KeyMaterialDsa;

/**
 * @brief Defines the struct for a DH key.
 *
 * @since 9
 */
typedef struct OH_Huks_KeyMaterialDh {
    /**
     * @brief Algorithm of the key.
     *
     * @since 9
     */
    enum OH_Huks_KeyAlg keyAlg;
    /**
     * @brief Length of the DH key, in bits.
     *
     * @since 9
     */
    uint32_t keySize;
    /**
     * @brief Length of the public key, in bytes.
     *
     * @since 9
     */
    uint32_t pubKeySize;
    /**
     * @brief Length of the private key, in bytes.
     *
     * @since 9
     */
    uint32_t priKeySize;
    /**
     * @brief Reserved field.
     *
     * @since 9
     */
    uint32_t reserved;
} OH_Huks_KeyMaterialDh;

/**
 * @brief Defines the struct of a 25519 key.
 *
 * @since 9
 */
typedef struct OH_Huks_KeyMaterial25519 {
    /**
     * @brief Algorithm of the key.
     *
     * @since 9
     */
    enum OH_Huks_KeyAlg keyAlg;
    /**
     * @brief Length of the 25519 key, in bits.
     *
     * @since 9
     */
    uint32_t keySize;
    /**
     * @brief Length of the public key, in bytes.
     *
     * @since 9
     */
    uint32_t pubKeySize;
    /**
     * @brief Length of the private key, in bytes.
     *
     * @since 9
     */
    uint32_t priKeySize;
    /**
     * @brief Reserved field.
     *
     * @since 9
     */
    uint32_t reserved;
} OH_Huks_KeyMaterial25519;

/**
 * @brief Defines the struct of a key alias set.
 *
 * @since 20
 */
typedef struct OH_Huks_KeyAliasSet {
    /**
     * @brief Number of key alias sets.
     *
     * @since 20
     */
    uint32_t aliasesCnt;
    /**
     * @brief Pointer to the key alias set data.
     *
     * @since 20
     */
    struct OH_Huks_Blob *aliases;
} OH_Huks_KeyAliasSet;

#ifdef __cplusplus
}
#endif

/** @} */
#endif /* NATIVE_OH_HUKS_TYPE_H */
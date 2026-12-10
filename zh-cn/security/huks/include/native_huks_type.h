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
 * @brief 提供通用密钥库（Universal Keystore Kit，HUKS）中的枚举变量、结构体定义、宏定义与错误码。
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
 * @brief AEAD认证标签的字节长度。
 *
 * @since 9
 */
#define OH_HUKS_AE_TAG_LEN 16

/**
 * @brief 每个字节的比特位数。
 *
 * @since 9
 */
#define OH_HUKS_BITS_PER_BYTE 8

/**
 * @brief 密钥最大字节长度。
 *
 * @since 9
 */
#define OH_HUKS_MAX_KEY_SIZE 2048

/**
 * @brief AEAD一次性随机数的字节长度。
 *
 * @since 9
 */
#define OH_HUKS_AE_NONCE_LEN 12

/**
 * @brief 密钥别名最大字节长度。
 *
 * @since 9
 */
#define OH_HUKS_MAX_KEY_ALIAS_LEN 64

/**
 * @brief 进程名最大字节长度。
 *
 * @since 9
 */
#define OH_HUKS_MAX_PROCESS_NAME_LEN 50

/**
 * @brief 随机数的最大字节长度。
 *
 * @since 9
 */
#define OH_HUKS_MAX_RANDOM_LEN 1024

/**
 * @brief 签名结果的最小字节长度。
 *
 * @since 9
 */
#define OH_HUKS_SIGNATURE_MIN_SIZE 64

/**
 * @brief 导出数据最大字节数。
 *
 * @since 9
 */
#define OH_HUKS_MAX_OUT_BLOB_SIZE (5 * 1024 * 1024)

/**
 * @brief 待导入加密密钥的最大字节数。
 *
 * @since 9
 */
#define OH_HUKS_WRAPPED_FORMAT_MAX_SIZE (1024 * 1024)

/**
 * @brief 待导入加密密钥传入数据的数据块最大数量。
 *
 * @since 9
 */
#define OH_HUKS_IMPORT_WRAPPED_KEY_TOTAL_BLOBS 10

/**
 * @brief 在进行访问控制时挑战值的字节长度。
 *
 * @since 9
 */
#define TOKEN_CHALLENGE_LEN 32

/**
 * @brief SHA256签名的字节长度。
 *
 * @since 9
 */
#define SHA256_SIGN_LEN 32

/**
 * @brief 在进行访问控制时挑战值的字节长度。
 *
 * @since 9
 */
#define TOKEN_SIZE 32

/**
 * @brief 最大用户认证超时时间，单位：s。
 *
 * @since 9
 */
#define MAX_AUTH_TIMEOUT_SECOND 60

/**
 * @brief 安全签名数据的版本。
 *
 * @since 9
 */
#define SECURE_SIGN_VERSION 0x01000001

/**
 * @brief 密钥用途类型。支持通过按位或（|）组合多个用途。
 *
 * @since 9
 */
typedef enum OH_Huks_KeyPurpose {
    /**
     * @brief 表示密钥用于对明文进行加密操作。
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_ENCRYPT = 1,
    /**
     * @brief 表示密钥用于对密文进行解密操作。
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_DECRYPT = 2,
    /**
     * @brief 表示密钥用于对数据进行签名。
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_SIGN = 4,
    /**
     * @brief 表示密钥用于验证签名后的数据。
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_VERIFY = 8,
    /**
     * @brief 表示密钥用于派生密钥。
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_DERIVE = 16,
    /**
     * @brief 表示密钥用于加密导出。
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_WRAP = 32,
    /**
     * @brief 表示密钥用于加密导入。
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_UNWRAP = 64,
    /**
     * @brief 表示密钥用于生成MAC消息验证码。
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_MAC = 128,
    /**
     * @brief 表示密钥用于进行密钥协商。
     *
     * @since 9
     */
    OH_HUKS_KEY_PURPOSE_AGREE = 256,
} OH_Huks_KeyPurpose;

/**
 * @brief 摘要算法类型。
 *
 * @since 9
 */
typedef enum OH_Huks_KeyDigest {
    /**
     * @brief 无摘要算法。
     *
     * @since 9
     */
    OH_HUKS_DIGEST_NONE = 0,
    /**
     * @brief MD5摘要算法。
     *
     * @since 9
     */
    OH_HUKS_DIGEST_MD5 = 1,
    /**
     * @brief SM3摘要算法。
     *
     * @since 9
     */
    OH_HUKS_DIGEST_SM3 = 2,
    /**
     * @brief SHA1摘要算法。
     *
     * @since 9
     */
    OH_HUKS_DIGEST_SHA1 = 10,
    /**
     * @brief SHA224摘要算法。
     *
     * @since 9
     */
    OH_HUKS_DIGEST_SHA224 = 11,
    /**
     * @brief SHA256摘要算法。
     *
     * @since 9
     */
    OH_HUKS_DIGEST_SHA256 = 12,
    /**
     * @brief SHA384摘要算法。
     *
     * @since 9
     */
    OH_HUKS_DIGEST_SHA384 = 13,
    /**
     * @brief SHA512摘要算法。
     *
     * @since 9
     */
    OH_HUKS_DIGEST_SHA512 = 14,
} OH_Huks_KeyDigest;

/**
 * @brief 填充算法类型。
 *
 * @since 9
 */
typedef enum OH_Huks_KeyPadding {
    /**
     * @brief 不使用填充算法。
     *
     * @since 9
     */
    OH_HUKS_PADDING_NONE = 0,
    /**
     * @brief 使用OAEP填充算法。
     *
     * @since 9
     */
    OH_HUKS_PADDING_OAEP = 1,
    /**
     * @brief 使用PSS填充算法。
     *
     * @since 9
     */
    OH_HUKS_PADDING_PSS = 2,
    /**
     * @brief 使用PKCS1_V1_5填充算法。
     *
     * @since 9
     */
    OH_HUKS_PADDING_PKCS1_V1_5 = 3,
    /**
     * @brief 使用PKCS5填充算法。
     *
     * @since 9
     */
    OH_HUKS_PADDING_PKCS5 = 4,
    /**
     * @brief 使用PKCS7填充算法。
     *
     * @since 9
     */
    OH_HUKS_PADDING_PKCS7 = 5,
    /**
     * @brief 使用ISO IEC 9796-2填充算法。
     *
     * @since 18
     */
    OH_HUKS_PADDING_ISO_IEC_9796_2 = 6,
    /**
     * @brief 使用ISO IEC 9797-1填充算法。
     *
     * @since 18
     */
    OH_HUKS_PADDING_ISO_IEC_9797_1 = 7,
} OH_Huks_KeyPadding;

/**
 * @brief 加密模式。
 *
 * @since 9
 */
typedef enum OH_Huks_CipherMode {
    /**
     * @brief 使用ECB模式。
     *
     * @since 9
     */
    OH_HUKS_MODE_ECB = 1,
    /**
     * @brief 使用CBC模式。
     *
     * @since 9
     */
    OH_HUKS_MODE_CBC = 2,
    /**
     * @brief 使用CTR模式。
     *
     * @since 9
     */
    OH_HUKS_MODE_CTR = 3,
    /**
     * @brief 使用OFB模式。
     *
     * @since 9
     */
    OH_HUKS_MODE_OFB = 4,
    /**
     * @brief 使用CFB模式。
     *
     * @since 12
     */
    OH_HUKS_MODE_CFB = 5,
    /**
     * @brief 使用CCM模式。
     *
     * @since 9
     */
    OH_HUKS_MODE_CCM = 31,
    /**
     * @brief 使用GCM模式。
     *
     * @since 9
     */
    OH_HUKS_MODE_GCM = 32,
} OH_Huks_CipherMode;

/**
 * @brief 算法密钥长度。
 *
 * @since 9
 */
typedef enum OH_Huks_KeySize {
    /**
     * @brief 使用RSA算法的密钥长度为512bit。
     *
     * @since 9
     */
    OH_HUKS_RSA_KEY_SIZE_512 = 512,
    /**
     * @brief 使用RSA算法的密钥长度为768bit。
     *
     * @since 9
     */
    OH_HUKS_RSA_KEY_SIZE_768 = 768,
    /**
     * @brief 使用RSA算法的密钥长度为1024bit。
     *
     * @since 9
     */
    OH_HUKS_RSA_KEY_SIZE_1024 = 1024,
    /**
     * @brief 使用RSA算法的密钥长度为2048bit。
     *
     * @since 9
     */
    OH_HUKS_RSA_KEY_SIZE_2048 = 2048,
    /**
     * @brief 使用RSA算法的密钥长度为3072bit。
     *
     * @since 9
     */
    OH_HUKS_RSA_KEY_SIZE_3072 = 3072,
    /**
     * @brief 使用RSA算法的密钥长度为4096bit。
     *
     * @since 9
     */
    OH_HUKS_RSA_KEY_SIZE_4096 = 4096,

    /**
     * @brief 使用ECC算法的密钥长度为224bit。
     *
     * @since 9
     */
    OH_HUKS_ECC_KEY_SIZE_224 = 224,
    /**
     * @brief 使用ECC算法的密钥长度为256bit。
     *
     * @since 9
     */
    OH_HUKS_ECC_KEY_SIZE_256 = 256,
    /**
     * @brief 使用ECC算法的密钥长度为384bit。
     *
     * @since 9
     */
    OH_HUKS_ECC_KEY_SIZE_384 = 384,
    /**
     * @brief 使用ECC算法的密钥长度为521bit。
     *
     * @since 9
     */
    OH_HUKS_ECC_KEY_SIZE_521 = 521,

    /**
     * @brief 使用AES算法的密钥长度为128bit。
     *
     * @since 9
     */
    OH_HUKS_AES_KEY_SIZE_128 = 128,
    /**
     * @brief 使用AES算法的密钥长度为192bit。
     *
     * @since 9
     */
    OH_HUKS_AES_KEY_SIZE_192 = 192,
    /**
     * @brief 使用AES算法的密钥长度为256bit。
     *
     * @since 9
     */
    OH_HUKS_AES_KEY_SIZE_256 = 256,
    /**
     * @brief 使用AES算法的密钥长度为512bit。
     *
     * @since 9
     */
    OH_HUKS_AES_KEY_SIZE_512 = 512,

    /**
     * @brief 使用CURVE25519算法的密钥长度为256bit。
     *
     * @since 9
     */
    OH_HUKS_CURVE25519_KEY_SIZE_256 = 256,

    /**
     * @brief 使用DH算法的密钥长度为2048bit。
     *
     * @since 9
     */
    OH_HUKS_DH_KEY_SIZE_2048 = 2048,
    /**
     * @brief 使用DH算法的密钥长度为3072bit。
     *
     * @since 9
     */
    OH_HUKS_DH_KEY_SIZE_3072 = 3072,
    /**
     * @brief 使用DH算法的密钥长度为4096bit。
     *
     * @since 9
     */
    OH_HUKS_DH_KEY_SIZE_4096 = 4096,

    /**
     * @brief 使用SM2算法的密钥长度为256bit。
     *
     * @since 9
     */
    OH_HUKS_SM2_KEY_SIZE_256 = 256,
    /**
     * @brief 使用SM4算法支持的密钥长度为128bit。
     *
     * @since 9
     */
    OH_HUKS_SM4_KEY_SIZE_128 = 128,

    /**
     * @brief 使用DES算法的密钥长度为64bit。
     *
     * @since 18
     */
    OH_HUKS_DES_KEY_SIZE_64 = 64,
    /**
     * @brief 使用3DES算法的密钥长度为128bit。
     *
     * @since 18
     */
    OH_HUKS_3DES_KEY_SIZE_128 = 128,
    /**
     * @brief 使用3DES算法的密钥长度为192bit。
     *
     * @since 18
     */
    OH_HUKS_3DES_KEY_SIZE_192 = 192,
} OH_Huks_KeySize;

/**
 * @brief 密钥使用的算法。
 *
 * @since 9
 */
typedef enum OH_Huks_KeyAlg {
    /**
     * @brief 使用RSA算法。
     *
     * @since 9
     */
    OH_HUKS_ALG_RSA = 1,
    /**
     * @brief 使用ECC算法。
     *
     * @since 9
     */
    OH_HUKS_ALG_ECC = 2,
    /**
     * @brief 使用DSA算法。
     *
     * @since 9
     */
    OH_HUKS_ALG_DSA = 3,

    /**
     * @brief 使用AES算法。
     *
     * @since 9
     */
    OH_HUKS_ALG_AES = 20,
    /**
     * @brief 使用HMAC算法。
     *
     * @since 9
     */
    OH_HUKS_ALG_HMAC = 50,
    /**
     * @brief 使用HKDF算法。
     *
     * @since 9
     */
    OH_HUKS_ALG_HKDF = 51,
    /**
     * @brief 使用PBKDF2算法。
     *
     * @since 9
     */
    OH_HUKS_ALG_PBKDF2 = 52,

    /**
     * @brief 使用ECDH算法。
     *
     * @since 9
     */
    OH_HUKS_ALG_ECDH = 100,
    /**
     * @brief 使用X25519算法。
     *
     * @since 9
     */
    OH_HUKS_ALG_X25519 = 101,
    /**
     * @brief 使用ED25519算法。
     *
     * @since 9
     */
    OH_HUKS_ALG_ED25519 = 102,
    /**
     * @brief 使用DH算法。
     *
     * @since 9
     */
    OH_HUKS_ALG_DH = 103,

    /**
     * @brief 使用SM2算法。
     *
     * @since 9
     */
    OH_HUKS_ALG_SM2 = 150,
    /**
     * @brief SM3摘要算法。
     *
     * @since 9
     */
    OH_HUKS_ALG_SM3 = 151,
    /**
     * @brief 使用SM4算法。
     *
     * @since 9
     */
    OH_HUKS_ALG_SM4 = 152,

    /**
     * @brief 使用DES算法。
     *
     * @since 18
     */
    OH_HUKS_ALG_DES = 160,
    /**
     * @brief 使用3DES算法。
     *
     * @since 18
     */
    OH_HUKS_ALG_3DES = 161,
    /**
     * @brief 使用CMAC算法。
     *
     * @since 18
     */
    OH_HUKS_ALG_CMAC = 162,
} OH_Huks_KeyAlg;

/**
 * @brief 密文导入所需的算法套件类型。
 * <br>OH_HUKS_UNWRAP_SUITE_X25519_AES_256_GCM_NOPADDING对应的密钥材料格式。
 * <br>| x25519_plain_pubkey_length  (4 Byte) | x25519_plain_pubkey |  agreekey_aad_length (4 Byte) | agreekey_aad
 * <br>|   agreekey_nonce_length     (4 Byte) |   agreekey_nonce    | agreekey_aead_tag_len(4 Byte) | agreekey_aead_tag
 * <br>|    kek_enc_data_length      (4 Byte) |    kek_enc_data     |    kek_aad_length    (4 Byte) | kek_aad
 * <br>|      kek_nonce_length       (4 Byte) |      kek_nonce      |   kek_aead_tag_len   (4 Byte) | kek_aead_tag
 * <br>|   key_material_size_len     (4 Byte) |  key_material_size  |   key_mat_enc_length (4 Byte) | key_mat_enc_data
 *
 * <br>OH_HUKS_UNWRAP_SUITE_ECDH_AES_256_GCM_NOPADDING对应的密钥材料格式。
 * <br>|  ECC_plain_pubkey_length    (4 Byte) |  ECC_plain_pubkey   |  agreekey_aad_length (4 Byte) | agreekey_aad
 * <br>|   agreekey_nonce_length     (4 Byte) |   agreekey_nonce    | agreekey_aead_tag_len(4 Byte) | agreekey_aead_tag
 * <br>|    kek_enc_data_length      (4 Byte) |    kek_enc_data     |    kek_aad_length    (4 Byte) | kek_aad
 * <br>|      kek_nonce_length       (4 Byte) |      kek_nonce      |   kek_aead_tag_len   (4 Byte) | kek_aead_tag
 * <br>|   key_material_size_len     (4 Byte) |  key_material_size  |   key_mat_enc_length (4 Byte) | key_mat_enc_data
 *
 * <br>OH_HUKS_UNWRAP_SUITE_SM2_SM4_ECB_NOPADDING对应的密钥材料格式。
 * <br>|     kek_SM4_enc_length      (4 Byte) |      EN_SM4_key     | importkey_enc_length (4 Byte) | importkey_enc
 *
 * @since 9
 */
typedef enum OH_Huks_AlgSuite {
    /**
     * @brief 密文导入密钥材料格式（Length-Value格式）采用X25519密钥协商同时采用AES-256-GCM加解密。具体材料格式见上方枚举描述。
     *
     * @since 9
     */
    OH_HUKS_UNWRAP_SUITE_X25519_AES_256_GCM_NOPADDING = 1,

    /**
     * @brief 密文导入密钥材料格式（Length-Value格式）采用ECDH-p256密钥协商同时采用AES-256-GCM加解密。具体材料格式见上方枚举描述。
     *
     * @since 9
     */
    OH_HUKS_UNWRAP_SUITE_ECDH_AES_256_GCM_NOPADDING = 2,
    /**
     * @brief 密文导入密钥材料格式（Length-Value格式）使用临时SM4密钥加密导入密钥，使用已导入HUKS的SM2密钥加密SM4密钥。具体材料格式见上方枚举描述。
     *
     * @since 23
     */
    OH_HUKS_UNWRAP_SUITE_SM2_SM4_ECB_NOPADDING = 5,
} OH_Huks_AlgSuite;

/**
 * @brief 生成的密钥类型。
 *
 * @since 9
 */
typedef enum OH_Huks_KeyGenerateType {
    /**
     * @brief 默认生成的密钥。
     *
     * @since 9
     */
    OH_HUKS_KEY_GENERATE_TYPE_DEFAULT = 0,
    /**
     * @brief 派生生成的密钥。
     *
     * @since 9
     */
    OH_HUKS_KEY_GENERATE_TYPE_DERIVE = 1,
    /**
     * @brief 协商生成的密钥。
     *
     * @since 9
     */
    OH_HUKS_KEY_GENERATE_TYPE_AGREE = 2,
} OH_Huks_KeyGenerateType;

/**
 * @brief 密钥的产生方式。
 *
 * @since 9
 */
typedef enum OH_Huks_KeyFlag {
    /**
     * @brief 通过导入公钥接口导入的密钥。
     *
     * @since 9
     */
    OH_HUKS_KEY_FLAG_IMPORT_KEY = 1,
    /**
     * @brief 通过生成密钥接口生成的密钥。
     *
     * @since 9
     */
    OH_HUKS_KEY_FLAG_GENERATE_KEY = 2,
    /**
     * @brief 通过生成密钥协商接口生成的密钥。
     *
     * @since 9
     */
    OH_HUKS_KEY_FLAG_AGREE_KEY = 3,
    /**
     * @brief 通过生成密钥派生接口生成的密钥。
     *
     * @since 9
     */
    OH_HUKS_KEY_FLAG_DERIVE_KEY = 4,
} OH_Huks_KeyFlag;

/**
 * @brief 密钥的存储方式。
 *
 * @since 9
 */
typedef enum OH_Huks_KeyStorageType {
    /**
     * @brief 通过接口返回给业务。
     *
     * @since 9
     */
    OH_HUKS_STORAGE_TEMP = 0,
    /**
     * @brief 密钥托管在HUKS中。
     *
     * @since 9
     */
    OH_HUKS_STORAGE_PERSISTENT = 1,
    /**
     * @brief 在进行密钥派生或协商时，结果密钥托管在HUKS中。
     *
     * @since 9
     */
    OH_HUKS_STORAGE_ONLY_USED_IN_HUKS = 2,
    /**
     * @brief 在进行密钥派生或协商时，结果密钥可以返回给业务。
     *
     * @since 9
     */
    OH_HUKS_STORAGE_KEY_EXPORT_ALLOWED = 3,
} OH_Huks_KeyStorageType;

/**
 * @brief 导入密钥的类型，默认为导入公钥，导入对称密钥时不需要该字段。
 *
 * @since 9
 */
typedef enum OH_Huks_ImportKeyType {
    /**
     * @brief 导入的密钥类型为公钥。
     *
     * @since 9
     */
    OH_HUKS_KEY_TYPE_PUBLIC_KEY = 0,
    /**
     * @brief 导入的密钥类型为私钥。
     *
     * @since 9
     */
    OH_HUKS_KEY_TYPE_PRIVATE_KEY = 1,
    /**
     * @brief 导入的密钥类型为公私钥对。
     *
     * @since 9
     */
    OH_HUKS_KEY_TYPE_KEY_PAIR = 2,
} OH_Huks_ImportKeyType;

/**
 * @brief RSA算法PSS填充模式下盐值长度类型。
 *
 * @since 10
 */
typedef enum OH_Huks_RsaPssSaltLenType {
    /**
     * @brief 以摘要长度设置盐值长度。
     *
     * @since 10
     */
    OH_HUKS_RSA_PSS_SALT_LEN_DIGEST = 0,
    /**
     * @brief 以最大长度设置盐值长度。
     *
     * @since 10
     */
    OH_HUKS_RSA_PSS_SALT_LEN_MAX = 1,
} OH_Huks_RsaPssSaltLenType;

/**
 * @brief 错误码。
 *
 * @since 9
 */
typedef enum OH_Huks_ErrCode {
    /**
     * @brief 成功。
     *
     * @since 9
     */
    OH_HUKS_SUCCESS = 0,
    /**
     * @brief 权限校验失败。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_PERMISSION_FAIL = 201,
    /**
     * @brief 非法参数（通用）。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT = 401,
    /**
     * @brief 不支持该API。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_NOT_SUPPORTED_API = 801,

    /**
     * @brief 不支持该子功能（特性）。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_FEATURE_NOT_SUPPORTED = 12000001,
    /**
     * @brief 缺少密钥算法参数。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_MISSING_CRYPTO_ALG_ARGUMENT = 12000002,
    /**
     * @brief 无效的密钥算法参数。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_INVALID_CRYPTO_ALG_ARGUMENT = 12000003,
    /**
     * @brief 文件错误。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_FILE_OPERATION_FAIL = 12000004,
    /**
     * @brief 进程通信错误。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_COMMUNICATION_FAIL = 12000005,
    /**
     * @brief 算法库操作失败。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_CRYPTO_FAIL = 12000006,
    /**
     * @brief 密钥访问失败 - 认证令牌已失效。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_KEY_AUTH_PERMANENTLY_INVALIDATED = 12000007,
    /**
     * @brief 密钥访问失败 - 认证令牌校验失败。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_KEY_AUTH_VERIFY_FAILED = 12000008,
    /**
     * @brief 密钥访问失败 - 认证令牌超时。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_KEY_AUTH_TIME_OUT = 12000009,
    /**
     * @brief 密钥操作会话数已达上限。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_SESSION_LIMIT = 12000010,
    /**
     * @brief 指定的对象不存在。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_ITEM_NOT_EXIST = 12000011,
    /**
     * @brief 内部错误。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_INTERNAL_ERROR = 12000012,
    /**
     * @brief 认证凭据不存在。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_CREDENTIAL_NOT_EXIST = 12000013,
    /**
     * @brief 内存不足。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY = 12000014,
    /**
     * @brief 调用服务失败。
     *
     * @since 9
     */
    OH_HUKS_ERR_CODE_CALL_SERVICE_FAILED = 12000015,
    /**
     * @brief 需要锁屏密码，但没有设置。
     *
     * @since 11
     */
    OH_HUKS_ERR_CODE_DEVICE_PASSWORD_UNSET = 12000016,
    /**
     * @brief 同名密钥已存在。
     *
     * @since 20
     */
    OH_HUKS_ERR_CODE_KEY_ALREADY_EXIST = 12000017,
    /**
     * @brief 输入的参数无效。
     *
     * @since 20
     */
    OH_HUKS_ERR_CODE_INVALID_ARGUMENT = 12000018,

    /**
     * @brief 指定的对象已存在。
     *
     * @since 22
     */
    OH_HUKS_ERR_CODE_ITEM_EXISTS = 12000019,

    /**
     * @brief 密钥管理扩展服务提供方或UKey内部执行失败。
     *
     * @since 22
     */
    OH_HUKS_ERR_CODE_EXTERNAL_MODULE = 12000020,

    /**
     * @brief PIN码被锁定。
     *
     * @since 22
     */
    OH_HUKS_ERR_CODE_PIN_LOCKED = 12000021,

    /**
     * @brief PIN码错误。
     *
     * @since 22
     */
    OH_HUKS_ERR_CODE_PIN_INCORRECT = 12000022,

    /**
     * @brief PIN码未认证通过。
     *
     * @since 22
     */
    OH_HUKS_ERR_CODE_PIN_NO_AUTH = 12000023,

    /**
     * @brief 密钥管理扩展服务提供方或UKey中的资源正在被使用。
     *
     * @since 22
     */
    OH_HUKS_ERR_CODE_BUSY = 12000024,

    /**
     * @brief 资源超过限制。
     *
     * @since 22
     */
    OH_HUKS_ERR_CODE_EXCEED_LIMIT = 12000025,

    /**
     * @brief 网络不可用。
     *
     * @since 26.1.0
     */
    OH_HUKS_ERR_CODE_NETWORK_UNAVAILABLE = 12000027
} OH_Huks_ErrCode;

/**
 * @brief 参数集中参数的类型。
 *
 * @see OH_Huks_Param
 *
 * @since 9
 */
typedef enum OH_Huks_TagType {
    /**
     * @brief 非法的Tag类型。
     *
     * @since 9
     */
    OH_HUKS_TAG_TYPE_INVALID = 0 << 28,
    /**
     * @brief 该Tag的数据类型为int32_t类型。
     *
     * @since 9
     */
    OH_HUKS_TAG_TYPE_INT = 1 << 28,
    /**
     * @brief 该Tag的数据类型为uint32_t类型。
     *
     * @since 9
     */
    OH_HUKS_TAG_TYPE_UINT = 2 << 28,
    /**
     * @brief 该Tag的数据类型为uint64_t类型。
     *
     * @since 9
     */
    OH_HUKS_TAG_TYPE_ULONG = 3 << 28,
    /**
     * @brief 该Tag的数据类型为bool类型。
     *
     * @since 9
     */
    OH_HUKS_TAG_TYPE_BOOL = 4 << 28,
    /**
     * @brief 该Tag的数据类型为{@link OH_Huks_Blob}类型。
     *
     * @since 9
     */
    OH_HUKS_TAG_TYPE_BYTES = 5 << 28,
} OH_Huks_TagType;

/**
 * @brief 密钥访问控制中的用户认证类型。
 *
 * @since 9
 */
typedef enum OH_Huks_UserAuthType {
    /**
     * @brief 用户认证类型为指纹。
     *
     * @since 9
     */
    OH_HUKS_USER_AUTH_TYPE_FINGERPRINT = 1 << 0,
    /**
     * @brief 用户认证类型为人脸。
     *
     * @since 9
     */
    OH_HUKS_USER_AUTH_TYPE_FACE = 1 << 1,
    /**
     * @brief 用户认证类型为PIN码。
     *
     * @since 9
     */
    OH_HUKS_USER_AUTH_TYPE_PIN = 1 << 2,
    /**
     * @brief 用户认证类型为TUI PIN码。
     *
     * @since 20
     */
    OH_HUKS_USER_AUTH_TYPE_TUI_PIN = 1 << 5,
} OH_Huks_UserAuthType;

/**
 * @brief 安全访问控制类型，表示密钥失效的原则。
 *
 * @since 9
 */
typedef enum OH_Huks_AuthAccessType {
    /**
     * @brief 安全访问控制类型为清除密码后密钥无效。
     *
     * @since 9
     */
    OH_HUKS_AUTH_ACCESS_INVALID_CLEAR_PASSWORD = 1 << 0,
    /**
     * @brief 安全访问控制类型为新录入生物特征后密钥无效。
     *
     * @since 9
     */
    OH_HUKS_AUTH_ACCESS_INVALID_NEW_BIO_ENROLL = 1 << 1,
    /**
     * @brief 安全访问控制类型为该密钥总是有效。
     *
     * @since 11
     */
    OH_HUKS_AUTH_ACCESS_ALWAYS_VALID = 1 << 2,
} OH_Huks_AuthAccessType;

/**
 * @brief 表示生成或导入密钥时，指定该密钥的存储安全等级。
 *
 * @since 11
 */
typedef enum OH_Huks_AuthStorageLevel {
    /**
     * @brief 表示密钥仅在开机后可访问。
     *
     * @since 11
     */
    OH_HUKS_AUTH_STORAGE_LEVEL_DE = 0,
    /**
     * @brief 表示密钥仅在首次解锁后可访问。
     *
     * @since 11
     */
    OH_HUKS_AUTH_STORAGE_LEVEL_CE = 1,
    /**
     * @brief 表示密钥仅在解锁状态时可访问。
     *
     * @since 11
     */
    OH_HUKS_AUTH_STORAGE_LEVEL_ECE = 2,
} OH_Huks_AuthStorageLevel;

/**
 * @brief 密钥访问控制中的用户认证模式。
 *
 * @since 12
 */
typedef enum OH_Huks_UserAuthMode {
    /**
     * @brief 本地认证模式。
     *
     * @since 12
     */
    OH_HUKS_USER_AUTH_MODE_LOCAL = 0,
    /**
     * @brief 跨端协同认证模式。
     *
     * @since 12
     */
    OH_HUKS_USER_AUTH_MODE_COAUTH = 1,
} OH_Huks_UserAuthMode;

/**
 * @brief 密钥使用时生成challenge的类型。
 *
 * @see OH_Huks_ChallengePosition
 *
 * @since 9
 */
typedef enum OH_Huks_ChallengeType {
    /**
     * @brief challenge为普通类型，默认32字节。
     *
     * @since 9
     */
    OH_HUKS_CHALLENGE_TYPE_NORMAL = 0,
    /**
     * @brief challenge为用户自定义类型。支持使用多个密钥仅一次认证，challenge长度8字节有效。
     *
     * @since 9
     */
    OH_HUKS_CHALLENGE_TYPE_CUSTOM = 1,
    /**
     * @brief 免challenge类型。
     *
     * @since 9
     */
    OH_HUKS_CHALLENGE_TYPE_NONE = 2,
} OH_Huks_ChallengeType;

/**
 * @brief challenge类型为用户自定义类型时，生成的challenge有效长度仅为8字节连续的数据，且仅支持4种位置。
 *
 * @since 9
 */
typedef enum OH_Huks_ChallengePosition {
    /**
     * @brief 0~7字节为当前密钥的有效challenge。
     *
     * @since 9
     */
    OH_HUKS_CHALLENGE_POS_0 = 0,
    /**
     * @brief 8~15字节为当前密钥的有效challenge。
     *
     * @since 9
     */
    OH_HUKS_CHALLENGE_POS_1 = 1,
    /**
     * @brief 16~23字节为当前密钥的有效challenge。
     *
     * @since 9
     */
    OH_HUKS_CHALLENGE_POS_2 = 2,
    /**
     * @brief 24~31字节为当前密钥的有效challenge。
     *
     * @since 9
     */
    OH_HUKS_CHALLENGE_POS_3 = 3,
} OH_Huks_ChallengePosition;

/**
 * @brief 生成或导入密钥时，指定该密钥的安全签名类型。
 *
 * @since 9
 */
typedef enum OH_Huks_SecureSignType {
    /**
     * @brief 签名类型为携带认证信息。生成或导入密钥时指定该字段，则在使用密钥进行签名时，对待签名的数据添加认证信息后进行签名。
     * 注意：携带的认证信息包含身份信息，开发者需在其隐私声明中对此身份信息的使用目的、存留策略和销毁方式进行说明。
     *
     * @since 9
     */
    OH_HUKS_SECURE_SIGN_WITH_AUTHINFO = 1,
} OH_Huks_SecureSignType;

/**
 * @brief 密钥类型。
 *
 * @since 22
 */
typedef enum OH_Huks_KeyClassType {
    /**
     * @brief 默认类型，指定密钥存储在HUKS中。
     *
     * @since 22
     */
    OH_HUKS_KEY_CLASS_DEFAULT = 0,
    /**
     * @brief 密钥存储在外部加密能力提供者中。
     *
     * @since 22
     */
    OH_HUKS_KEY_CLASS_EXTENSION = 1,
} OH_Huks_KeyClassType;

/**
 * @brief 生成或导入密钥时，指定该密钥的封装类型。
 *
 * @since 20
 */
typedef enum OH_Huks_KeyWrapType {
    /**
     * @brief 硬件唯一密钥的封装类型。
     *
     * @since 20
     */
    OH_HUKS_KEY_WRAP_TYPE_HUK_BASED = 2,
} OH_Huks_KeyWrapType;

/**
 * @brief 参数集所用的TAG值枚举。
 * <br>1-200：密钥参数标签值。
 * <br>301-500：密钥使用访问控制和使用认证相关的标签值。
 * <br>501-600：密钥认证相关的标签值。
 * <br>601-1000：其他类型的标签值预留值。
 * <br>1001-9999：扩展标签值。
 * <br>11000-12000：预留值。
 * <br>20001-N：其他标签预留值。
 *
 * @since 9
 */
typedef enum OH_Huks_Tag {
    /**
     * @brief 算法类型，类型可在枚举{@link OH_Huks_KeyAlg}中选择。
     *
     * @since 9
     */
    OH_HUKS_TAG_ALGORITHM = OH_HUKS_TAG_TYPE_UINT | 1,
    /**
     * @brief 密钥用途，类型可在枚举{@link OH_Huks_KeyPurpose}中选择。
     *
     * @since 9
     */
    OH_HUKS_TAG_PURPOSE = OH_HUKS_TAG_TYPE_UINT | 2,
    /**
     * @brief 密钥长度，长度可在枚举{@link OH_Huks_KeySize}中选择，单位：Bit。
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_SIZE = OH_HUKS_TAG_TYPE_UINT | 3,
    /**
     * @brief 摘要算法，类型可在枚举{@link OH_Huks_KeyDigest}中选择。
     *
     * @since 9
     */
    OH_HUKS_TAG_DIGEST = OH_HUKS_TAG_TYPE_UINT | 4,
    /**
     * @brief 填充算法，类型可在枚举{@link OH_Huks_KeyPadding}中选择。
     *
     * @since 9
     */
    OH_HUKS_TAG_PADDING = OH_HUKS_TAG_TYPE_UINT | 5,
    /**
     * @brief 加密模式，类型可在枚举{@link OH_Huks_CipherMode}中选择。
     *
     * @since 9
     */
    OH_HUKS_TAG_BLOCK_MODE = OH_HUKS_TAG_TYPE_UINT | 6,
    /**
     * @brief 密钥类型。
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_TYPE = OH_HUKS_TAG_TYPE_UINT | 7,
    /**
     * @brief 附加身份验证数据。
     *
     * @since 9
     */
    OH_HUKS_TAG_ASSOCIATED_DATA = OH_HUKS_TAG_TYPE_BYTES | 8,
    /**
     * @brief 密钥加解密的NONCE字段。
     *
     * @since 9
     */
    OH_HUKS_TAG_NONCE = OH_HUKS_TAG_TYPE_BYTES | 9,
    /**
     * @brief 初始化的向量。
     *
     * @since 9
     */
    OH_HUKS_TAG_IV = OH_HUKS_TAG_TYPE_BYTES | 10,
    /**
     * @brief 密钥派生时的信息。
     *
     * @since 9
     */
    OH_HUKS_TAG_INFO = OH_HUKS_TAG_TYPE_BYTES | 11,
    /**
     * @brief 派生盐值。
     *
     * @since 9
     */
    OH_HUKS_TAG_SALT = OH_HUKS_TAG_TYPE_BYTES | 12,
    /**
     * @brief 派生迭代次数。
     *
     * @since 9
     */
    OH_HUKS_TAG_ITERATION = OH_HUKS_TAG_TYPE_UINT | 14,

    /**
     * @brief 生成密钥的类型，类型可在枚举{@link OH_Huks_KeyGenerateType}中选择。
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_GENERATE_TYPE = OH_HUKS_TAG_TYPE_UINT | 15,
    /**
     * @brief 密钥协商时的算法类型。
     *
     * @since 9
     */
    OH_HUKS_TAG_AGREE_ALG = OH_HUKS_TAG_TYPE_UINT | 19,
    /**
     * @brief 密钥协商时的公钥别名。
     *
     * @since 9
     */
    OH_HUKS_TAG_AGREE_PUBLIC_KEY_IS_KEY_ALIAS = OH_HUKS_TAG_TYPE_BOOL | 20,
    /**
     * @brief 密钥协商时的私钥别名。
     *
     * @since 9
     */
    OH_HUKS_TAG_AGREE_PRIVATE_KEY_ALIAS = OH_HUKS_TAG_TYPE_BYTES | 21,
    /**
     * @brief 用于协商的公钥。
     *
     * @since 9
     */
    OH_HUKS_TAG_AGREE_PUBLIC_KEY = OH_HUKS_TAG_TYPE_BYTES | 22,
    /**
     * @brief 密钥认证时的别名。
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_ALIAS = OH_HUKS_TAG_TYPE_BYTES | 23,
    /**
     * @brief 派生密钥大小，单位：Byte。
     *
     * @since 9
     */
    OH_HUKS_TAG_DERIVE_KEY_SIZE = OH_HUKS_TAG_TYPE_UINT | 24,
    /**
     * @brief 导入密钥类型，类型可在枚举{@link OH_Huks_ImportKeyType}中选择。
     *
     * @since 9
     */
    OH_HUKS_TAG_IMPORT_KEY_TYPE = OH_HUKS_TAG_TYPE_UINT | 25,
    /**
     * @brief 导入加密密钥的套件，类型可在枚举{@link OH_Huks_AlgSuite}中选择。
     *
     * @since 9
     */
    OH_HUKS_TAG_UNWRAP_ALGORITHM_SUITE = OH_HUKS_TAG_TYPE_UINT | 26,
    /**
     * @brief 派生密钥/协商密钥的存储类型，类型可在枚举{@link OH_Huks_KeyStorageType}中选择。
     *
     * @since 9
     */
    OH_HUKS_TAG_DERIVED_AGREED_KEY_STORAGE_FLAG = OH_HUKS_TAG_TYPE_UINT | 29,
    /**
     * @brief RSA算法，填充模式为PSS时的盐值长度类型，类型可在枚举{@link OH_Huks_RsaPssSaltLenType}中选择。
     *
     * @since 9
     */
    OH_HUKS_TAG_RSA_PSS_SALT_LEN_TYPE = OH_HUKS_TAG_TYPE_UINT | 30,

    /**
     * @brief 多用户中的所有用户。
     *
     * @since 9
     */
    OH_HUKS_TAG_ALL_USERS = OH_HUKS_TAG_TYPE_BOOL | 301,
    /**
     * @brief 表示多用户ID。
     *
     * @since 9
     */
    OH_HUKS_TAG_USER_ID = OH_HUKS_TAG_TYPE_UINT | 302,
    /**
     * @brief 表示是否需要密钥访问控制。
     *
     * @since 9
     */
    OH_HUKS_TAG_NO_AUTH_REQUIRED = OH_HUKS_TAG_TYPE_BOOL | 303,
    /**
     * @brief 表示密钥访问控制中用户认证类型，类型可在枚举{@link OH_Huks_UserAuthType}中选择。
     *
     * @since 9
     */
    OH_HUKS_TAG_USER_AUTH_TYPE = OH_HUKS_TAG_TYPE_UINT | 304,
    /**
     * @brief 表示密钥访问控制类型中密钥访问的超时时间，单位：s。
     *
     * @since 9
     */
    OH_HUKS_TAG_AUTH_TIMEOUT = OH_HUKS_TAG_TYPE_UINT | 305,
    /**
     * @brief 表示密钥访问控制中使用密钥时传入的authtoken的类型。
     *
     * @since 9
     */
    OH_HUKS_TAG_AUTH_TOKEN = OH_HUKS_TAG_TYPE_BYTES | 306,
    /**
     * @brief 表示安全访问控制类型，需要和用户认证类型同时设置，类型可在枚举{@link OH_Huks_AuthAccessType}中选择。
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_AUTH_ACCESS_TYPE = OH_HUKS_TAG_TYPE_UINT | 307,
    /**
     * @brief 表示生成或导入密钥时，指定该密钥的签名类型。
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_SECURE_SIGN_TYPE = OH_HUKS_TAG_TYPE_UINT | 308,
    /**
     * @brief 表示密钥使用时生成的challenge类型，类型可在枚举{@link OH_Huks_ChallengeType}中选择。
     *
     * @since 9
     */
    OH_HUKS_TAG_CHALLENGE_TYPE = OH_HUKS_TAG_TYPE_UINT | 309,
    /**
     * @brief 表示challenge类型为用户自定义类型时，HUKS产生的challenge有效长度仅为8字节连续的数据的位置，类型可在枚举{@link OH_Huks_ChallengePosition}中选择。
     *
     * @since 9
     */
    OH_HUKS_TAG_CHALLENGE_POS = OH_HUKS_TAG_TYPE_UINT | 310,

    /**
     * @brief 表示密钥认证用途的类型。
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_AUTH_PURPOSE = OH_HUKS_TAG_TYPE_UINT | 311,

    /**
     * @brief 密钥文件存储访问控制的类别，类型可在枚举{@link OH_Huks_AuthStorageLevel}中选择。
     *
     * @since 11
     */
    OH_HUKS_TAG_AUTH_STORAGE_LEVEL = OH_HUKS_TAG_TYPE_UINT | 316,

    /**
     * @brief 表示密钥访问控制中用户认证模式，类型可在枚举{@link OH_Huks_UserAuthMode}中选择。
     *
     * @since 12
     */
    OH_HUKS_TAG_USER_AUTH_MODE = OH_HUKS_TAG_TYPE_UINT | 319,
    
    /**
     * @brief 密钥认证时的挑战值。
     *
     * @since 9
     */
    OH_HUKS_TAG_ATTESTATION_CHALLENGE = OH_HUKS_TAG_TYPE_BYTES | 501,
    /**
     * @brief 密钥认证时拥有该密钥的应用的ID。
     *
     * @since 9
     */
    OH_HUKS_TAG_ATTESTATION_APPLICATION_ID = OH_HUKS_TAG_TYPE_BYTES | 502,
    /**
     * @brief 密钥认证时的别名。
     *
     * @since 9
     */
    OH_HUKS_TAG_ATTESTATION_ID_ALIAS = OH_HUKS_TAG_TYPE_BYTES | 511,
    /**
     * @brief 密钥认证时的安全凭据。
     *
     * @since 9
     */
    OH_HUKS_TAG_ATTESTATION_ID_SEC_LEVEL_INFO = OH_HUKS_TAG_TYPE_BYTES | 514,
    /**
     * @brief 密钥认证时的版本号。
     *
     * @since 9
     */
    OH_HUKS_TAG_ATTESTATION_ID_VERSION_INFO = OH_HUKS_TAG_TYPE_BYTES | 515,
    /**
     * @brief 是否覆写同名密钥。
     *
     * @since 20
     */
    OH_HUKS_TAG_KEY_OVERRIDE = OH_HUKS_TAG_TYPE_BOOL | 520,
    /**
     * @brief CCM模式下指定的AEAD长度，单位：Byte。
     *
     * @since 22
     */
    OH_HUKS_TAG_AE_TAG_LEN = OH_HUKS_TAG_TYPE_UINT | 521,
    /**
     * @brief 密钥类别，用于区分设备本地由HUKS管理的密钥或者外部装置中存储的密钥。
     *
     * @since 22
     */
    OH_HUKS_TAG_KEY_CLASS = OH_HUKS_TAG_TYPE_UINT | 522,
    /**
     * @brief 表示群组标识，在同一开发者ID下归属于相同的群组可共享该群组下的密钥。
     *
     * @since 23
     */
    OH_HUKS_TAG_KEY_ACCESS_GROUP = OH_HUKS_TAG_TYPE_BYTES | 523,
    /**
     * @brief 异步超时时长，单位为秒，可由业务逻辑自定义。
     *
     * @since 26.0.1
     */
    OH_HUKS_TAG_TIMEOUT = OH_HUKS_TAG_TYPE_UINT | 529,

    /**
     * @brief 是否是密钥别名。
     *
     * @since 9
     */
    OH_HUKS_TAG_IS_KEY_ALIAS = OH_HUKS_TAG_TYPE_BOOL | 1001,
    /**
     * @brief 密钥存储方式的标签，类型可在枚举 {@link OH_Huks_KeyStorageType}选择。
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_STORAGE_FLAG = OH_HUKS_TAG_TYPE_UINT | 1002,
    /**
     * @brief 是否允许密钥封装。
     *
     * @since 9
     */
    OH_HUKS_TAG_IS_ALLOWED_WRAP = OH_HUKS_TAG_TYPE_BOOL | 1003,
    /**
     * @brief 密钥封装的类型。
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_WRAP_TYPE = OH_HUKS_TAG_TYPE_UINT | 1004,
    /**
     * @brief 密钥认证的ID。
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_AUTH_ID = OH_HUKS_TAG_TYPE_BYTES | 1005,
    /**
     * @brief 密钥角色。
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_ROLE = OH_HUKS_TAG_TYPE_UINT | 1006,
    /**
     * @brief 密钥标记，类型可在枚举{@link OH_Huks_KeyFlag}选择。
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_FLAG = OH_HUKS_TAG_TYPE_UINT | 1007,
    /**
     * @brief 是否异步。
     *
     * @since 9
     */
    OH_HUKS_TAG_IS_ASYNCHRONIZED = OH_HUKS_TAG_TYPE_UINT | 1008,
    /**
     * @brief 密钥域。
     *
     * @since 9
     */
    OH_HUKS_TAG_KEY_DOMAIN = OH_HUKS_TAG_TYPE_UINT | 1011,
    /**
     * @brief 表示密钥锁屏密码访问控制字段，可限制密钥只有在用户设置了锁屏密码时可用。
     * <br> true表示只有在密码设置时才能生成和使用密钥。false表示不需要设置锁屏密码即能生成和使用密钥。
     *
     * @since 11
     */
    OH_HUKS_TAG_IS_DEVICE_PASSWORD_SET = OH_HUKS_TAG_TYPE_BOOL | 1012,

    /**
     * @brief 用于传入GCM模式中的AEAD数据的字段。
     *
     * @since 9
     */
    OH_HUKS_TAG_AE_TAG = OH_HUKS_TAG_TYPE_BYTES | 10009,


    /**
     * @brief 对称密钥数据。
     *
     * @since 9
     */
    OH_HUKS_TAG_SYMMETRIC_KEY_DATA = OH_HUKS_TAG_TYPE_BYTES | 20001,
    /**
     * @brief 非对称密钥公钥数据。
     *
     * @since 9
     */
    OH_HUKS_TAG_ASYMMETRIC_PUBLIC_KEY_DATA = OH_HUKS_TAG_TYPE_BYTES | 20002,
    /**
     * @brief 非对称密钥私钥数据。
     *
     * @since 9
     */
    OH_HUKS_TAG_ASYMMETRIC_PRIVATE_KEY_DATA = OH_HUKS_TAG_TYPE_BYTES | 20003,
} OH_Huks_Tag;

/**
 * @brief 表示状态返回数据，包括返回码和消息。
 *
 * @since 9
 */
typedef struct OH_Huks_Result {
    /**
     * @brief 状态返回码，参考{@link OH_Huks_ErrCode}。
     *
     * @since 9
     */
    int32_t errorCode;
    /**
     * @brief 对状态返回码的说明信息。
     *
     * @since 9
     */
    const char *errorMsg;
    /**
     * @brief 其他返回数据。
     *
     * @since 9
     */
    uint8_t *data;
} OH_Huks_Result;

/**
 * @brief 定义存放数据的结构体类型。
 *
 * @since 9
 */
typedef struct OH_Huks_Blob {
    /**
     * @brief 数据大小，单位：Byte。
     *
     * @since 9
     */
    uint32_t size;
    /**
     * @brief 指向数据的指针。
     *
     * @since 9
     */
    uint8_t *data;
} OH_Huks_Blob;

/**
 * @brief 定义参数集中的参数结构体类型。
 *
 * @since 9
 */
typedef struct OH_Huks_Param {
    /**
     * @brief 标签值。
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
     * @brief 标签内容。
     *
     * @since 9
     */
    union {
        /**
         * @brief bool型参数。
         *
         * @since 9
         */
        bool boolParam;
        /**
         * @brief int32_t型参数。
         *
         * @since 9
         */
        int32_t int32Param;
        /**
         * @brief uint32_t型参数。
         *
         * @since 9
         */
        uint32_t uint32Param;
        /**
         * @brief uint64_t型参数。
         *
         * @since 9
         */
        uint64_t uint64Param;
        /**
         * @brief OH_Huks_Blob型参数。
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
 * @brief 定义参数集的结构体类型。
 *
 * @since 9
 */
typedef struct OH_Huks_ParamSet {
    /**
     * @brief 参数集的内存大小，单位：Byte。
     *
     * @since 9
     */
    uint32_t paramSetSize;
    /**
     * @brief 参数的个数。
     *
     * @since 9
     */
    uint32_t paramsCnt;
    /**
     * @brief 参数数组。
     *
     * @since 9
     */
    struct OH_Huks_Param params[];
} OH_Huks_ParamSet;

/**
 * @brief 定义证书链的结构体类型。
 *
 * @since 9
 */
typedef struct OH_Huks_CertChain {
    /**
     * @brief 指向证书数据的指针。
     *
     * @since 9
     */
    struct OH_Huks_Blob *certs;
    /**
     * @brief 证书数量。
     *
     * @since 9
     */
    uint32_t certsCount;
} OH_Huks_CertChain;

/**
 * @brief 定义密钥信息的结构体类型。
 *
 * @since 9
 */
typedef struct OH_Huks_KeyInfo {
    /**
     * @brief 密钥认证时的别名。
     *
     * @since 9
     */
    struct OH_Huks_Blob alias;
    /**
     * @brief 指向密钥参数集的指针。
     *
     * @since 9
     */
    struct OH_Huks_ParamSet *paramSet;
} OH_Huks_KeyInfo;

/**
 * @brief 定义公钥信息的结构体类型。
 *
 * @since 9
 */
typedef struct OH_Huks_PubKeyInfo {
    /**
     * @brief 公钥的算法类型。
     *
     * @since 9
     */
    enum OH_Huks_KeyAlg keyAlg;
    /**
     * @brief 公钥的长度，单位：Bit。
     *
     * @since 9
     */
    uint32_t keySize;
    /**
     * @brief n或X值的长度，单位：Byte。
     *
     * @since 9
     */
    uint32_t nOrXSize;
    /**
     * @brief e或Y值的长度，单位：Byte。
     *
     * @since 9
     */
    uint32_t eOrYSize;
    /**
     * @brief 占位符，用于对齐内存或为未来的算法扩展提供预留空间。
     *
     * @since 9
     */
    uint32_t placeHolder;
} OH_Huks_PubKeyInfo;

/**
 * @brief 定义RSA密钥的结构体类型。
 *
 * @since 9
 */
typedef struct OH_Huks_KeyMaterialRsa {
    /**
     * @brief 密钥的算法类型。
     *
     * @since 9
     */
    enum OH_Huks_KeyAlg keyAlg;
    /**
     * @brief 密钥的长度，单位：Bit。
     *
     * @since 9
     */
    uint32_t keySize;
    /**
     * @brief n值的长度，单位：Byte。
     *
     * @since 9
     */
    uint32_t nSize;
    /**
     * @brief e值的长度，单位：Byte。
     *
     * @since 9
     */
    uint32_t eSize;
    /**
     * @brief d值的长度，单位：Byte。
     *
     * @since 9
     */
    uint32_t dSize;
} OH_Huks_KeyMaterialRsa;

/**
 * @brief 定义ECC密钥的结构体类型。
 *
 * @since 9
 */
typedef struct OH_Huks_KeyMaterialEcc {
    /**
     * @brief 密钥的算法类型。
     *
     * @since 9
     */
    enum OH_Huks_KeyAlg keyAlg;
    /**
     * @brief 密钥的长度，单位：Bit。
     *
     * @since 9
     */
    uint32_t keySize;
    /**
     * @brief x值的长度，单位：Byte。
     *
     * @since 9
     */
    uint32_t xSize;
    /**
     * @brief y值的长度，单位：Byte。
     *
     * @since 9
     */
    uint32_t ySize;
    /**
     * @brief z值的长度，对应私钥d的数据大小，单位：Byte。
     *
     * @since 9
     */
    uint32_t zSize;
} OH_Huks_KeyMaterialEcc;

/**
 * @brief 定义DSA密钥的结构体类型。
 *
 * @since 9
 */
typedef struct OH_Huks_KeyMaterialDsa {
    /**
     * @brief 密钥的算法类型。
     *
     * @since 9
     */
    enum OH_Huks_KeyAlg keyAlg;
    /**
     * @brief 密钥的长度，单位：Bit。
     *
     * @since 9
     */
    uint32_t keySize;
    /**
     * @brief x值的长度，单位：Byte。
     *
     * @since 9
     */
    uint32_t xSize;
    /**
     * @brief y值的长度，单位：Byte。
     *
     * @since 9
     */
    uint32_t ySize;
    /**
     * @brief p值的长度，单位：Byte。
     *
     * @since 9
     */
    uint32_t pSize;
    /**
     * @brief q值的长度，单位：Byte。
     *
     * @since 9
     */
    uint32_t qSize;
    /**
     * @brief g值的长度，单位：Byte。
     *
     * @since 9
     */
    uint32_t gSize;
} OH_Huks_KeyMaterialDsa;

/**
 * @brief 定义DH密钥的结构体类型。
 *
 * @since 9
 */
typedef struct OH_Huks_KeyMaterialDh {
    /**
     * @brief 密钥的算法类型。
     *
     * @since 9
     */
    enum OH_Huks_KeyAlg keyAlg;
    /**
     * @brief DH密钥的长度，单位：Bit。
     *
     * @since 9
     */
    uint32_t keySize;
    /**
     * @brief 公钥的长度，单位：Byte。
     *
     * @since 9
     */
    uint32_t pubKeySize;
    /**
     * @brief 私钥的长度，单位：Byte。
     *
     * @since 9
     */
    uint32_t priKeySize;
    /**
     * @brief 保留字段。
     *
     * @since 9
     */
    uint32_t reserved;
} OH_Huks_KeyMaterialDh;

/**
 * @brief 定义25519类型密钥的结构体类型。
 *
 * @since 9
 */
typedef struct OH_Huks_KeyMaterial25519 {
    /**
     * @brief 密钥的算法类型。
     *
     * @since 9
     */
    enum OH_Huks_KeyAlg keyAlg;
    /**
     * @brief 25519类型密钥的长度，单位：Bit。
     *
     * @since 9
     */
    uint32_t keySize;
    /**
     * @brief 公钥的长度，单位：Byte。
     *
     * @since 9
     */
    uint32_t pubKeySize;
    /**
     * @brief 私钥的长度，单位：Byte。
     *
     * @since 9
     */
    uint32_t priKeySize;
    /**
     * @brief 保留字段。
     *
     * @since 9
     */
    uint32_t reserved;
} OH_Huks_KeyMaterial25519;

/**
 * @brief 定义密钥别名集的结构体类型。
 *
 * @since 20
 */
typedef struct OH_Huks_KeyAliasSet {
    /**
     * @brief 密钥别名集个数。
     *
     * @since 20
     */
    uint32_t aliasesCnt;
    /**
     * @brief 指向密钥别名集数据的指针。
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
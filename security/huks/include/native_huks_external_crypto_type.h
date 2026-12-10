/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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
 * @addtogroup HuksExternalCryptoTypeApi
 * @{
 *
 * @brief 定义通用密钥库（HUKS）针对外部密钥管理扩展使用的宏、枚举值和数据结构。
 *
 * @since 22
 */

/**
 * @file native_huks_external_crypto_type.h
 *
 * @brief Defines the structs, enums, and macros for external key management extensions.
 *
 * @syscap SystemCapability.Security.Huks.CryptoExtension
 * @include <huks/native_huks_external_crypto_type.h>
 * @library libhuks_external_crypto.z.so
 * @kit UniversalKeystoreKit
 * @since 22
 */

#ifndef NATIVE_HUKS_EXTERNAL_CRYPTO_TYPE_H
#define NATIVE_HUKS_EXTERNAL_CRYPTO_TYPE_H

#include "native_huks_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Defines the maximum length of the provider name.
 *
 * @since 22
 */
#define OH_HUKS_EXTERNAL_CRYPTO_MAX_PROVIDER_NAME_LEN 100

/**
 * @brief Defines the maximum length of the resource ID.
 *
 * @since 22
 */
#define OH_HUKS_EXTERNAL_CRYPTO_MAX_RESOURCE_ID_LEN   512

/**
 * @brief Defines a single parameter in a parameter set.
 *
 * @since 22
 */
typedef struct OH_Huks_ExternalCryptoParam {
    /**
     * @brief Tag value.
     *
     * @since 22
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
     * @brief Tag Content.
     *
     * @since 22
     */
    union {
        /**
         * @brief Parameter of the Boolean type.
         *
         * @since 22
         */
        bool boolParam;
        /**
         * @brief Parameter of the int32_t type.
         *
         * @since 22
         */
        int32_t int32Param;
        /**
         * @brief Parameter of the uint32_t type.
         *
         * @since 22
         */
        uint32_t uint32Param;
        /**
         * @brief Parameter of the uint64_t type.
         *
         * @since 22
         */
        uint64_t uint64Param;
        /**
         * @brief Parameter of the struct OH_Huks_Blob type.
         *
         * @since 22
         */
        struct OH_Huks_Blob blob;
    };
#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
} OH_Huks_ExternalCryptoParam;

/**
 * @brief Defines an external cryptographic parameter set.
 *
 * @since 22
 */
typedef struct OH_Huks_ExternalCryptoParamSet {
    /**
     * @brief Size of the parameter set, in bytes.
     *
     * @since 22
     */
    uint32_t paramSetSize;
    /**
     * @brief Number of parameters in the parameter set.
     *
     * @since 22
     */
    uint32_t paramsCnt;
    /**
     * @brief Parameter array. The size is determined by **paramSetSize** and **paramsCnt**.
     *
     * @since 22
     */
    OH_Huks_ExternalCryptoParam params[];
} OH_Huks_ExternalCryptoParamSet;

/**
 * @brief Enumerates the tag values used in a parameter set.
 *
 * @since 22
 */
typedef enum OH_Huks_ExternalCryptoTag {
    /**
     * @brief PIN code.
     *
     * @since 22
     */
    OH_HUKS_EXT_CRYPTO_TAG_UKEY_PIN = OH_HUKS_TAG_TYPE_BYTES | 200001,

    /**
     * @brief Ability name.
     *
     * @since 22
     */
    OH_HUKS_EXT_CRYPTO_TAG_ABILITY_NAME = OH_HUKS_TAG_TYPE_BYTES | 200002,

    /**
     * @brief Extra data.
     *
     * @since 22
     */
    OH_HUKS_EXT_CRYPTO_TAG_EXTRA_DATA = OH_HUKS_TAG_TYPE_BYTES | 200003,

    /**
     * @brief UID of the caller.
     *
     * @since 22
     */
    OH_HUKS_EXT_CRYPTO_TAG_UID = OH_HUKS_TAG_TYPE_INT | 200004,

    /**
     * @brief Purpose of the certificate chain.
     *
     * @since 22
     */
    OH_HUKS_EXT_CRYPTO_TAG_PURPOSE = OH_HUKS_TAG_TYPE_INT | 200005,

    /**
     * @brief Timeout interval for obtaining properties, in seconds.
     *
     * @since 22
     */
    OH_HUKS_EXT_CRYPTO_TAG_TIMEOUT = OH_HUKS_TAG_TYPE_UINT | 200006
} OH_Huks_ExternalCryptoTag;

/**
 * @brief Enumerates the UKey PIN authentication states.
 *
 * @since 22
 */
typedef enum OH_Huks_ExternalPinAuthState {
    /**
     * @brief PIN code not authenticated.
     *
     * @since 22
     */
    OH_HUKS_EXT_CRYPTO_PIN_NO_AUTH = 0,

    /**
     * @brief PIN code authentication succeeded.
     *
     * @since 22
     */
    OH_HUKS_EXT_CRYPTO_PIN_AUTH_SUCCEEDED = 1,

    /**
     * @brief PIN code locked.
     *
     * @since 22
     */
    OH_HUKS_EXT_CRYPTO_PIN_LOCKED = 2
} OH_Huks_ExternalPinAuthState;

#ifdef __cplusplus
}
#endif

/** @} */
#endif /* NATIVE_HUKS_EXTERNAL_CRYPTO_TYPE_H */
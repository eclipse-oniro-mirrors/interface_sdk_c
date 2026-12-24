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
 * @brief 描述OpenHarmony为应用提供的消息认证码(MAC)接口。
 * @since 20
 */

/**
 * @file crypto_mac.h
 * @brief 定义消息认证码接口。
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
 * @brief MAC结构体，表示MAC上下文。
 * @since 20
 */
typedef struct OH_CryptoMac OH_CryptoMac;

/**
 * @brief 定义MAC算法参数类型。
 * @since 20
 */
typedef enum {
    /**
     * @brief HMAC的消息摘要算法名称，通过{@link OH_CryptoMac_SetParam}设置。
     * 取值："SHA1"、"SHA224"、"SHA256"、"SHA384"、"SHA512"、"SM3"、"MD5"。
     * 从API版本26.0.0开始支持"SHA3-256"、"SHA3-384"、"SHA3-512"。
     * @since 20
     */
    CRYPTO_MAC_DIGEST_NAME_STR = 0,

    /**
     * @brief CMAC的对称加密算法名称，通过{@link OH_CryptoMac_SetParam}设置。
     * 取值："AES128"、"AES256"。
     * @since 20
     */
    CRYPTO_MAC_CIPHER_NAME_STR = 1,
} CryptoMac_ParamType;

/**
 * @brief 根据给定的算法名称创建MAC上下文。
 * @param algoName [in] MAC算法名称，不能为NULL。支持"HMAC"和"CMAC"。
 * @param ctx [out] 指向MAC上下文指针的指针。ctx不能为NULL，*ctx必须为NULL。
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} 操作成功。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} algoName或ctx为NULL，或algoName不是"HMAC"或"CMAC"。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} 不支持的操作或算法。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} 内存操作失败。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} 密码操作失败。</li>
 *     </ul>
 * @release CryptoArchitectureKit/crypto_mac.h/OH_CryptoMac_Destroy {ctx}
 * @see OH_CryptoMac_SetParam
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoMac_Create(const char *algoName, OH_CryptoMac **ctx);

/**
 * @brief 设置MAC上下文的指定参数。
 * 该接口在同一上下文中不具备并发安全性。调用方必须将同一OH_CryptoMac上下文上的调用串行化。
 * 该接口为必选配置接口，必须在OH_CryptoMac_Create之后、首次OH_CryptoMac_Init之前调用至少 1 次，
 * 且可在首次OH_CryptoMac_Init之前调用多次，不得在首次OH_CryptoMac_Init之后调用。
 * 不同OH_CryptoMac上下文可以并发使用。
 * @param ctx [in] MAC上下文。不能为NULL。
 * @param type [in] MAC参数类型。
 * @param value [in] 参数值。本接口会对value中的数据进行深拷贝，调用者在接口返回后可立即释放value。不能为NULL。
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} 操作成功。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} ctx、value或value->data为NULL，
 *     type对当前MAC算法无效，或摘要/加密算法名称不支持。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} 不支持的操作或算法。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} 参数拷贝内存分配失败。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} 密码操作失败。</li>
 *     </ul>
 * @concurrency unsafe
 * @see OH_CryptoMac_Init
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoMac_SetParam(OH_CryptoMac *ctx, CryptoMac_ParamType type, const Crypto_DataBlob *value);

/**
 * @brief 使用对称密钥初始化MAC上下文。
 * 该接口在同一上下文中不具备并发安全性。调用方必须将同一OH_CryptoMac上下文上的调用串行化。
 * 调用顺序：先调用OH_CryptoMac_Create创建MAC上下文，再调用OH_CryptoMac_SetParam设置MAC参数（至少 1 次）。
 * 之后执行以下操作：先调用OH_CryptoMac_Init初始化MAC上下文（1 次），再调用OH_CryptoMac_Update更新MAC数据（0 次或多次），
 * 最后调用OH_CryptoMac_Final结束MAC操作（1 次）；该组操作可在OH_CryptoMac_Final后重复，以开始新的MAC操作。
 * 全部完成后调用OH_CryptoMac_Destroy销毁MAC上下文（1 次）。
 * 不同OH_CryptoMac上下文可以并发使用，但不得共享密钥对象。
 * @param ctx [in] MAC上下文。不能为NULL。
 * @param key [in] 对称密钥。不能为NULL。
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} 操作成功。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} ctx或key为NULL。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} 不支持的操作或算法。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} 内存操作失败。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} MAC初始化失败。可能的原因：密钥长度与算法不匹配
 *     （例如CMAC使用AES-128需要16字节密钥）。</li>
 *     </ul>
 * @concurrency unsafe
 * @see OH_CryptoMac_Update
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoMac_Init(OH_CryptoMac *ctx, const OH_CryptoSymKey *key);

/**
 * @brief 更新MAC数据。
 * 该接口在同一上下文中不具备并发安全性。调用方必须将同一OH_CryptoMac上下文上的调用串行化。
 * 调用顺序：先调用OH_CryptoMac_Create创建MAC上下文，再调用OH_CryptoMac_SetParam设置MAC参数（至少 1 次）。
 * 之后执行以下操作：先调用OH_CryptoMac_Init初始化MAC上下文（1 次），再调用OH_CryptoMac_Update更新MAC数据（0 次或多次），
 * 最后调用OH_CryptoMac_Final结束MAC操作（1 次）；该组操作可在OH_CryptoMac_Final后重复，以开始新的MAC操作。
 * 全部完成后调用OH_CryptoMac_Destroy销毁MAC上下文（1 次）。
 * 不同OH_CryptoMac上下文可以并发使用，但不得共享密钥对象。
 * @param ctx [in] MAC上下文。不能为NULL。
 * @param in [in] 待更新的数据。不能为NULL。
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} 操作成功。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} ctx或in为NULL。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} 不支持的操作或算法。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} 内存操作失败。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} MAC更新失败。</li>
 *     </ul>
 * @concurrency unsafe
 * @see OH_CryptoMac_Final
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoMac_Update(OH_CryptoMac *ctx, const Crypto_DataBlob *in);

/**
 * @brief 结束MAC操作。
 * 该接口在同一上下文中不具备并发安全性。调用方必须将同一OH_CryptoMac上下文上的调用串行化。
 * 调用顺序：先调用OH_CryptoMac_Create创建MAC上下文，再调用OH_CryptoMac_SetParam设置MAC参数（至少 1 次）。
 * 之后执行以下操作：先调用OH_CryptoMac_Init初始化MAC上下文（1 次），再调用OH_CryptoMac_Update更新MAC数据（0 次或多次），
 * 最后调用OH_CryptoMac_Final结束MAC操作（1 次）；该组操作可在OH_CryptoMac_Final后重复，以开始新的MAC操作。
 * 全部完成后调用OH_CryptoMac_Destroy销毁MAC上下文（1 次）。
 * 不同OH_CryptoMac上下文可以并发使用，但不得共享密钥对象。
 * @param ctx [in] MAC上下文。不能为NULL。
 * @param out [out] 指向用于存储MAC结果的Crypto_DataBlob结构体的指针。不能为NULL。调用前需将out初始化为{0}，不要预分配out->data内存。
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} 操作成功。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} ctx或out为NULL。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} 不支持的操作或算法。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} 内存操作失败。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} MAC完成操作失败。</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_common.h/OH_Crypto_FreeDataBlob {out}
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoMac_Final(OH_CryptoMac *ctx, Crypto_DataBlob *out);

/**
 * @brief 获取MAC结果的长度。
 * 该接口在同一上下文中不具备并发安全性。调用方必须将同一OH_CryptoMac上下文上的调用串行化。
 * 该接口只能在OH_CryptoMac_SetParam之后、OH_CryptoMac_Destroy之前调用。
 * 该接口可在上下文有效期内调用 0 次或多次。
 * 不同OH_CryptoMac上下文可以并发使用。
 * @param ctx [in] MAC上下文。不能为NULL。
 * @param length [out] 指向uint32_t变量的指针，用于接收MAC结果的字节长度。不能为NULL。
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} 操作成功。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} ctx或length为NULL。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} 不支持的操作或算法。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} 内存操作失败。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} 密码操作失败。</li>
 *     </ul>
 * @concurrency unsafe
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoMac_GetLength(OH_CryptoMac *ctx, uint32_t *length);

/**
 * @brief 销毁MAC上下文。
 * 该接口在同一上下文中不具备并发安全性。当不再需要使用该上下文时，应调用该接口释放资源，该接口仅能调用1次。调用该接口后，上下文将被销毁，不能再使用。
 * @param ctx [in] MAC上下文。
 * @concurrency unsafe
 * @since 20
 */
void OH_CryptoMac_Destroy(OH_CryptoMac *ctx);

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_MAC_H */
/** @} */

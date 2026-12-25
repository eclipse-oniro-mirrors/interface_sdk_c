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
 * @brief 描述OpenHarmony为应用提供的随机数生成接口。
 * @since 20
 */

/**
 * @file crypto_rand.h
 * @brief 定义随机数生成器接口。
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
 * @brief 随机数生成器结构体，表示随机数生成器上下文。
 * @since 20
 */
typedef struct OH_CryptoRand OH_CryptoRand;

/**
 * @brief 创建随机数生成器上下文。
 * @param ctx [out] 指向随机数生成器上下文指针的指针。ctx不能为NULL，*ctx必须为NULL。
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} 操作成功。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} ctx为NULL。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} 不支持的操作或算法。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} 内存操作失败。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} 密码操作失败。</li>
 *     </ul>
 * @release CryptoArchitectureKit/crypto_rand.h/OH_CryptoRand_Destroy {ctx}
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoRand_Create(OH_CryptoRand **ctx);

/**
 * @brief 生成随机数。
 * 该接口在同一上下文中不具备并发安全性。调用方必须将同一OH_CryptoRand上下文上的调用串行化。
 * 调用顺序：先调用OH_CryptoRand_Create创建随机数生成器上下文。之后可按任意顺序调用OH_CryptoRand_SetSeed设置种子、
 * OH_CryptoRand_EnableHardwareEntropy启用硬件熵源和OH_CryptoRand_GenerateRandom生成随机数，各调用 0 次或多次。
 * 最后调用OH_CryptoRand_Destroy销毁随机数生成器上下文（1 次）。
 * 不同OH_CryptoRand上下文可以并发使用。
 * @param ctx [in] 随机数生成器上下文。不能为NULL。
 * @param len [in] 随机数的字节长度。
 * @param out [out] 指向用于存储随机数的Crypto_DataBlob结构体的指针。不能为NULL。调用前需将out初始化为{0}，不要预分配out->data内存。
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} 操作成功。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} ctx或out为NULL，或len小于等于0。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} 不支持的操作或算法。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} 内存操作失败。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} 密码操作失败。</li>
 *     </ul>
 * @concurrency unsafe
 * @release CryptoArchitectureKit/crypto_common.h/OH_Crypto_FreeDataBlob {out}
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoRand_GenerateRandom(OH_CryptoRand *ctx, int len, Crypto_DataBlob *out);

/**
 * @brief 获取随机数生成器的算法名称。
 * 该接口在同一上下文中不具备并发安全性。调用方必须将同一OH_CryptoRand上下文上的调用串行化。
 * 该接口只能在OH_CryptoRand_Create之后、OH_CryptoRand_Destroy之前调用。
 * 该接口可在上下文有效期内调用 0 次或多次。
 * 不同OH_CryptoRand上下文可以并发使用。
 * @param ctx [in] 随机数生成器上下文。不能为NULL。
 * @return 返回随机数生成器的算法名称，不需要调用者释放，上下文销毁后不可使用。
 * @concurrency unsafe
 * @since 20
 */
const char *OH_CryptoRand_GetAlgoName(OH_CryptoRand *ctx);

/**
 * @brief 设置随机数生成器的种子。
 * 该接口在同一上下文中不具备并发安全性。调用方必须将同一OH_CryptoRand上下文上的调用串行化。
 * 该接口只能在OH_CryptoRand_Create之后、OH_CryptoRand_Destroy之前调用。
 * 该接口可调用 0 次或多次。OH_CryptoRand_SetSeed会修改软件熵上下文共享的进程级默认随机数生成器，
 * 因此其他OH_CryptoRand上下文的随机数生成可能受到影响。对于已启用硬件熵的上下文，后续
 * OH_CryptoRand_GenerateRandom调用使用硬件熵源，不受该种子影响。
 * 不同OH_CryptoRand上下文可以并发使用。
 * @param ctx [in] 随机数生成器上下文。不能为NULL。
 * @param seed [in] 种子数据。本接口不会保存seed指针，调用者在接口返回后可立即释放seed。不能为NULL。
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} 操作成功。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} ctx为NULL，
 *     或seed无效（seed为NULL、seed->data为NULL、seed->len为0、或seed->len超过INT_MAX）。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} 不支持的操作或算法。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} 内存操作失败。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} 密码操作失败。</li>
 *     </ul>
 * @concurrency unsafe
 * @since 20
 */
OH_Crypto_ErrCode OH_CryptoRand_SetSeed(OH_CryptoRand *ctx, Crypto_DataBlob *seed);

/**
 * @brief 启用硬件熵源。
 * 该接口在同一上下文中不具备并发安全性。调用方必须将同一OH_CryptoRand上下文上的调用串行化。
 * 该接口只能在OH_CryptoRand_Create之后、OH_CryptoRand_Destroy之前调用。
 * 该设置会影响后续OH_CryptoRand_GenerateRandom调用。
 * 该接口可调用 0 次或多次。
 * 不同OH_CryptoRand上下文可以并发使用。
 * @param ctx [in] 随机数生成器上下文。不能为NULL。
 * @return <ul>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_SUCCESS} 操作成功。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_PARAMETER_CHECK_FAILED} ctx为NULL。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_NOT_SUPPORTED} 不支持的操作或算法。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_MEMORY_ERROR} 内存操作失败。</li>
 *     <li>{@link OH_Crypto_ErrCode#CRYPTO_OPERTION_ERROR} 密码操作失败。</li>
 *     </ul>
 * @concurrency unsafe
 * @since 21
 */
OH_Crypto_ErrCode OH_CryptoRand_EnableHardwareEntropy(OH_CryptoRand *ctx);

/**
 * @brief 销毁随机数生成器上下文。
 * 该接口在同一上下文中不具备并发安全性。当不再需要使用该上下文时，应调用该接口释放资源，该接口仅能调用1次。调用该接口后，上下文将被销毁，不能再使用。
 * @param ctx [in] 随机数生成器上下文。
 * @concurrency unsafe
 * @since 20
 */
void OH_CryptoRand_Destroy(OH_CryptoRand *ctx);

#ifdef __cplusplus
}
#endif

#endif /* CRYPTO_RAND_H */
/** @} */

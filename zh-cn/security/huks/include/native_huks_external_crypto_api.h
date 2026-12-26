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
 * @addtogroup HuksExternalCryptoApi
 * @{
 *
 * @brief 通用密钥库（HUKS）针对外部密钥管理扩展的能力，包括提供者管理、UKey PIN码管理及其它对应用提供的操作接口。
 *
 * @since 22
 */

/**
 * @file native_huks_external_crypto_api.h
 *
 * @brief 定义面向外部密钥管理扩展的通用密钥库（Universal Keystore Kit，HUKS）API。
 *
 * @syscap SystemCapability.Security.Huks.CryptoExtension
 * @include <huks/native_huks_external_crypto_api.h>
 * @library libhuks_external_crypto.z.so
 * @kit UniversalKeystoreKit
 * @since 22
 */

#ifndef NATIVE_HUKS_EXTERNAL_CRYPTO_API_H
#define NATIVE_HUKS_EXTERNAL_CRYPTO_API_H

#include "native_huks_external_crypto_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 注册外部密钥管理能力扩展提供者。
 *
 * @permission ohos.permission.CRYPTO_EXTENSION_REGISTER
 * @param providerName [in] 指定提供者名称。不能为NULL。
 * @param paramSet [in] 指向注册参数的指针。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_PERMISSION_FAIL 201：权限校验失败，请先申请所需权限。</li>
 *     <li>OH_HUKS_ERR_CODE_NOT_SUPPORTED_API 801：不支持的API。</li>
 *     <li>OH_HUKS_ERR_CODE_MISSING_CRYPTO_ALG_ARGUMENT 12000002：未能获取提供者参数。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：providerName或paramSet无效。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_EXISTS 12000019：提供者已被注册。</li>
 *     <li>OH_HUKS_ERR_CODE_EXTERNAL_MODULE 12000020：依赖模块发生错误。</li>
 *     <li>OH_HUKS_ERR_CODE_EXCEED_LIMIT 12000025：提供者数量超过限制。</li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_RegisterProvider(
    const struct OH_Huks_Blob *providerName, const OH_Huks_ExternalCryptoParamSet *paramSet);

/**
 * @brief 注销外部密钥管理能力扩展提供者。
 *
 * @permission ohos.permission.CRYPTO_EXTENSION_REGISTER
 * @param providerName [in] 指定提供者名称。不能为NULL。
 * @param paramSet [in] 指向注销参数的指针。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_PERMISSION_FAIL 201：权限校验失败，请先申请所需权限。</li>
 *     <li>OH_HUKS_ERR_CODE_NOT_SUPPORTED_API 801：不支持的API。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：未找到指定的提供者。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：发生系统内部错误，密钥管理扩展模块没有加载。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：providerName无效。</li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_UnregisterProvider(
    const struct OH_Huks_Blob *providerName, const OH_Huks_ExternalCryptoParamSet *paramSet);

/**
 * @brief 根据指定的资源ID打开资源。
 * <br>注意：打开的资源必须通过{@link OH_Huks_CloseResource}关闭。
 *
 * @param resourceId [in] 指定提供者的资源ID。不能为NULL。
 * @param paramSet [in] 指向句柄操作参数的指针。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_NOT_SUPPORTED_API 801：不支持的API。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_CRYPTO_FAIL 12000006：UKey驱动报错。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：未找到缓存的资源句柄，需要先根据资源ID打开资源。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：发生系统内部错误，处理函数未找到。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_KEY_ALREADY_EXIST 12000017：资源已打开。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：resourceId或paramSet无效。</li>
 *     <li>OH_HUKS_ERR_CODE_EXTERNAL_MODULE 12000020：提供者执行失败。</li>
 *     <li>OH_HUKS_ERR_CODE_BUSY 12000024：提供者或UKey忙。</li>
 *     <li>OH_HUKS_ERR_CODE_EXCEED_LIMIT 12000025：打开资源的数量超过限制。</li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_OpenResource(
    const struct OH_Huks_Blob *resourceId, const OH_Huks_ExternalCryptoParamSet *paramSet);

/**
 * @brief 根据指定的资源ID关闭资源。
 *
 * @param resourceId [in] 指定提供者的资源ID。不能为NULL。
 * @param paramSet [in] 指向句柄操作参数的指针。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_NOT_SUPPORTED_API 801：不支持的API。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_CRYPTO_FAIL 12000006：UKey驱动报错。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：发生系统内部错误，处理函数未找到。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：resourceId或paramSet无效。</li>
 *     <li>OH_HUKS_ERR_CODE_EXTERNAL_MODULE 12000020：提供者执行失败。</li>
 *     <li>OH_HUKS_ERR_CODE_BUSY 12000024：提供者或UKey忙。</li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_CloseResource(
    const struct OH_Huks_Blob *resourceId, const OH_Huks_ExternalCryptoParamSet *paramSet);

/**
 * @brief 获取指定UKey资源ID的PIN授权状态。
 *
 * @param resourceId [in] 指定提供者的资源ID。不能为NULL。
 * @param paramSet [in] 指向PIN授权参数的指针。不能为NULL。
 * @param authState [out] 用于返回指定索引的授权状态。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_NOT_SUPPORTED_API 801：不支持的API。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_CRYPTO_FAIL 12000006：UKey驱动报错。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：指定的资源ID无效。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：发生系统内部错误，处理函数未找到。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：resourceId或paramSet无效。</li>
 *     <li>OH_HUKS_ERR_CODE_EXTERNAL_MODULE 12000020：提供者执行失败。</li>
 *     <li>OH_HUKS_ERR_CODE_BUSY 12000024：提供者或UKey忙。</li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_GetUkeyPinAuthState(
    const struct OH_Huks_Blob *resourceId, const OH_Huks_ExternalCryptoParamSet *paramSet,
    OH_Huks_ExternalPinAuthState *authState);

/**
 * @brief 获取外部密钥管理能力扩展提供者的属性信息。
 *
 * @param resourceId [in] 指定提供者的资源ID。不能为NULL。
 * @param propertyId [in] 指定按GMT 0016-2023定义的属性函数名称。不能为NULL。
 * @param paramSetIn [in] 指向输入操作参数的指针。不能为NULL。
 * @param paramSetOut [out] 指向输出参数的指针，且需包含参数OH_HUKS_EXT_CRYPTO_TAG_EXTRA_DATA。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_NOT_SUPPORTED_API 801：不支持的API。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_CRYPTO_FAIL 12000006：驱动错误。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：未找到缓存的指定句柄。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：发生系统内部错误，处理函数未找到。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：resourceId、propertyId、paramSetIn、paramSetOut存在无效参数。</li>
 *     <li>OH_HUKS_ERR_CODE_EXTERNAL_MODULE 12000020：提供者或UKey内部执行失败。</li>
 *     <li>OH_HUKS_ERR_CODE_PIN_LOCKED 12000021：PIN码被锁定。</li>
 *     <li>OH_HUKS_ERR_CODE_PIN_NO_AUTH 12000023：PIN码未通过认证。</li>
 *     <li>OH_HUKS_ERR_CODE_BUSY 12000024：提供者或UKey中的资源正在被使用。</li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_GetProperty(const struct OH_Huks_Blob *resourceId,
    const struct OH_Huks_Blob *propertyId, const OH_Huks_ExternalCryptoParamSet *paramSetIn,
    OH_Huks_ExternalCryptoParamSet **paramSetOut);

/**
 * @brief 初始化一个参数集合。
 *
 * @param paramSet [out] 指向要初始化的参数集合的二级指针。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：paramSet无效。</li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_InitExternalCryptoParamSet(OH_Huks_ExternalCryptoParamSet **paramSet);

/**
 * @brief 向参数集合中添加参数。
 *
 * @param paramSet [in,out] 指向将要添加参数的参数集合。不能为NULL。
 * @param params [in] 指向要添加的参数数组。不能为NULL。
 * @param paramCnt [in] 要添加的参数数量。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：params为NULL或paramSet无效。</li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_AddExternalCryptoParams(OH_Huks_ExternalCryptoParamSet *paramSet,
    const OH_Huks_ExternalCryptoParam *params, uint32_t paramCnt);

/**
 * @brief 构建一个参数集合。
 *
 * @param paramSet [in,out] 指向要构建的参数集合的二级指针。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：paramSet无效。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_BuildExternalCryptoParamSet(OH_Huks_ExternalCryptoParamSet **paramSet);

/**
 * @brief 销毁一个参数集合并释放相关内存。
 *
 * @param paramSet [in,out] 指向要销毁的参数集合的二级指针。如果该参数为NULL，则不执行任何操作。
 * @since 22
 */
void OH_Huks_FreeExternalCryptoParamSet(OH_Huks_ExternalCryptoParamSet **paramSet);

/**
 * @brief 从参数集合中获取指定参数。
 *
 * @param paramSet [in] 指向目标参数集合的指针。不能为NULL。
 * @param tag [in] 指定要获取的参数标签值。
 * @param param [out] 用于返回获取到的参数的二级指针。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：paramSet或param无效，或参数在集合中不存在。</li>
 *     </ul>
 * @since 22
 */
struct OH_Huks_Result OH_Huks_GetExternalCryptoParam(OH_Huks_ExternalCryptoParamSet *paramSet,
    const uint32_t tag, OH_Huks_ExternalCryptoParam **param);
#ifdef __cplusplus
}
#endif

/** @} */
#endif /* NATIVE_HUKS_EXTERNAL_CRYPTO_API_H */
/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#ifndef NET_SSL_C_H
#define NET_SSL_C_H

/**
 * @addtogroup netstack
 * @{
 *
 * @brief Provides C APIs for the SSL/TLS certificate chain verification module.
 *
 * @since 11
 * @version 1.0
 */

/**
 * @file net_ssl_c.h
 *
 * @brief Defines C APIs for the SSL/TLS certificate chain verification module.
 *
 * @library libnet_ssl.so
 * @kit NetworkKit
 * @syscap SystemCapability.Communication.NetStack
 * @since 11
 * @version 1.0
 */

#include "net_ssl_c_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 对外暴露的证书链校验接口。
 *
 * @param cert 用户传入的待校验证书。
 * @param caCert 用户指定的证书，若为空则以系统预置证书进行校验。
 * @return 0 - 成功。
 *     <br>2305001 - 未指定的错误。
 *     <br>2305002 - 无法获取颁发者证书。
 *     <br>2305003 - 无法获取证书吊销列表（CRL）。
 *     <br>2305004 - 无法解密证书签名。
 *     <br>2305005 - 无法解密CRL签名。
 *     <br>2305006 - 无法解码颁发者公钥。
 *     <br>2305007 - 证书签名失败。
 *     <br>2305008 - CRL签名失败。
 *     <br>2305009 - 证书尚未生效。
 *     <br>2305010 - 证书已过期。
 *     <br>2305011 - CRL尚未有效。
 *     <br>2305012 - CRL已过期。
 *     <br>2305023 - 证书已被吊销。
 *     <br>2305024 - 证书颁发机构（CA）无效。
 *     <br>2305027 - 证书不受信任。
 * @syscap SystemCapability.Communication.NetStack
 * @since 11
 * @version 1.0
 */
uint32_t OH_NetStack_CertVerification(const struct NetStack_CertBlob *cert, const struct NetStack_CertBlob *caCert);

/**
 * @brief 传入证书链数组进行校验，并构建从叶子节点到根节点的排序证书链。
 *
 * @param cert 待校验证书数组。第一个元素（cert[0]）必须是叶子证书（end-entity certificate），其余元素为中间证书。
 * @param certCount 待校验证书数组cert的实际大小。
 * @param caCert 用户指定的CA证书，传入NULL则使用系统预置证书进行校验。
 * @param hostname 需要验证的主机名，传入NULL则跳过主机名验证。
 * @param outSortedChain 输出参数，排序后的证书链（从叶子节点到根节点）。调用者需要使用{@link OH_NetStack_FreeCertChain}释放，否则会导致内存泄漏。
 * @param outSortedCount 输出参数，排序后证书链outSortedChain的实际大小。
 * @return 0 - 成功。
 *     <br>2305001 - 未指定的错误。
 *     <br>2305002 - 无法获取颁发者证书。
 *     <br>2305003 - 无法获取证书吊销列表（CRL）。
 *     <br>2305004 - 无法解密证书签名。
 *     <br>2305005 - 无法解密CRL签名。
 *     <br>2305006 - 无法解码颁发者公钥。
 *     <br>2305007 - 证书签名失败。
 *     <br>2305008 - CRL签名失败。
 *     <br>2305009 - 证书尚未生效。
 *     <br>2305010 - 证书已过期。
 *     <br>2305011 - CRL尚未有效。
 *     <br>2305012 - CRL已过期。
 *     <br>2305018 - 自签名证书。
 *     <br>2305023 - 证书已被吊销。
 *     <br>2305024 - 证书颁发机构（CA）无效。
 *     <br>2305027 - 证书不受信任。
 *     <br>2305062 - 主机名验证失败。
 *     <br>2305069 - 无效的证书验证上下文。
 * @stagemodelonly
 * @since 26.0.0
 */
uint32_t OH_NetStack_CreateAndVerifySortedCertChain(const struct NetStack_CertBlob *cert, size_t certCount,
    const struct NetStack_CertBlob *caCert, const char *hostname,
    struct NetStack_CertBlob **outSortedChain, size_t *outSortedCount);

/**
 * @brief 释放由{@link OH_NetStack_CreateAndVerifySortedCertChain}分配的证书链内存。
 *
 * @param certChain 由{@link OH_NetStack_CreateAndVerifySortedCertChain}返回的证书链。
 * @param certCount 证书链certChain的实际大小。
 * @stagemodelonly
 * @since 26.0.0
 */
void OH_NetStack_FreeCertChain(struct NetStack_CertBlob *certChain, size_t certCount);

/**
 * @brief 获取证书锁定信息。
 *
 * @param hostname 主机名。
 * @param pin 证书锁定信息的结构体。
 * @return 0 - 成功。
 *     <br>401 - 参数设置错误。
 *     <br>2305999 - 内存错误。
 * @syscap SystemCapability.Communication.NetStack
 * @since 12
 * @version 1.0
 */
int32_t OH_NetStack_GetPinSetForHostName(const char *hostname, NetStack_CertificatePinning *pin);

/**
 * @brief 获取证书信息。
 *
 * @param hostname 主机名。
 * @param certs 证书信息的结构体。
 * @return 0 - 成功。
 *     <br>401 - 参数设置错误。
 *     <br>2305999 - 内存错误。
 * @syscap SystemCapability.Communication.NetStack
 * @since 12
 * @version 1.0
 */
int32_t OH_NetStack_GetCertificatesForHostName(const char *hostname, NetStack_Certificates *certs);

/**
 * @brief 释放证书内容。
 *
 * @param certs 证书信息。
 * @syscap SystemCapability.Communication.NetStack
 * @since 12
 * @version 1.0
 */
void OH_Netstack_DestroyCertificatesContent(NetStack_Certificates *certs);

/**
 * @brief 整体明文HTTP是否允许。
 *
 * @param isCleartextPermitted 输出参数，如果允许明文流量，则true，否则false。
 * @return 0 - 成功。
 *     <br>201 - 权限被拒。
 *     <br>401 - 参数错误。
 * @permission ohos.permission.INTERNET
 * @since 18
 */
int32_t OH_Netstack_IsCleartextPermitted(bool *isCleartextPermitted);

/**
 * @brief 按域名明文HTTP是否允许。
 *
 * @param hostname 主机名。
 * @param isCleartextPermitted 输出参数，如果允许指定主机名的明文流量，则true，否则false。
 * @return 0 - 成功。
 *     <br>201 - 权限被拒。
 *     <br>401 - 参数错误。
 * @permission ohos.permission.INTERNET
 * @since 18
 */
int32_t OH_Netstack_IsCleartextPermittedByHostName(const char *hostname, bool *isCleartextPermitted);

/**
 * @brief 检查组件是否已配置开启明文HTTP拦截功能。
 *
 * @param component 组件名称，当前支持的组件：Network Kit、ArkWeb。
 * @param componentCfg 输出参数，组件是否配置开启明文HTTP拦截功能，如果开启则为true，否则为false。
 * @return 0 - 成功。
 *     <br>2100001 - 无效的参数值。
 * @since 20
 */
int32_t OH_Netstack_IsCleartextCfgByComponent(const char *component, bool *componentCfg);

#ifdef __cplusplus
}
#endif

/** @} */

#endif // NET_SSL_C_H
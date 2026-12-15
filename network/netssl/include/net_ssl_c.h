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

#include <stdbool.h>

#include "net_ssl_c_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Provides certificate chain verification APIs for external systems.
 *
 * @param cert Certificate to be verified.
 * @param caCert Certificate specified by the user. If this parameter is left blank, the preset certificate is used for
 *     verification.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**2305001**: Unspecified error.</li>
 *     <li>**2305002**: Cannot obtain issuer certificate.</li>
 *     <li>**2305003**: Cannot obtain certificate CRL.</li>
 *     <li>**2305004**: Unable to decrypt certificate's signature.</li>
 *     <li>**2305005**: Unable to decrypt CRL's signature.</li>
 *     <li>**2305006**: Unable to decode issuer public key.</li>
 *     <li>**2305007**: Certificate signature failure.</li>
 *     <li>**2305008**: CRL signature failure.</li>
 *     <li>**2305009**: Certificate is not yet valid.</li>
 *     <li>**2305010**: Certificate has expired.</li>
 *     <li>**2305011**: CRL is not yet valid.</li>
 *     <li>**2305012**: CRL has expired.</li>
 *     <li>**2305023**: Certificate revoked.</li>
 *     <li>**2305024**: Invalid CA.</li>
 *     <li>**2305027**: Certificate untrusted.</li></ul>
 * @syscap SystemCapability.Communication.NetStack
 * @since 11
 * @version 1.0
 */
uint32_t OH_NetStack_CertVerification(const struct NetStack_CertBlob *cert, const struct NetStack_CertBlob *caCert);

/**
 * @brief Verifies the input certificate chain array and builds a sorted certificate chain from the leaf node to
 * the root node.
 *
 * @param cert Array of certificates to verify. The first element (cert[0]) must be the end-entity certificate,
 *     and the remaining elements are intermediate certificates.
 * @param certCount Actual size of the certificate array **cert** to verify.
 * @param caCert CA certificate specified by the user. If **NULL** is passed, the system preset certificate
 *     is used for verification.
 * @param hostname Hostname to verify. If **NULL** is passed, hostname verification is skipped.
 * @param outSortedChain Output parameter, which is the sorted certificate chain (from the leaf node to the root node).
 *     The caller must release it using {@link OH_NetStack_FreeCertChain}; otherwise, a memory leak occurs.
 * @param outSortedCount Output parameter, which is the actual size of the sorted certificate chain **outSortedChain**.
 * @return Result code. <ul><li>**0**: Success.</li>
 *     <li>**2305001**: Unspecified error.</li>
 *     <li>**2305002**: Cannot obtain issuer certificate.</li>
 *     <li>**2305003**: Cannot obtain certificate CRL.</li>
 *     <li>**2305004**: Unable to decrypt certificate's signature.</li>
 *     <li>**2305005**: Unable to decrypt CRL's signature.</li>
 *     <li>**2305006**: Unable to decode issuer public key.</li>
 *     <li>**2305007**: Certificate signature failure.</li>
 *     <li>**2305008**: CRL signature failure.</li>
 *     <li>**2305009**: Certificate is not yet valid.</li>
 *     <li>**2305010**: Certificate has expired.</li>
 *     <li>**2305011**: CRL is not yet valid.</li>
 *     <li>**2305012**: CRL has expired.</li>
 *     <li>**2305018**: Self-signed certificate.</li>
 *     <li>**2305023**: Certificate revoked.</li>
 *     <li>**2305024**: Invalid CA.</li>
 *     <li>**2305027**: Certificate untrusted.</li>
 *     <li>**2305062**: Hostname mismatch.</li>
 *     <li>**2305069**: Invalid certificate verification context.</li></ul>
 * @stagemodelonly
 * @since 26.0.0
 */
uint32_t OH_NetStack_CreateAndVerifySortedCertChain(const struct NetStack_CertBlob *cert, size_t certCount,
    const struct NetStack_CertBlob *caCert, const char *hostname,
    struct NetStack_CertBlob **outSortedChain, size_t *outSortedCount);

/**
 * @brief Frees the memory of the certificate chain allocated by {@link OH_NetStack_CreateAndVerifySortedCertChain}.
 *
 * @param certChain Certificate chain returned by {@link OH_NetStack_CreateAndVerifySortedCertChain}.
 * @param certCount Actual size of the certificate chain **certChain**.
 * @stagemodelonly
 * @since 26.0.0
 */
void OH_NetStack_FreeCertChain(struct NetStack_CertBlob *certChain, size_t certCount);

/**
 * @brief Obtains the certificate lock information.
 *
 * @param hostname Host name.
 * @param pin Defines the certificate lock information structure.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2305999**: Memory error.</li></ul>
 * @syscap SystemCapability.Communication.NetStack
 * @since 12
 * @version 1.0
 */
int32_t OH_NetStack_GetPinSetForHostName(const char *hostname, NetStack_CertificatePinning *pin);

/**
 * @brief Obtains the certificate information.
 *
 * @param hostname Host name.
 * @param certs Defines the certificate information structure.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2305999**: Memory error.</li></ul>
 * @syscap SystemCapability.Communication.NetStack
 * @since 12
 * @version 1.0
 */
int32_t OH_NetStack_GetCertificatesForHostName(const char *hostname, NetStack_Certificates *certs);

/**
 * @brief Releases the certificate content.
 *
 * @param certs Represents the certificate information.
 * @syscap SystemCapability.Communication.NetStack
 * @since 12
 * @version 1.0
 */
void OH_Netstack_DestroyCertificatesContent(NetStack_Certificates *certs);

/**
 * @brief Boolean value indicating whether plaintext HTTP is allowed.
 *
 * @param isCleartextPermitted Boolean value indicating whether plaintext HTTP is allowed. The value **true** means
 *     that plaintext HTTP is allowed, and the value **false** means the opposite.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter.</li></ul>
 * @permission ohos.permission.INTERNET
 * @since 18
 */
int32_t OH_Netstack_IsCleartextPermitted(bool *isCleartextPermitted);

/**
 * @brief Boolean value indicating whether host name–based plaintext HTTP is allowed.
 *
 * @param hostname Host name.
 * @param isCleartextPermitted Boolean value indicating whether host name–based plaintext HTTP is allowed. The value
 *     **true** means that host name–based plaintext HTTP is allowed, and the value **false** means the opposite.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter.</li></ul>
 * @permission ohos.permission.INTERNET
 * @since 18
 */
int32_t OH_Netstack_IsCleartextPermittedByHostName(const char *hostname, bool *isCleartextPermitted);

/**
 * @brief Checks whether plaintext HTTP interception is enabled.
 *
 * @param component Component name. The following components are supported: Network Kit and ArkWeb.
 * @param componentCfg Output parameter, which indicates whether plaintext HTTP interception is enabled. The value
 *     **true** indicates that plaintext HTTP interception is enabled, and the value **false** indicates the opposite.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**2100001**: Invalid parameter value.</li></ul>
 * @since 20
 */
int32_t OH_Netstack_IsCleartextCfgByComponent(const char *component, bool *componentCfg);

#ifdef __cplusplus
}
#endif

/** @} */

#endif // NET_SSL_C_H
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

#ifndef NET_SSL_C_TYPE_H
#define NET_SSL_C_TYPE_H

/**
 * @addtogroup netstack
 * @{
 *
 * @brief 提供SSL/TLS证书链校验模块的C接口。
 *
 * @since 11
 * @version 1.0
 */

/**
 * @file net_ssl_c_type.h
 * @brief 定义SSL/TLS证书链校验模块的C接口需要的数据结构。
 *
 * @library libnet_ssl.so
 * @kit NetworkKit
 * @syscap SystemCapability.Communication.NetStack
 * @since 11
 * @version 1.0
 */

#include <stdint.h>
#ifdef __cplusplus
#include <cstddef>
#else
#include <stddef.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 证书类型枚举。
 *
 * @since 11
 * @version 1.0
 */
enum NetStack_CertType {
    /**
     * PEM证书类型。
     */
    NETSTACK_CERT_TYPE_PEM = 0,
    /**
     * DER证书类型。
     */
    NETSTACK_CERT_TYPE_DER = 1,
    /**
     * 错误证书类型。
     */
    NETSTACK_CERT_TYPE_INVALID
};

/**
 * @brief 证书数据结构体。
 *
 * @since 11
 * @version 1.0
 */
struct NetStack_CertBlob {
    /**
     * 证书类型。
     */
    enum NetStack_CertType type;
    /**
     * 证书内容长度。
     */
    uint32_t size;
    /**
     * 证书数据。
     */
    uint8_t *data;
};

/**
 * @brief 定义证书锁定类型枚举。
 *
 * @since 12
 * @version 1.0
 */
typedef enum NetStack_CertificatePinningKind {
    /**
     * 公钥锁定类型。
     */
    PUBLIC_KEY
} NetStack_CertificatePinningKind;

/**
 * @brief 定义哈希算法。
 *
 * @since 12
 * @version 1.0
 */
typedef enum NetStack_HashAlgorithm {
    /**
     * Sha256算法。
     */
    SHA_256
} NetStack_HashAlgorithm;

/**
 * @brief 定义证书锁定信息。
 *
 * @since 12
 * @version 1.0
 */
typedef struct NetStack_CertificatePinning {
    /** 证书锁定类型。 */
    NetStack_CertificatePinningKind kind;
    /** 哈希算法。 */
    NetStack_HashAlgorithm hashAlgorithm;
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc11-extensions"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
#endif
    /** 哈希值。 */
    union {
        char *publicKeyHash;
    };
#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
} NetStack_CertificatePinning;

/**
 * @brief 定义证书信息。
 *
 * @since 12
 * @version 1.0
 */
typedef struct NetStack_Certificates {
    /**
     * 证书的PEM内容。
     */
    char **content;
    /**
     * 证书数量。
     */
    size_t length;
} NetStack_Certificates;

#ifdef __cplusplus
}
#endif

/** @} */

#endif // NET_SSL_C_TYPE_H
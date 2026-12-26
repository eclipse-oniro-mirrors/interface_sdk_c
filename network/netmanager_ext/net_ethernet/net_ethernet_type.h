/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License"),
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
 * @addtogroup netmanager_ext
 * @{
 *
 * @brief Provides C APIs for the ethernet module.
 *
 * @since 26.0.0
 */

/**
 * @addtogroup NetEthernet
 * @{
 *
 * @brief Provides C APIs for the ethernet module.
 *
 * @since 26.0.0
 */

/**
 * @file net_ethernet_type.h
 * @brief Defines the data structures for the C APIs of the Ethernet NIC module.
 *
 * @library libnet_ethernet.so
 * @kit NetworkKit
 * @syscap SystemCapability.Communication.NetManager.Ethernet
 * @since 26.0.0
 */

#ifndef NET_ETHERNET_TYPE_H
#define NET_ETHERNET_TYPE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Maximum number of Ethernet NIC connections.
 *
 * @since 26.0.0
 */
#define ETHERNET_MAX_NET_SIZE 32

/**
 * @brief Maximum length of the Ethernet NIC MAC address and IP address.
 *
 * @since 26.0.0
 */
#define ETHERNET_MAX_STR_LEN 256

/**
 * @brief Defines the MAC address of the Ethernet NIC.
 *
 * @since 26.0.0
 */
typedef struct Ethernet_MacAddressInfo  {
    /**
     * @brief Name of the Ethernet NIC.
     * @since 26.0.0
     */
    char ifaceName[ETHERNET_MAX_STR_LEN];
    /**
     * @brief MAC address of the Ethernet NIC.
     * @since 26.0.0
     */
    char macAddr[ETHERNET_MAX_STR_LEN];
} Ethernet_MacAddressInfo;

/**
 * @brief Defines the MAC address list of Ethernet NICs.
 *
 * @since 26.0.0
 */
typedef struct Ethernet_MacAddrInfoList  {
    /**
     * @brief MAC address list of Ethernet NICs.
     * @since 26.0.0
     */
    Ethernet_MacAddressInfo macInfoList[ETHERNET_MAX_NET_SIZE];
    /**
     * @brief Actual size of the **macInfoList** array.
     * @since 26.0.0
     */
    int32_t macInfoListSize;
} Ethernet_MacAddrInfoList;

/**
 * @brief Defines a network address.
 *
 * @since 26.0.0
 */
typedef struct Ethernet_NetAddr {
    /**
     * @brief Network address family. IPv4 = 1, IPv6 = 2.
     * @since 26.0.0
     */
    uint8_t family;
    /**
     * @brief Prefix length.
     * @since 26.0.0
     */
    uint8_t prefixlen;
    /**
     * @brief Port number.
     * @since 26.0.0
     */
    uint16_t port;
    /**
     * @brief IP address.
     * @since 26.0.0
     */
    char address[ETHERNET_MAX_STR_LEN];
} Ethernet_NetAddr;

/**
 * @brief Defines the network address of the Ethernet NIC, including the Ethernet NIC name and the network address
 * information.
 *
 * @since 26.0.0
 */
typedef struct Ethernet_NetAddrInfo  {
    /**
     * @brief Ethernet NIC name.
     * @since 26.0.0
     */
    char ifaceName[ETHERNET_MAX_STR_LEN];
    /**
     * @brief Network address.
     * @since 26.0.0
     */
    Ethernet_NetAddr netAddrInfo[ETHERNET_MAX_NET_SIZE];
    /**
     * @brief Actual size of the **netAddrInfo** array.
     * @since 26.0.0
     */
    int32_t netAddrInfoSize;
} Ethernet_NetAddrInfo;

/**
 * @brief Defines the network address list of Ethernet NICs.
 *
 * @since 26.0.0
 */
typedef struct Ethernet_NetAddrList {
    /**
     * @brief Network address list of Ethernet NICs.
     * @since 26.0.0
     */
    Ethernet_NetAddrInfo netAddrList[ETHERNET_MAX_NET_SIZE];
    /**
     * @brief Actual size of **netAddrList**.
     * @since 26.0.0
     */
    int32_t netAddrListSize;
} Ethernet_NetAddrList;

#ifdef __cplusplus
}
#endif
#endif // NET_HTTP_TYPE_H

/** @} */
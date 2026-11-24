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
 * @file net_ethernet.h
 * @brief Provides C APIs for the Ethernet NIC module.
 *
 * @library libnet_ethernet.so
 * @kit NetworkKit
 * @syscap SystemCapability.Communication.NetManager.Ethernet
 * @since 26.0.0
 */

#ifndef NET_ETHERNET_H
#define NET_ETHERNET_H

#include <stdint.h>
#include <string.h>

#include "net_ethernet_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Obtains the MAC address list of Ethernet NICs.
 *
 * @permission ohos.permission.GET_ETHERNET_LOCAL_MAC
 * @param macAddrList Pointer to the MAC address list of NICs.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**2200001**: Parameter error.</li>
 *     <li>**2200002**: Service connection failure.</li>
 *     <li>**2201005**: Device information does not exist.</li></ul>
 * @syscap SystemCapability.Communication.NetManager.Ethernet
 * @since 26.0.0
 */
int32_t OH_Ethernet_GetMacAddress(Ethernet_MacAddrInfoList *macAddrList);

/**
 * @brief Obtains the IP address list of Ethernet NICs.
 *
 * @permission ohos.permission.GET_NETWORK_INFO
 * @param netAddrList Pointer to the IP address list of NICs.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**2200001**: Parameter error.</li>
 *     <li>**2200002**: Service connection failure.</li>
 *     <li>**2201005**: Device information does not exist.</li></ul>
 * @syscap SystemCapability.Communication.NetManager.Ethernet
 * @since 26.0.0
 */
int32_t OH_Ethernet_GetNetAddress(Ethernet_NetAddrList *netAddrList);

#ifdef __cplusplus
}
#endif
#endif // NET_ETHERNET_H

/** @} */
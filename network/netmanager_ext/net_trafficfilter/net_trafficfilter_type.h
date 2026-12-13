/*
 * Copyright (C) 2026 Huawei Device Co., Ltd.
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
 * @addtogroup TrafficFilter
 * @{
 *
 * @brief Traffic filter and redirection subsystem - common types and error codes definition.
 *
 * @since 26.0.0
 */

/**
 * @file net_trafficfilter_type.h
 * @brief Declares the common types and error codes required for network traffic filtering and redirection. This header
 * file defines the matching condition structs for IP address, port, MAC address, interface, TCP flags, and connection
 * tracking used in traffic filtering and redirection, the configuration structs for packet filtering rules,
 * redirection rules, and NFQueue configuration, as well as the packet descriptor, packet processing decision, packet
 * copy mode, and error codes returned by operations.
 * <br>Applicable to constructing parameters and parsing return values when calling APIs such as
 * {@link OH_TrafficFilter_CreateRedirector} or {@link OH_TrafficFilter_CreatePacketController}.
 *
 * @library libnet_trafficfilter.so
 * @kit NetworkKit
 * @syscap SystemCapability.Communication.NetManager.NetFirewall
 * @since 26.0.0
 */

#ifndef NET_TRAFFICFILTER_TYPE_H
#define NET_TRAFFICFILTER_TYPE_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Maximum length of the IP address byte array (compatible with both IPv4 and IPv6).
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_IP_ADDRLEN       16

/**
 * @brief Maximum number of IP addresses supported for multi–IP address matching.
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_MAX_MULTI_IP_COUNT  16

/**
 * @brief Maximum number of ports supported for multi-port matching.
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_MAX_MULTI_PORT_COUNT 64

/**
 * @brief NFQueue packet copy mode: copies only metadata.
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_NFQUEUE_COPY_META   0

/**
 * @brief NFQueue packet copy mode: copies the entire packet.
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_NFQUEUE_COPY_PACKET 0xFFFF

/**
 * @brief Default length of the copied NFQueue packet, in bytes. If the value is **0xFFFF**, the entire packet is
 * copied; if a smaller value, such as **128**, is used, only the packet header is copied.
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_DEFAULT_COPY_LEN    0xFFFF

/**
 * @brief Default maximum length of the NFQueue queue (number of packets).
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_DEFAULT_QUEUE_MAXLEN  1024

/**
 * @brief NFQueue queue flag: FAIL-OPEN mode. When a user-mode process crashes, the kernel automatically allows packets
 * to pass to avoid network interruption.
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_NFQUEUE_FLAG_FAIL_OPEN  0x1

/**
 * @brief Maximum length of a MAC address string (in the XX:XX:XX:XX:XX:XX format).
 * @since 26.0.1
 */
#define OH_TRAFFICFILTER_MAC_ADDRSTRLEN       18

/**
 * @brief Minimum priority.
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_MIN_PRIORITY        1

/**
 * @brief Maximum priority.
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_MAX_PRIORITY        10000

/**
 * @brief Minimum group ID value.
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_MIN_GROUP_ID        1

/**
 * @brief Maximum group ID value.
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_MAX_GROUP_ID        65535

/**
 * @brief Maximum length of the network interface name.
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_IFNAMSIZ            32

/**
 * @brief Protocol constant: any protocol.
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_PROTO_ANY           0
/**
 * @brief Protocol constant: TCP.
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_PROTO_TCP           6
/**
 * @brief Protocol constant: UDP.
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_PROTO_UDP           17
/**
 * @brief Protocol constant: ICMP.
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_PROTO_ICMP          1
/**
 * @brief Protocol constant: ICMPv6.
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_PROTO_ICMPV6        58

/**
 * @brief Maximum number of capture sessions globally.
 * @since 26.1.0
 */
#define OH_TRAFFICFILTER_CAPTURE_SESSION_MAX      5

/**
 * @brief Maximum number of capture sessions per user.
 * @since 26.1.0
 */
#define OH_TRAFFICFILTER_CAPTURE_USER_SESSION_MAX 2

/**
 * @brief Maximum capture length (snaplen) in bytes. 0 means no truncation.
 * @since 26.1.0
 */
#define OH_TRAFFICFILTER_CAPTURE_MAX_SNAPLEN      65535

/**
 * @brief Default capture length (snaplen) in bytes.
 * @since 26.1.0
 */
#define OH_TRAFFICFILTER_CAPTURE_DEFAULT_SNAPLEN  1500

/**
 * @brief Default ring buffer capacity in bytes.
 * @since 26.1.0
 */
#define OH_TRAFFICFILTER_CAPTURE_DEFAULT_RINGBUF_SIZE   (2 * 1024 * 1024)

/**
 * @brief Minimum ring buffer capacity in bytes.
 * @since 26.1.0
 */
#define OH_TRAFFICFILTER_CAPTURE_MIN_RINGBUF_SIZE      (1 * 1024 * 1024)

/**
 * @brief Maximum ring buffer capacity in bytes.
 * @since 26.1.0
 */
#define OH_TRAFFICFILTER_CAPTURE_MAX_RINGBUF_SIZE      (16 * 1024 * 1024)

/**
 * @brief Default capture session timeout in seconds.
 * The system reclaims the session when no consumer activity is observed
 * within this window (for example, the capturing application exited
 * silently).
 * @since 26.1.0
 */
#define OH_TRAFFICFILTER_CAPTURE_DEFAULT_TIMEOUT_SEC   600

/**
 * @brief Defines the error codes for traffic filtering and redirection.
 *
 * @since 26.0.0
 */
typedef enum OH_TrafficFilter_ErrCode {
    /**
     * @brief Operation succeeded.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_OK = 0,

    /**
     * @brief Base value for the error code.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_E_BASE = 29410000,

    /**
     * @brief Permission denied.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED = 201,

    /**
     * @brief Parameter error (invalid priority, IP address, port, or group ID).
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_ERROR_INVALID_PARAM = (OH_TRAFFICFILTER_E_BASE + 101),

    /**
     * @brief Resource not found (rule, target, process, or group ID not found).
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_ERROR_NOT_FOUND = (OH_TRAFFICFILTER_E_BASE + 102),

    /**
     * @brief Too many rules.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_ERROR_TOO_MANY_RULES = (OH_TRAFFICFILTER_E_BASE + 103),

    /**
     * @brief Group ID already in use.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_ERROR_GROUP_ID_IN_USE = (OH_TRAFFICFILTER_E_BASE + 104),

    /**
     * @brief NFQueue error (initialization failed or no available queue).
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_ERROR_NFQUEUE_ERROR = (OH_TRAFFICFILTER_E_BASE + 105),

    /**
     * @brief The UDP redirection in TPROXY mode fails. Scenarios include transparent socket creation failure, TPR proxy
     * resource exhaustion, policy-based routing or rule delivery failure, service unavailability, or IPC invoking
     * failure.
     * @since 26.1.0
     */
    OH_TRAFFICFILTER_ERROR_TPROXY_ERROR = (OH_TRAFFICFILTER_E_BASE + 106),

    /**
     * @brief The number of global packet capture sessions has reached the upper limit(five) of the system or the upper
     * limit(two) of packet capture sessions of a single application UID.
     * @since 26.1.0
     */
    OH_TRAFFICFILTER_ERROR_CAPTURE_SESSION_LIMIT = (OH_TRAFFICFILTER_E_BASE + 107),

    /**
     * @brief An internal error occurs in the packet capture service. This parameter is returned when the packet capture
     * service is unavailable, the IPC fails to be invoked, or the packet capture resource fails to be allocated.
     * @since 26.1.0
     */
    OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR = (OH_TRAFFICFILTER_E_BASE + 108)
} OH_TrafficFilter_ErrCode;

/**
 * @brief Defines an IP match type.
 *
 * @since 26.0.0
 */
typedef enum OH_TrafficFilter_IPMatchType {
    /**
     * @brief Any IP address.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_IP_MATCH_ANY = 0,
    /**
     * @brief Single IP address.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_IP_MATCH_SINGLE,
    /**
     * @brief CIDR (for example, **192.168.1.0/24**, which matches all IP addresses in the subnet).
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_IP_MATCH_CIDR,
    /**
     * @brief IP address range.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_IP_MATCH_RANGE,
    /**
     * @brief Multiple IP addresses.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_IP_MATCH_MULTI
} OH_TrafficFilter_IPMatchType;

/**
 * @brief Defines an IP address family.
 *
 * @since 26.0.0
 */
typedef enum OH_TrafficFilter_IPFamily {
    /**
     * @brief Unspecified IP address family.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_IP_FAMILY_UNSPEC = 0,
    /**
     * @brief IPv4 address family.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_IP_FAMILY_V4 = 1,
    /**
     * @brief IPv6 address family.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_IP_FAMILY_V6 = 2
} OH_TrafficFilter_IPFamily;

/**
 * @brief Defines a port match type.
 *
 * @since 26.0.0
 */
typedef enum OH_TrafficFilter_PortMatchType {
    /**
     * @brief Any port.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_PORT_MATCH_ANY = 0,
    /**
     * @brief Single port.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_PORT_MATCH_SINGLE,
    /**
     * @brief Port range.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_PORT_MATCH_RANGE,
    /**
     * @brief Multiple ports.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_PORT_MATCH_MULTI
} OH_TrafficFilter_PortMatchType;

/**
 * @brief Enumerates the hook points, specifying where the rule takes effect in the network protocol stack. As packets
 * pass through the kernel network protocol stack, hook points are triggered at different stages, and the rule
 * intercepts packets at the corresponding hook points. For example, the INPUT chain processes packets entering the
 * local device, and the OUTPUT chain processes packets sent from the local device.
 *
 * @since 26.0.0
 */
typedef enum OH_TrafficFilter_HookPoint {
    /**
     * @brief INPUT chain that processes packets received by the local host.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_HOOK_INPUT = 0,
    /**
     * @brief OUTPUT chain that processes packets sent from the local host.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_HOOK_OUTPUT,
    /**
     * @brief FORWARD chain that processes packets forwarded by the local host.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_HOOK_FORWARD,
    /**
     * @brief PREROUTING chain that processes packets that have arrived at the NIC but not been routed.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_HOOK_PREROUTING,
    /**
     * @brief POSTROUTING chain that processes packets about to be sent from the NIC.
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_HOOK_POSTROUTING
} OH_TrafficFilter_HookPoint;

/**
 * @brief Indicates the direction in which packets are captured in bypass mode. This parameter specifies whether to
 * capture incoming, outgoing, or bidirectional packets in a packet capture session.
 * @since 26.1.0
 */
typedef enum OH_TrafficFilter_CaptureDirection {
    /**
     * @brief Capture incoming and outgoing packets at the same time.
     * @since 26.1.0
     */
    OH_TRAFFICFILTER_CAPTURE_DIR_BOTH = 0,
    /**
     * @brief 
Captures only incoming packets.
     * @since 26.1.0
     */
    OH_TRAFFICFILTER_CAPTURE_DIR_INGRESS = 1,
    /**
     * @brief Only packets in the direction are captured.
     * @since 26.1.0
     */
    OH_TRAFFICFILTER_CAPTURE_DIR_EGRESS = 2
} OH_TrafficFilter_CaptureDirection;

/**
 * @brief Defines an IP address in binary form, supporting both IPv4 and IPv6.
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_IPAddress {
    /**
     * @brief Address family. If **OH_TRAFFICFILTER_IP_FAMILY_UNSPEC** is specified, IPv4 is used by default.
     * @since 26.0.0
     */
    OH_TrafficFilter_IPFamily family;
    /**
     * @brief IP address bytes. The bytes must be stored in network byte order.
     * For IPv4, {@link addr}[0] to {@link addr}[3] store the IPv4 address, and {@link addr}[4] to {@link addr}[15] must
     * be set to **0**. For IPv6, {@link addr}[0] to {@link addr}[15] store the IPv6 address.
     * If the bytes do not match the address layout required by {@link family}, the interface that uses this struct
     * returns {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}.
     *
     * @since 26.0.0
     */
    uint8_t addr[OH_TRAFFICFILTER_IP_ADDRLEN];
} OH_TrafficFilter_IPAddress;

/**
 * @brief Defines the IP match value for Classless Inter-Domain Routing (CIDR) matching.
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_IPCidr {
    /**
     * @brief Base IP address of the CIDR block.
     * @since 26.0.0
     */
    OH_TrafficFilter_IPAddress base;
    /**
     * @brief CIDR prefix length, which indicates the number of leading 1 bits in the network mask (for example, **24**
     * indicates the subnet mask 255.255.255.0).
     * @since 26.0.0
     */
    uint8_t prefixLen;
} OH_TrafficFilter_IPCidr;

/**
 * @brief Defines the IP match value for range matching.
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_IPRange {
    /**
     * @brief Start IP address of the range.
     * @since 26.0.0
     */
    OH_TrafficFilter_IPAddress start;
    /**
     * @brief End IP address of the range.
     * @since 26.0.0
     */
    OH_TrafficFilter_IPAddress end;
} OH_TrafficFilter_IPRange;

/**
 * @brief Defines the IP match value for multi-IP matching.
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_IPMulti {
    /**
     * @brief Number of IP addresses in the array.
     * @since 26.0.0
     */
    uint32_t ipCount;
    /**
     * @brief Array of IP addresses.
     * @since 26.0.0
     */
    OH_TrafficFilter_IPAddress ips[OH_TRAFFICFILTER_MAX_MULTI_IP_COUNT];
} OH_TrafficFilter_IPMulti;

/**
 * @brief Defines the IP match condition.
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_IPMatch {
    /**
     * @brief Match type.
     * @since 26.0.0
     */
    OH_TrafficFilter_IPMatchType type;
    /**
     * @brief Whether to invert the match result.
     * @since 26.0.0
     */
    bool invert;
    /**
     * @brief Match rule. ({@link OH_TrafficFilter_IPAddress} single, {@link OH_TrafficFilter_IPCidr} cidr,
     * {@link OH_TrafficFilter_IPRange} range, {@link OH_TrafficFilter_IPMulti} multi).
     *
     * @since 26.0.0
     */
    union {
        /**
         * @brief Single IP address, used when type is OH_TRAFFICFILTER_IP_MATCH_SINGLE
         * @since 26.0.0
         */
        OH_TrafficFilter_IPAddress single;
        /**
         * @brief CIDR match value, used when type is OH_TRAFFICFILTER_IP_MATCH_CIDR
         * @since 26.0.0
         */
        OH_TrafficFilter_IPCidr cidr;
        /**
         * @brief IP range match value, used when type is OH_TRAFFICFILTER_IP_MATCH_RANGE
         * @since 26.0.0
         */
        OH_TrafficFilter_IPRange range;
        /**
         * @brief Multi-IP match value, used when type is OH_TRAFFICFILTER_IP_MATCH_MULTI
         * @since 26.0.0
         */
        OH_TrafficFilter_IPMulti multi;
    } value;
} OH_TrafficFilter_IPMatch;

/**
 * @brief Defines the interface match condition.
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_InterfaceMatch {
    /**
     * @brief Whether to enable interface match.
     * The value **true** means to enable interface match,and **false** means not to enable interface match.
     *
     * @since 26.0.0
     */
    bool enabled;
    /**
     * @brief Whether to invert the match result.
     * The value **true** means to invert the match result, and **false** means not to invert the match result.
     * @since 26.0.0
     */
    bool invert;
    /**
     * @brief Whether to match the interface name by prefix.
     * The value **true** means to match by prefix, and **false** means not to match by prefix.
     *
     * @since 26.0.0
     */
    bool isPrefix;
    /**
     * @brief Interface name. The string must be UTF-8 encoded and NULL-terminated.
     * The buffer capacity is {@link OH_TRAFFICFILTER_IFNAMSIZ} bytes, including the terminating NULL character.
     * Therefore, the maximum length of the interface name is {@link OH_TRAFFICFILTER_IFNAMSIZ} - 1 bytes,
     * excluding the terminating NULL character. If {@link enabled} is **true**, the string cannot be empty.
     * If the string is not NULL-terminated within {@link OH_TRAFFICFILTER_IFNAMSIZ} bytes, or its length exceeds
     * {@link OH_TRAFFICFILTER_IFNAMSIZ} - 1 bytes, the API that uses this struct returns
     * {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}. If {@link enabled} is **false**, this field is ignored.
     * It is recommended to set the entire buffer to zero when interface match is disabled.
     *
     * @since 26.0.0
     */
    char ifName[OH_TRAFFICFILTER_IFNAMSIZ];
} OH_TrafficFilter_InterfaceMatch;

/**
 * @brief Defines the port matching value for range matching.
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_PortRange {
    /**
     * @brief Start port of the range.
     * @since 26.0.0
     */
    uint16_t startPort;
    /**
     * @brief End port of the range.
     * @since 26.0.0
     */
    uint16_t endPort;
} OH_TrafficFilter_PortRange;

/**
 * @brief Defines the port matching value for multi-port matching.
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_PortMulti {
    /**
     * @brief Number of ports in the array.
     * @since 26.0.0
     */
    uint32_t portCount;
    /**
     * @brief Port array.
     * @since 26.0.0
     */
    uint16_t ports[OH_TRAFFICFILTER_MAX_MULTI_PORT_COUNT];
} OH_TrafficFilter_PortMulti;

/**
 * @brief Defines the port match condition.
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_PortMatch {
    /**
     * @brief Match type.
     * @since 26.0.0
     */
    OH_TrafficFilter_PortMatchType type;
    /**
     * @brief Whether to invert the match result.
     * The value true means to invert the match result, and false means the opposite.
     *
     * @since 26.0.0
     */
    bool invert;
    /**
     * @brief Match rule.
     * (uint16_t single, {@link OH_TrafficFilter_PortRange} range, {@link OH_TrafficFilter_PortMulti} multi)
     *
     * @since 26.0.0
     */
    union {
        /**
         * @brief Single port, used when type is OH_TRAFFICFILTER_PORT_MATCH_SINGLE
         * @since 26.0.0
         */
        uint16_t single;
        /**
         * @brief Port range match value, used when type is OH_TRAFFICFILTER_PORT_MATCH_RANGE
         * @since 26.0.0
         */
        OH_TrafficFilter_PortRange range;
        /**
         * @brief Multi-port match value, used when type is OH_TRAFFICFILTER_PORT_MATCH_MULTI
         * @since 26.0.0
         */
        OH_TrafficFilter_PortMulti multi;
    } value;
} OH_TrafficFilter_PortMatch;

/**
 * @brief Defines the connection information struct.
 * It describes the five-tuple information of a network connection (source IP, destination IP, source port,
 * destination port, and protocol type), which is used to query the process that initiates the connection.
 * Initialization rule: Before calling {@link OH_TrafficFilter_QueryProcess}, the caller must clear this struct
 * to zero (for example, using **memset**), and then set {@link size} to the actual size of the struct allocated
 * by the caller, which is usually **sizeof(OH_TrafficFilter_ConnectionInfo)**.
 * Binary compatibility rule (ABI, that is, Application Binary Interface, which ensures that code compiled by old
 * and new versions can recognize each other's struct layout): The system determines which fields can be safely
 * read based on {@link size}. If {@link size} is smaller than the minimum size required by the current interface,
 * the interface returns {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}. If {@link size} is larger than the size known
 * to the system, the extra fields are ignored.
 *
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_ConnectionInfo {
    /**
     * @brief Actual size of the struct allocated by the caller.
     * @since 26.0.0
     */
    uint32_t size;
    /**
     * @brief Source IP address, which supports IPv4 and IPv6.
     * @since 26.0.0
     */
    OH_TrafficFilter_IPAddress srcIp;
    /**
     * @brief Source port. 0 indicates any source port.
     * @since 26.0.0
     */
    uint16_t srcPort;
    /**
     * @brief Destination IP address, which supports IPv4 and IPv6.
     * It must be in the same address family as the source IP address.
     *
     * @since 26.0.0
     */
    OH_TrafficFilter_IPAddress dstIp;
    /**
     * @brief Destination port. **0** indicates any destination port.
     * @since 26.0.0
     */
    uint16_t dstPort;
    /**
     * @brief Protocol type.
     * Supported values:
     * - OH_TRAFFICFILTER_PROTO_TCP (6)
     * - OH_TRAFFICFILTER_PROTO_UDP (17)
     * @since 26.0.0
     */
    uint8_t protocol;
} OH_TrafficFilter_ConnectionInfo;

/**
 * @brief Defines the process information struct.
 * Stores the process information returned by {@link OH_TrafficFilter_QueryProcess}.
 * Initialization rule: Before calling {@link OH_TrafficFilter_QueryProcess}, the caller must clear this struct to
 * zero (for example, using memset), and then set {@link size} to the actual size of the struct allocated by the caller,
 * which is usually **sizeof(OH_TrafficFilter_ProcessInfo)**.
 * Binary compatibility rule (ABI, that is, Application Binary Interface, which ensures that code compiled by old and
 * new versions can recognize each other's struct layout): The system uses {@link size} to determine which output fields
 * can be safely written. Only fields fully covered by {@link size} are written by the system.
 * If {@link size} is smaller than the minimum size required to read the {@link size} field itself,
 * the API returns {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}. If {@link size} is larger than the size known to
 * the system, the extra fields are ignored. Output validity rule: When {@link OH_TrafficFilter_QueryProcess}
 * returns {@link OH_TRAFFICFILTER_OK}, the fields covered by {@link size} contain valid output values.
 * When the API returns an error, the caller must not rely on the values of output fields other than {@link size}.
 *
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_ProcessInfo {
    /**
     * @brief Actual size of the struct allocated by the caller.
     * @since 26.0.0
     */
    uint32_t size;
    /**
     * @brief Process ID.
     * @since 26.0.0
     */
    uint32_t pid;
    /**
     * @brief App UID.
     * @since 26.0.0
     */
    uint32_t uid;
} OH_TrafficFilter_ProcessInfo;

/**
 * @brief Defines a traffic redirector.
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_Redirector OH_TrafficFilter_Redirector;

/**
 * @brief UDP TPROXY redirection rule.
 * <br>Initialization rule: Before the {@link OH_TrafficFilter_AddUdpTproxyRule} structure is invoked,
 * The caller must clear the structure (for example, memset).
 * Set {@link size} to the actual size of the structure allocated by the caller,
 * The value is usually sizeof(OH_TrafficFilter_UdpTproxyRule).
 * <br>Binary compatibility rules (ABI, i.e. application binary interface,
 *Ensure that the code compiled in the old and new versions can identify each other. Structure layout:
 * The system uses {@link size} to determine which fields can be safely read.
 * If {@link size} is less than the minimum size required by the current interface,
 * The interface returns {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}.
 * If {@link size} is larger than the size known to the system, extra fields will be ignored.
 * Fields added in later versions should be zero-initialized when not in use.
 *
 *
 * @since 26.1.0
 */
typedef struct OH_TrafficFilter_UdpTproxyRule {
    /**
     * @brief The actual size of the structure allocated by the caller.
     * @since 26.1.0
     */
    uint32_t size;

    /**
     * @brief Indicates the priority. A smaller value indicates a higher priority. The valid range is
     * [{@link OH_TRAFFICFILTER_MIN_PRIORITY}, {@link OH_TRAFFICFILTER_MAX_PRIORITY}], including the boundary value.
     * @since 26.1.0
     */
    uint32_t priority;

    /**
     * @brief Hook point. Only {@link OH_TRAFFICFILTER_HOOK_PREROUTING} and {@link OH_TRAFFICFILTER_HOOK_OUTPUT} are
     * supported.
     * @since 26.1.0
     */
    OH_TrafficFilter_HookPoint hookPoint;

    /**
     * @brief Source IP match condition.
     * @since 26.1.0
     */
    OH_TrafficFilter_IPMatch srcIp;

    /**
     * @brief Source port match condition.
     * @since 26.1.0
     */
    OH_TrafficFilter_PortMatch srcPort;

    /**
     * @brief Destination IP match condition.
     * @since 26.1.0
     */
    OH_TrafficFilter_IPMatch dstIp;

    /**
     * @brief Destination port match condition.
     * @since 26.1.0
     */
    OH_TrafficFilter_PortMatch dstPort;

    /**
     * @brief Indicates the matching condition of the inbound interface.
     * @since 26.1.0
     */
    OH_TrafficFilter_InterfaceMatch inInterface;

    /**
     * @brief Indicates the matching condition of the outbound interface. This parameter is valid only when the hook
     * point is {@link OH_TRAFFICFILTER_HOOK_OUTPUT}.
     * @since 26.1.0
     */
    OH_TrafficFilter_InterfaceMatch outInterface;

    /**
     * @brief Start value of the application UID range. The value range is [0, UINT32_MAX]. UINT32_MAX indicates any
     * UID. UID matching is supported only when the hook point is {@link OH_TRAFFICFILTER_HOOK_OUTPUT}.
     * @since 26.1.0
     */
    uint32_t uidStart;

    /**
     * @brief End value of the application UID range. The value range is [0, UINT32_MAX]. UINT32_MAX indicates any UID.
     * Generally, the value must be greater than or equal to the value of uidStart.
     * @since 26.1.0
     */
    uint32_t uidEnd;

    /**
     * @brief Indicates the source MAC address matching condition. This parameter is valid only when srcMacEnabled is
     * not 0. This parameter is supported only when the hook point is {@link OH_TRAFFICFILTER_HOOK_PREROUTING}.
     * @since 26.1.0
     */
    uint8_t srcMac[6];

    /**
     * @brief Indicates whether to enable the source MAC address matching function. The value 0 indicates that the
     * source MAC address matching function is disabled.
     * @since 26.1.0
     */
    uint8_t srcMacEnabled;

    /**
     * @brief Listening port of the TPROXY. The value 0 indicates that the port is automatically allocated by the
     * system.
     * @since 26.1.0
     */
    uint16_t tproxyLocalPort;

    /**
     * @brief Indicates the index of the TPROXY resource. The value 0 indicates that the TPROXY resource is automatically
     * allocated by the system. The value ranges from 1 to 255. The original fwmark is derived by the system.
     * @since 26.1.0
     */
    uint32_t tproxyMark;

    /**
     * @brief Indicates the index of the TPROXY policy-based routing table. The value 0 indicates that the TPROXY
     * policy-based routing table is automatically allocated by the system. The value ranges from 1 to 255. The original
     * table ID is derived by the system.
     * @since 26.1.0
     */
    uint32_t tproxyTableId;
} OH_TrafficFilter_UdpTproxyRule;

/**
 * @brief Defines the traffic redirection rule. Defines a TCP traffic redirection rule to redirect matching traffic to
 * a specified proxy server. Initialization rule: Before calling {@link OH_TrafficFilter_AddRedirectRule},
 * the caller must clear this struct to zero (for example, using **memset**), and then set {@link size} to the actual
 * size of the struct allocated by the caller, usually **sizeof(OH_TrafficFilter_RedirectRule)**. Binary compatibility
 * rule (ABI, that is, application binary interface, which ensures that code compiled by old and new versions can
 * recognize each other's struct layout): The system determines which fields can be safely read based on {@link size}.
 * If {@link size} is smaller than the minimum size required by the current API, the API returns
 * {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}. If {@link size} is larger than the size known to the system,
 * the extra fields are ignored. Failure rule: If {@link OH_TrafficFilter_AddRedirectRule} returns an error, it is not
 * guaranteed that the rule has been added or taken effect. The caller should check the return value before assuming
 * that the rule has taken effect.
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_RedirectRule {
    /**
     * @brief Actual size of the struct allocated by the caller.
     * @since 26.0.0
     */
    uint32_t size;
    /**
     * @brief Priority. A smaller value indicates a higher priority. The rule is the same as that of the packet filter.
     * @since 26.0.0
     */
    uint32_t priority;
    /**
     * @brief Hook point, which specifies where the rule takes effect in the network protocol stack.
     * Only **PREROUTING** and **OUTPUT** are supported. For details, see {@link OH_TrafficFilter_HookPoint}.
     * @since 26.0.0
     */
    OH_TrafficFilter_HookPoint hookPoint;
    /**
     * @brief Protocol, fixed to TCP=6.
     * @since 26.0.0
     */
    uint8_t protocol;
    /**
     * @brief Source IP matching condition.
     * @since 26.0.0
     */
    OH_TrafficFilter_IPMatch srcIp;
    /**
     * @brief Source port matching condition.
     * @since 26.0.0
     */
    OH_TrafficFilter_PortMatch srcPort;
    /**
     * @brief Destination IP matching condition.
     * @since 26.0.0
     */
    OH_TrafficFilter_IPMatch dstIp;
    /**
     * @brief Destination port matching condition.
     * @since 26.0.0
     */
    OH_TrafficFilter_PortMatch dstPort;
    /**
     * @brief Inbound interface matching condition.
     * @since 26.0.0
     */
    OH_TrafficFilter_InterfaceMatch inInterface;
    /**
     * @brief Outbound interface matching condition.
     * @since 26.0.0
     */
    OH_TrafficFilter_InterfaceMatch outInterface;
    /**
     * @brief Start value of the app UID range. The value range is [0, UINT32_MAX], where **UINT32_MAX** indicates any
     * UID.
     * @since 26.0.0
     */
    uint32_t uidStart;
    /**
     * @brief End value of the app UID range. The value range is [0, UINT32_MAX], where **UINT32_MAX** indicates any
     * UID. Generally, this value must be greater than or equal to **uidStart** (the start value of the app UID range).
     * @since 26.0.0
     */
    uint32_t uidEnd;
    /**
     * @brief IP address of the proxy server. Both IPv4 and IPv6 are supported.
     * @since 26.0.0
     */
    OH_TrafficFilter_IPAddress proxyIp;
    /**
     * @brief Port of the proxy server.
     * @since 26.0.0
     */
    uint16_t proxyPort;
} OH_TrafficFilter_RedirectRule;

/**
 * @brief Defines the packet descriptor.
 * @since 26.0.1
 */
typedef struct OH_TrafficFilter_PacketDesc {
    /**
     * @brief Packet ID (assigned by the kernel when the packet arrives at netfilter (Network Filter)).
     * @since 26.0.1
     */
    uint32_t packetId;
    /**
     * @brief Protocol type.
     * @since 26.0.1
     */
    uint8_t protocol;
    /**
     * @brief Source IP address (supports IPv4 and IPv6).
     * @since 26.0.1
     */
    OH_TrafficFilter_IPAddress srcIp;
    /**
     * @brief Source port.
     * @since 26.0.1
     */
    uint16_t srcPort;
    /**
     * @brief Destination IP address (supports IPv4 and IPv6).
     * @since 26.0.1
     */
    OH_TrafficFilter_IPAddress dstIp;
    /**
     * @brief Destination port.
     * @since 26.0.1
     */
    uint16_t dstPort;
    /**
     * @brief Packet length.
     * @since 26.0.1
     */
    uint32_t packetLen;
    /**
     * @brief Pointer to the packet data (modifiable by the user; the memory is managed by the system, and **it is
     * valid only during the callback. Do not access this pointer after the callback returns**).
     * @since 26.0.1
     */
    uint8_t* data;
    /**
     * @brief Pointer to the user data (used in the callback).
     * @since 26.0.1
     */
    void* userData;
} OH_TrafficFilter_PacketDesc;

/**
 * @brief Defines the configuration struct of an NFQueue (a packet queuing channel in the Netfilter framework).
 * Initialization rule: Before calling {@link OH_TrafficFilter_CreatePacketController}, the caller must clear this
 * struct to zero (for example, using **memset**), and then set {@link size} to the actual size of the struct allocated
 * by the caller, which is usually **sizeof(OH_TrafficFilter_Config)**.
 * Binary compatibility rule (ABI, that is, application binary interface, which ensures that code compiled by old
 * and new versions can recognize each other's struct layout): The system determines which fields can be safely read
 * based on {@link size}. If {@link size} is smaller than the minimum size required by the current API,
 * the API returns {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}. If {@link size} is larger than the size known to the
 * system, the extra fields are ignored.
 * @note Failure to follow this initialization contract may lead to undefined behavior or binary incompatibility
 *     across versions.
 * @since 26.0.1
 */
typedef struct OH_TrafficFilter_Config {
     /**
      * @brief Actual size of the struct allocated by the caller.
      * @since 26.0.1
      */
     uint32_t size;
     /**
      * @brief Packet copy mode. For details, see {@link OH_TrafficFilter_PacketCopyMode}. The default value is **2**.
      * @since 26.0.1
      */
     uint32_t packetCopyMode;
     /**
      * @brief Length (in bytes) of the packet copied by the NFQueue.
      * The value ranges from 0 to 0xFFFF. 0xFFFF means copying the entire packet,
      * and other values mean copying the packet header of the specified length. The default value is 0xFFFF.
      * @since 26.0.1
      */
     uint32_t packetCopyLen;
     /**
      * @brief Maximum queue length (number of packets) of the NFQueue.
      * **0** means using the system default value (1024).
      * @since 26.0.1
      */
     uint32_t nfqueueMaxlen;
     /**
      * @brief NFQueue queue flag.
      * For details, see {@link OH_TRAFFICFILTER_NFQUEUE_FLAG_FAIL_OPEN}. The default value is **0x1**.
      * @since 26.0.1
      */
     uint32_t nfqueueFlags;
} OH_TrafficFilter_Config;

/**
 * @brief Enumerates the packet processing decision types.
 * @since 26.0.1
 */
typedef enum OH_TrafficFilter_PacketDecision {
    /**
     * @brief Accepts the packet.
     * @since 26.0.1
     */
    OH_TRAFFICFILTER_DECISION_ACCEPT = 0,
    /**
     * @brief Drops the packet.
     * @since 26.0.1
     */
    OH_TRAFFICFILTER_DECISION_DROP
} OH_TrafficFilter_PacketDecision;

/**
 * @brief Packet callback function type
 *
 * @param packet Packet descriptor
 * @param userData User data
 * @return Packet decision (ACCEPT or DROP)
 * @since 26.0.1
 */
typedef OH_TrafficFilter_PacketDecision (*OH_TrafficFilter_PacketCallback)(
    const OH_TrafficFilter_PacketDesc* packet,
    void* userData
);

/**
 * @brief Enumerates the packet copy modes.
 * @since 26.0.1
 */
typedef enum OH_TrafficFilter_PacketCopyMode {
     /**
      * @brief Copies only the metadata (without copying the packet data).
      * @since 26.0.1
      */
     OH_TRAFFICFILTER_COPY_MODE_META = 0,
     /**
      * @brief Copies only the packet header (specified by **packetCopyLen**).
      * @since 26.0.1
      */
     OH_TRAFFICFILTER_COPY_MODE_HEADER = 1,
     /**
      * @brief Copies the entire packet.
      * @since 26.0.1
      */
     OH_TRAFFICFILTER_COPY_MODE_FULL = 2,
     /**
      * @brief Copies the packet of the specified maximum length.
      * @since 26.0.1
      */
     OH_TRAFFICFILTER_COPY_MODE_MAXLEN = 3
} OH_TrafficFilter_PacketCopyMode;

/**
 * @brief Defines the MAC address matching condition.
 * @since 26.0.1
 */
typedef struct OH_TrafficFilter_MACMatch {
    /**
     * @brief Whether to enable MAC address matching.
     * The value **true** means to enable MAC address matching, and **false** means the opposite.
     * @since 26.0.1
     */
    bool enable;
    /**
     * @brief Whether to invert the matching result.
     * The value **true** means to invert the matching result, and **false** means the opposite.
     * @since 26.0.1
     */
    bool invert;
    /**
     * @brief Source MAC address (in the XX:XX:XX:XX:XX:XX format).
     * @since 26.0.1
     */
    char srcMac[OH_TRAFFICFILTER_MAC_ADDRSTRLEN];
} OH_TrafficFilter_MACMatch;

/**
 * @brief Defines the TCP flag matching condition. It is valid only for the TCP protocol.
 * @since 26.0.1
 */
typedef struct OH_TrafficFilter_TCPFlagsMatch {
    /**
     * @brief Whether to enable TCP flag matching.
     * The value **true** means to enable TCP flag matching, and **false** means not to enable TCP flag matching.
     * @since 26.0.1
     */
    bool enable;
    /**
     * @brief Flag mask (specifies the flags to check).
     * @since 26.0.1
     */
    uint8_t flagMask;
    /**
     * @brief Flag comparison value (value to compare against the flags).
     * @since 26.0.1
     */
    uint8_t flagComp;
} OH_TrafficFilter_TCPFlagsMatch;

/**
 * @brief Defines the connection tracking match condition.
 * @since 26.0.1
 */
typedef struct OH_TrafficFilter_ConntrackMatch {
    /**
     * @brief Whether to enable connection tracking match. The value **true** means to enable connection tracking
     * match, and **false** means not to enable it.
     * @since 26.0.1
     */
    bool enable;
    /**
     * @brief Connection state.
     * @since 26.0.1
     */
    uint8_t stateMask;
} OH_TrafficFilter_ConntrackMatch;

/**
 * @brief Defines a packet filtering rule. The conditions within a single **OH_TrafficFilter_FilterRule** struct are
 * in a logical AND relationship, and multiple rules added to the same **OH_TrafficFilter_PacketController** are in a
 * logical OR relationship. Initialization rule: Before calling {@link OH_TrafficFilter_AddPacketRule}, the caller must
 * clear this struct to zero (for example, using **memset**), and then set {@link size} to the actual size of the struct
 * allocated by the caller, usually **sizeof(OH_TrafficFilter_FilterRule)**. Binary compatibility rule (ABI, that is,
 * application binary interface, which ensures that code compiled by old and new versions can recognize each
 * other's struct layout): The system determines which fields can be safely read based on {@link size}. If {@link size}
 * is smaller than the minimum size required by the current API, the API returns
 * {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}. If {@link size} is larger than the size known to the system,
 * the extra fields are ignored. Failure rule: If {@link OH_TrafficFilter_AddPacketRule} returns an error,
 * it is not guaranteed that the rule has been added or taken effect. The caller should check the return value
 * before assuming that the rule has taken effect.
 *
 * @note Failure to follow this initialization contract may lead to undefined behavior or binary incompatibility across
 *     versions.
 * @since 26.0.1
 */
typedef struct OH_TrafficFilter_FilterRule {
     /**
      * @brief Actual size of the struct allocated by the caller.
      * @since 26.0.1
      */
     uint32_t size;
     /**
      * @brief Priority. A smaller value indicates a higher priority.
      * @since 26.0.1
      */
     uint32_t priority;
     /**
      * @brief Hook point. Adds the rule to the chain of a different hook point.
      * @since 26.0.1
      */
     OH_TrafficFilter_HookPoint hookPoint;
     /**
      * @brief Protocol type. **0** indicates no restriction, **6** indicates TCP, and **17** indicates UDP.
      * @since 26.0.1
      */
     uint8_t protocol;
     /**
      * @brief Source IP matching condition.
      * @since 26.0.1
      */
     OH_TrafficFilter_IPMatch srcIp;
     /**
      * @brief Source port matching condition.
      * @since 26.0.1
      */
     OH_TrafficFilter_PortMatch srcPort;
     /**
      * @brief Destination IP matching condition.
      * @since 26.0.1
      */
     OH_TrafficFilter_IPMatch dstIp;
     /**
      * @brief Destination port matching condition.
      * @since 26.0.1
      */
     OH_TrafficFilter_PortMatch dstPort;
     /**
      * @brief Inbound interface matching condition.
      * @since 26.0.1
      */
     OH_TrafficFilter_InterfaceMatch inInterface;
     /**
      * @brief Outbound interface matching condition.
      * @since 26.0.1
      */
     OH_TrafficFilter_InterfaceMatch outInterface;
     /**
      * @brief Start value of the application UID range. **UINT32_MAX** indicates any value.
      * @since 26.0.1
      */
     uint32_t uidStart;
     /**
      * @brief End value of the application UID range. **UINT32_MAX** indicates any value.
      * @since 26.0.1
      */
     uint32_t uidEnd;
     /**
      * @brief MAC address matching condition. Applies to the source MAC address only.
      * @since 26.0.1
      */
     OH_TrafficFilter_MACMatch macMatch;
     /**
      * @brief TCP flag matching condition. Valid only for the TCP protocol.
      * @since 26.0.1
      */
     OH_TrafficFilter_TCPFlagsMatch tcpFlagsMatch;
     /**
      * @brief Connection tracking matching condition.
      * @since 26.0.1
      */
     OH_TrafficFilter_ConntrackMatch conntrackMatch;
} OH_TrafficFilter_FilterRule;

/**
 * @brief Defines the packet controller.
 * @since 26.0.1
 */
typedef struct OH_TrafficFilter_PacketController OH_TrafficFilter_PacketController;

/**
 * @brief Handle of the packet capture session. The handle is managed by the system. The caller cannot modify it, copy
 * it to other processes, or release it. After {@link OH_TrafficFilter_DestroyCaptureSession} is successfully called,
 * the handle becomes invalid.
 * @since 26.1.0
 */
typedef struct OH_TrafficFilter_CaptureSession OH_TrafficFilter_CaptureSession;

/**
 * @brief Configure the packet capture session. A packet capture session consists of a filtering rule and an independent
 * kernel ring buffer. The filtering rule and ring buffer are created by the system when
 * {@link OH_TrafficFilter_CreateCaptureSession} is called. The file descriptor of the ring buffer is held and used by
 * the system internally and is not provided to the caller. Packet capture records are delivered through the callback
 * registered by {@link OH_TrafficFilter_RegisterCaptureCallback}. After {@link OH_TrafficFilter_StartCapture} is
 * invoked to start packet capture, the internal consumption thread of the system delivers the records through the
 * callback. The filter criteria consist of the UID, packet capture direction, protocol, source/destination IP address(
 * single IP address), and source/destination port range. If the value of ifindex is not 0, only packets on the
 * interface are matched. The packet capture direction and UID are matched by the system in the kernel(and isolated by
 * system user). Other conditions are met.(Protocol, source/destination IP address, source/destination port range)
 * Matches in the kernel. You can view all packets that pass through the mounting point of the kernel packet capture,
 * including packets blocked by firewalls or network policies. The source/destination IP address must be a single IPv4
 * or IPv6 address. 0.0.0.0 or:: indicates any IP address. When both the source and destination IP addresses are
 * specific addresses, they must have the same address family; otherwise, {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}
 * is returned. ICMP/ICMPv6 does not support port filtering. When configuring ICMP/ICMPv6, all port fields must be set
 * to 0. Otherwise, {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} is returned. UID selection(packet capture range): -
 * When capturing all applications(full packet capture), set uid to UINT32_MAX. - Set uid to the UID of the specified
 * application when fetching a specified application. - Only single-UID filtering is supported. UID range filtering is
 * not supported. If uid is set to another value, only packets with this UID are matched. Initialization rule: Before
 * calling {@link OH_TrafficFilter_CreateCaptureSession}, the caller must clear the structure(for example, use memset),
 * and then set size to the actual size of the structure allocated by the caller, which is usually sizeof(
 * OH_TrafficFilter_CaptureConfig). Binary compatibility rules(ABI, that is, the application binary interface, ensures
 * that the code compiled in the old and new versions can identify the structure layout of each other): The system
 * determines which fields can be securely read by size. If size is less than the minimum size required by the current
 * interface, the interface returns {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}. If the size is greater than the size
 * known to the system, the extra fields are ignored. Fields added in later versions should be zero-initialized when not
 * in use.
 *
 * @since 26.1.0
 */
typedef struct OH_TrafficFilter_CaptureConfig {
    /**
     * @brief The actual size of the structure allocated by the caller.
     * @since 26.1.0
     */
    uint32_t size;

    /**
     * @brief Application UID. The value range is [0, UINT32_MAX]. UINT32_MAX indicates that all UIDs are captured(full
     * packet capture). Other values indicate that only the packets with the specified UID are captured. UID range
     * filtering is not supported.
     * @since 26.1.0
     */
    uint32_t uid;

    /**
     * @brief Packet capture direction. For details, see {@link OH_TrafficFilter_CaptureDirection}.
     * @since 26.1.0
     */
    uint8_t direction;

    /**
     * @brief Indicates the protocol to be filtered. The value must be OH_TRAFFICFILTER_PROTO_ANI(indicating any
     * protocol), OH_TRAFFICFILTER_PROTO_TCP, OH_TRAFFICFILTER_PROTO_UDP, OH_TRAFFICFILTER_PROTO_ICMP, or
     * OH_TRAFFICFILTER_PROTO_ICMPV6. Port filtering takes effect when the protocol is TCP/UDP. When Protocol is set to
     * ANY, port filtering takes effect only for TCP/UDP packets. If the protocol is ICMP/ICMPv6, the four port fields
     * must be set to 0. Otherwise, {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} is returned.
     * @since 26.1.0
     */
    uint8_t protocol;

    /**
     * @brief Maximum number of bytes that can be captured in each packet. 0 means no truncation(up to 65535 bytes). The
     * larger the value, the higher the kernel copy overhead and the higher the ring buffer pressure.
     * @since 26.1.0
     */
    uint16_t snaplen;

    /**
     * @brief Indicates whether to add a 16-byte PCAP record header before the data field in each captured packet
     * record. The value 0 indicates that no data is added. If the value is not 0, the value is added.(Any non-zero
     * value is equivalent. The data layout is a 16-byte record header followed by the original IP packet, which can be
     * directly written into the PCAP file.) The record header is generated by the system on the consumer side and does
     * not change the kernel record format. After a session is created, the record header cannot be modified. The system
     * generates only the 16-byte record header of each record. The 24-byte global header of the PCAP file is generated
     * by the invoker.
     * @since 26.1.0
     */
    uint8_t pcapHeader;

    /**
     * @brief Indicates the source IP address matching condition. Only one IP address can be matched. family specifies
     * an IPv4 or IPv6 address. If this parameter is not set, the IPv4 address is used. 0.0.0.0 or:: indicates any IP
     * address. If both the source and destination IP addresses are specific addresses(non-wildcard addresses), the
     * address families of the two addresses must be the same. Otherwise, {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}
     * is returned.
     * @since 26.1.0
     */
    OH_TrafficFilter_IPAddress srcIp;

    /**
     * @brief Destination IP address matching condition. The semantics are the same as those of srcIp.
     * @since 26.1.0
     */
    OH_TrafficFilter_IPAddress dstIp;

    /**
     * @brief Indicates the start value of the source port range. When the start and end values are both 0, any port is
     * matched. If the end value is 0 and the start value is not 0, a single port is matched.
     * @since 26.1.0
     */
    uint16_t srcPortStart;

    /**
     * @brief Indicates the end value of the source port range. See srcPortStart for semantics.
     * @since 26.1.0
     */
    uint16_t srcPortEnd;

    /**
     * @brief Start value of the destination port range. See srcPortStart for semantics.
     * @since 26.1.0
     */
    uint16_t dstPortStart;

    /**
     * @brief End value of the destination port range. For semantics, see srcPortStart.
     * @since 26.1.0
     */
    uint16_t dstPortEnd;

    /**
     * @brief Indicates the network adapter index. The value 0 indicates that the network adapter is not limited and the
     * data packets that meet the current filter criteria on all network interfaces are captured. If the value is not 0,
     * only the data packets that meet the filter criteria on the network adapter corresponding to the index are
     * captured. The value range is [0, 65535]. If the value is beyond the range,
     * {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} is returned.
     * @since 26.1.0
     */
    uint32_t ifindex;
} OH_TrafficFilter_CaptureConfig;

/**
 * @brief Indicates the packet capture record. A record corresponds to a captured packet(or its truncated part). The
 * system uses the internal transmission header to store the filtering metadata such as the UID and direction, followed
 * by the original IP data. The system peels off the internal transfer header and delivers the record through this
 * structure.
 * @since 26.1.0
 */
typedef struct OH_TrafficFilter_CaptureRecord {
    /**
     * @brief The second part of the timestamp (actual time, aligned when the session was created).
     * @since 26.1.0
     */
    uint32_t tsSec;
    /**
     * @brief The microsecond portion of the timestamp.
     * @since 26.1.0
     */
    uint32_t tsUsec;
    /**
     * @brief Actual capture length (after snaplen is truncated), in bytes.
     * @since 26.1.0
     */
    uint32_t inclLen;
    /**
     * @brief Original packet length (before snaplen truncation), in bytes.
     * @since 26.1.0
     */
    uint32_t origLen;
    /**
     * @brief Pointer to the packet capture data. The data layout is determined by the
     * {@link OH_TrafficFilter_CaptureConfig#pcapHeader} field. If the value is not 0, the data starts with a 16-byte
     * PCAP record header(ts_sec/ts_usec/incl_len/orig_len, little-endian order) followed by the original IP packet. If
     * the value is 0, the data is the original IP packet. The pointer is valid only during the callback. The pointer
     * cannot be accessed after the callback is returned.
     * @since 26.1.0
     */
    const uint8_t *data;
} OH_TrafficFilter_CaptureRecord;

/**
 * @brief Callback function type of packet capture records. This interface is invoked each time a packet capture record
 * is obtained from the ring buffer. It needs to be registered through {@link OH_TrafficFilter_RegisterCaptureCallback}.
 *
 * @param record [in] Packet capture records. Valid only during the current callback call.
 * @param userData [in] User data, that is, the value transferred during registration callback.
 * @since 26.1.0
 */
typedef void (*OH_TrafficFilter_CaptureCallback)(
    const OH_TrafficFilter_CaptureRecord *record,
    void *userData
);

#ifdef __cplusplus
}
#endif

#endif /* NET_TRAFFICFILTER_TYPE_H */
/** @} */
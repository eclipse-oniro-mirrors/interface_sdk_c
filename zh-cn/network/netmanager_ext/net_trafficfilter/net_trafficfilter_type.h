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
 * @brief 实现网络流量过滤与重定向功能。流量过滤是指在系统内核网络协议栈中拦截网络数据包（报文），根据预设规则决定报文的放行或丢弃，适用于防火墙、家长控制、应用流量管控等场景。
 * <br>流量重定向是指将匹配规则的TCP流量转发到指定的代理服务器，适用于企业网络审计、内容过滤代理、VPN透明代理等场景。
 * <br>使用时，先创建控制器或重定向器实例，再添加过滤或重定向规则，即可对网络流量进行管控。使用完毕后需调用对应的销毁接口释放资源。
 *
 * @since 26.0.0
 */

/**
 * @file net_trafficfilter_type.h
 * @brief 声明网络流量过滤与重定向功能所需的通用类型和错误码。
 * 该头文件定义了流量过滤与重定向功能中使用的IP地址、端口、接口等匹配条件结构体，报文过滤规则、重定向规则等配置结构体，以及操作返回的错误码。
 * <br>适用于调用{@link OH_TrafficFilter_CreateRedirector}等接口时构造参数和解析返回值。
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
 * @brief IP地址字节数组最大长度（兼容IPv4和IPv6）。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_IP_ADDRLEN       16

/**
 * @brief 多IP匹配支持的最大IP数量。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_MAX_MULTI_IP_COUNT  16

/**
 * @brief 多端口匹配支持的最大端口数量。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_MAX_MULTI_PORT_COUNT 64

/**
 * @brief NFQueue报文拷贝模式：仅拷贝元数据。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_NFQUEUE_COPY_META   0

/**
 * @brief NFQueue报文拷贝模式：拷贝整个报文。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_NFQUEUE_COPY_PACKET 0xFFFF

/**
 * @brief 默认NFQueue报文拷贝长度（字节）。设置为0xFFFF表示拷贝整个报文，较小的值（如128）仅拷贝报文头。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_DEFAULT_COPY_LEN    0xFFFF

/**
 * @brief 默认NFQueue最大队列长度（报文数量）。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_DEFAULT_QUEUE_MAXLEN  1024

/**
 * @brief NFQueue队列标志：FAIL-OPEN模式。当用户态进程崩溃时，内核自动放行报文以避免网络中断。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_NFQUEUE_FLAG_FAIL_OPEN  0x1

/**
 * @brief MAC地址字符串最大长度（XX:XX:XX:XX:XX:XX）。
 * @since 26.0.1
 */
#define OH_TRAFFICFILTER_MAC_ADDRSTRLEN       18

/**
 * @brief 最小优先级值。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_MIN_PRIORITY        1

/**
 * @brief 最大优先级值。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_MAX_PRIORITY        10000

/**
 * @brief 最小Group ID值。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_MIN_GROUP_ID        1

/**
 * @brief 最大Group ID值。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_MAX_GROUP_ID        65535

/**
 * @brief 网络接口名称最大长度。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_IFNAMSIZ            32

/**
 * @brief 协议类型常量：任意协议。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_PROTO_ANY           0
/**
 * @brief 协议类型常量：TCP协议。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_PROTO_TCP           6
/**
 * @brief 协议类型常量：UDP协议。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_PROTO_UDP           17
/**
 * @brief 协议类型常量：ICMP协议。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_PROTO_ICMP          1
/**
 * @brief 协议类型常量：ICMPV6协议。
 * @since 26.0.0
 */
#define OH_TRAFFICFILTER_PROTO_ICMPV6        58

/**
 * @brief 全局最大捕获会话数。
 * @since 26.1.0
 */
#define OH_TRAFFICFILTER_CAPTURE_SESSION_MAX      5

/**
 * @brief 每个用户的最大捕获会话数。
 * @since 26.1.0
 */
#define OH_TRAFFICFILTER_CAPTURE_USER_SESSION_MAX 2

/**
 * @brief 以字节为单位的最大捕获长度(snaplen)。0表示不截断。
 * @since 26.1.0
 */
#define OH_TRAFFICFILTER_CAPTURE_MAX_SNAPLEN      65535

/**
 * @brief 默认捕获长度（snaplen）以字节为单位。
 * @since 26.1.0
 */
#define OH_TRAFFICFILTER_CAPTURE_DEFAULT_SNAPLEN  1500

/**
 * @brief 默认环形缓冲区容量（以字节为单位）。
 * @since 26.1.0
 */
#define OH_TRAFFICFILTER_CAPTURE_DEFAULT_RINGBUF_SIZE   (2 * 1024 * 1024)

/**
 * @brief 最小环形缓冲区容量（以字节为单位）。
 * @since 26.1.0
 */
#define OH_TRAFFICFILTER_CAPTURE_MIN_RINGBUF_SIZE      (1 * 1024 * 1024)

/**
 * @brief 最大环形缓冲区容量（以字节为单位）。
 * @since 26.1.0
 */
#define OH_TRAFFICFILTER_CAPTURE_MAX_RINGBUF_SIZE      (16 * 1024 * 1024)

/**
 * @brief 默认捕获会话超时（以秒为单位）。
 * 当没有观察到消费者活动时，系统将回收会话
 * 在此窗口内(例如，捕获应用程序退出
 * 悄无声息地)。
 * @since 26.1.0
 */
#define OH_TRAFFICFILTER_CAPTURE_DEFAULT_TIMEOUT_SEC   600

/**
 * @brief 流量过滤与重定向错误码。
 *
 * @since 26.0.0
 */
typedef enum OH_TrafficFilter_ErrCode {
    /**
     * @brief 操作成功。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_OK = 0,

    /**
     * @brief 错误码基值。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_E_BASE = 29410000,

    /**
     * @brief 缺少权限。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED = 201,

    /**
     * @brief 参数错误（无效的优先级、IP地址、端口或Group ID）。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_ERROR_INVALID_PARAM = (OH_TRAFFICFILTER_E_BASE + 101),

    /**
     * @brief 资源未找到（规则、目标、进程或Group ID未找到）。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_ERROR_NOT_FOUND = (OH_TRAFFICFILTER_E_BASE + 102),

    /**
     * @brief 规则数量过多。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_ERROR_TOO_MANY_RULES = (OH_TRAFFICFILTER_E_BASE + 103),

    /**
     * @brief Group ID已被占用。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_ERROR_GROUP_ID_IN_USE = (OH_TRAFFICFILTER_E_BASE + 104),

    /**
     * @brief NFQueue错误（初始化失败或无可用队列）。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_ERROR_NFQUEUE_ERROR = (OH_TRAFFICFILTER_E_BASE + 105),

    /**
     * @brief TPROXY方式的UDP重定向失败。
     * 包含透明Socket创建失败、TPROXY资源分配耗尽、策略路由或规则下发失败，
     * 以及服务不可用或IPC调用失败等场景。
     * @since 26.1.0
     */
    OH_TRAFFICFILTER_ERROR_TPROXY_ERROR = (OH_TRAFFICFILTER_E_BASE + 106),

    /**
     * @brief 已达到系统全局抓包会话上限（5个）或单个应用UID抓包会话上限（2个）。
     * @since 26.1.0
     */
    OH_TRAFFICFILTER_ERROR_CAPTURE_SESSION_LIMIT = (OH_TRAFFICFILTER_E_BASE + 107),

    /**
     * @brief 抓包服务内部错误。抓包服务不可用、IPC调用失败或抓包资源分配失败时返回。
     * @since 26.1.0
     */
    OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR = (OH_TRAFFICFILTER_E_BASE + 108),
} OH_TrafficFilter_ErrCode;

/**
 * @brief IP匹配类型。
 *
 * @since 26.0.0
 */
typedef enum OH_TrafficFilter_IPMatchType {
    /**
     * @brief 任意IP。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_IP_MATCH_ANY = 0,
    /**
     * @brief 单个IP。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_IP_MATCH_SINGLE,
    /**
     * @brief CIDR格式（如192.168.1.0/24，表示匹配该子网内的所有IP）。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_IP_MATCH_CIDR,
    /**
     * @brief IP范围。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_IP_MATCH_RANGE,
    /**
     * @brief 多个IP。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_IP_MATCH_MULTI
} OH_TrafficFilter_IPMatchType;

/**
 * @brief IP地址族。
 *
 * @since 26.0.0
 */
typedef enum OH_TrafficFilter_IPFamily {
    /**
     * @brief 未指定的IP地址族。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_IP_FAMILY_UNSPEC = 0,
    /**
     * @brief IPv4地址族。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_IP_FAMILY_V4 = 1,
    /**
     * @brief IPv6地址族。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_IP_FAMILY_V6 = 2
} OH_TrafficFilter_IPFamily;

/**
 * @brief 端口匹配类型。
 *
 * @since 26.0.0
 */
typedef enum OH_TrafficFilter_PortMatchType {
    /**
     * @brief 任意端口。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_PORT_MATCH_ANY = 0,
    /**
     * @brief 单个端口。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_PORT_MATCH_SINGLE,
    /**
     * @brief 端口范围。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_PORT_MATCH_RANGE,
    /**
     * @brief 多个端口。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_PORT_MATCH_MULTI
} OH_TrafficFilter_PortMatchType;

/**
 * @brief 钩子点类型，指定规则在网络协议栈中生效的位置。
 * 报文经过内核网络协议栈时会在不同阶段触发钩子点，规则在对应钩子点处对报文进行拦截。
 * 例如INPUT链处理进入本机的报文，OUTPUT链处理本机发出的报文。
 *
 * @since 26.0.0
 */
typedef enum OH_TrafficFilter_HookPoint {
    /**
     * @brief INPUT链，处理进入本机的报文。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_HOOK_INPUT = 0,
    /**
     * @brief OUTPUT链，处理本机发出的报文。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_HOOK_OUTPUT,
    /**
     * @brief FORWARD链，处理本机转发的报文。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_HOOK_FORWARD,
    /**
     * @brief PREROUTING链，处理刚到达网卡、尚未路由的报文。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_HOOK_PREROUTING,
    /**
     * @brief POSTROUTING链，处理即将从网卡发出的报文。
     * @since 26.0.0
     */
    OH_TRAFFICFILTER_HOOK_POSTROUTING
} OH_TrafficFilter_HookPoint;

/**
 * @brief 旁路抓包的抓包方向。
 * 用于指定抓包会话捕获入方向报文、出方向报文或双向报文。
 * @since 26.1.0
 */
typedef enum OH_TrafficFilter_CaptureDirection {
    /**
     * @brief 同时抓取入方向和出方向的报文。
     * @since 26.1.0
     */
    OH_TRAFFICFILTER_CAPTURE_DIR_BOTH = 0,
    /**
     * @brief 仅抓取入方向的报文。
     * @since 26.1.0
     */
    OH_TRAFFICFILTER_CAPTURE_DIR_INGRESS = 1,
    /**
     * @brief 仅抓取出方向的报文。
     * @since 26.1.0
     */
    OH_TRAFFICFILTER_CAPTURE_DIR_EGRESS = 2
} OH_TrafficFilter_CaptureDirection;

/**
 * @brief 二进制形式的IP地址，支持IPv4和IPv6。
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_IPAddress {
    /**
     * @brief 地址族。若指定为OH_TRAFFICFILTER_IP_FAMILY_UNSPEC，默认使用IPv4。
     * @since 26.0.0
     */
    OH_TrafficFilter_IPFamily family;
    /**
     * @brief IP地址字节。
     *
     * 字节必须以网络字节序存储。
     * 对于IPv4，{@link addr}[0]到{@link addr}[3]存储IPv4地址，{@link addr}[4]到{@link addr}[15]必须设置为0。
     * 对于IPv6，{@link addr}[0]到{@link addr}[15]存储IPv6地址。
     *
     * 如果字节与{@link family}要求的地址布局不匹配，使用该结构体的接口将返回{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。
     *
     * @since 26.0.0
     */
    uint8_t addr[OH_TRAFFICFILTER_IP_ADDRLEN];
} OH_TrafficFilter_IPAddress;

/**
 * @brief CIDR（Classless Inter-Domain Routing，无类别域间路由）匹配的IP匹配值。
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_IPCidr {
    /**
     * @brief CIDR（无类别域间路由）块的基IP地址。
     * @since 26.0.0
     */
    OH_TrafficFilter_IPAddress base;
    /**
     * @brief CIDR前缀长度，表示网络掩码中前导1的位数（如24表示子网掩码255.255.255.0）。
     * @since 26.0.0
     */
    uint8_t prefixLen;
} OH_TrafficFilter_IPCidr;

/**
 * @brief 范围匹配的IP匹配值。
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_IPRange {
    /**
     * @brief 范围的起始IP地址。
     * @since 26.0.0
     */
    OH_TrafficFilter_IPAddress start;
    /**
     * @brief 范围的结束IP地址。
     * @since 26.0.0
     */
    OH_TrafficFilter_IPAddress end;
} OH_TrafficFilter_IPRange;

/**
 * @brief 多IP匹配的IP匹配值。
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_IPMulti {
    /**
     * @brief 数组中的IP地址数量。
     * @since 26.0.0
     */
    uint32_t ipCount;
    /**
     * @brief IP地址数组。
     * @since 26.0.0
     */
    OH_TrafficFilter_IPAddress ips[OH_TRAFFICFILTER_MAX_MULTI_IP_COUNT];
} OH_TrafficFilter_IPMulti;

/**
 * @brief IP匹配条件。
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_IPMatch {
    /**
     * @brief 匹配类型。
     * @since 26.0.0
     */
    OH_TrafficFilter_IPMatchType type;
    /**
     * @brief 是否反转匹配结果。
     * @since 26.0.0
     */
    bool invert;
    /**
     * @brief 匹配规则。
     * @since 26.0.0
     */
    union {
        /**
         * @brief 单个IP地址，当type为OH_TRAFFICFILTER_IP_MATCH_SINGLE时使用。
         * @since 26.0.0
         */
        OH_TrafficFilter_IPAddress single;
        /**
         * @brief CIDR匹配值，当type为OH_TRAFFICFILTER_IP_MATCH_CIDR时使用。
         * @since 26.0.0
         */
        OH_TrafficFilter_IPCidr cidr;
        /**
         * @brief IP范围匹配值，当type为OH_TRAFFICFILTER_IP_MATCH_RANGE时使用。
         * @since 26.0.0
         */
        OH_TrafficFilter_IPRange range;
        /**
         * @brief 多IP匹配值，当type为OH_TRAFFICFILTER_IP_MATCH_MULTI时使用。
         * @since 26.0.0
         */
        OH_TrafficFilter_IPMulti multi;
    } value;
} OH_TrafficFilter_IPMatch;

/**
 * @brief 接口匹配条件。
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_InterfaceMatch {
    /**
     * @brief 是否启用接口匹配，true表示启用接口匹配，false表示不启用接口匹配。
     * @since 26.0.0
     */
    bool enabled;
    /**
     * @brief 是否反转匹配结果，true表示反转匹配结果，false表示不反转匹配结果。
     * @since 26.0.0
     */
    bool invert;
    /**
     * @brief 接口名称是否按前缀匹配，true表示按前缀匹配，false表示不按前缀匹配。
     * @since 26.0.0
     */
    bool isPrefix;
    /**
     * @brief 接口名称。
     *
     * 该字符串必须以UTF-8编码，且必须以NUL结尾。该缓冲区的容量为{@link OH_TRAFFICFILTER_IFNAMSIZ}字节，包含结尾的NUL字符。
     * 因此，接口名称的最大长度为{@link OH_TRAFFICFILTER_IFNAMSIZ} - 1字节，不包含结尾的NUL字符。
     *
     * 如果{@link enabled}为true，该字符串不能为空。
     * 如果该字符串在{@link OH_TRAFFICFILTER_IFNAMSIZ}
     * 字节内没有以NUL结尾，或者其长度超过{@link OH_TRAFFICFILTER_IFNAMSIZ} - 1字节，
     * 使用该结构体的接口将返回{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。
     *
     * 如果{@link enabled}为false，该字段将被忽略。建议在禁用接口匹配时将该缓冲区全部置零。
     *
     * @since 26.0.0
     */
    char ifName[OH_TRAFFICFILTER_IFNAMSIZ];
} OH_TrafficFilter_InterfaceMatch;

/**
 * @brief 范围匹配的端口匹配值。
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_PortRange {
    /**
     * @brief 范围的起始端口。
     * @since 26.0.0
     */
    uint16_t startPort;
    /**
     * @brief 范围的结束端口。
     * @since 26.0.0
     */
    uint16_t endPort;
} OH_TrafficFilter_PortRange;

/**
 * @brief 多端口匹配的端口匹配值。
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_PortMulti {
    /**
     * @brief 数组中的端口数量。
     * @since 26.0.0
     */
    uint32_t portCount;
    /**
     * @brief 端口数组
     * @since 26.0.0
     */
    uint16_t ports[OH_TRAFFICFILTER_MAX_MULTI_PORT_COUNT];
} OH_TrafficFilter_PortMulti;

/**
 * @brief 端口匹配条件。
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_PortMatch {
    /**
     * @brief 匹配类型。
     * @since 26.0.0
     */
    OH_TrafficFilter_PortMatchType type;
    /**
     * @brief 是否反转匹配结果。true表示反转匹配结果，false表示不反转匹配结果。
     * @since 26.0.0
     */
    bool invert;
    /**
     * @brief 匹配规则。
     * @since 26.0.0
     */
    union {
        /**
         * @brief 单个端口，当type为OH_TRAFFICFILTER_PORT_MATCH_SINGLE时使用。
         * @since 26.0.0
         */
        uint16_t single;
        /**
         * @brief 端口范围匹配值，当type为OH_TRAFFICFILTER_PORT_MATCH_RANGE时使用。
         * @since 26.0.0
         */
        OH_TrafficFilter_PortRange range;
        /**
         * @brief 多端口匹配值，当type为OH_TRAFFICFILTER_PORT_MATCH_MULTI时使用。
         * @since 26.0.0
         */
        OH_TrafficFilter_PortMulti multi;
    } value;
} OH_TrafficFilter_PortMatch;

/**
 * @brief 连接信息结构体。
 * 描述一条网络连接的五元组信息（源IP、目的IP、源端口、目的端口、协议类型），用于查询发起该连接的进程信息。
 * <br>初始化规则：调用{@link OH_TrafficFilter_QueryProcess}之前，调用者必须将该结构体清零（例如使用memset），
 * 然后将{@link size}设置为调用者分配的结构体实际大小，通常为sizeof(OH_TrafficFilter_ConnectionInfo)。
 * <br>二进制兼容规则（ABI，即应用程序二进制接口，保证新旧版本编译的代码能互相识别结构体布局）：系统通过{@link size}来确定哪些字段可以被安全读取。
 * 如果{@link size}小于当前接口所需的最小大小，接口将返回{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。如果{@link size}大于系统已知的大小，多余的字段将被忽略。
 *
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_ConnectionInfo {
    /**
     * @brief 调用者分配的结构体实际大小。
     * @since 26.0.0
     */
    uint32_t size;
    /**
     * @brief 源IP地址，支持IPv4和IPv6。
     * @since 26.0.0
     */
    OH_TrafficFilter_IPAddress srcIp;
    /**
     * @brief 源端口。0表示任意源端口。
     * @since 26.0.0
     */
    uint16_t srcPort;
    /**
     * @brief 目的IP地址，支持IPv4和IPv6，需要与源IP地址的地址族相同。
     * @since 26.0.0
     */
    OH_TrafficFilter_IPAddress dstIp;
    /**
     * @brief 目的端口。0表示任意目的端口。
     * @since 26.0.0
     */
    uint16_t dstPort;
    /**
     * @brief 协议类型。
     * 支持的取值：
     * - OH_TRAFFICFILTER_PROTO_TCP (6)
     * - OH_TRAFFICFILTER_PROTO_UDP (17)
     * @since 26.0.0
     */
    uint8_t protocol;
} OH_TrafficFilter_ConnectionInfo;

/**
 * @brief 进程信息结构体。
 * 存储{@link OH_TrafficFilter_QueryProcess}返回的进程信息。<br>初始化规则：调用{@link OH_TrafficFilter_QueryProcess}之前，
 * 调用者必须将该结构体清零（例如使用memset），然后将{@link size}设置为调用者分配的结构体实际大小，
 * 通常为sizeof(OH_TrafficFilter_ProcessInfo)。
 * <br>二进制兼容规则（ABI，即应用程序二进制接口，保证新旧版本编译的代码能互相识别结构体布局）：
 * 系统通过{@link size}来确定哪些输出字段可以被安全写入。只有被{@link size}完全覆盖的字段才会被系统写入。
 * 如果{@link size}小于读取{@link size}字段本身所需的最小大小，接口将返回{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。
 * 如果{@link size}大于系统已知的大小，多余的字段将被忽略。
 * <br>输出有效性规则：当{@link OH_TrafficFilter_QueryProcess}返回{@link OH_TRAFFICFILTER_OK}时，被{@link size}覆盖的字段包含有效的输出值。
 * 当接口返回错误时，调用者不应依赖{@link size}以外的输出字段的值。
 *
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_ProcessInfo {
    /**
     * @brief 调用者分配的结构体实际大小。
     * @since 26.0.0
     */
    uint32_t size;
    /**
     * @brief 进程ID。
     * @since 26.0.0
     */
    uint32_t pid;
    /**
     * @brief 应用UID。
     * @since 26.0.0
     */
    uint32_t uid;
} OH_TrafficFilter_ProcessInfo;

/**
 * @brief 流量重定向器。
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_Redirector OH_TrafficFilter_Redirector;

/**
 * @brief UDP TPROXY重定向规则。
 * <br>初始化规则：调用{@link OH_TrafficFilter_AddUdpTproxyRule}传入本结构体之前，
 * 调用者必须将该结构体清零（例如使用memset），
 * 然后将{@link size}设置为调用者分配的结构体实际大小，
 * 通常为sizeof(OH_TrafficFilter_UdpTproxyRule)。
 * <br>二进制兼容规则（ABI，即应用程序二进制接口，
 * 保证新旧版本编译的代码能互相识别结构体布局）：
 * 系统通过{@link size}来确定哪些字段可以被安全读取。
 * 如果{@link size}小于当前接口所需的最小大小，
 * 接口将返回{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。
 * 如果{@link size}大于系统已知的大小，多余的字段将被忽略。
 * 后续版本新增的字段在不使用时应保持零初始化。
 *
 * @since 26.1.0
 */
typedef struct OH_TrafficFilter_UdpTproxyRule {
    /**
     * @brief 调用者分配的结构体实际大小。
     * @since 26.1.0
     */
    uint32_t size;

    /**
     * @brief 优先级（数值越小优先级越高）。
     * 有效范围为[{@link OH_TRAFFICFILTER_MIN_PRIORITY},
     * {@link OH_TRAFFICFILTER_MAX_PRIORITY}]，包含边界值。
     * @since 26.1.0
     */
    uint32_t priority;

    /**
     * @brief 钩子点。仅支持{@link OH_TRAFFICFILTER_HOOK_PREROUTING}和{@link OH_TRAFFICFILTER_HOOK_OUTPUT}。
     * @since 26.1.0
     */
    OH_TrafficFilter_HookPoint hookPoint;

    /**
     * @brief 源IP匹配条件。
     * @since 26.1.0
     */
    OH_TrafficFilter_IPMatch srcIp;

    /**
     * @brief 源端口匹配条件。
     * @since 26.1.0
     */
    OH_TrafficFilter_PortMatch srcPort;

    /**
     * @brief 目的IP匹配条件。
     * @since 26.1.0
     */
    OH_TrafficFilter_IPMatch dstIp;

    /**
     * @brief 目的端口匹配条件。
     * @since 26.1.0
     */
    OH_TrafficFilter_PortMatch dstPort;

    /**
     * @brief 入接口匹配条件。
     * @since 26.1.0
     */
    OH_TrafficFilter_InterfaceMatch inInterface;

    /**
     * @brief 出接口匹配条件。仅当钩子点为{@link OH_TRAFFICFILTER_HOOK_OUTPUT}时有效。
     * @since 26.1.0
     */
    OH_TrafficFilter_InterfaceMatch outInterface;

    /**
     * @brief 应用UID范围起始值，有效范围：[0, UINT32_MAX]，其中UINT32_MAX表示任意UID。
     * 仅当钩子点为{@link OH_TRAFFICFILTER_HOOK_OUTPUT}时支持UID匹配。
     * @since 26.1.0
     */
    uint32_t uidStart;

    /**
     * @brief 应用UID范围结束值，有效范围：[0, UINT32_MAX]，其中UINT32_MAX表示任意UID。
     * 一般应大于或等于uidStart。
     * @since 26.1.0
     */
    uint32_t uidEnd;

    /**
     * @brief 源MAC地址匹配条件，仅当srcMacEnabled非0时生效。
     * 仅当钩子点为{@link OH_TRAFFICFILTER_HOOK_PREROUTING}时支持。
     * @since 26.1.0
     */
    uint8_t srcMac[6];

    /**
     * @brief 是否启用源MAC匹配，0表示不启用。
     * @since 26.1.0
     */
    uint8_t srcMacEnabled;

    /**
     * @brief TPROXY监听端口，0表示由系统自动分配。
     * @since 26.1.0
     */
    uint16_t tproxyLocalPort;

    /**
     * @brief TPROXY资源索引，0表示由系统自动分配，有效范围为1~255。
     * 原始fwmark由系统内部推导。
     * @since 26.1.0
     */
    uint32_t tproxyMark;

    /**
     * @brief TPROXY策略路由表索引，0表示由系统自动分配，有效范围为1~255。
     * 原始表ID由系统内部推导。
     * @since 26.1.0
     */
    uint32_t tproxyTableId;
} OH_TrafficFilter_UdpTproxyRule;

/**
 * @brief 流量重定向规则。定义TCP流量重定向规则，将匹配的流量重定向到指定的代理服务器。
 * <br>初始化规则：调用{@link OH_TrafficFilter_AddRedirectRule}之前，调用者必须将该结构体清零（例如使用memset），
 * 然后将{@link size}设置为调用者分配的结构体实际大小，通常为sizeof(OH_TrafficFilter_RedirectRule)。
 * <br>二进制兼容规则（ABI，即应用程序二进制接口，
 * 保证新旧版本编译的代码能互相识别结构体布局）：系统通过{@link size}来确定哪些字段可以被安全读取。
 * 如果{@link size}小于当前接口所需的最小大小，接口将返回{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。
 * 如果{@link size}大于系统已知的大小，多余的字段将被忽略。
 * <br>失败规则：如果{@link OH_TrafficFilter_AddRedirectRule}返回错误，不保证规则已被添加或生效。
 * 调用者应在假设规则生效之前检查返回值。
 *
 * @since 26.0.0
 */
typedef struct OH_TrafficFilter_RedirectRule {
    /**
     * @brief 调用者分配的结构体实际大小。
     * @since 26.0.0
     */
    uint32_t size;
    /**
     * @brief 优先级（数值越小优先级越高，规则与报文过滤器相同）。
     * @since 26.0.0
     */
    uint32_t priority;
    /**
     * @brief 钩子点，指定规则在网络协议栈中生效的位置（仅支持PREROUTING和OUTPUT）。
     * @since 26.0.0
     */
    OH_TrafficFilter_HookPoint hookPoint;
    /**
     * @brief 协议（固定为TCP=6）。
     * @since 26.0.0
     */
    uint8_t protocol;
    /**
     * @brief 源IP匹配条件。
     * @since 26.0.0
     */
    OH_TrafficFilter_IPMatch srcIp;
    /**
     * @brief 源端口匹配条件。
     * @since 26.0.0
     */
    OH_TrafficFilter_PortMatch srcPort;
    /**
     * @brief 目的IP匹配条件。
     * @since 26.0.0
     */
    OH_TrafficFilter_IPMatch dstIp;
    /**
     * @brief 目的端口匹配条件。
     * @since 26.0.0
     */
    OH_TrafficFilter_PortMatch dstPort;
    /**
     * @brief 入接口匹配条件。
     * @since 26.0.0
     */
    OH_TrafficFilter_InterfaceMatch inInterface;
    /**
     * @brief 出接口匹配条件。
     * @since 26.0.0
     */
    OH_TrafficFilter_InterfaceMatch outInterface;
    /**
     * @brief 应用UID范围起始值，有效范围：[0, UINT32_MAX]。
     * 如需匹配任意UID，将uidStart和uidEnd都设置为UINT32_MAX。
     * 如果uidStart > uidEnd，规则设置接口返回{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。
     * 零初始化后，uidStart=0且uidEnd=0，仅匹配UID 0。
     * @since 26.0.0
     */
    uint32_t uidStart;
    /**
     * @brief 应用UID范围结束值，有效范围：[0, UINT32_MAX]，使用详情参见uidStart。
     * @since 26.0.0
     */
    uint32_t uidEnd;
    /**
     * @brief 代理服务器IP地址（支持IPv4和IPv6）。
     * @since 26.0.0
     */
    OH_TrafficFilter_IPAddress proxyIp;
    /**
     * @brief 代理服务器端口。
     * @since 26.0.0
     */
    uint16_t proxyPort;
} OH_TrafficFilter_RedirectRule;

/**
 * @brief 报文描述符。
 *
 * 包含五元组信息和报文数据
 * @since 26.0.1
 */
typedef struct OH_TrafficFilter_PacketDesc {
    /**
     * @brief 报文ID（报文到达netfilter时由内核分配）。
     * @since 26.0.1
     */
    uint32_t packetId;
    /**
     * @brief 协议类型。
     * @since 26.0.1
     */
    uint8_t protocol;
    /**
     * @brief 源IP地址（支持IPv4和IPv6）。
     * @since 26.0.1
     */
    OH_TrafficFilter_IPAddress srcIp;
    /**
     * @brief 源端口。
     * @since 26.0.1
     */
    uint16_t srcPort;
    /**
     * @brief 目的IP地址（支持IPv4和IPv6）。
     * @since 26.0.1
     */
    OH_TrafficFilter_IPAddress dstIp;
    /**
     * @brief 目的端口。
     * @since 26.0.1
     */
    uint16_t dstPort;
    /**
     * @brief 报文长度。
     * @since 26.0.1
     */
    uint32_t packetLen;
    /**
     * @brief 报文数据指针（用户可修改，内存由系统管理，仅在回调期间有效，回调返回后不可再访问该指针）。
     * @since 26.0.1
     */
    uint8_t* data;
    /**
     * @brief 用户数据（在回调中使用）。
     * @since 26.0.1
     */
    void* userData;
} OH_TrafficFilter_PacketDesc;

/**
 * @brief NFQueue（Netfilter 框架里的一个“数据包排队通道”）配置结构体。
 * <br>初始化规则：调用{@link OH_TrafficFilter_CreatePacketController}之前，调用者必须将该结构体清零（例如使用memset），
 * 然后将size设置为调用者分配的结构体实际大小，通常为sizeof(OH_TrafficFilter_Config)。
 * <br>二进制兼容规则（ABI，即应用程序二进制接口，保证新旧版本编译的代码能互相识别结构体布局）：系统通过size来确定哪些字段可以被安全读取。
 * 如果size小于当前接口所需的最小大小，接口将返回{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。
 * 如果size大于系统已知的大小，多余的字段将被忽略。
 *
 * @since 26.0.1
 */
typedef struct OH_TrafficFilter_Config {
     /**
      * @brief 调用者分配的结构体实际大小。
      * @since 26.0.1
      */
     uint32_t size;
     /**
      * @brief 报文拷贝模式，请参考{@link OH_TrafficFilter_PacketCopyMode}。默认值为2。
      * @since 26.0.1
      */
     uint32_t packetCopyMode;
     /**
      * @brief NFQueue报文拷贝长度（字节），取值范围为[0, 0xFFFF]，0xFFFF表示复制整个报文，其他值复制指定长度的报文头部。默认值为0xFFFF。
      * @since 26.0.1
      */
     uint32_t packetCopyLen;
     /**
      * @brief NFQueue最大队列长度（报文数量），0表示使用系统默认值（1024）。
      * @since 26.0.1
      */
     uint32_t nfqueueMaxlen;
     /**
      * @brief NFQueue队列标志，参见{@link OH_TRAFFICFILTER_NFQUEUE_FLAG_FAIL_OPEN}。默认值为0x1。
      * @since 26.0.1
      */
     uint32_t nfqueueFlags;
} OH_TrafficFilter_Config;

/**
 * @brief 报文处理决策类型。
 * @since 26.0.1
 */
typedef enum OH_TrafficFilter_PacketDecision {
    /**
     * @brief 接收报文。
     * @since 26.0.1
     */
    OH_TRAFFICFILTER_DECISION_ACCEPT = 0,
    /**
     * @brief 丢弃报文。
     * @since 26.0.1
     */
    OH_TRAFFICFILTER_DECISION_DROP
} OH_TrafficFilter_PacketDecision;

/**
 * @brief 报文回调函数类型。
 *
 * @param packet 报文描述符。
 * @param userData 用户数据。
 * @return 报文决策（接收或丢弃）。
 * @since 26.0.1
 */
typedef OH_TrafficFilter_PacketDecision (*OH_TrafficFilter_PacketCallback)(
    const OH_TrafficFilter_PacketDesc* packet,
    void* userData
);

/**
 * @brief 报文拷贝模式枚举。
 * @since 26.0.1
 */
typedef enum OH_TrafficFilter_PacketCopyMode {
     /**
      * @brief 仅拷贝元数据（不拷贝报文数据）。
      * @since 26.0.1
      */
     OH_TRAFFICFILTER_COPY_MODE_META = 0,
     /**
      * @brief 仅拷贝报文头（由packetCopyLen指定）。
      * @since 26.0.1
      */
     OH_TRAFFICFILTER_COPY_MODE_HEADER = 1,
     /**
      * @brief 拷贝整个报文。
      * @since 26.0.1
      */
     OH_TRAFFICFILTER_COPY_MODE_FULL = 2,
     /**
      * @brief 按指定最大长度拷贝报文。
      * @since 26.0.1
      */
     OH_TRAFFICFILTER_COPY_MODE_MAXLEN = 3
} OH_TrafficFilter_PacketCopyMode;

/**
 * @brief MAC地址匹配条件。
 *
 * @since 26.0.1
 */
typedef struct OH_TrafficFilter_MACMatch {
    /**
     * @brief 是否启用MAC地址匹配，true表示启用MAC地址匹配，false表示不启用MAC地址匹配。
     * @since 26.0.1
     */
    bool enable;
    /**
     * @brief 是否反转匹配结果。true表示反转匹配结果，false表示不反转匹配结果。
     * @since 26.0.1
     */
    bool invert;
    /**
     * @brief 源MAC地址，格式为"XX:XX:XX:XX:XX:XX"。
     * ASCII/UTF-8编码，必须以null结尾。
     * OH_TRAFFICFILTER_MAC_ADDRSTRLEN包含null终止符；
     * 最大有效字符串长度为17个字符。
     * 格式无效将导致规则设置接口返回{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。
     * @since 26.0.1
     */
    char srcMac[OH_TRAFFICFILTER_MAC_ADDRSTRLEN];
} OH_TrafficFilter_MACMatch;

/**
 * @brief TCP标志位匹配条件。仅对TCP协议有效。
 * @since 26.0.1
 */
typedef struct OH_TrafficFilter_TCPFlagsMatch {
    /**
     * @brief 是否启用TCP标志位匹配，true表示启用TCP标志位匹配，false表示不启用TCP标志位匹配。
     * @since 26.0.1
     */
    bool enable;
    /**
     * @brief 标志位掩码（指定要检查的标志，使用OH_TRAFFICFILTER_TCP_FLAG_*常量）。
     * @since 26.0.1
     */
    uint8_t flagMask;
    /**
     * @brief 标志位比较值（指定必须设置的标志）。
     * @since 26.0.1
     */
    uint8_t flagComp;
} OH_TrafficFilter_TCPFlagsMatch;

/**
 * @brief 连接跟踪（Connection Tracking）匹配条件。
 *
 * @since 26.0.1
 */
typedef struct OH_TrafficFilter_ConntrackMatch {
    /**
     * @brief 是否启用连接跟踪匹配，true表示启用连接跟踪匹配，false表示不启用连接跟踪匹配。
     * @since 26.0.1
     */
    bool enable;
    /**
     * @brief 连接状态（使用OH_TRAFFICFILTER_CT_STATE_*位图）。
     * @since 26.0.1
     */
    uint8_t stateMask;
} OH_TrafficFilter_ConntrackMatch;

/**
 * @brief 报文过滤规则。单个OH_TrafficFilter_FilterRule结构内的条件为逻辑与关系，
 * 添加到同一OH_TrafficFilter_PacketController的多个规则为逻辑或关系。
 * <br>初始化规则：调用{@link OH_TrafficFilter_AddPacketRule}之前，调用者必须将该结构体清零（例如使用memset），
 * 然后将{@link size}设置为调用者分配的结构体实际大小，通常为sizeof(OH_TrafficFilter_FilterRule)。
 * <br>二进制兼容规则（ABI，即应用程序二进制接口，保证新旧版本编译的代码能互相识别结构体布局）：
 * 系统通过{@link size}来确定哪些字段可以被安全读取。如果{@link size}小于当前接口所需的最小大小，
 * 接口将返回{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。如果{@link size}大于系统已知的大小，多余的字段将被忽略。
 * <br>失败规则：如果{@link OH_TrafficFilter_AddPacketRule}返回错误，不保证规则已被添加或生效。
 * 调用者应先检查返回值，再确认规则是否生效。
 * @since 26.0.1
 */
typedef struct OH_TrafficFilter_FilterRule {
     /**
      * @brief 调用者分配的结构体实际大小。
      * @since 26.0.1
      */
     uint32_t size;
     /**
      * @brief 优先级（数值越小优先级越高）。
      * @since 26.0.1
      */
     uint32_t priority;
     /**
      * @brief 钩子点（添加规则到不同钩子点的链上）。
      * @since 26.0.1
      */
     OH_TrafficFilter_HookPoint hookPoint;
     /**
      * @brief 协议类型（0=不限制，6=TCP，17=UDP）。
      * @since 26.0.1
      */
     uint8_t protocol;
     /**
      * @brief 源IP匹配条件。
      * @since 26.0.1
      */
     OH_TrafficFilter_IPMatch srcIp;
     /**
      * @brief 源端口匹配条件。
      * @since 26.0.1
      */
     OH_TrafficFilter_PortMatch srcPort;
     /**
      * @brief 目的IP匹配条件。
      * @since 26.0.1
      */
     OH_TrafficFilter_IPMatch dstIp;
     /**
      * @brief 目的端口匹配条件。
      * @since 26.0.1
      */
     OH_TrafficFilter_PortMatch dstPort;
     /**
      * @brief 入接口匹配条件。
      * @since 26.0.1
      */
     OH_TrafficFilter_InterfaceMatch inInterface;
     /**
      * @brief 出接口匹配条件。
      * @since 26.0.1
      */
     OH_TrafficFilter_InterfaceMatch outInterface;
     /**
      * @brief 应用UID范围起始值（UINT32_MAX表示任意UID）。
      * @since 26.0.1
      */
     uint32_t uidStart;
     /**
      * @brief 应用UID范围结束值（UINT32_MAX表示任意UID）。
      * @since 26.0.1
      */
     uint32_t uidEnd;
     /**
      * @brief MAC地址匹配条件（仅源MAC地址）。
      * @since 26.0.1
      */
     OH_TrafficFilter_MACMatch macMatch;
     /**
      * @brief TCP标志位匹配条件（仅对TCP协议有效）。
      * @since 26.0.1
      */
     OH_TrafficFilter_TCPFlagsMatch tcpFlagsMatch;
     /**
      * @brief 连接跟踪匹配条件。
      * @since 26.0.1
      */
     OH_TrafficFilter_ConntrackMatch conntrackMatch;
} OH_TrafficFilter_FilterRule;

/**
 * @brief 报文控制器。
 * @since 26.0.1
 */
typedef struct OH_TrafficFilter_PacketController OH_TrafficFilter_PacketController;

/**
 * @brief 抓包会话句柄。
 * 该句柄由系统内部管理，调用者不得修改，不得拷贝到其他进程，也不得自行释放。
 * 调用{@link OH_TrafficFilter_DestroyCaptureSession}成功后，句柄失效。
 * @since 26.1.0
 */
typedef struct OH_TrafficFilter_CaptureSession OH_TrafficFilter_CaptureSession;

/**
 * @brief 抓包会话配置。
 *
 * 一个抓包会话由一个过滤规则和一个独立的内核环形缓冲区组成，过滤规则和环形缓冲区在调用
 * {@link OH_TrafficFilter_CreateCaptureSession}时由系统创建，环形缓冲区的文件描述符由系统内部持有和使用，
 * 不向调用者提供。抓包记录通过{@link OH_TrafficFilter_RegisterCaptureCallback}注册的回调递送，
 * 调用{@link OH_TrafficFilter_StartCapture}启动抓包后，由系统内部的消费线程通过回调递送。
 *
 * 过滤条件由UID、抓包方向、协议、源/目的IP（单个IP）和源/目的端口范围组成。ifindex非0时，仅匹配该接口上的报文。
 * 抓包方向与UID由系统在内核中匹配（并按系统用户隔离），其他条件（协议、源/目的IP、源/目的端口范围）在内核中匹配。
 * 抓包可以看到经过内核抓包挂载点的所有报文，包括被防火墙或网络策略阻断的报文。
 *
 * 源/目的IP仅支持单个IPv4或IPv6地址，0.0.0.0或::表示任意IP。当源IP和目的IP均为具体地址时，
 * 两者的地址族必须相同，否则接口将返回{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。
 * ICMP/ICMPV6协议不支持端口过滤，配置这两个协议时所有端口字段必须为0，否则接口将返回
 * {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。
 *
 * UID选择（抓包范围）：
 * - 抓取所有应用（全量抓包）时，将uid设置为UINT32_MAX。
 * - 抓取指定应用时，将uid设置为该应用的UID。
 * - 仅支持单UID过滤，不支持UID范围过滤；uid取其他值时，仅匹配该UID的报文。
 *
 * 初始化规则：调用{@link OH_TrafficFilter_CreateCaptureSession}之前，调用者必须将该结构体清零（例如使用memset），
 * 然后将size设置为调用者分配的结构体实际大小，通常为sizeof(OH_TrafficFilter_CaptureConfig)。
 *
 * 二进制兼容规则（ABI，即应用程序二进制接口，保证新旧版本编译的代码能互相识别结构体布局）：
 * 系统通过size来确定哪些字段可以被安全读取。如果size小于当前接口所需的最小大小，
 * 接口将返回{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。如果size大于系统已知的大小，多余的字段将被忽略。
 * 后续版本新增的字段在未使用时应保持零初始化。
 *
 * @since 26.1.0
 */
typedef struct OH_TrafficFilter_CaptureConfig {
    /**
     * @brief 调用者分配的结构体实际大小。
     * @since 26.1.0
     */
    uint32_t size;

    /**
     * @brief 应用UID。取值范围为[0, UINT32_MAX]。UINT32_MAX表示抓取所有UID（全量抓包）；
     * 其他值表示仅抓取该UID的报文。不支持UID范围过滤。
     * @since 26.1.0
     */
    uint32_t uid;

    /**
     * @brief 抓包方向，请参考{@link OH_TrafficFilter_CaptureDirection}。
     * @since 26.1.0
     */
    uint8_t direction;

    /**
     * @brief 过滤的协议。取值必须为OH_TRAFFICFILTER_PROTO_ANY（表示任意协议）、OH_TRAFFICFILTER_PROTO_TCP、
     * OH_TRAFFICFILTER_PROTO_UDP、OH_TRAFFICFILTER_PROTO_ICMP、OH_TRAFFICFILTER_PROTO_ICMPV6之一。
     * 协议为TCP/UDP时端口过滤生效；协议为ANY时端口过滤仅对TCP/UDP报文生效；协议为ICMP/ICMPV6时
     * 四个端口字段必须为0，否则接口将返回{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。
     * @since 26.1.0
     */
    uint8_t protocol;

    /**
     * @brief 每个报文最多抓取的字节数。0表示不截断（上限为65535字节）。取值越大，内核拷贝开销和环形缓冲区压力越大。
     * @since 26.1.0
     */
    uint16_t snaplen;

    /**
     * @brief 是否在每条抓包记录的data字段前添加16字节PCAP记录头。0表示不添加；非0表示添加
     * （任意非0值等效，数据布局为16字节记录头后跟原始IP报文，可直接写入PCAP文件）。记录头由系统在消费侧生成，
     * 不改变内核记录格式，会话创建后不可修改。系统仅生成每条记录的16字节记录头，
     * PCAP文件的24字节全局头需由调用者生成。
     * @since 26.1.0
     */
    uint8_t pcapHeader;

    /**
     * @brief 源IP匹配条件，仅支持匹配单个IP。family指定IPv4或IPv6，未设置时按IPv4处理。0.0.0.0或::表示任意IP。
     * 当源、目的IP均为具体地址（非通配地址）时，两者的地址族必须相同，否则接口将返回
     * {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。
     * @since 26.1.0
     */
    OH_TrafficFilter_IPAddress srcIp;

    /**
     * @brief 目的IP匹配条件，语义同srcIp。
     * @since 26.1.0
     */
    OH_TrafficFilter_IPAddress dstIp;

    /**
     * @brief 源端口范围起始值。起始值和结束值均为0时匹配任意端口；结束值为0、起始值非0时匹配单个端口。
     * @since 26.1.0
     */
    uint16_t srcPortStart;

    /**
     * @brief 源端口范围结束值（包含该值）。语义参见srcPortStart。
     * @since 26.1.0
     */
    uint16_t srcPortEnd;

    /**
     * @brief 目的端口范围起始值。语义参见srcPortStart。
     * @since 26.1.0
     */
    uint16_t dstPortStart;

    /**
     * @brief 目的端口范围结束值（包含该值）。语义参见srcPortStart。
     * @since 26.1.0
     */
    uint16_t dstPortEnd;

    /**
     * @brief 网卡索引，0表示不限定网卡、捕获所有网络接口上符合当前过滤条件的数据报文，
     * 非0仅捕获该索引对应网卡上符合过滤条件的数据报文，取值范围 [0, 65535]，超出范围时接口返回
     * {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。
     * @since 26.1.0
     */
    uint32_t ifindex;
} OH_TrafficFilter_CaptureConfig;

/**
 * @brief 抓包记录。
 * 一条记录对应一个被捕获的报文（或其截断部分）。系统使用内部传输头存放UID、方向等过滤元数据，其后为原始IP数据；
 * 系统会剥离内部传输头，并通过该结构体递送记录。
 * @since 26.1.0
 */
typedef struct OH_TrafficFilter_CaptureRecord {
    /**
     * @brief 时间戳的秒部分（实际时间，在创建会话时对齐）。
     * @since 26.1.0
     */
    uint32_t tsSec;
    /**
     * @brief 时间戳的微秒部分。
     * @since 26.1.0
     */
    uint32_t tsUsec;
    /**
     * @brief 实际抓取长度（snaplen截断后），单位为字节。
     * @since 26.1.0
     */
    uint32_t inclLen;
    /**
     * @brief 报文原始长度（snaplen截断前），单位为字节。
     * @since 26.1.0
     */
    uint32_t origLen;
    /**
     * @brief 抓包数据指针。数据布局由{@link OH_TrafficFilter_CaptureConfig#pcapHeader}字段决定：非0时，
     * 数据以16字节PCAP记录头（ts_sec/ts_usec/incl_len/orig_len，小端序）开始，后跟原始IP报文；
     * 为0时，数据直接为原始IP报文。仅在回调调用期间有效，回调返回后不可再访问该指针。
     * @since 26.1.0
     */
    const uint8_t *data;
} OH_TrafficFilter_CaptureRecord;

/**
 * @brief 抓包记录回调函数类型。
 * 每从环形缓冲区取到一条抓包记录时调用，需通过{@link OH_TrafficFilter_RegisterCaptureCallback}注册。
 *
 * @param record [in] 抓包记录。仅在当前回调调用期间有效。
 * @param userData [in] 用户数据，即注册回调时传入的值。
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
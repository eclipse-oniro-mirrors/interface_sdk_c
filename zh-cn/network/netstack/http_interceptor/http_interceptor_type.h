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
 * @addtogroup netstack
 * @{
 *
 * @brief 定义HTTP全局拦截器模块的接口。
 *
 * @since 24
 */

/**
 * @file http_interceptor_type.h
 * @brief 为HTTP全局拦截器模块提供C接口的数据结构定义，包含拦截器的请求/响应头信息、HTTP请求/响应数据包结构、拦截器配置信息以及相关的枚举类型和函数指针。
 *
 * @library libhttp_interceptor.so
 * @kit NetworkKit
 * @syscap SystemCapability.Communication.NetStack
 * @since 24
 */

#ifndef HTTP_INTERCEPTOR_TYPE_H
#define HTTP_INTERCEPTOR_TYPE_H

#include <stdint.h>
#ifdef __cplusplus
#include <cstddef>
#else
#include <stddef.h>
#endif
#include "net_http_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 定义连接的TLS版本。
 *
 * @since 26.1.0
 */
typedef enum OH_Http_TlsVersion {
    /**
     * @brief 未知TLS版本，表示TLS版本尚未协商或无法判定，采用系统默认值。明文HTTP连接的TLS版本默认返回0。
     *
     * @since 26.1.0
     */
    OH_HTTP_TLS_VERSION_DEFAULT = 0,
    /**
     * @brief TLS 1.0版本。
     *
     * @since 26.1.0
     */
    OH_HTTP_TLS_VERSION_1_0 = 4,
    /**
     * @brief TLS 1.1版本。
     *
     * @since 26.1.0
     */
    OH_HTTP_TLS_VERSION_1_1 = 5,
    /**
     * @brief TLS 1.2版本。
     *
     * @since 26.1.0
     */
    OH_HTTP_TLS_VERSION_1_2 = 6,
    /**
     * @brief TLS 1.3版本。
     *
     * @since 26.1.0
     */
    OH_HTTP_TLS_VERSION_1_3 = 7,
} OH_Http_TlsVersion;

/**
 * @brief 定义HTTP响应各阶段的性能时间信息，时间单位为毫秒（ms）。可通过{@link OH_Http_GetResponsePerformanceTimingInfo}接口在拦截器处理函数回调中获取。
 * <br>取值范围：所有成员变量的类型均为double，时间单位为毫秒（ms），取值范围为大于等于0的实数，实际取值取决于请求耗时。
 * 
 * @since 26.1.0
 */
typedef struct OH_Http_PerformanceTimingInfo {
    /**
     * @brief 从request请求开始到DNS解析完成的耗时。
     *
     * @since 26.1.0
     */
    double dnsTiming;
    /**
     * @brief 从request请求开始到TCP连接完成的耗时。
     *
     * @since 26.1.0
     */
    double tcpTiming;
    /**
     * @brief 从request请求开始到TLS握手完成的耗时。
     *
     * @since 26.1.0
     */
    double tlsTiming;
    /**
     * @brief 从request请求开始到即将开始传输数据的耗时。
     *
     * @since 26.1.0
     */
    double firstSendTiming;
    /**
     * @brief 从request请求开始到接收到第一个字节的耗时。
     *
     * @since 26.1.0
     */
    double firstReceiveTiming;
    /**
     * @brief 从request请求开始到HTTP传输完成的耗时。
     *
     * @since 26.1.0
     */
    double totalFinishTiming;
    /**
     * @brief 从request请求开始到所有重定向步骤完成的耗时。
     *
     * @since 26.1.0
     */
    double redirectTiming;
    /**
     * @brief 从request函数请求开始到响应头接收完成的耗时，由Network Kit在回调时自行计时；未在请求发起时启用响应拦截器时为0。
     *
     * @since 26.1.0
     */
    double responseHeaderTiming;
    /**
     * @brief 从request函数请求开始到响应体接收完成的耗时，由Network Kit在回调时自行计时；未在请求发起时启用响应拦截器时为0。
     *
     * @since 26.1.0
     */
    double responseBodyTiming;
    /**
     * @brief 从request函数请求开始到拦截器获取响应快照时的时间点的耗时，由Network Kit在回调时自行计时；未在请求发起时启用响应拦截器时为0。
     *
     * @since 26.1.0
     */
    double totalTiming;
} OH_Http_PerformanceTimingInfo;

/**
 * @brief 定义拦截器的请求/响应头信息。
 *
 * @since 24
 */
typedef struct OH_Http_Interceptor_Headers {
    /**
     * @brief 拦截器请求/响应头信息。
     *
     * @since 24
     */
    char *data;
    /**
     * @brief 指向下一个头信息的指针。
     *
     * @since 24
     */
    struct OH_Http_Interceptor_Headers *next;
} OH_Http_Interceptor_Headers;

/**
 * @brief 定义拦截器的HTTP请求数据包结构。
 *
 * @since 24
 */
typedef struct OH_Http_Interceptor_Request {
    /**
     * @brief 请求URL，详情请参考{@link Http_Buffer}定义。
     *
     * @since 24
     */
    Http_Buffer url;
    /**
     * @brief 请求方法，详情请参考{@link Http_Buffer}定义。
     *
     * @since 24
     */
    Http_Buffer method;
    /**
     * @brief HTTP请求头信息，详情请参考{@link OH_Http_Interceptor_Headers}定义。
     *
     * @since 24
     */
    OH_Http_Interceptor_Headers *headers;
    /**
     * @brief 请求体内容，详情请参考{@link Http_Buffer}定义。
     *
     * @since 24
     */
    Http_Buffer body;
} OH_Http_Interceptor_Request;

/**
 * @brief 定义拦截器的HTTP响应数据包结构。
 *
 * @since 24
 */
typedef struct OH_Http_Interceptor_Response {
    /**
     * @brief 响应体内容，详情请参考{@link Http_Buffer}定义。
     *
     * @since 24
     */
    Http_Buffer body;
    /**
     * @brief 响应状态码，详情请参考{@link Http_ResponseCode}枚举定义。
     *
     * @since 24
     */
    Http_ResponseCode responseCode;
    /**
     * @brief HTTP响应头信息，详情请参考{@link OH_Http_Interceptor_Headers}定义。
     *
     * @since 24
     */
    OH_Http_Interceptor_Headers *headers;
    /**
     * @brief 响应性能信息，详情请参考{@link Http_PerformanceTiming}定义。
     *
     * @since 24
     */
    Http_PerformanceTiming performanceTiming;
} OH_Http_Interceptor_Response;

/**
 * @brief 定义HTTP响应的扩展连接信息，包括网络协议、TLS版本、加密套件、IP地址和端口、连接复用、代理及重定向等信息。
 * <br>可通过{@link OH_Http_GetResponseConnectionExtraInfo}接口在拦截器处理函数回调中获取。发生重定向时，上述连接信息为最终一跳连接的信息。
 *
 * @since 26.1.0
 */
typedef struct OH_Http_ConnectionExtraInfo {
    /**
     * @brief 网络协议名称，例如HTTP/1.1、HTTP/2、HTTP/3或Unknown/Non-HTTP。
     *
     * @since 26.1.0
     */
    char networkProtocolName[32];
    /**
     * @brief TLS版本，详情请参考{@link OH_Http_TlsVersion}枚举定义。明文HTTP连接时为{@link OH_HTTP_TLS_VERSION_DEFAULT}。
     *
     * @since 26.1.0
     */
    int32_t tlsVersion;
    /**
     * @brief 协商的加密套件的IANA标准名称，例如“TLS_AES_128_GCM_SHA256”。明文HTTP连接时为空字符串。
     *
     * @since 26.1.0
     */
    char cipherSuite[64];
    /**
     * @brief 本地IP地址，无法连接时为空字符串。
     *
     * @since 26.1.0
     */
    char localAddress[48];
    /**
     * @brief 远端IP地址，无法连接时为空字符串。使用代理连接时，该字段返回代理服务器的IP地址，可结合 isProxyConnection 判断。
     *
     * @since 26.1.0
     */
    char remoteAddress[48];
    /**
     * @brief 本地端口，无法连接时为-1。
     *
     * @since 26.1.0
     */
    int32_t localPort;
    /**
     * @brief 远端端口，无法连接时为-1。
     *
     * @since 26.1.0
     */
    int32_t remotePort;
    /**
     * @brief 连接是否复用。1表示复用，0表示未复用。
     *
     * @since 26.1.0
     */
    int32_t isReusedConnection;
    /**
     * @brief 是否使用代理连接。1表示使用代理，0表示未使用代理。
     *
     * @since 26.1.0
     */
    int32_t isProxyConnection;
    /**
     * @brief 响应是否命中缓存。1表示命中缓存，0表示未命中缓存。由于缓存命中的响应不会被拦截，当前该字段固定为0。
     *
     * @since 26.1.0
     */
    int32_t isCacheHit;
    /**
     * @brief 请求的重定向次数。
     *
     * @since 26.1.0
     */
    int32_t redirectCount;
} OH_Http_ConnectionExtraInfo;

/**
 * @brief 定义拦截器的执行阶段。
 *
 * @since 24
 */
typedef enum OH_Interceptor_Stage {
    /**
     * @brief 拦截器处理请求。
     *
     * @since 24
     */
    OH_STAGE_REQUEST,
    /**
     * @brief 拦截器处理响应。
     *
     * @since 24
     */
    OH_STAGE_RESPONSE
} OH_Interceptor_Stage;

/**
 * @brief 定义拦截器的类型。
 *
 * @since 24
 */
typedef enum OH_Interceptor_Type {
    /**
     * @brief 只读拦截器。
     *
     * @since 24
     */
    OH_TYPE_READ_ONLY,
    /**
     * @brief 可修改拦截器。仅针对Network Kit HTTP请求生效。
     *
     * @since 26.0.0
     */
    OH_TYPE_MODIFY_NETWORK_KIT
} OH_Interceptor_Type;

/**
 * @brief 定义拦截器的处理结果。
 *
 * @since 24
 */
typedef enum OH_Interceptor_Result {
    /**
     * @brief 继续处理。
     *
     * @since 24
     */
    OH_CONTINUE,
    /**
     * @brief 拦截处理。
     *
     * @since 24
     */
    OH_ABORT
} OH_Interceptor_Result;

/**
 * @brief 定义HTTP拦截器处理函数。
 *
 * @param request HTTP请求数据包指针（仅在请求阶段有效）。
 * @param response HTTP响应数据包指针（仅在响应阶段有效）。
 * @param isModified 标识拦截器是否修改了数据包。对OH_TYPE_READ_ONLY类型拦截器无效，可配置为nullptr。
 *     <br>**0**：表示未对数据执行修改操作。
 *     <br>**非0**：表示已对数据执行修改操作。
 * @return 拦截器处理结果。
 *     <br>**OH_CONTINUE**：继续处理。
 *     <br>**OH_ABORT**：拦截处理。
 * @since 24
 */
typedef OH_Interceptor_Result (*OH_Http_InterceptorHandler)(
    OH_Http_Interceptor_Request *request,
    OH_Http_Interceptor_Response *response,
    int32_t *isModified);

/**
 * @brief 定义HTTP全局拦截器的配置信息。
 *
 * @since 24
 */
typedef struct OH_Http_Interceptor {
    /**
     * @brief 拦截器组ID。
     *
     * @since 24
     */
    int32_t groupId;
    /**
     * @brief 拦截器的执行阶段，详情请参考{@link OH_Interceptor_Stage}枚举定义。
     *
     * @since 24
     */
    OH_Interceptor_Stage stage;
    /**
     * @brief 拦截器的类型，详情请参考{@link OH_Interceptor_Type}枚举定义。
     *
     * @since 24
     */
    OH_Interceptor_Type type;
    /**
     * @brief 拦截器处理函数，详情请参考{@link OH_Http_InterceptorHandler}函数指针定义。
     *
     * @since 24
     */
    OH_Http_InterceptorHandler handler;
    /**
     * @brief 拦截器的启用状态。0代表未启用，非0代表启用。
     *
     * @since 24
     */
    int32_t enabled;
} OH_Http_Interceptor;

#ifdef __cplusplus
}
#endif
#endif // HTTP_INTERCEPTOR_TYPE_H

/** @} */

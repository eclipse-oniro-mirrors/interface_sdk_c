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
 * @brief Defines the APIs for http global interceptor.
 *
 * @since 24
 */

/**
 * @file http_interceptor_type.h
 * @brief Defines the data structures for the C APIs of the global HTTP interceptor module, including the interceptor
 * request/response header information, HTTP request/response data packet structure, interceptor configuration
 * information, and related enum types and function pointers.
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
 * @brief 定义连接的TLS版本，值与@ohos.net.http的TlsVersion枚举相同。
 *
 * @since 26.1.0
 */
typedef enum OH_Http_TlsVersion {
    /**
     * 未知或默认的TLS版本。
     *
     * @since 26.1.0
     */
    OH_HTTP_TLS_VERSION_DEFAULT = 0,
    /**
     * TLSv1.0
     *
     * @since 26.1.0
     */
    OH_HTTP_TLS_VERSION_1_0 = 4,
    /**
     * TLSv1.1
     *
     * @since 26.1.0
     */
    OH_HTTP_TLS_VERSION_1_1 = 5,
    /**
     * TLSv1.2
     *
     * @since 26.1.0
     */
    OH_HTTP_TLS_VERSION_1_2 = 6,
    /**
     * TLSv1.3
     *
     * @since 26.1.0
     */
    OH_HTTP_TLS_VERSION_1_3 = 7
} OH_Http_TlsVersion;

/**
 * @brief 定义HTTP请求的完整性能时序，包括本地的
 * 测量的响应头/正文/总时长。
 *
 * @since 26.1.0
 */
typedef struct OH_Http_PerformanceTimingInfo {
    /**
     * 从启动到解析远程主机名的时间（以毫秒为单位）。
     *
     * @since 26.1.0
     */
    double dnsTiming;
    /**
     * 从启动到远程主机（或代理）连接完成的时间（以毫秒为单位）。
     *
     * @since 26.1.0
     */
    double tcpTiming;
    /**
     * 从启动到SSL/SSH/etc连接/握手到远程主机的时间（毫秒）
     * （或代理）已完成。
     *
     * @since 26.1.0
     */
    double tlsTiming;
    /**
     * 从开始到即将开始传输所用的时间（以毫秒为单位）。
     *
     * @since 26.1.0
     */
    double firstSendTiming;
    /**
     * 以毫秒为单位的时间，从开始到接收到第一个字节所花费的时间。
     *
     * @since 26.1.0
     */
    double firstReceiveTiming;
    /**
     * HTTP传输的总时间（以毫秒为单位），包括名称解析、TCP连接等。
     *
     * @since 26.1.0
     */
    double totalFinishTiming;
    /**
     * 所有重定向步骤（包括名称查找、连接等）所用的时间（以毫秒为单位）。
     *
     * @since 26.1.0
     */
    double redirectTiming;
    /**
     * 从请求开始到完全接收响应标头的时间（以毫秒为单位）。
     *
     * @since 26.1.0
     */
    double responseHeaderTiming;
    /**
     * 从请求开始到完全接收响应正文之间的时间（以毫秒为单位）。
     *
     * @since 26.1.0
     */
    double responseBodyTiming;
    /**
     * 从请求开始到整个请求完成的总时间（以毫秒为单位）。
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
     * @brief Pointer to the request/response header information of the interceptor.
     * 
     * @since 24
     */
    char *data;
    /**
     * @brief Pointer to the next header information.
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
     * @brief Request body. For details, see {@link Http_Buffer}.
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
     * @brief Response status code. For details, see {@link Http_ResponseCode}.
     * 
     * @since 24
     */
    Http_ResponseCode responseCode;
    /**
     * @brief 	HTTP响应头信息，详情请参考{@link OH_Http_Interceptor_Headers}定义。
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
 * @brief 定义HTTP响应的额外连接信息，字段与
 * @since 26.1.0
 */
typedef struct OH_Http_ConnectionExtraInfo {
    /**
     * 连接的网络协议名称，例如“HTTP/1.1”、“HTTP/2”或“HTTP/3”。
     * 如果未知，则为空字符串。
     *
     * @since 26.1.0
     */
    char networkProtocolName[32];

    /**
     * 连接的TLS版本，请参见{@link Http_TlsVersion}。
     *
     * @since 26.1.0
     */
    int32_t tlsVersion;

    /**
     * 协商算法套件的IANA标准名称，例如“TLS_AES_256_GCM_SHA384”。
     * 如果未知或连接未受TLS保护，则为空字符串。
     *
     * @since 26.1.0
     */
    char cipherSuite[64];

    /**
     * 连接的本地IP地址。如果未知，则为空字符串。
     *
     * @since 26.1.0
     */
    char localAddress[48];

    /**
     * 连接的远端IP地址。如果未知，则为空字符串。
     *
     * @since 26.1.0
     */
    char remoteAddress[48];

    /**
     * 连接的本地端口，如果未知，则为-1。
     *
     * @since 26.1.0
     */
    int32_t localPort;

    /**
     * 连接的远程端口，如果未知，则为-1。
     *
     * @since 26.1.0
     */
    int32_t remotePort;

    /**
     * 连接是否复用，1代表true，0代表false。
     *
     * @since 26.1.0
     */
    int32_t isReusedConnection;

    /**
     * 是否使用代理连接，1代表true，0代表false。
     *
     * @since 26.1.0
     */
    int32_t isProxyConnection;

    /**
     * 响应是否从缓存中命中，1为真，0为假。
     *
     * @since 26.1.0
     */
    int32_t isCacheHit;

    /**
     * 请求的重定向计数。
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
     * @since 24
     */
    OH_TYPE_READ_ONLY,
    /**
     * @brief 可修改拦截器。仅针对Network Kit HTTP请求生效。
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
 *     <br>- 0表示未对数据执行修改操作。
 *     <br>- 非0表示已对数据执行修改操作。
 * @return 拦截器处理结果。
 *     <br>- OH_CONTINUE：继续处理
 *     <br>- OH_ABORT：拦截处理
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
     * @brief 拦截器的执行阶段，详情请参考{@link OH_Interceptor_Stage} 枚举定义。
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
     * @brief Interceptor handler. For details, see {@link OH_Http_InterceptorHandler}.
     * 
     * @since 24
     */
    OH_Http_InterceptorHandler handler;
    /**
     * @brief Enabling status of the interceptor. The value **0** indicates that the interceptor is disabled, and a non-
     * zero value indicates the opposite.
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
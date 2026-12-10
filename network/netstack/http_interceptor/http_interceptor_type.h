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
 * @brief Defines the TLS version of the connection.
 *
 * @since 26.1.0
 */
typedef enum OH_Http_TlsVersion {
    /**
     * @brief Unknown TLS version: indicates that the TLS version has not been negotiated or cannot be determined. The
     * default value is used. The TLS version of the plaintext HTTP connection is 0 by default.
     *
     * @since 26.1.0
     */
    OH_HTTP_TLS_VERSION_DEFAULT = 0,
    /**
     * @brief TLS 1.0.
     *
     * @since 26.1.0
     */
    OH_HTTP_TLS_VERSION_1_0 = 4,
    /**
     * @brief TLS 1.1.
     *
     * @since 26.1.0
     */
    OH_HTTP_TLS_VERSION_1_1 = 5,
    /**
     * @brief TLS 1.2.
     *
     * @since 26.1.0
     */
    OH_HTTP_TLS_VERSION_1_2 = 6,
    /**
     * @brief TLS 1.3.
     *
     * @since 26.1.0
     */
    OH_HTTP_TLS_VERSION_1_3 = 7,
} OH_Http_TlsVersion;

/**
 * @brief Defines the performance time of each HTTP response phase, in milliseconds. You can use the
 * {@link OH_Http_GetResponsePerformanceTimingInfo} interface to obtain the value from the interceptor processing
 * function callback.
 * <br>Value range: The type of all member variables is double. The time unit is ms. The value range is a real number
 * greater than or equal to 0. The actual value depends on the request duration.
 *
 *
 * @since 26.1.0
 */
typedef struct OH_Http_PerformanceTimingInfo {
    /**
     * @brief Duration from the time when the request starts to the time when the DNS resolution is complete.
     *
     * @since 26.1.0
     */
    double dnsTiming;
    /**
     * @brief Duration from the start of a request to the completion of a TCP connection.
     *
     * @since 26.1.0
     */
    double tcpTiming;
    /**
     * @brief Duration from the time when a request is sent to the time when the TLS handshake is complete.
     *
     * @since 26.1.0
     */
    double tlsTiming;
    /**
     * @brief Duration from the time when a request is sent to the time when data is about to be transferred.
     *
     * @since 26.1.0
     */
    double firstSendTiming;
    /**
     * @brief Duration from the time when a request is sent to the time when the first byte is received.
     *
     * @since 26.1.0
     */
    double firstReceiveTiming;
    /**
     * @brief Duration from the time when the request starts to the time when the HTTP transmission is complete.

     *
     * @since 26.1.0
     */
    double totalFinishTiming;
    /**
     * @brief Duration from the time when a request is sent to the time when all redirection steps are completed.

     * @since 26.1.0
     */
    double redirectTiming;
    /**
     * @brief The duration from the time when the request function starts to the time when the response header is
     * received is timed by the Network Kit during callback. 0 if the response interceptor is not enabled at request
     * initiation.
     *
     * @since 26.1.0
     */
    double responseHeaderTiming;
    /**
     * @brief The duration from the time when the request function starts to the time when the response body is received
     * is counted by the network kit during callback. 0 if the response interceptor is not enabled at request
     * initiation.
     *
     * @since 26.1.0
     */
    double responseBodyTiming;
    /**
     * @brief The duration from the time when the request function starts to the time when the interceptor obtains the
     * response snapshot is counted by the Network Kit during callback. 0 if the response interceptor is not enabled at
     * request initiation.
     *
     * @since 26.1.0
     */
    double totalTiming;
} OH_Http_PerformanceTimingInfo;

/**
 * @brief Defines a struct for the request/response header information of the interceptor.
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
 * @brief Defines a struct for the HTTP request data packet of the interceptor.
 *
 * @since 24
 */
typedef struct OH_Http_Interceptor_Request {
    /**
     * @brief Request URL. For details, see {@link Http_Buffer}.
     *
     * @since 24
     */
    Http_Buffer url;
    /**
     * @brief Request method. For details, see {@link Http_Buffer}.
     *
     * @since 24
     */
    Http_Buffer method;
    /**
     * @brief HTTP request header. For details, see {@link OH_Http_Interceptor_Headers}.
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
 * @brief Defines a struct for the HTTP response data packet of the interceptor.
 *
 * @since 24
 */
typedef struct OH_Http_Interceptor_Response {
    /**
     * @brief Response body. For details, see {@link Http_Buffer}.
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
     * @brief HTTP response header. For details, see {@link OH_Http_Interceptor_Headers}.
     *
     * @since 24
     */
    OH_Http_Interceptor_Headers *headers;
    /**
     * @brief Response performance information. For details, see {@link Http_PerformanceTiming}.
     *
     * @since 24
     */
    Http_PerformanceTiming performanceTiming;
} OH_Http_Interceptor_Response;

/**
 * @brief Defines the extra connection information of an HTTP response, including the network protocol, TLS version,
 * <br>cipher suite, IP address and port, connection reuse, proxy, and redirection.
 * <br>It can be obtained through the {@link OH_Http_GetResponseConnectionExtraInfo} function in the interceptor
 * <br>handler callback. When redirects occur, the connection information reflects the final hop.
 *
 * @since 26.1.0
 */
typedef struct OH_Http_ConnectionExtraInfo {
    /**
     * @brief Network protocol name, such as "HTTP/1.1", "HTTP/2", "HTTP/3", or "Unknown/Non-HTTP".
     *
     * @since 26.1.0
     */
    char networkProtocolName[32];
    /**
     * @brief TLS version. For details, see the {@link OH_Http_TlsVersion} enum. For plain HTTP connections,
     * <br>this field is {@link OH_HTTP_TLS_VERSION_DEFAULT}.
     *
     * @since 26.1.0
     */
    int32_t tlsVersion;
    /**
     * @brief IANA standard name of the negotiated cipher suite, for example "TLS_AES_128_GCM_SHA256". 
     * <br>Empty string for plain HTTP connections.
     *
     * @since 26.1.0
     */
    char cipherSuite[64];
    /**
     * @brief Local IP address. Empty string if no connection is available.
     *
     * @since 26.1.0
     */
    char localAddress[48];
    /**
     * @brief Remote IP address. Empty string if no connection is available. When a proxy is used, this field returns
     * <br>the proxy server's IP address; check isProxyConnection to determine whether a proxy was used.
     *
     * @since 26.1.0
     */
    char remoteAddress[48];
    /**
     * @brief Local port, -1 if no connection is available.
     *
     * @since 26.1.0
     */
    int32_t localPort;
    /**
     * @brief Remote port, -1 if no connection is available.
     *
     * @since 26.1.0
     */
    int32_t remotePort;
    /**
     * @brief Whether the connection is reused. 1 indicates reused; 0 indicates not reused.
     *
     * @since 26.1.0
     */
    int32_t isReusedConnection;
    /**
     * @brief Whether a proxy is used for the connection. 1 indicates a proxy is used; 0 indicates no proxy.
     *
     * @since 26.1.0
     */
    int32_t isProxyConnection;
    /**
     * @brief Whether the response is hit from cache. 1 indicates a cache hit; 0 indicates a cache miss.
     * <br>Because cache-hit responses are not intercepted, this field is always 0 currently.
     *
     * @since 26.1.0
     */
    int32_t isCacheHit;
    /**
     * @brief Number of redirects of the request.
     *
     * @since 26.1.0
     */
    int32_t redirectCount;
} OH_Http_ConnectionExtraInfo;

/**
 * @brief Defines an enum for the interceptor stages.
 *
 * @since 24
 */
typedef enum OH_Interceptor_Stage {
    /**
     * @brief The interceptor processes the request.
     *
     * @since 24
     */
    OH_STAGE_REQUEST,
    /**
     * @brief The interceptor processes the response.
     *
     * @since 24
     */
    OH_STAGE_RESPONSE
} OH_Interceptor_Stage;

/**
 * @brief Defines an enum for the interceptor types.
 *
 * @since 24
 */
typedef enum OH_Interceptor_Type {
    /**
     * @brief Read-only interceptor.
     *
     * @since 24
     */
    OH_TYPE_READ_ONLY,
    /**
     * @brief interceptor will modify the packet from Network Kit
     * @since 26.0.0
     */
    OH_TYPE_MODIFY_NETWORK_KIT
} OH_Interceptor_Type;

/**
 * @brief Defines an enum for the interceptor results.
 *
 * @since 24
 */
typedef enum OH_Interceptor_Result {
    /**
     * @brief The processing continues.
     *
     * @since 24
     */
    OH_CONTINUE,
    /**
     * @brief The processing is aborted.
     *
     * @since 24
     */
    OH_ABORT
} OH_Interceptor_Result;
/**
 * @brief Defines the HTTP interceptor handler function.
 *
 * @param request Pointer to the HTTP request data packet (valid only in the request stage).
 * @param response Pointer to the HTTP response data packet (valid only in the response stage).
 * @param isModified Output parameter, which indicates whether the interceptor has modified the data packet. This
 *     parameter is invalid for the interceptor of the **OH_TYPE_READ_ONLY** type.
 * @return Interceptor processing result. - **OH_CONTINUE**: The processing continues. - **OH_ABORT**: The processing
 *     is aborted.
 * @since 24
 */
typedef OH_Interceptor_Result (*OH_Http_InterceptorHandler)(
    OH_Http_Interceptor_Request *request,
    OH_Http_Interceptor_Response *response,
    int32_t *isModified);

/**
 * @brief Defines a struct for the configuration information of the global HTTP interceptor.
 *
 * @since 24
 */
typedef struct OH_Http_Interceptor {
    /**
     * @brief Interceptor group ID.
     *
     * @since 24
     */
    int32_t groupId;
    /**
     * @brief Execution stage of the interceptor. For details, see {@link OH_Interceptor_Stage}.
     *
     * @since 24
     */
    OH_Interceptor_Stage stage;
    /**
     * @brief Interceptor type. For details, see {@link OH_Interceptor_Type}.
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
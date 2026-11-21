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
 * @brief Defines the TLS version of the connection, same values as the TlsVersion enum of @ohos.net.http.
 *
 * @since 26.1.0
 */
typedef enum OH_Http_TlsVersion {
    /**
     * Unknown or default TLS version.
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
 * @brief Defines the complete performance timing of an HTTP request, including the locally
 *     measured response header/body/total durations.
 *
 * @since 26.1.0
 */
typedef struct OH_Http_PerformanceTimingInfo {
    /**
     * The time in milliseconds from the start until the remote host name was resolved.
     *
     * @since 26.1.0
     */
    double dnsTiming;
    /**
     * The time in milliseconds from the start until the connection to the remote host (or proxy) was completed.
     *
     * @since 26.1.0
     */
    double tcpTiming;
    /**
     * The time in milliseconds from the start until the SSL/SSH/etc connect/handshake to the remote host
     * (or proxy) was completed.
     *
     * @since 26.1.0
     */
    double tlsTiming;
    /**
     * The time in milliseconds, it took from the start until the transfer is just about to begin.
     *
     * @since 26.1.0
     */
    double firstSendTiming;
    /**
     * The time in milliseconds, it took from the start until the first byte is received.
     *
     * @since 26.1.0
     */
    double firstReceiveTiming;
    /**
     * The total time in milliseconds for the HTTP transfer, including name resolving, TCP connect etc.
     *
     * @since 26.1.0
     */
    double totalFinishTiming;
    /**
     * The time in milliseconds it took for all redirection steps including name lookup, connect, etc.
     *
     * @since 26.1.0
     */
    double redirectTiming;
    /**
     * The time in milliseconds from the start of the request until the response header is completely received.
     *
     * @since 26.1.0
     */
    double responseHeaderTiming;
    /**
     * The time in milliseconds from the start of the request until the response body is completely received.
     *
     * @since 26.1.0
     */
    double responseBodyTiming;
    /**
     * The total time in milliseconds from the start of the request until the whole request is finished.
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
 * @brief Defines the extra connection information of an HTTP response, same fields as
 *        the connectionExtraInfo of @ohos.net.http HttpResponse.
 *
 * @since 26.1.0
 */
typedef struct OH_Http_ConnectionExtraInfo {
    /**
     * Network protocol name of the connection, such as "HTTP/1.1", "HTTP/2" or "HTTP/3".
     * Empty string if unknown.
     *
     * @since 26.1.0
     */
    char networkProtocolName[32];

    /**
     * TLS version of the connection, see {@link Http_TlsVersion}.
     *
     * @since 26.1.0
     */
    int32_t tlsVersion;

    /**
     * IANA standard name of the negotiated cipher suite, such as "TLS_AES_256_GCM_SHA384".
     * Empty string if unknown or the connection is not protected by TLS.
     *
     * @since 26.1.0
     */
    char cipherSuite[64];

    /**
     * Local IP address of the connection. Empty string if unknown.
     *
     * @since 26.1.0
     */
    char localAddress[48];

    /**
     * Remote IP address of the connection. Empty string if unknown.
     *
     * @since 26.1.0
     */
    char remoteAddress[48];

    /**
     * Local port of the connection, -1 if unknown.
     *
     * @since 26.1.0
     */
    int32_t localPort;

    /**
     * Remote port of the connection, -1 if unknown.
     *
     * @since 26.1.0
     */
    int32_t remotePort;

    /**
     * Whether the connection is reused, 1 for true and 0 for false.
     *
     * @since 26.1.0
     */
    int32_t isReusedConnection;

    /**
     * Whether a proxy is used for the connection, 1 for true and 0 for false.
     *
     * @since 26.1.0
     */
    int32_t isProxyConnection;

    /**
     * Whether the response is hit from cache, 1 for true and 0 for false.
     *
     * @since 26.1.0
     */
    int32_t isCacheHit;

    /**
     * The redirect count of the request.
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
     * @brief Modifiable interceptor. Takes effect only for Network Kit HTTP requests.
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
 * @param request Pointer to the HTTP request packet (valid only during the request phase).
 * @param response Pointer to the HTTP response packet (valid only during the response phase).
 * @param isModified Pointer to whether the interceptor has modified the packet. This is invalid for
 *     **OH_TYPE_READ_ONLY** interceptors and can be set to **nullptr**.<br>- **0** indicates that no modification has
 *     been performed on the data.<br>- Non-0 values indicate that modification has been performed on the data.
 * @return Interceptor processing result. <ul><li>**OH_CONTINUE**: continue processing</li>
 *     <li>**OH_ABORT**: abort processing</li></ul>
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
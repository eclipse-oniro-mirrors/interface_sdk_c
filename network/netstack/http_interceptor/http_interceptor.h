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
 * @file http_interceptor.h
 * @brief Defines the APIs of the HTTP global interceptor module. With interceptors, you can monitor HTTP mobile data
 * and implement the logging feature.
 *
 * @library libhttp_interceptor.so
 * @kit NetworkKit
 * @syscap SystemCapability.Communication.NetStack
 * @since 24
 */

#ifndef HTTP_INTERCEPTOR_H
#define HTTP_INTERCEPTOR_H

#include "http_interceptor_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Adds a global read-only HTTP interceptor.
 *
 * @param interceptor Http global interceptor configuration, Pointer to {@link OH_Http_Interceptor}.
 * @return {@link OH_HTTP_RESULT_OK} 0 -if the operation is successful.
 *     {@link OH_HTTP_PERMISSION_DENIED} 201 -if permission is denied.
 * @permission ohos.permission.INTERNET
 * @note The interceptor remains active until it is explicitly removed by the developer.
 *     you must call {@link OH_Http_RemoveInterceptor} to release a specific interceptor
 *     or {@link OH_Http_RemoveAllInterceptors} to release a group of interceptors.
 * @since 24
 */
int32_t OH_Http_AddReadOnlyInterceptor(struct OH_Http_Interceptor *interceptor);

/**
 * @brief add a writable http global interceptor for HTTP requests.
 *
 * @param interceptor Http global interceptor configuration, Pointer to {@link OH_Http_Interceptor}.
 * @return {@link OH_HTTP_RESULT_OK} 0 -if the operation is successful.
 *         {@link OH_HTTP_PERMISSION_DENIED} 201 -if permission is denied.
 * @permission ohos.permission.INTERNET
 * @note The interceptor remains active until it is explicitly removed by the developer.
 *     you must call {@link OH_Http_RemoveInterceptor} to release a specific interceptor
 *     or {@link OH_Http_RemoveAllInterceptors} to release a group of interceptors.
 * @since 26.0.0
 */
int32_t OH_Http_AddWritableInterceptor(struct OH_Http_Interceptor *interceptor);

/**
 * @brief Removes a specified global HTTP interceptor.
 *
 * @param interceptor Http global interceptor configuration, Pointer to {@link OH_Http_Interceptor}.
 * @return {@link OH_HTTP_RESULT_OK} 0 -if the operation is successful.
 *     {@link OH_HTTP_PERMISSION_DENIED} 201 -if permission is denied.
 * @permission ohos.permission.INTERNET
 * @since 24
 */
int32_t OH_Http_RemoveInterceptor(struct OH_Http_Interceptor *interceptor);

/**
 * @brief Removes all HTTP interceptors of a specified group ID.
 *
 * @param groupId http global interceptor group id
 * @return {@link OH_HTTP_RESULT_OK} 0 -if the operation is successful.
 *     {@link OH_HTTP_PERMISSION_DENIED} 201 -if permission is denied.
 * @permission ohos.permission.INTERNET
 * @note The groupId is allocated and managed by the application itself when creating
 *     interceptors. If multiple modules within the application need to use interceptors,
 *     the application must properly allocate and manage groupId to avoid conflicts.
 *     Conflicts in groupId between internal modules may lead to accidental deletion
 *     of interceptors when calling this function.
 * @since 24
 */
int32_t OH_Http_RemoveAllInterceptors(int32_t groupId);

/**
 * @brief Enables all HTTP interceptors of a specified group ID.
 *
 * @param groupId http global interceptor group id
 * @return {@link OH_HTTP_RESULT_OK} 0 -if the operation is successful.
 *     {@link OH_HTTP_PERMISSION_DENIED} 201 -if permission is denied.
 * @permission ohos.permission.INTERNET
 * @since 24
 */
int32_t OH_Http_StartAllInterceptors(int32_t groupId);

/**
 * @brief Disables all HTTP interceptors of a specified group ID.
 *
 * @param groupId http global interceptor group id
 * @return {@link OH_HTTP_RESULT_OK} 0 -if the operation is successful.
 *     {@link OH_HTTP_PERMISSION_DENIED} 201 -if permission is denied.
 * @permission ohos.permission.INTERNET
 * @since 24
 */
int32_t OH_Http_StopAllInterceptors(int32_t groupId);

/**
 * @brief Gets the complete performance time information of the HTTP response in the interceptor processing function
 * callback.
 *
 * <br>-This interface can be invoked only in the callback of the interceptor in the response phase(OH_STAGE_RESPONSE),
 * and the response must be the response pointer transferred in the callback.
 * <br>response is held by the network kit and is valid only in the callback function. After the callback function is
 * returned, the response is invalid and cannot be released by the caller.
 * <br>- TimingInfo does not need to be initialized before invoking the interface. When the interface is successfully
 * invoked, all fields are filled. If the interface fails to be invoked, the timingInfo remains unchanged.
 * <br>- dnsTiming, tcpTiming, tlsTiming, firstSendTiming, firstReceiveTiming, totalFinishTiming,
 * <br>redirectTiming is the same as the value of the performanceTiming field in the response structure.
 * <br>responseHeaderTiming, responseBodyTiming,
 * <br>totalTiming is timed by the Network Kit during callback. This parameter is valid only when an enabled response
 * interceptor exists when the request is initiated.
 * <br>The value is 0 when the response interceptor is not enabled when the request is initiated.
 * <br>- This interface can only be invoked synchronously in the thread where the interceptor processing function
 * callback is located. A new thread is started in the callback or
 * <br>Invoke this interface asynchronously. As a result, the input parameter response pointer is null, and error code
 * 401 is returned.
 *
 *
 * @param response [in] Pointer to the {@link OH_Http_Interceptor_Response} structure for the HTTP response
 *     transferred by the interceptor in function callback. The value cannot be NULL. This pointer is held by the
 *     network kit and is valid only in the callback function. After the callback function is returned, it becomes
 *     invalid and cannot be released by the caller.
 * @param timingInfo [out] Pointer to the {@link OH_Http_PerformanceTimingInfo} structure for receiving performance
 *     time information. The value cannot be NULL. You do not need to initialize the parameters before invoking the
 *     interface. If the interface is successfully invoked, the fields are filled in. If the interface fails to be
 *     invoked, the structure remains unchanged.
 * @return <ul><li>If the return value is 0, the execution is successful. </li>
 *     <li>If the return value is 401, it indicates that the parameter is incorrect. For example, if the pointer is
 *     NULL, it is not invoked in the callback of the interceptor processing function,
 *     The response is not created by the network kit, or the performance time information in the input parameter of the
 *     response is unavailable.
 *     For details about the error codes, see {@link OH_HTTP_RESULT_OK} and {@link OH_HTTP_PARAMETER_ERROR}. </li></ul>
 * @since 26.1.0
 */
int32_t OH_Http_GetResponsePerformanceTimingInfo(
    const struct OH_Http_Interceptor_Response *response,
    OH_Http_PerformanceTimingInfo *timingInfo
);

/**
 * @brief Obtains the extended connection information of the HTTP response in the interceptor processing function
 * callback.
 *
 * <br>-This interface can be invoked only in the callback of the interceptor in the response phase(OH_STAGE_RESPONSE),
 * and the response must be the response pointer transferred in the callback.
 * <br>response is held by the network kit and is valid only in the callback function. After the callback function is
 * returned, the response is invalid and cannot be released by the caller.
 * <br>- The info does not need to be initialized before the invoking. When the invoking is successful, the fields are
 * filled. The info remains unchanged when the call fails.
 * <br>- This interface can only be invoked synchronously in the thread where the interceptor processing function
 * callback is located. A new thread is started in the callback or
 * <br>Invoke this interface asynchronously. As a result, the input parameter response pointer is null, and error code
 * 401 is returned.
 * <br>- For plaintext HTTP connections, the tlsVersion field in info is
 * <br>{@link OH_HTTP_TLS_VERSION_DEFAULT}: The cipherSuite field is an empty string.
 *
 *
 * @param response [in] Pointer to the {@link OH_Http_Interceptor_Response} structure for the HTTP response
 *     transferred by the interceptor in function callback. The value cannot be NULL. This pointer is held by the
 *     network kit and is valid only in the callback function. After the callback function is returned, it becomes
 *     invalid and cannot be released by the caller.
 * @param info [out] Pointer to the {@link OH_Http_ConnectionExtraInfo} structure for receiving connection
 *     information. The value cannot be NULL. You do not need to initialize the parameters before invoking the
 *     interface. If the interface is successfully invoked, the fields are filled in. If the interface fails to be
 *     invoked, the structure remains unchanged.
 * @return <ul><li>If the return value is 0, the execution is successful. </li>
 *     <li>If the return value is 401, it indicates that the parameter is incorrect. For example, if the pointer is
 *     NULL, it is not invoked in the callback of the interceptor processing function,
 *     or the response was not created by the Network Kit, or the connection information is not available). For details
 *     about error codes, see.
 *     {@link OH_HTTP_RESULT_OK} and {@link OH_HTTP_PARAMETER_ERROR}. </li></ul>
 * @since 26.1.0
 */
int32_t OH_Http_GetResponseConnectionExtraInfo(
    const struct OH_Http_Interceptor_Response *response,
    OH_Http_ConnectionExtraInfo *info
);

#ifdef __cplusplus
}
#endif
#endif // HTTP_INTERCEPTOR_H

/** @} */
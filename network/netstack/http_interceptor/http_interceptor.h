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
 * @brief Defines the APIs of the HTTP global interceptor module, which includes read-only interceptors and writable
 * interceptors. With global read-only interceptors, you can monitor all HTTP requests initiated by the application
 * through supported system network components to implement the logging feature. With global writable interceptors,
 * you can add custom logic to modify the request headers, response headers, and response bodies of HTTP requests
 * initiated by the application through supported system network components.
 *
 * - Read-only interceptors are supported since API version 24. Writable interceptors are supported since API
 *   version 26.0.0.
 * - **Restrictions on read-only interceptors**: Do not modify the request and response content or release the pointer
 *   in a read-only interceptor. Even if you modify the content, the modification will not take effect on the request,
 *   but may affect the subsequent read-only interceptors' reading of the data packet content. In addition, setting
 *   **OH_ABORT** in a read-only interceptor will not take effect.
 * - **Supported components**:
 *   - Read-only interceptors currently support **\@ohos.net.http**, **net_http.h**, **rcp**, and
 *     **\@ohos.request.cacheDownload**.
 *   - Writable interceptors currently support **\@ohos.net.http** and **net_http.h**.
 *
 * - **Trigger conditions**:
 *   - The intermediate process of automatic redirection is not intercepted (only the final response is exposed).
 *   - The response when a cache hit occurs is not intercepted (because there is no actual network request).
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
 * > **NOTE**
 * > - Currently, only read-only response (OH_STAGE_RESPONSE) interceptors are supported.
 * > - After an interceptor is added, it takes effect continuously. You need to explicitly call APIs to release
 * >   resources. You can call {@link OH_Http_RemoveInterceptor} to remove a single interceptor, or call
 * >   {@link OH_Http_RemoveAllInterceptors} to remove an entire interceptor group to release resources.
 * > - On-demand startup control is supported. If the **enabled** property of the interceptor
 * >   {@link OH_Http_Interceptor} is set to **0**, the interceptor will not start immediately after the add API is
 * >   called. You need to call {@link OH_Http_StartAllInterceptors} later to enable the interceptor. If the
 * >   **enabled** property is set to **1**, you can also call {@link OH_Http_StopAllInterceptors} to disable the
 * >   interceptor.
 *
 * @param interceptor Pointer to the {@link OH_Http_Interceptor} struct, which is the interceptor to add.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter. For example, the pointer is **nullptr**, or the added interceptor type is not
 *     supported.</li></ul>
 *     For details about the error codes, see {@link OH_HTTP_RESULT_OK}, {@link OH_HTTP_PERMISSION_DENIED}, and
 *     {@link OH_HTTP_PARAMETER_ERROR}.
 * @permission ohos.permission.INTERNET
 * @since 24
 */
int32_t OH_Http_AddReadOnlyInterceptor(struct OH_Http_Interceptor *interceptor);

/**
 * @brief Adds a global writable HTTP interceptor.
 *
 * > **NOTE**
 * > - After an interceptor is added, it takes effect continuously. You need to explicitly call APIs to release
 * >   resources. You can call {@link OH_Http_RemoveInterceptor} to remove a single interceptor, or call
 * >   {@link OH_Http_RemoveAllInterceptors} to remove an entire interceptor group to release resources.
 * > - On-demand startup control is supported. If the **enabled** property of the interceptor
 * >   {@link OH_Http_Interceptor} is set to **0**, the interceptor will not start immediately after the add API is
 * >   called. You need to call {@link OH_Http_StartAllInterceptors} later to enable the interceptor. If the
 * >   **enabled** property is set to **1**, you can also call {@link OH_Http_StopAllInterceptors} to disable the
 * >   interceptor.
 *
 * @param interceptor Pointer to the {@link OH_Http_Interceptor} struct to be added.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter. For example, the pointer is **nullptr** or the added interceptor type is not
 *     supported.</li></ul>
 *     For details about the error codes, see {@link OH_HTTP_RESULT_OK}, {@link OH_HTTP_PERMISSION_DENIED}, and
 *     {@link OH_HTTP_PARAMETER_ERROR}.
 * @permission ohos.permission.INTERNET
 * @since 26.0.0
 */
int32_t OH_Http_AddWritableInterceptor(struct OH_Http_Interceptor *interceptor);

/**
 * @brief Removes a specified global HTTP interceptor.
 *
 * @param interceptor Pointer to the {@link OH_Http_Interceptor} struct to be removed.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter. For example, the pointer is **nullptr**.</li></ul>
 *     For details about the error codes, see {@link OH_HTTP_RESULT_OK}, {@link OH_HTTP_PERMISSION_DENIED}, and
 *     {@link OH_HTTP_PARAMETER_ERROR}.
 * @permission ohos.permission.INTERNET
 * @since 24
 */
int32_t OH_Http_RemoveInterceptor(struct OH_Http_Interceptor *interceptor);

/**
 * @brief Removes all HTTP interceptors of a specified group ID. - The group ID is allocated and managed by the
 * application when the interceptors are created. - If multiple modules in the application use interceptors,
 * you must properly set group IDs to avoid conflicts. - If a group ID conflict occurs, interceptors of other
 * modules may be deleted unexpectedly when this function is called.
 *
 * > **NOTE**
 * > The groupId is allocated and managed by the application itself when creating interceptors. If multiple modules
 * > within the application need to use interceptors, the application must properly allocate and manage groupId to
 * > avoid conflicts. Conflicts in groupId between internal modules may lead to accidental deletion of interceptors
 * > when calling this function.
 *
 * @param groupId Interceptor group ID.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li></ul>
 *     For details about the error codes, see {@link OH_HTTP_RESULT_OK} and {@link OH_HTTP_PERMISSION_DENIED}.
 * @permission ohos.permission.INTERNET
 * @since 24
 */
int32_t OH_Http_RemoveAllInterceptors(int32_t groupId);

/**
 * @brief Enables all HTTP interceptors of a specified group ID. - Call {@link OH_Http_StopAllInterceptors} to stop the
 * interceptors.
 *
 * @param groupId Interceptor group ID.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li></ul>
 *     For details about the error codes, see {@link OH_HTTP_RESULT_OK} and {@link OH_HTTP_PERMISSION_DENIED}.
 * @permission ohos.permission.INTERNET
 * @since 24
 */
int32_t OH_Http_StartAllInterceptors(int32_t groupId);

/**
 * @brief Disables all HTTP interceptors of a specified group ID. - Call {@link OH_Http_StartAllInterceptors} to enable
 * the interceptors again.
 *
 * @param groupId Interceptor group ID.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li></ul>
 *     For details about the error codes, see {@link OH_HTTP_RESULT_OK} and {@link OH_HTTP_PERMISSION_DENIED}.
 * @permission ohos.permission.INTERNET
 * @since 24
 */
int32_t OH_Http_StopAllInterceptors(int32_t groupId);

/**
 * @brief Gets the complete performance timing information of an HTTP response inside the
 * interceptor handler callback.
 *
 * @param response [in] HTTP response passed to the interceptor handler, pointer to
 *     {@link OH_Http_Interceptor_Response}. Must not be NULL. The pointer is owned by the
 *     Network Kit and is only valid inside the interceptor handler callback; it becomes
 *     invalid after the callback returns, and must not be released by the caller.
 * @param timingInfo [out] Pointer to {@link Http_PerformanceTimingInfo} to receive the timing
 *     data. Must not be NULL. No initialization is required before the call; the fields are
 *     filled on success. On failure, the structure is left unchanged. The timing values are
 *     only valid inside the interceptor handler callback, and become invalid after the
 *     callback returns.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**401**: Invalid parameter. The parameter is invalid, or the response is not created by the network kit, or
 *     the timing information is not available.</li></ul>
 *     For details about the error codes, see {@link OH_HTTP_RESULT_OK} and {@link OH_HTTP_PARAMETER_ERROR}.
 * @see This function can only be called inside the interceptor handler callback with the
 *     response pointer passed to the handler. The response pointer is invalid after the
 *     callback returns, so does the timing information.
 * @since 26.1.0
 */
int32_t OH_Http_GetResponsePerformanceTimingInfo(const struct OH_Http_Interceptor_Response *response,
                                                 struct Http_PerformanceTimingInfo *timingInfo);

/**
 * @brief Gets the extra connection information of an HTTP response inside the interceptor
 * handler callback.
 *
 * @param response [in] HTTP response passed to the interceptor handler, pointer to
 *     {@link OH_Http_Interceptor_Response}. Must not be NULL. The pointer is owned by the
 *     Network Kit and is only valid inside the interceptor handler callback; it becomes
 *     invalid after the callback returns, and must not be released by the caller.
 * @param info [out] Pointer to {@link Http_ConnectionExtraInfo} to receive the connection
 *     information. Must not be NULL. No initialization is required before the call; the
 *     fields are filled on success. On failure, the structure is left unchanged. The
 *     connection information is only valid inside the interceptor handler callback, and
 *     becomes invalid after the callback returns.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**401**: Invalid parameter. The parameter is invalid, or the response is not created by the network kit, or
 *     the connection information is not available.</li></ul>
 *     For details about the error codes, see {@link OH_HTTP_RESULT_OK} and {@link OH_HTTP_PARAMETER_ERROR}.
 * @see This function can only be called inside the interceptor handler callback with the
 *     response pointer passed to the handler. The response pointer is invalid after the
 *     callback returns, so does the connection information.
 * @since 26.1.0
 */
int32_t OH_Http_GetResponseConnectionExtraInfo(const struct OH_Http_Interceptor_Response *response,
                                               struct Http_ConnectionExtraInfo *info);

#ifdef __cplusplus
}
#endif
#endif // HTTP_INTERCEPTOR_H

/** @} */
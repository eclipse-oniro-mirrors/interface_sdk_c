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
 * @brief 添加一个HTTP全局只读拦截器。
 *
 * - 当前仅支持只读响应（OH_STAGE_RESPONSE）拦截器。
 * - 拦截器添加后将持续生效，开发者需显式调用接口释放资源。可调用{@link OH_Http_RemoveInterceptor}移除单个拦截器，
 *   或调用{@link OH_Http_RemoveAllInterceptors}移除整组拦截器以释放资源。
 * - 支持按需启动控制。若拦截器{@link OH_Http_Interceptor}的`enabled`属性设为0，调用添加接口后拦截器不会立即启动，
 *   后续需调用{@link OH_Http_StartAllInterceptors}接口以启用拦截器。若`enabled`属性设为1，
 *   也可调用{@link OH_Http_StopAllInterceptors}接口以停用拦截器。
 *
 * @param interceptor 待添加的拦截器，指向OH_Http_Interceptor结构体的指针。
 * @return 返回值为0表示执行成功；<br>201表示权限被拒绝；<br>401表示参数错误（如指针为nullptr，
 *     或不支持所添加的拦截器类型）。<br>详细错误码请参考{@link OH_HTTP_RESULT_OK}、{@link OH_HTTP_PERMISSION_DENIED}
 *     和{@link OH_HTTP_PARAMETER_ERROR}。
 * @permission ohos.permission.INTERNET
 * @since 24
 */
int32_t OH_Http_AddReadOnlyInterceptor(struct OH_Http_Interceptor *interceptor);

/**
 * @brief 添加一个HTTP全局可修改拦截器。
 *
 * - 拦截器添加后将持续生效，开发者需显式调用接口释放资源。可调用{@link OH_Http_RemoveInterceptor}移除单个拦截器，
 *   或调用{@link OH_Http_RemoveAllInterceptors}移除整组拦截器以释放资源。
 * - 支持按需启动控制。若拦截器{@link OH_Http_Interceptor}的`enabled`属性设为0，调用添加接口后拦截器不会立即启动，
 *   后续需调用{@link OH_Http_StartAllInterceptors}接口以启用拦截器。若`enabled`属性设为1，也可调用
 *   {@link OH_Http_StopAllInterceptors}接口以停用拦截器。
 *
 * @param interceptor 待添加的拦截器，指向OH_Http_Interceptor结构体的指针。
 * @return 返回值为0表示执行成功；
 *     <br>201表示权限被拒绝；
 *     <br>401表示参数错误（如指针为nullptr，或不支持所添加的拦截器类型）。
 *     <br>详细错误码请参考{@link OH_HTTP_RESULT_OK}、{@link OH_HTTP_PERMISSION_DENIED}和{@link OH_HTTP_PARAMETER_ERROR}。
 * @permission ohos.permission.INTERNET
 * @since 26.0.0
 */
int32_t OH_Http_AddWritableInterceptor(struct OH_Http_Interceptor *interceptor);

/**
 * @brief 删除指定的HTTP全局拦截器。
 *
 * @param interceptor 待删除的拦截器，指向OH_Http_Interceptor结构体的指针。
 * @return 返回值为0表示执行成功；<br>201表示权限被拒绝；<br>401表示参数错误（如指针为 nullptr）。
 *     <br>详细错误码请参考{@link OH_HTTP_RESULT_OK}、{@link OH_HTTP_PERMISSION_DENIED}和{@link OH_HTTP_PARAMETER_ERROR}。
 * @permission ohos.permission.INTERNET
 * @since 24
 */
int32_t OH_Http_RemoveInterceptor(struct OH_Http_Interceptor *interceptor);

/**
 * @brief 删除指定组ID的所有HTTP拦截器。
 *
 * - 组ID由应用在创建拦截器时自行分配和管理。
 * - 若应用内部多个模块使用拦截器，必须合理规划组ID，避免冲突。
 * - 组ID冲突可能导致调用此函数时意外删除其他模块的拦截器。
 *
 * @param groupId 拦截器组ID。
 * @return 返回值为0表示执行成功；<br>201表示权限被拒绝。
 *     <br>详细错误码请参考{@link OH_HTTP_RESULT_OK}和{@link OH_HTTP_PERMISSION_DENIED}。
 * @permission ohos.permission.INTERNET
 * @since 24
 */
int32_t OH_Http_RemoveAllInterceptors(int32_t groupId);

/**
 * @brief 启用指定组ID的所有HTTP拦截器。
 *
 * - 调用{@link OH_Http_StopAllInterceptors}停止拦截器。
 *
 * @param groupId 拦截器组ID。
 * @return 返回值为0表示执行成功；<br>201表示权限被拒绝。
 *     <br>详细错误码请参考{@link OH_HTTP_RESULT_OK}和{@link OH_HTTP_PERMISSION_DENIED}。
 * @permission ohos.permission.INTERNET
 * @since 24
 */
int32_t OH_Http_StartAllInterceptors(int32_t groupId);

/**
 * @brief 停用指定组ID的所有HTTP拦截器。
 *
 * - 调用{@link OH_Http_StartAllInterceptors}重新启用拦截器。
 *
 * @param groupId 拦截器组ID。
 * @return 返回值为0表示执行成功；<br>201表示权限被拒绝。
 *     <br>详细错误码请参考{@link OH_HTTP_RESULT_OK}和{@link OH_HTTP_PERMISSION_DENIED}。
 * @permission ohos.permission.INTERNET
 * @since 24
 */
int32_t OH_Http_StopAllInterceptors(int32_t groupId);

/**
 * @brief 中获取HTTP响应的完整性能计时信息
 * 拦截器处理程序回调。
 *
 * @param response HTTP响应传递给拦截器处理程序，指针指向
 * {@link Http_Interceptor_Response}。不能为NULL。
 * @param timingInfo {@link Http_PerformanceTimingInfo}指针，用于接收定时数据。
 * 不能为NULL。
 * @return {@link OH_HTTP_RESULT_OK} 0 -如果操作成功。
 *     <br>{@link OH_HTTP_PARAMETER_ERROR} 401 -如果参数无效，或者响应不是由网络工具包创建，或时序信息不可用。
 * @see This function can only be called inside the interceptor handler callback with the
 *     response pointer passed to the handler. The response pointer is invalid after the
 *     callback returns, so does the timing information.
 * @since 26.1.0
 */
int32_t OH_Http_GetResponsePerformanceTimingInfo(const struct OH_Http_Interceptor_Response *response,
                                                 struct Http_PerformanceTimingInfo *timingInfo);

/**
 * @brief 获取拦截器内部HTTP响应的额外连接信息
 * handler回调。
 *
 * @param response HTTP响应传递给拦截器处理程序，指针指向{@link Http_Interceptor_Response}。不能为NULL。
 * @param info 指向{@link Http_ConnectionExtraInfo}的指针，用于接收连接信息。不能为NULL。
 * @return {@link OH_HTTP_RESULT_OK} 0 -如果操作成功。
 *     <br>{@link OH_HTTP_PARAMETER_ERROR} 401 -如果参数无效，或者响应不是由网络工具包创建，或连接信息不可用。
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
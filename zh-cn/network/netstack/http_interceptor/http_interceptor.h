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
 * @file http_interceptor.h
 * @brief 定义HTTP全局拦截器模块的接口，分为只读拦截器与可修改拦截器两类。
 * 通过全局只读拦截器，开发者可以监控应用内部通过所支持的系统网络组件发起的所有HTTP请求，实现日志记录功能。
 * 通过全局可修改拦截器，开发者可以添加自定义逻辑，修改应用内部通过所支持的系统网络组件发起的HTTP请求的请求头、响应头和响应体。
 *
 * - 只读拦截器自API版本24起支持，可修改拦截器自API版本26.0.0起支持。
 * - **只读拦截器限制**：请勿在只读拦截器中修改请求和响应内容或释放指针。即使修改内容，也不会对请求生效，
 *   但可能影响后续只读拦截器读取数据包内容。此外，在只读拦截器中设置**OH_ABORT**不会生效。
 * - **支持的组件**：
 *   - 只读拦截器当前支持**\@ohos.net.http**、**net_http.h**、**rcp**和**\@ohos.request.cacheDownload**。
 *   - 可修改拦截器当前支持**\@ohos.net.http**和**net_http.h**。
 *
 * - **触发条件**：
 *   - 不拦截自动重定向的中间过程（仅暴露最终响应）。
 *   - 不拦截缓存命中时的响应（因无实际的网络请求）。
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
 * @return 返回值为0表示执行成功；<br>201表示权限被拒绝；<br>401表示参数错误（如指针为nullptr）。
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
 * @brief 获取拦截器处理函数回调中HTTP响应的完整性能时间信息。
 *
 * <br>- 该接口仅支持在响应阶段（OH_STAGE_RESPONSE）拦截器回调中调用，且response必须为回调传入的响应指针。
 * <br>response由Network Kit持有，仅在回调函数内部有效，回调返回后失效，调用方不得释放。
 * <br>- 调用前无需初始化timingInfo，调用成功时会填充各字段；调用失败时timingInfo保持不变。
 * <br>- timingInfo返回的dnsTiming、tcpTiming、tlsTiming、firstSendTiming、firstReceiveTiming、totalFinishTiming、
 * <br>redirectTiming与响应结构体response的performanceTiming字段中同名项的取值相同；
 * <br>responseHeaderTiming、responseBodyTiming、
 * <br>totalTiming在回调时由Network Kit自行计时，仅当请求发起时已存在启用的响应拦截器时才有意义；
 * <br>未在请求发起时启用响应拦截器时为0。
 * <br>- 该接口只能在拦截器处理函数回调所在线程内同步调用，在回调内另起新线程或
 * <br>异步调用该接口会导致入参response指针为空，返回401错误码。
 *
 * @param response [in] 拦截器处理函数回调中传入的HTTP响应，指向
 *     {@link OH_Http_Interceptor_Response}结构体的指针，不能为NULL。该指针由Network Kit持有，
 *     仅在回调函数内部有效，回调返回后失效，调用方不得释放。
 * @param timingInfo [out] 指向用于接收性能时间信息的
 *     {@link OH_Http_PerformanceTimingInfo}结构体的指针，不能为NULL。调用前无需初始化，
 *     调用成功时会填充各字段，调用失败时结构体保持不变。
 * @return <ul><li>返回值为0表示执行成功。</li>
 *     <li>返回值为401表示参数错误（如指针为NULL，不在拦截器处理函数回调中调用，
 *     或响应并非由Network Kit创建，或response入参中的性能时间信息不可用）。
 *     详细错误码请参考{@link OH_HTTP_RESULT_OK}和{@link OH_HTTP_PARAMETER_ERROR}。</li></ul>
 * @since 26.1.0
 */
int32_t OH_Http_GetResponsePerformanceTimingInfo(
    const struct OH_Http_Interceptor_Response *response,
    OH_Http_PerformanceTimingInfo *timingInfo
);

/**
 * @brief 获取拦截器处理函数回调中HTTP响应的扩展连接信息。
 *
 * <br>- 该接口仅支持在响应阶段（OH_STAGE_RESPONSE）拦截器回调中调用，且response必须为回调传入的响应指针。
 * <br>response由Network Kit持有，仅在回调函数内部有效，回调返回后失效，调用方不得释放。
 * <br>- 调用前无需初始化info，调用成功时会填充各字段；调用失败时info保持不变。
 * <br>- 该接口只能在拦截器处理函数回调所在线程内同步调用，在回调内另起新线程或
 * <br>异步调用该接口会导致入参response指针为空，返回401错误码。
 * <br>- 对于明文HTTP连接，info中的tlsVersion字段为
 * <br>{@link OH_HTTP_TLS_VERSION_DEFAULT}，cipherSuite字段为空字符串。
 *
 * @param response [in] 拦截器处理函数回调中传入的HTTP响应，指向
 *     {@link OH_Http_Interceptor_Response}结构体的指针，不能为NULL。该指针由Network Kit持有，
 *     仅在回调函数内部有效，回调返回后失效，调用方不得释放。
 * @param info [out] 指向用于接收连接信息的
 *     {@link OH_Http_ConnectionExtraInfo}结构体的指针，不能为NULL。调用前无需初始化，
 *     调用成功时会填充各字段，调用失败时结构体保持不变。
 * @return <ul><li>返回值为0表示执行成功。</li>
 *     <li>返回值为401表示参数错误（如指针为NULL，不在拦截器处理函数回调中调用，
 *     或响应并非由Network Kit创建，或连接信息不可用）。详细错误码请参考
 *     {@link OH_HTTP_RESULT_OK}和{@link OH_HTTP_PARAMETER_ERROR}。</li></ul>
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
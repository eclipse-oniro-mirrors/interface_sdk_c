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
 * @file net_trafficfilter.h
 * @brief 声明网络流量过滤与重定向功能的C接口。该头文件提供创建和销毁报文控制器、注册报文回调、添加和清除过滤规则，以及创建和销毁流量重定向器、添加和清除重定向规则的接口。
 * <br>适用于需要在系统层面对网络数据包进行拦截、过滤和重定向的应用场景。
 *
 * @library libnet_trafficfilter.so
 * @kit NetworkKit
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @syscap SystemCapability.Communication.NetManager.NetFirewall
 * @since 26.0.0
 */

#ifndef NET_TRAFFICFILTER_H
#define NET_TRAFFICFILTER_H

#include "net_trafficfilter_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 创建流量重定向实例，用于将TCP流量重定向到代理服务器。
 * 资源管理：必须调用{@link OH_TrafficFilter_DestroyRedirector}释放资源。
 * 如果该函数失败，不会返回有效的重定向器。
 *
 * @param group_id 重定向链标识符。这是应用内的逻辑分组ID。同一应用内的多个重定向器可以使用不同的group_id。
 *     不同应用的相同group_id会自动隔离。有效范围为[{@link OH_TRAFFICFILTER_MIN_GROUP_ID}, {@link OH_TRAFFICFILTER_MAX_GROUP_ID}]，包含两个边界。
 *     如果group_id超出此范围，该函数返回 {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。
 * @param priority 优先级。决定不同group_id链之间的执行顺序，数值越小越先执行。
 *     注意：重定向器优先级高于报文过滤器优先级。
 *     有效范围为[{@link OH_TRAFFICFILTER_MIN_PRIORITY}, {@link OH_TRAFFICFILTER_MAX_PRIORITY}]，包含两个边界。
 *     如果priority超出此范围，该函数返回{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。
 * @param redirector 出参，成功时为重定向句柄。
 * @return {@link OH_TRAFFICFILTER_OK} - 成功。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_GROUP_ID_IN_USE} - group_id已存在。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - 参数错误。
 * @release TrafficFilter/OH_TrafficFilter_DestroyRedirector {redirector}
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.0
 */
int32_t OH_TrafficFilter_CreateRedirector(
    uint32_t group_id,
    uint32_t priority,
    OH_TrafficFilter_Redirector** redirector
);

/**
 * @brief 销毁重定向实例并释放相关资源（包括规则），调用后句柄将失效。
 *
 * @param redirector OH_TrafficFilter_Redirector句柄。
 * @return {@link OH_TRAFFICFILTER_OK} - 成功。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - redirector为NULL。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND} - 未找到指定的重定向器句柄。
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.0
 */
int32_t OH_TrafficFilter_DestroyRedirector(OH_TrafficFilter_Redirector* redirector);

/**
 * @brief 添加TCP流量重定向规则，将匹配的流量重定向到指定的代理服务器。
 * 如需清除重定向规则，需要调用{@link OH_TrafficFilter_ClearRedirectRule}。
 *
 * @param redirector OH_TrafficFilter_Redirector句柄。
 * @param rule 重定向规则。不能为NULL。
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - 成功。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - redirector或rule为NULL。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_TOO_MANY_RULES} - 规则数量过多。</li></ul>
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.0
 */
int32_t OH_TrafficFilter_AddRedirectRule(
    OH_TrafficFilter_Redirector* redirector,
    const OH_TrafficFilter_RedirectRule* rule
);

/**
 * @brief 清除所有重定向规则。
 *
 * @param redirector OH_TrafficFilter_Redirector句柄。
 * @return {@link OH_TRAFFICFILTER_OK} - 成功。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - redirector为NULL。
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.0
 */
int32_t OH_TrafficFilter_ClearRedirectRule(OH_TrafficFilter_Redirector* redirector);

/**
 * @brief 添加一条UDP TPROXY重定向规则，将匹配的UDP报文透明重定向到
 * 重定向实例的本地监听Socket。
 * 规则添加成功后，可通过{@link OH_TrafficFilter_GetTproxyFd}获取透明监听Socket
 * 的文件描述符并接收重定向报文。
 * 删除规则请调用{@link OH_TrafficFilter_ClearRedirectRule}。
 *
 * @param redirector [in] OH_TrafficFilter_Redirector句柄。不能为NULL。
 * @param rule [in] UDP TPROXY重定向规则，由{@link OH_TrafficFilter_UdpTproxyRule}描述。不能为NULL。
 * @return {@link OH_TRAFFICFILTER_OK} - 成功。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - redirector或rule为NULL，或规则参数不合法。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_TOO_MANY_RULES} - 规则数量超过上限。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_TPROXY_ERROR} - TPROXY资源分配或规则下发失败，或服务不可用。
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.1.0
 */
int32_t OH_TrafficFilter_AddUdpTproxyRule(
    OH_TrafficFilter_Redirector* redirector,
    const OH_TrafficFilter_UdpTproxyRule* rule
);

/**
 * @brief 获取重定向实例的UDP透明监听Socket文件描述符。
 * 透明监听Socket在第一条UDP重定向规则添加成功后创建。
 * 返回的fd是重定向实例透明Socket的副本，由调用方持有；
 * 不再需要时，调用方必须调用close()关闭该fd。
 * 销毁重定向实例时，仅关闭该实例持有的Socket，不会关闭本接口返回的fd副本。
 * 返回的fd可通过recvmsg()接收重定向的UDP报文，报文原始目的地址通过IP_ORIGDSTADDR或
 * IPV6_ORIGDSTADDR辅助控制消息获取。
 *
 * @param redirector [in] OH_TrafficFilter_Redirector句柄。不能为NULL。
 * @param fd [out] 出参，成功时为UDP透明监听Socket文件描述符，失败时为-1。不能为NULL。
 * @return {@link OH_TRAFFICFILTER_OK} - 成功。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限，或重定向实例不属于调用方。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - redirector或fd为NULL。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND} - 未找到重定向实例句柄。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_TPROXY_ERROR} - 未添加UDP重定向规则、
 *     复制透明Socket文件描述符失败或服务不可用。
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.1.0
 */
int32_t OH_TrafficFilter_GetTproxyFd(OH_TrafficFilter_Redirector* redirector, int32_t* fd);

/**
 * @brief 根据网络连接信息查询对应的进程信息。
 * 通过源IP、目的IP、源端口、目的端口和协议类型组成的五元组连接信息，查询发起该连接的进程信息。
 *
 * @param connection_info 输入的连接信息。
 * @param process_info 输出的进程信息。
 * @return {@link OH_TRAFFICFILTER_OK} - 成功。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - 输入参数无效。
 *     <br>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND} - 未找到进程。
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.0
 */
int32_t OH_TrafficFilter_QueryProcess(
    const OH_TrafficFilter_ConnectionInfo* connection_info,
    OH_TrafficFilter_ProcessInfo* process_info
);
/**
 * @brief 设置报文过滤规则
 * 向控制器链添加报文过滤规则。
 * 仅匹配规则的报文会被拦截并发送到回调函数。
 * @param controller [in] OH_TrafficFilter_PacketController句柄。
 * @param rule [in] 过滤规则。不能为NULL。
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - 成功。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - controller或rule为NULL。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_TOO_MANY_RULES} - 规则数量过多。</li></ul>
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.1
 */
int32_t OH_TrafficFilter_AddPacketRule(
    OH_TrafficFilter_PacketController* controller,
    const OH_TrafficFilter_FilterRule* rule
);

/**
 * @brief 清除控制器中的所有报文过滤规则。
 *
 * @param controller [in] OH_TrafficFilter_PacketController句柄。
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - 成功。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - controller为NULL。</li></ul>
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.1
 */
int32_t OH_TrafficFilter_ClearPacketRule(OH_TrafficFilter_PacketController* controller);

/**
 * @brief 创建报文控制器实例。
 * 创建用于拦截和过滤网络报文的报文控制器。
 * 资源管理：该实例占用系统资源。
 * 必须调用{@link OH_TrafficFilter_DestroyPacketController}释放资源。
 * 如果该函数失败，不会返回有效的控制器。
 *
 * @param groupId [in] 过滤链标识符。
 *     这是应用内的逻辑分组ID。
 *     同一应用内的多个控制器可以使用不同的groupId。
 *     不同应用的相同groupId会自动隔离。
 * @param priority [in] 优先级（决定不同groupId链之间的执行顺序，数值越小越先执行）。
 * @param config [in] 配置参数（可以为NULL以使用默认配置）。
 * @param controller [out] 出参，<ul><li>成功时为报文控制器句柄。</li></ul>
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - 成功。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_GROUP_ID_IN_USE} - groupId已存在。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - priority无效。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NFQUEUE_ERROR} - NFQueue初始化失败。</li></ul>
 *
 * @release TrafficFilter/OH_TrafficFilter_DestroyPacketController {controller}
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.1
 */
int32_t OH_TrafficFilter_CreatePacketController(
    uint32_t groupId,
    uint32_t priority,
    const OH_TrafficFilter_Config* config,
    OH_TrafficFilter_PacketController** controller
);

/**
 * @brief 销毁报文控制器实例。
 * 销毁控制器并释放相关资源，包括规则和回调。
 * 调用此函数后，句柄将失效，请勿再次使用。
 *
 * @param controller [in] OH_TrafficFilter_PacketController句柄。
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - 成功。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - controller为NULL。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND} - 未找到指定的控制器句柄。</li></ul>
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.1
 */
int32_t OH_TrafficFilter_DestroyPacketController(OH_TrafficFilter_PacketController* controller);
/**
 * @brief 注册报文回调函数。
 * 注册回调函数以处理拦截的报文。
 * 当报文匹配过滤规则时，将触发该回调。
 *
 * @param controller [in] OH_TrafficFilter_PacketController句柄。不能为NULL。
 * @param callback [in] 回调函数指针。不能为NULL。
 * @param userData [in] 用户数据（将在回调中传回）。
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - 成功。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - controller或callback为NULL。</li></ul>
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.1
 */
int32_t OH_TrafficFilter_RegisterPacketCallback(
    OH_TrafficFilter_PacketController* controller,
    OH_TrafficFilter_PacketCallback callback,
    void* userData
);

/**
 * @brief 注销当前的报文回调函数。
 * 调用此函数后，将不再向回调传递报文。
 *
 * @param controller [in] OH_TrafficFilter_PacketController句柄。
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - 成功。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - controller为NULL。</li></ul>
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.1
 */
int32_t OH_TrafficFilter_UnregisterPacketCallback(OH_TrafficFilter_PacketController* controller);

/**
 * @brief 创建旁路抓包会话，用于将匹配过滤条件的报文副本发送到应用进程。
 * 旁路抓包会话由一个过滤规则和一个独立的内核环形缓冲区组成，用于在不影响原始报文转发的前提下，
 * 将匹配过滤条件的报文副本发送到应用进程。会话创建后，过滤规则和环形缓冲区由系统创建，
 * 环形缓冲区的文件描述符由系统内部持有和使用，不向调用者提供；抓包记录通过
 * {@link OH_TrafficFilter_RegisterCaptureCallback}注册的回调发送。
 *
 * 资源管理：每个会话占用一个系统环形缓冲区槽位，当前版本系统全局最多支持5个会话，
 * 单个应用UID（调用方UID）最多支持2个并发会话。必须调用{@link OH_TrafficFilter_DestroyCaptureSession}
 * 释放资源，会话不会自动过期，在被销毁前一直占用其槽位；应用进程退出后由系统回收。
 * 如果该函数失败，不会返回有效的会话。
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @param config [in] 抓包配置参数。不能为NULL。使用前须通过memset清零并设置size字段。
 * @param session [out] 出参，成功时为抓包会话句柄。
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - 成功。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - config或session为NULL，或config字段无效
 *     （例如非法的抓包方向或协议取值、源IP与目的IP的地址族不一致、ICMP/ICMPV6协议下配置了端口过滤、
 *     网卡索引[0, 65535]）。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_CAPTURE_SESSION_LIMIT} - 已达到系统全局会话上限（5个）
 *     或单个应用UID会话上限（2个）。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR} - 抓包服务内部错误
 *     （服务不可用、IPC调用失败或资源分配失败）。</li></ul>
 *
 * @release OH_TrafficFilter_DestroyCaptureSession {session}
 * @since 26.1.0
 */
int32_t OH_TrafficFilter_CreateCaptureSession(
    const OH_TrafficFilter_CaptureConfig *config,
    OH_TrafficFilter_CaptureSession **session
);

/**
 * @brief 更新抓包会话的过滤规则。
 * 可更新会话的UID、抓包方向、协议、每个报文最多抓取的字节数、源/目的IP、端口范围和接口索引等过滤条件。
 * 会话处于启动状态时不能更新，需先调用{@link OH_TrafficFilter_StopCapture}停止抓包。
 * 抓包会话创建后不支持修改pcapHeader配置，如果新配置的pcapHeader值与创建会话时不一致
 * （一方为0、另一方非0），该函数返回{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}。
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @param session [in] 抓包会话句柄，通过{@link OH_TrafficFilter_CreateCaptureSession}创建。
 * @param config [in] 新的抓包配置。不能为NULL。使用前须通过memset清零并设置size字段。
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - 成功。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - session或config为NULL，config字段无效，
 *     或pcapHeader值与创建会话时不一致（一方为0、另一方非0）。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND} - 未找到指定的会话句柄。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR} - 会话处于启动状态、在抓包回调中调用，
 *     或抓包服务内部错误。</li></ul>
 * @since 26.1.0
 */
int32_t OH_TrafficFilter_UpdateCaptureConfig(
    OH_TrafficFilter_CaptureSession *session,
    const OH_TrafficFilter_CaptureConfig *config
);

/**
 * @brief 注册抓包记录回调，每次从环形缓冲区取到一条抓包记录时触发该回调。
 * 该函数在系统内部设置会话的回调状态，必须在调用{@link OH_TrafficFilter_StartCapture}之前完成。
 * 重复调用该函数会替换已有回调。会话处于启动状态时不能更换回调，需先调用
 * {@link OH_TrafficFilter_StopCapture}停止抓包。
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @param session [in] 抓包会话句柄，通过{@link OH_TrafficFilter_CreateCaptureSession}创建。
 * @param callback [in] 每捕获到一条记录时触发的回调函数，不能为NULL，回调不得无限阻塞
 *     （超时上限为3s，超时将清除当前数据），且上一次回调返回前不会触发下一次回调。
 * @param userData [in] 回传给回调的用户数据。该数据由调用者持有，必须保持有效，直到回调被替换、注销，
 *     或会话销毁且对应的正在执行的回调全部结束。
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - 成功，已有回调会被替换。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - session或callback为NULL。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND} - 未找到指定的会话句柄。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR} - 会话处于启动状态、在抓包回调中调用，
 *     或抓包服务内部错误。</li></ul>
 *
 * @release OH_TrafficFilter_UnregisterCaptureCallback {session}
 * @since 26.1.0
 */
int32_t OH_TrafficFilter_RegisterCaptureCallback(
    OH_TrafficFilter_CaptureSession *session,
    OH_TrafficFilter_CaptureCallback callback,
    void *userData
);

/**
 * @brief 注销抓包记录回调。
 * 注销由{@link OH_TrafficFilter_RegisterCaptureCallback}注册的回调，调用后不再向回调发送抓包记录
 * （未发送的本地积压记录已在停止抓包时丢弃）。该函数会等待正在执行的回调返回（超时上限为3s），
 * 回调不得无限阻塞或在执行期间释放userData；该函数返回后不再以该userData调用回调。
 * 会话处于启动状态时不能注销回调，需先调用{@link OH_TrafficFilter_StopCapture}停止抓包。
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @param session [in] 抓包会话句柄，通过{@link OH_TrafficFilter_CreateCaptureSession}创建。
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - 成功。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - session为NULL。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND} - 未找到指定的会话句柄。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR} - 会话处于启动状态、在抓包回调中调用，
 *     或抓包服务内部错误。</li></ul>
 * @since 26.1.0
 */
int32_t OH_TrafficFilter_UnregisterCaptureCallback(OH_TrafficFilter_CaptureSession *session);

/**
 * @brief 启动抓包会话，开始从内核环形缓冲区读取抓包记录并通过回调发送。
 * 启动后，持续从内核环形缓冲区读取抓包记录，并通过已注册的回调发送。
 * 启动前必须已通过{@link OH_TrafficFilter_RegisterCaptureCallback}注册回调，否则返回
 * {@link OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR}。已停止的会话可再次启动。
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @param session [in] 抓包会话句柄，通过{@link OH_TrafficFilter_CreateCaptureSession}创建。
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - 成功。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - session为NULL。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND} - 未找到指定的会话句柄。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR} - 会话未注册回调、会话已启动、
 *     在抓包回调中调用，或抓包服务内部错误。</li></ul>
 * @since 26.1.0
 */
int32_t OH_TrafficFilter_StartCapture(OH_TrafficFilter_CaptureSession *session);

/**
 * @brief 停止抓包会话。
 * 停止后不再向回调发送抓包记录，未发送的本地积压记录被丢弃。停止已停止的会话会成功且不执行任何操作。
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @param session [in] 抓包会话句柄，通过{@link OH_TrafficFilter_CreateCaptureSession}创建。
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - 成功。停止已停止的会话也会成功且不执行任何操作。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - session为NULL。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND} - 未找到指定的会话句柄。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR} - 会话从未启动、在抓包回调中调用，
 *     或抓包服务内部错误。</li></ul>
 * @since 26.1.0
 */
int32_t OH_TrafficFilter_StopCapture(OH_TrafficFilter_CaptureSession *session);

/**
 * @brief 销毁抓包会话，删除过滤规则并释放系统环形缓冲区槽位。
 * 销毁会话时删除过滤规则、释放系统环形缓冲区槽位，并关闭会话的环形缓冲区文件描述符。
 * 调用后句柄失效，不可再使用。该函数会等待正在执行的回调返回（超时上限为3s）。
 * 会话处于启动状态时不能销毁，需先调用{@link OH_TrafficFilter_StopCapture}停止抓包。
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @param session [in] 抓包会话句柄，通过{@link OH_TrafficFilter_CreateCaptureSession}创建。
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - 成功。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - 缺少权限。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - session为NULL。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND} - 未找到指定的会话句柄。</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR} - 会话处于启动状态、在抓包回调中调用，
 *     或抓包服务内部错误。</li></ul>
 * @since 26.1.0
 */
int32_t OH_TrafficFilter_DestroyCaptureSession(OH_TrafficFilter_CaptureSession *session);

#ifdef __cplusplus
}
#endif

#endif /* NET_TRAFFICFILTER_H */
/** @} */
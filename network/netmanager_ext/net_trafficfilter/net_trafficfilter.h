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
 * @brief This module implements network traffic filtering and redirection. Traffic filtering intercepts network data
 * packets in the kernel network protocol stack of the system and allows or discards packets based on preset rules. It
 * applies to scenarios such as firewalls, parental controls, and application traffic management.
 * <br>Traffic redirection forwards TCP traffic that matches rules to a specified proxy server. It applies to
 * scenarios such as enterprise network auditing, content filtering proxies, and VPN transparent proxies.
 * <br>To use this module, first create a controller or redirector instance, then add filtering or redirection rules
 * to manage network traffic. After use, call the corresponding destroy API to release resources.
 *
 * @since 26.0.0
 */

/**
 * @file net_trafficfilter.h
 * @brief Declares the C APIs for network traffic filtering and redirection. This header file provides the APIs for
 * creating and destroying a packet controller, registering packet callbacks, adding and clearing filtering rules, as
 * well as creating and destroying a traffic redirector, and adding and clearing redirection rules.
 * <br>It is applicable to scenarios where network packets need to be intercepted, filtered, and redirected at the
 * system level.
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
 * @brief Creates a traffic redirection instance for redirecting TCP traffic to a proxy server.
 * {@link OH_TrafficFilter_DestroyRedirector} must be called to release resources. If this function fails, no valid
 * redirector is returned.
 *
 * @param group_id Redirection link ID, which is a logical group ID within an app. Different **group_id** values can be
 *     used for multiple redirectors within the same app. Redirectors with the same **group_id** in different apps are
 *     automatically isolated. The value range is [{@link OH_TRAFFICFILTER_MIN_GROUP_ID},
 *     {@link OH_TRAFFICFILTER_MAX_GROUP_ID}]. If the value is out of this range, the function returns
 *     {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}.
 * @param priority Priority, which determines the execution order among links with different **group_id** values. A
 *     smaller value indicates a higher priority. Note: The redirector priority is higher than the packet filter
 *     priority. The value range is [{@link OH_TRAFFICFILTER_MIN_PRIORITY}, {@link OH_TRAFFICFILTER_MAX_PRIORITY}]. If
 *     the value is out of range, the function returns {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}.
 * @param redirector Output parameter. On success, it is the double pointer to the redirector handle.
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK}: Success.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED}: Permission denied.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_GROUP_ID_IN_USE}: group_id already exists.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}: Invalid parameter.</li></ul>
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
 * @brief Destroys the redirection instance and releases related resources (including rules). The handle becomes
 * invalid after the function is called.
 *
 * @param redirector Pointer to the handle to **OH_TrafficFilter_Redirector**.
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK}: Success.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED}: Permission denied.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}: The **redirector** value is **NULL**.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND}: The specified redirector handle is not found.</li></ul>
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.0
 */
int32_t OH_TrafficFilter_DestroyRedirector(OH_TrafficFilter_Redirector* redirector);

/**
 * @brief Adds a TCP traffic redirection rule to redirect matching traffic to the specified proxy server. To delete a
 * redirection rule, call {@link OH_TrafficFilter_ClearRedirectRule}.
 *
 * @param redirector Pointer to the handle to **OH_TrafficFilter_Redirector**.
 * @param rule Pointer to the redirection rule. Cannot be NULL.
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK}: Success.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED}: Permission denied.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}: The **redirector** or **rule** value is **NULL**.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_TOO_MANY_RULES}: Too many rules added.</li></ul>
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.0
 */
int32_t OH_TrafficFilter_AddRedirectRule(
    OH_TrafficFilter_Redirector* redirector,
    const OH_TrafficFilter_RedirectRule* rule
);

/**
 * @brief Clears all redirection rules.
 *
 * @param redirector Pointer to the handle to **OH_TrafficFilter_Redirector**.
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK}: Success.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED}: Permission denied.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}: The **redirector** value is NULL.</li></ul>
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.0
 */
int32_t OH_TrafficFilter_ClearRedirectRule(OH_TrafficFilter_Redirector* redirector);

/**
 * @brief Add a UDP proxy redirection rule to transparently redirect matched UDP packets to the local listening socket
 * of the redirection instance. After the rule is added successfully, {@link OH_TrafficFilter_GetTproxyFd} can be used
 * to obtain the file descriptor of the transparent listening socket and receive redirection packets. To delete a rule,
 * call {@link OH_TrafficFilter_ClearRedirectRule}.
 *
 * @param redirector [in] OH_TrafficFilter_Redirector handle. Cannot be null.
 * @param rule [in] UDP TPROXY redirection rule, which is described by {@link OH_TrafficFilter_UdpTproxyRule}. The
 * value cannot be NULL.
 * @return {@link OH_TRAFFICFILTER_OK} - Success.
 * <br>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - Missing permission.
 * <br>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - The redirector or rule is NULL, or the rule parameter is
 * invalid.
 * <br>{@link OH_TRAFFICFILTER_ERROR_TOO_MANY_RULES} - The number of rules exceeds the upper limit.
 * <br>{@link OH_TRAFFICFILTER_ERROR_TPROXY_ERROR} - The TPROXY resource allocation or rule delivery fails, or the
 * service is unavailable.
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.1.0
 */
int32_t OH_TrafficFilter_AddUdpTproxyRule(
    OH_TrafficFilter_Redirector* redirector,
    const OH_TrafficFilter_UdpTproxyRule* rule
);

/**
 * @brief Obtains the UDP transparent listening socket file descriptor of the redirected instance. The transparent
 * listening socket is created after the first UDP redirection rule is added. The returned fd is a copy of the
 * transparent socket of the redirect instance and is held by the caller. The caller must call close() to close the fd
 * when it is no longer needed. When a redirection instance is destroyed, only the socket held by the instance is
 * closed, but the FD copy returned by this API is not closed. The returned fd can be used to receive the redirected UDP
 * packet through recvmsg(). The original destination address of the packet is obtained from the IP_ORIGDSTADDR or
 * IPV6_ORIGDSTADDR auxiliary control message.
 *
 * @param redirector [in] OH_TrafficFilter_Redirector handle. Cannot be null.
 * @param fd [out] Output parameter. If the operation is successful, the UDP transparently listens to the socket
 *     file descriptor. If the operation fails, the value is – 1. The value cannot be NULL.
 * @return {@link OH_TRAFFICFILTER_OK} - Success.
 *     <br>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - The permission is missing, or the redirect instance does
 *     not belong to the caller.
 *     <br>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - The redirector or fd is NULL.
 *     <br>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND} - No redirect instance handle found.
 *     <br>{@link OH_TRAFFICFILTER_ERROR_TPROXY_ERROR} - No UDP redirection rule is added.
 *     Failed to copy the transparent socket file descriptor or the service is unavailable.
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.1.0
 */
int32_t OH_TrafficFilter_GetTproxyFd(OH_TrafficFilter_Redirector* redirector, int32_t* fd);

/**
 * @brief Queries the process information based on network connection. This function queries the process that starts
 * the connection using the five-tuple connection information, including the source IP address, destination IP address,
 * source port number, destination port number, and protocol type.
 *
 * @param connection_info Pointer to the input connection information.
 * @param process_info Pointer to the output process information.
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK}: Success.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED}: Permission denied.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}: Invalid parameter.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND}: Process not found.</li></ul>
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.0
 */
int32_t OH_TrafficFilter_QueryProcess(
    const OH_TrafficFilter_ConnectionInfo* connection_info,
    OH_TrafficFilter_ProcessInfo* process_info
);
/**
 * @brief Adds a packet filter rule. The conditions within a single {@link OH_TrafficFilter_FilterRule} struct are in
 * a logical AND relationship. Multiple rules added to the same {@link OH_TrafficFilter_PacketController} are in a
 * logical OR relationship. To clear the filter rules, call {@link OH_TrafficFilter_ClearPacketRule}.
 *
 * @param controller [in] Pointer to the handle to the **OH_TrafficFilter_PacketController**.
 * @param rule [in] Filter rule. Cannot be NULL.
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK}: Success.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED}: Permission denied.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}: **controller** or **rule** is NULL.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_TOO_MANY_RULES}: More than 2000 rules are added.</li></ul>
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.1
 */
int32_t OH_TrafficFilter_AddPacketRule(
    OH_TrafficFilter_PacketController* controller,
    const OH_TrafficFilter_FilterRule* rule
);

/**
 * @brief Clears packet filter rules (clears all packet filter rules added to the controller handle).
 *
 * @param controller [in] Pointer to the handle to **OH_TrafficFilter_PacketController**.
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK}: Success.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED}: Permission denied.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}: **controller** is NULL.</li></ul>
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.1
 */
int32_t OH_TrafficFilter_ClearPacketRule(OH_TrafficFilter_PacketController* controller);

/**
 * @brief Creates a packet controller instance.
 * Creates a packet controller for intercepting and filtering network packets
 * Resource Management: This instance occupies system resources.
 * You must call {@link OH_TrafficFilter_DestroyPacketController} to release resources.
 * If this function fails, no valid controller is returned.
 *
 * @param groupId [in] Filter chain identifier. This is the logical group ID within the application. Multiple
 *     controllers in the same application can use different groupIds. The same group ID of different applications is
 *     automatically isolated.
 * @param priority [in] Priority(Determine the execution sequence of different groupId chains. The smaller the
 *     value, the earlier the execution.)
 * @param config [in] Configuration parameters (can be NULL to use default configuration)
 * @param controller [out] Output parameter, <ul><li>the packet controller handle on success.</li></ul>
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - succeeded.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - Missing permission. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_GROUP_ID_IN_USE} - The groupId already exists. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - The priority is invalid. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NFQUEUE_ERROR} - NFQueue initialization failed. </li></ul>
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
 * @brief Destroys a packet controller instance. Destroys the controller instance and releases related resources
 * (including rules). After the call, the handle becomes invalid.
 *
 * @param controller [in] Pointer to the **OH_TrafficFilter_PacketController** handle.
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK}: Success.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED}: Permission denied.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}: **controller** is NULL.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND}: The specified controller handle is not found.</li></ul>
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.1
 */
int32_t OH_TrafficFilter_DestroyPacketController(OH_TrafficFilter_PacketController* controller);
/**
 * @brief Registers a packet callback function. Registers a callback function to process intercepted packets. When a
 * packet matches a filter rule, the callback is triggered. To release the callback, call
 * {@link OH_TrafficFilter_UnregisterPacketCallback}.
 *
 * @param controller [in] Pointer to the handle to the **OH_TrafficFilter_PacketController**.
 * @param callback [in] Callback function pointer. Cannot be NULL.
 * @param userData [in] Pointer to the user data (returned in the callback).
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK}: Success.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED}: Permission denied.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}: **controller** or **callback** is NULL.</li></ul>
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
 * @brief Unregisters the packet callback function.
 *
 * @param controller [in] Pointer to the handle to the **OH_TrafficFilter_PacketController**.
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK}: Success.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED}: Permission denied.</li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM}: **controller** is NULL.</li></ul>
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @since 26.0.1
 */
int32_t OH_TrafficFilter_UnregisterPacketCallback(OH_TrafficFilter_PacketController* controller);

/**
 * @brief Create an off-line packet capture session to send copies of the packets that match the filtering conditions to
 * the application process. The bypass packet capture session consists of a filtering rule and an independent kernel
 * ring buffer. The bypass packet capture session is used to send copies of packets that match the filtering conditions
 * to the application process without affecting the forwarding of original packets. After a session is created,
 * filtering rules and ring buffers are created by the system. The file descriptors of the ring buffers are held and
 * used by the system and are not provided to the caller. Packet capture records are sent through the
 * {@link OH_TrafficFilter_RegisterCaptureCallback} registered callback. Resource management: Each session occupies a
 * ring buffer slot. In the current version, the system supports a maximum of five sessions, and a single application
 * UID(invoking party UID) supports a maximum of two concurrent sessions. {@link OH_TrafficFilter_DestroyCaptureSession}
 * must be invoked to release resources. Sessions do not automatically expire and occupy slots before being destroyed.
 * The application process is reclaimed by the system after it exits. If the function fails, no valid session is
 * returned.
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @param config [in] Packet capture configuration parameters. The value cannot be NULL. Run the memset command to
 *     clear the size field and set the size field.
 * @param session [out] Output parameter. If the packet capture is successful, this parameter is the session handle.
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - Success. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - Missing permission. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - The config or session is NULL, or the config field is invalid.
 *     (For example, the packet capture direction or protocol value is invalid, the address family of the source IP
 *     address is inconsistent with that of the destination IP address, and port filtering is configured for
 *     ICMP/ICMPv6.)
 *     NIC index [0, 65535]) </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_CAPTURE_SESSION_LIMIT} - System global session limit reached (5)
 *     or maximum number of UID sessions for a single application (two). </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR} - Internal error of the packet capture service
 *     (service unavailable, IPC invoking failure, or resource allocation failure) </li></ul>
 *
 *
 * @release OH_TrafficFilter_DestroyCaptureSession {session}
 * @since 26.1.0
 */
int32_t OH_TrafficFilter_CreateCaptureSession(
    const OH_TrafficFilter_CaptureConfig *config,
    OH_TrafficFilter_CaptureSession **session
);

/**
 * @brief Update the filtering rules for packet capture sessions. The UID, packet capture direction, protocol, maximum
 * number of bytes that can be captured in each packet, source/destination IP address, port range, and interface index
 * of a session can be updated. The session cannot be updated when it is started. You need to invoke
 * {@link OH_TrafficFilter_StopCapture} to stop packet capture. After a packet capture session is created, the
 * pcapHeader configuration cannot be modified. If the new pcapHeader value is different from that when the session is
 * created(the value of one pcapHeader is 0 and the value of the other pcapHeader is not 0),
 * {@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} is returned.
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @param session [in] Packet capture session handle, which is created by using
 *     {@link OH_TrafficFilter_CreateCaptureSession}.
 * @param config [in] New packet capture configuration. The value cannot be NULL. Run the memset command to clear
 *     the size field and set the size field.
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - Success. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - Missing permission. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - If the session or config is NULL, the config field is invalid,
The value of * or pcapHeader is different from that when the session is created (one is 0 and the other is not 0). </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND} - The specified session handle was not found. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR} - The session is started and is invoked in the packet capture
 *     callback,
 *     or an internal error occurs in the packet capture service. </li></ul>
 * @since 26.1.0
 */
int32_t OH_TrafficFilter_UpdateCaptureConfig(
    OH_TrafficFilter_CaptureSession *session,
    const OH_TrafficFilter_CaptureConfig *config
);

/**
 * @brief Registers the packet capture record callback. This callback is triggered each time a packet capture record is
 * obtained from the ring buffer. This function is used to set the callback status of a session in the system. This
 * function must be completed before {@link OH_TrafficFilter_StartCapture} is called. Invoking this function repeatedly
 * replaces the existing callback. When a session is started, the callback cannot be changed. You need to invoke
 * {@link OH_TrafficFilter_StopCapture} to stop packet capture.
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @param session [in] Packet capture session handle, which is created by using
 *     {@link OH_TrafficFilter_CreateCaptureSession}.
 * @param callback [in] Callback function triggered when a record is captured. The value cannot be NULL. The
 *     callback function cannot be blocked infinitely.(The upper limit of timeout is 3s. The current data will be
 *     cleared after timeout.), and the next callback is not triggered before the previous callback is returned.
 * @param userData [in] User data sent back to the callback. This data is held by the caller and must remain valid
 *     until the callback is replaced, deregistered, or the session is destroyed and the corresponding ongoing callback
 *     is completed.
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - Success, existing callbacks will be replaced. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - Missing permission. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - The session or callback is NULL. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND} - The specified session handle was not found. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR} - The session is started and is invoked in the packet capture
 *     callback,
 *     or an internal error occurs in the packet capture service. </li></ul>
 *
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
 * @brief Callback for deregistering packet capture records. Deregisters the callback registered by
 * {@link OH_TrafficFilter_RegisterCaptureCallback}. After this interface is invoked, packet capture records are not
 * sent to the callback.(The local accumulated records that are not sent are discarded when packet capture is stopped.)
 * This function waits for the callback that is being executed to return(the upper limit of timeout is 3s). The callback
 * cannot be blocked indefinitely or userData cannot be released during execution. After the function is returned, the
 * callback is not invoked with the userData. When a session is started, you cannot log out of the callback. You need to
 * invoke {@link OH_TrafficFilter_StopCapture} to stop packet capture.
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @param session [in] Packet capture session handle, which is created by using
 *     {@link OH_TrafficFilter_CreateCaptureSession}.
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - Success. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - Missing permission. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - The session is NULL. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND} - The specified session handle was not found. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR} - The session is started and is invoked in the packet capture
 *     callback,
 *     or an internal error occurs in the packet capture service. </li></ul>
 * @since 26.1.0
 */
int32_t OH_TrafficFilter_UnregisterCaptureCallback(OH_TrafficFilter_CaptureSession *session);

/**
 * @brief Start a packet capture session, read packet capture records from the kernel ring buffer, and send the records
 * through callback. After startup, packet capture records are continuously read from the kernel ring buffer and sent
 * through registered callbacks. The callback must have been registered with
 * {@link OH_TrafficFilter_RegisterCaptureCallback} before starting, otherwise
 * {@link OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR} is returned. Stopped sessions can be started again.
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @param session [in] Packet capture session handle, which is created by using
 *     {@link OH_TrafficFilter_CreateCaptureSession}.
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - Success. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - Missing permission. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - The session is NULL. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND} - The specified session handle was not found. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR} - Session unregistered callback, session started,
 *     This API is invoked in the packet capture callback or an internal error occurs in the packet capture service.
 *     </li></ul>
 * @since 26.1.0
 */
int32_t OH_TrafficFilter_StartCapture(OH_TrafficFilter_CaptureSession *session);

/**
 * @brief Stop the packet capture session. After the packet capture is stopped, the does not send packet capture records
 * to the callback, and the local accumulated records that are not sent are discarded. Stopping a stopped session
 * succeeds and no action is taken.
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @param session [in] Packet capture session handle, which is created by using
 *     {@link OH_TrafficFilter_CreateCaptureSession}.
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - Success. Stopping a stopped session also succeeds with no action. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - Missing permission. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - The session is NULL. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND} - The specified session handle was not found. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR} - The session is never started and is invoked in the packet
 *     capture callback,
 *     or an internal error occurs in the packet capture service. </li></ul>
 * @since 26.1.0
 */
int32_t OH_TrafficFilter_StopCapture(OH_TrafficFilter_CaptureSession *session);

/**
 * @brief Destroy the packet capture session, delete the filtering rule, and release the ring buffer slot. When a
 * session is destroyed, the filtering rule is deleted, the system ring buffer slot is released, and the ring buffer
 * file descriptor of the session is closed. The handle becomes invalid and cannot be used again. This function waits
 * for the callback that is being executed to return. The timeout limit is 3s. The session cannot be destroyed when it
 * is started. You need to invoke {@link OH_TrafficFilter_StopCapture} to stop packet capture.
 *
 * @permission ohos.permission.kernel.TRAFFIC_FILTER
 * @param session [in] Packet capture session handle, which is created by using
 *     {@link OH_TrafficFilter_CreateCaptureSession}.
 * @return <ul><li>{@link OH_TRAFFICFILTER_OK} - Success. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_PERMISSION_DENIED} - Missing permission. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_INVALID_PARAM} - The session is NULL. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_NOT_FOUND} - The specified session handle was not found. </li>
 *     <li>{@link OH_TRAFFICFILTER_ERROR_CAPTURE_ERROR} - The session is started and is invoked in the packet capture
 *     callback,
 *     or an internal error occurs in the packet capture service. </li></ul>
 * @since 26.1.0
 */
int32_t OH_TrafficFilter_DestroyCaptureSession(OH_TrafficFilter_CaptureSession *session);

#ifdef __cplusplus
}
#endif

#endif /* NET_TRAFFICFILTER_H */
/** @} */
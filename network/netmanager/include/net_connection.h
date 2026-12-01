/*
 * Copyright (c) 2023-2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef NATIVE_NET_CONN_API_H
#define NATIVE_NET_CONN_API_H

/**
 * @addtogroup NetConnection
 * @{
 *
 * @brief Provide C interface for the data network connection module of network management.
 *
 * @since 11
 * @version 1.0
 */

/**
 * @file net_connection.h
 *
 * @brief Provide C interface for the data network connection module of network management.
 *
 * @kit NetworkKit
 * @syscap SystemCapability.Communication.NetManager.Core
 * @library libnet_connection.so
 * @since 11
 * @version 1.0
 */

#include <netdb.h>

#include "net_connection_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Checks whether a default activated data network is available.
 *
 * @param hasDefaultNet Whether there is a default network.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2100002**: Service connection failure.</li>
 *     <li>**2100003**: Internal error.</li></ul>
 * @permission ohos.permission.GET_NETWORK_INFO
 * @syscap SystemCapability.Communication.NetManager.Core
 * @since 11
 * @version 1.0
 */
int32_t OH_NetConn_HasDefaultNet(int32_t *hasDefaultNet);

/**
 * @brief Obtains the default activated data network.
 *
 * @param netHandle Network ID.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2100002**: Service connection failure.</li>
 *     <li>**2100003**: Internal error.</li></ul>
 * @permission ohos.permission.GET_NETWORK_INFO
 * @syscap SystemCapability.Communication.NetManager.Core
 * @since 11
 * @version 1.0
 */
int32_t OH_NetConn_GetDefaultNet(NetConn_NetHandle *netHandle);

/**
 * @brief Checks whether metering is enabled for the default data network.
 *
 * @param isMetered Whether metering is enabled.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2100002**: Service connection failure.</li>
 *     <li>**2100003**: Internal error.</li></ul>
 * @permission ohos.permission.GET_NETWORK_INFO
 * @syscap SystemCapability.Communication.NetManager.Core
 * @since 11
 * @version 1.0
 */
int32_t OH_NetConn_IsDefaultNetMetered(int32_t *isMetered);

/**
 * @brief Obtains the link information of a data network.
 *
 * @param netHandle Network ID.
 * @param prop Link information.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2100002**: Service connection failure.</li>
 *     <li>**2100003**: Internal error.</li></ul>
 * @permission ohos.permission.GET_NETWORK_INFO
 * @syscap SystemCapability.Communication.NetManager.Core
 * @since 11
 * @version 1.0
 */
int32_t OH_NetConn_GetConnectionProperties(NetConn_NetHandle *netHandle, NetConn_ConnectionProperties *prop);

/**
 * @brief Obtains the capabilities of a data network.
 *
 * @param netHandle Network ID.
 * @param netCapabilities Capability set.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2100002**: Service connection failure.</li>
 *     <li>**2100003**: Internal error.</li></ul>
 * @permission ohos.permission.GET_NETWORK_INFO
 * @syscap SystemCapability.Communication.NetManager.Core
 * @since 11
 * @version 1.0
 */
int32_t OH_NetConn_GetNetCapabilities(NetConn_NetHandle *netHandle, NetConn_NetCapabilities *netCapabilities);

/**
 * @brief Obtains the default network proxy.
 *
 * @param httpProxy Proxy configuration.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2100002**: Service connection failure.</li>
 *     <li>**2100003**: Internal error.</li></ul>
 * @syscap SystemCapability.Communication.NetManager.Core
 * @since 11
 * @version 1.0
 */
int32_t OH_NetConn_GetDefaultHttpProxy(NetConn_HttpProxy *httpProxy);

/**
 * @brief Obtains the DNS result based on the specified **netId**.
 *
 * @param host Host name.
 * @param serv Service name.
 * @param hint Pointer to the addrinfo structure.
 * @param res DNS query result, which is in the format of linked lists.
 * @param netId When **netId** is **0** for DNS query, the default **netId** is used for the query.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2100002**: Service connection failure.</li>
 *     <li>**2100003**: Internal error.</li></ul>
 * @permission ohos.permission.INTERNET
 * @syscap SystemCapability.Communication.NetManager.Core
 * @since 11
 * @version 1.0
 */
int32_t OH_NetConn_GetAddrInfo(char *host, char *serv, struct addrinfo *hint, struct addrinfo **res, int32_t netId);

/**
 * @brief Releases the DNS query result.
 *
 * @param res Header of the DNS query result, which is in the format of linked lists.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2100002**: Service connection failure.</li>
 *     <li>**2100003**: Internal error.</li></ul>
 * @permission ohos.permission.INTERNET
 * @syscap SystemCapability.Communication.NetManager.Core
 * @since 11
 * @version 1.0
 */
int32_t OH_NetConn_FreeDnsResult(struct addrinfo *res);

/**
 * @brief Obtains all activated data networks.
 *
 * @param netHandleList Network information list.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2100002**: Service connection failure.</li>
 *     <li>**2100003**: Internal error.</li></ul>
 * @permission ohos.permission.GET_NETWORK_INFO
 * @syscap SystemCapability.Communication.NetManager.Core
 * @since 11
 * @version 1.0
 */
int32_t OH_NetConn_GetAllNets(NetConn_NetHandleList *netHandleList);

/**
 * @brief Registers a custom DNS resolver.
 *
 * @param resolver Pointer to the custom DNS resolver.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2100002**: Service connection failure.</li>
 *     <li>**2100003**: Internal error.</li></ul>
 * @syscap SystemCapability.Communication.NetManager.Core
 * @deprecated since 13
 * @useinstead OH_NetConn_RegisterDnsResolver
 * @since 11
 * @version 1.0
 */
int32_t OHOS_NetConn_RegisterDnsResolver(OH_NetConn_CustomDnsResolver resolver);

/**
 * @brief Unregisters a custom DNS resolver.
 *
 * @return <ul><li>**0**: Success.</li>
 *     <li>**2100002**: Service connection failure.</li>
 *     <li>**2100003**: Internal error.</li></ul>
 * @syscap SystemCapability.Communication.NetManager.Core
 * @deprecated since 13
 * @useinstead OH_NetConn_UnregisterDnsResolver
 * @since 11
 * @version 1.0
 */
int32_t OHOS_NetConn_UnregisterDnsResolver(void);

/**
 * @brief Registers a custom DNS resolver. When the custom DNS resolver is no longer needed, call
 * {@link OH_NetConn_UnregisterDnsResolver} to unregister it.
 *
 * It is recommended to use the {@link OH_NetConn_RegisterCustomDnsResolver} API for registration. When using
 * {@link OH_NetConn_RegisterCustomDnsResolver}, you need to use the {@link OH_NetConn_UnregisterCustomDnsResolver}
 * API to unregister the resolver.
 *
 * @param resolver Pointer to the custom DNS resolver.
 * @return Result code. <ul><li>**NETMANAGER_EXT_SUCCESS**: Operation success.</li>
 *     <li>**NETMANAGER_ERR_PARAMETER_ERROR**: Parameter error. Enter a correct parameter.</li></ul>
 * @deprecated since 26.0.0
 * @useinstead OH_NetConn_RegisterCustomDnsResolver
 * @since 13
 * @version 1.0
 */
int32_t OH_NetConn_RegisterDnsResolver(OH_NetConn_CustomDnsResolver resolver);

/**
 * @brief Unregisters a custom DNS resolver.
 *
 * @return <ul><li>**0**: Success.</li>
 *     <li>**2100002**: Service connection failure.</li>
 *     <li>**2100003**: Internal error.</li></ul>
 * @deprecated since 26.0.0
 * @useinstead OH_NetConn_UnregisterCustomDnsResolver
 * @since 13
 * @version 1.0
 */
int32_t OH_NetConn_UnregisterDnsResolver(void);

/**
 * @brief Registers a custom DNS resolver. After registration, system DNS resolution requests will preferentially call
 * back this resolver, allowing you to return custom resolution results as needed. If no custom result is returned, the
 * system default DNS resolution rules will continue to be used. Only one custom DNS resolver can be active globally at
 * a time. To change the resolver, call {@link OH_NetConn_UnregisterCustomDnsResolver} to unregister the existing
 * resolver first, and then register a new one. Scope: Applicable to system DNS queries and DNS queries initiated by
 * applications through the system network library. Not applicable to resolution requests through non-system DNS
 * channels, such as HTTPDNS resolution or encrypted DNS resolution (e.g., DoH/DoT) implemented by the application
 * itself. When the custom DNS resolver is no longer needed, call {@link OH_NetConn_UnregisterCustomDnsResolver} to
 * unregister it.
 * @param resolver Pointer to the custom DNS resolver.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2101008**: Resolver already exists.</li></ul>
 * @stagemodelonly
 * @since 26.0.0
 */
int32_t OH_NetConn_RegisterCustomDnsResolver(OH_NetConn_CustomDnsResolver resolver);

/**
 * @brief Unregisters the custom DNS resolver.
 *
 * @return <ul><li>**0**: Success.</li>
 *     <li>**2100003**: Internal error.</li></ul>
 * @stagemodelonly
 * @since 26.0.0
 */
int32_t OH_NetConn_UnregisterCustomDnsResolver(void);

/**
 * @brief Binds a socket to the specified network.
 *
 * @param socketFd Socket constructed by the user.
 * @param netHandle Pointer to the network handle containing the network ID.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2100002**: Service connection failure.</li>
 *     <li>**2100003**: Internal error.</li></ul>
 * @syscap SystemCapability.Communication.NetManager.Core
 * @since 12
 * @version 1.0
 */
int32_t OH_NetConn_BindSocket(int32_t socketFd, NetConn_NetHandle *netHandle);

/**
 * @brief Sets an HTTP proxy for the current application.
 *
 * @param httpProxy HTTP proxy to set.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**401**: Invalid parameter.</li></ul>
 * @syscap SystemCapability.Communication.NetManager.Core
 * @since 12
 * @version 1.0
 */
int32_t OH_NetConn_SetAppHttpProxy(NetConn_HttpProxy *httpProxy);

/**
 * @brief Registers a callback for HTTP proxy changes of the application.
 *
 * @param appHttpProxyChange Callback to register.
 * @param callbackId ID generated after callback registration, associated with the registered callback.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**401**: Invalid parameter.</li></ul>
 * @syscap SystemCapability.Communication.NetManager.Core
 * @since 12
 * @version 1.0
 */
int32_t OH_NetConn_RegisterAppHttpProxyCallback(OH_NetConn_AppHttpProxyChange appHttpProxyChange, uint32_t *callbackId);

/**
 * @brief Unregisters the callback for HTTP proxy changes of the application.
 *
 * @param callbackId ID of the callback to unregister.
 * @syscap SystemCapability.Communication.NetManager.Core
 * @since 12
 * @version 1.0
 */
void OH_NetConn_UnregisterAppHttpProxyCallback(uint32_t callbackId);

/**
 * @brief Requests re-authentication of the global HTTP proxy. Calling this API triggers an asynchronous
 * re-authentication request. After the authentication is complete, a callback is triggered once to notify the
 * authentication result.<br>A return value of 0 indicates that the request has been accepted, not that the
 * re-authentication has succeeded. The final authentication result is notified through the callback. If a non-zero
 * value is returned, the callback will not be triggered.<br>
 * @permission ohos.permission.INTERNET
 * @param callback Callback invoked to return the re-authentication result. If this parameter is NULL, the API
 *     returns 401.
 * @param userContext User-defined data, which is returned to the caller through the callback. The system does not
 *     access, copy, or release this data. It can be set to NULL.
 * @return Result code. <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter.</li></ul>
 * @since 26.0.0
 */
int32_t OH_NetConn_RefreshGlobalHttpProxyWithCallback(
    OH_NetConn_GlobalHttpProxyRefreshCallback callback, void *userContext);

/**
 * @brief Registers a callback for network status changes.
 *
 * @param specifier Network specifier.
 * @param netConnCallback Registered callback function set.
 * @param timeout Timeout duration, in milliseconds. The value **0** indicates infinite waiting.
 * @param callbackId Callback IDs.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2100002**: Service connection failure.</li>
 *     <li>**2100003**: Internal error.</li>
 *     <li>**2101008**: Callback already registered.</li>
 *     <li>**2101022**: Maximum number of requests exceeded.</li></ul>
 * @permission ohos.permission.GET_NETWORK_INFO
 * @syscap SystemCapability.Communication.NetManager.Core
 * @since 12
 * @version 1.0
 */
int32_t OH_NetConn_RegisterNetConnCallback(NetConn_NetSpecifier *specifier, NetConn_NetConnCallback *netConnCallback,
                                           uint32_t timeout, uint32_t *callbackId);

/**
 * @brief Registers a callback for status changes of the default network.
 *
 * @param netConnCallback Set of registered callback functions.
 * @param callbackId Callback IDs.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2100002**: Service connection failure.</li>
 *     <li>**2100003**: Internal error.</li>
 *     <li>**2101008**: Callback already registered.</li>
 *     <li>**2101022**: Maximum number of requests exceeded.</li></ul>
 * @permission ohos.permission.GET_NETWORK_INFO
 * @syscap SystemCapability.Communication.NetManager.Core
 * @since 12
 * @version 1.0
 */
int32_t OH_NetConn_RegisterDefaultNetConnCallback(NetConn_NetConnCallback *netConnCallback, uint32_t *callbackId);

/**
 * @brief Unregisters the callback for network status changes.
 *
 * @param callBackId ID of the callback to be unregistered.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2100002**: Service connection failure.</li>
 *     <li>**2100003**: Internal error.</li>
 *     <li>**2101007**: Callback not exist.</li></ul>
 * @permission ohos.permission.GET_NETWORK_INFO
 * @syscap SystemCapability.Communication.NetManager.Core
 * @since 12
 * @version 1.0
 */
int32_t OH_NetConn_UnregisterNetConnCallback(uint32_t callBackId);

/**
 * @brief Sets the URL of the system-level Proxy Auto Config (PAC) script, for example,
 * **http://127.0.0.1:21998/PacProxyScript.pac**. You can obtain the proxy information by parsing the URL.
 *
 * @param pacUrl Address of the PAC script.
 * @return Result code defined in {@link NetConn_ErrorCode}. <ul><li>{@link NETCONN_SUCCESS}: success.</li>
 *     <li>{@link NETCONN_PERMISSION_DENIED}: Permission denied.</li>
 *     <li>{@link NETCONN_PARAMETER_ERROR}: parameter error.</li>
 *     <li>{@link NETCONN_OPERATION_FAILED}: unable to connect to the service.</li>
 *     <li>{@link NETCONN_INTERNAL_ERROR}: internal error.</li></ul>
 * @permission ohos.permission.SET_PAC_URL
 * @since 15
 */
NetConn_ErrorCode OH_NetConn_SetPacUrl(const char *pacUrl);

/**
 * @brief Obtains the URL of the system-level PAC script.
 *
 * @param pacUrl URL of the PAC script.
 * @return Result code defined in {@link NetConn_ErrorCode}. <ul><li>{@link NETCONN_SUCCESS}: success.</li>
 *     <li>{@link NETCONN_PARAMETER_ERROR}: parameter error.</li>
 *     <li>{@link NETCONN_OPERATION_FAILED}: unable to connect to the service.</li>
 *     <li>{@link NETCONN_INTERNAL_ERROR}: internal error.</li></ul>
 * @since 15
 */
NetConn_ErrorCode OH_NetConn_GetPacUrl(char *pacUrl);

/**
 * @brief Queries network probe results. If an exception (for example, network disconnection) occurs and the request
 * fails to be sent, the API immediately returns the result without performing subsequent probe. This API involves
 * network operations. Do not call it in the main process. Otherwise, the UI may freeze.
 * @param destination Target domain name or IP address to be detected. For a domain name, the domain name is resolved
 *     to the target IP address before the probe, and then the probe is initiated. The domain name resolution time is
 *     not included in the probe duration indicated by duration.
 * @param duration Probe duration. in seconds. The probe interval is 1 second. Therefore, you can use this field to
 *     control the number of probes.
 * @param probeResultInfo Packet loss rate and round-trip time (RTT).
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li>
 *     <li>**401**: Invalid parameter.</li>
 *     <li>**2100003**: Internal error.</li></ul>
 * @permission ohos.permission.INTERNET
 * @since 20
 */
int32_t OH_NetConn_QueryProbeResult(char *destination, int32_t duration, NetConn_ProbeResultInfo *probeResultInfo);
/**
 * @brief Queries network trace route information.
 *
 * @note To call this API, the app needs to apply for the precise location permission. <!--RP1-->According to
 * [Applying for Location Permissions (ArkTS)](../../device/location/location-permission-guidelines.md)<!--RP1End-->,
 * the caller needs to apply for both ohos.permission.APPROXIMATELY_LOCATION and ohos.permission.LOCATION.
 * @param destination Destination address.
 * @param option Route options.
 * @param traceRouteInfo Route result. An array pointer needs to be passed. The array size indicates the number of
 *     route hops, which is **30** by default. If you customize the number of hops, ensure that the array size is the
 *     same as the value of **maxJumpNumber** in the **option** field.
 * @return <ul><li>**0**: Success.</li>
 *     <li>**201**: Permission denied.</li></ul>
 * @permission ohos.permission.INTERNET and ohos.permission.LOCATION and ohos.permission.ACCESS_NET_TRACE_INFO
 * @since 20
 */
int32_t OH_NetConn_QueryTraceRoute(char *destination, NetConn_TraceRouteOption *option,
    NetConn_TraceRouteInfo *traceRouteInfo);

#ifdef __cplusplus
}
#endif

/** @} */
#endif /* NATIVE_NET_CONN_API_H */
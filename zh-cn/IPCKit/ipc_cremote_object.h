/*
 * Copyright (C) 2024-2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * @addtogroup OHIPCRemoteObject
 * @{
 *
 * @brief 提供远端对象创建、销毁、数据发送、远端对象死亡状态监听等功能的C接口，适用于IPC（Inter-Process Communication，进
 * 程间通信）和RPC（Remote Procedure Call，远程过程调用）通信场景。
 */
/**
 * @file ipc_cremote_object.h
 *
 * @brief 提供远端对象创建、销毁、数据发送、远端对象死亡状态监听等功能的C接口，适用于IPC（Inter-Process Communication，进
 * 程间通信）和RPC（Remote Procedure Call，远程过程调用）通信场景。
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @include <IPCKit/ipc_cremote_object.h>
 * @library libipc_capi.so
 * @kit IPCKit
 * @since 12
 */

#ifndef CAPI_INCLUDE_IPC_CREMOTE_OBJECT_H
#define CAPI_INCLUDE_IPC_CREMOTE_OBJECT_H

#include <stdint.h>

#include "ipc_cparcel.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief IPC死亡通知对象，用于监听IPC远程对象的死亡事件。创建OHIPCDeathRecipient对象后，必须注册到
 * {@link ipc_cremote_object.h#OHIPCRemoteObject}对象才能生效；若未注册，将无法监听死亡事件。当远程进程意外终止或主动销毁
 * 时，注册了死亡监听的本地进程将收到死亡通知回调，从而及时释放相关资源或进行错误处理。
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @since 12
 */
struct OHIPCDeathRecipient;

/**
 * @brief IPC死亡通知对象，用于监听IPC远程对象的死亡事件。创建OHIPCDeathRecipient对象后，必须注册到
 * {@link ipc_cremote_object.h#OHIPCRemoteObject}对象才能生效；若未注册，将无法监听死亡事件。当远程进程意外终止或主动销毁
 * 时，注册了死亡监听的本地进程将收到死亡通知回调，从而及时释放相关资源或进行错误处理。
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @since 12
 */
typedef struct OHIPCDeathRecipient OHIPCDeathRecipient;

/**
 * @brief Stub端用于处理远端数据请求的回调函数。
 * <br>- 服务端实现自定义IPC通信协议时，用于接收并处理来自客户端的跨进程请求。
 * <br>- 需要跨进程调用服务端能力时，服务端通过此回调函数处理具体业务逻辑。
 * <br>- 当Proxy端通过{@link OH_IPCRemoteProxy_SendRequest}发送请求时，系统会触发此回调函数。
 * <br>- 回调函数在Binder线程池中执行，需要注意线程安全。回调函数应尽快返回，避免长时间阻塞，否则可能影响其他IPC请求的处理。
 * <br>- 实现RPC服务端能力时，作为消息分发和处理的入口。
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param code 用户定义的IPC命令字，范围：[0x01, 0x00ffffff]。建议按业务模块分段定义code值，避免不同功能命令冲突。例如：
 *     0x01-0x100用于基础功能，0x101-0x200用于扩展功能。
 * @param data 请求数据对象指针，不会为空，函数内不允许释放。
 * @param reply 响应数据对象指针，不会为空，函数内不允许释放。如果函数返回错误，该值不允许写入数据。
 * @param userData 用户私有数据，当需要在回调函数中访问用户自定义数据时传入此参数，不需要访问用户数据时可以传NULL。为NULL
 *     时回调函数无法访问用户私有数据。
 * @return <ul>
 *         <li>成功返回{@link OH_IPC_SUCCESS}；</li>
 *         <li>否则返回用户自定义错误码或系统错误码，自定义错误码范围：[1909000, 1909999]；</li>
 *         <li>如果用户自定义错误码超出范围，将返回{@link OH_IPC_INVALID_USER_ERROR_CODE}。</li>
 *         </ul>
 * @since 12
 */
typedef int (*OH_OnRemoteRequestCallback)(uint32_t code, const OHIPCParcel *data,
    OHIPCParcel *reply, void *userData);

/**
 * @brief 用于监听对象销毁的回调函数。
 * <br>- 需要在Stub对象销毁时释放相关资源（如内存、文件句柄）。
 * <br>- 需要在对象销毁时通知其他模块进行状态同步。
 * <br>- 需要在对象销毁时清理用户私有数据。
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param userData 用户私有数据，当需要在回调函数中访问用户自定义数据时传入此参数，不需要访问用户数据时可为NULL。传入NULL
 *     时回调函数无法访问用户私有数据。
 * @since 12
 */
typedef void (*OH_OnRemoteDestroyCallback)(void *userData);

/**
 * @brief 创建{@link OHIPCRemoteStub}对象，用于Stub端创建服务端对象，处理来自Proxy端的远端数据请求。
 * <br>- 服务端需要提供跨进程服务能力时，创建Stub对象作为服务端实体。
 * <br>- 实现自定义IPC通信协议的服务端部分，构建RPC服务端服务能力。
 * <br>- 创建Stub对象后，通常需要通过{@link OHIPCRemoteProxy}相关接口将Stub对象注册到服务管理器，供Proxy端发现和连接。
 * <br>- requestCallback中应避免耗时操作，以免阻塞IPC通信。
 * <br>- 如需处理耗时任务，可在回调中返回错误码并使用线程池异步处理。
 * <br>- 确保userData的生命周期覆盖Stub对象的生命周期，避免悬空指针。
 * <br>- 调用OH_IPCRemoteStub_Create()创建对象后，必须在使用完毕后调用{@link OH_IPCRemoteStub_Destroy}销毁对象释放资源。
 * <br>- 未销毁会导致内存泄漏。
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param descriptor {@link OHIPCRemoteStub}对象描述符，不能为空。字符串长度取值范围：(0, 204800]字节。超出范围时返回NULL。
 *     建议使用唯一的标识符字符串，如：“com.example.myservice”或“MyService”。格式通常为反向域名或简单服务名称，用于标识不
 *     同的IPC服务接口。
 * @param requestCallback 数据请求处理函数，不能为空。
 * @param destroyCallback 对象销毁回调函数，当需要在Stub对象销毁时执行清理操作（如释放userData资源）时传入此参数，不需要清
 *     理操作时可以不传或传NULL。不传入时对象销毁不会触发任何回调通知。
 * @param userData 用户私有数据，当需要在回调函数中访问用户自定义数据时传入此参数，不需要访问用户数据时可为NULL。为NULL时
 *     回调函数中无法访问用户私有数据。
 * @return <ul>
 *         <li>成功返回OHIPCRemoteStub对象指针；失败返回NULL。</li>
 *         </ul>
 * @since 12
 */
OHIPCRemoteStub* OH_IPCRemoteStub_Create(const char *descriptor, OH_OnRemoteRequestCallback requestCallback,
    OH_OnRemoteDestroyCallback destroyCallback, void *userData);

/**
 * @brief 销毁{@link OHIPCRemoteStub}对象。
 * <br>- 服务端不再需要提供IPC服务时，释放Stub对象。
 * <br>- 服务端退出或模块卸载时，清理IPC资源。
 * <br>- 与{@link OH_IPCRemoteStub_Create}配对使用。
 * <br>- 必须在Stub对象不再被使用时调用。
 * <br>- 若创建时传入了destroyCallback，销毁后会自动触发destroyCallback释放userData。
 * <br>- 销毁后不能再使用该Stub对象进行任何操作。
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param stub 要销毁的OHIPCRemoteStub对象指针，不能为空。
 * @since 12
 */
void OH_IPCRemoteStub_Destroy(OHIPCRemoteStub *stub);

/**
 * @brief 销毁{@link OHIPCRemoteProxy}对象。
 * <br>- 客户端不再需要调用远端服务时，释放Proxy对象。
 * <br>- 客户端退出或模块卸载时，清理IPC资源。
 * <br>- 必须先调用{@link OH_IPCRemoteProxy_RemoveDeathRecipient}移除所有已添加的死亡监听。
 * <br>- 如果未移除监听就销毁Proxy对象，将导致死亡监听回调异常或内存泄漏。
 * <br>- 销毁后不能再调用该Proxy的任何方法。
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param proxy 要销毁的OHIPCRemoteProxy对象指针，不能为空。
 * @since 12
 */
void OH_IPCRemoteProxy_Destroy(OHIPCRemoteProxy *proxy);

/**
 * @brief IPC请求模式定义。同步请求模式适用于需要等待远端响应的场景，异步请求模式适用于不需要等待远端响应或需要提高并发性能
 * 的场景。
 *
 * @since 12
 */
typedef enum {
    /**
     * 同步请求模式。适用于需要等待返回结果的场景，如查询操作、简单请求响应场景。
     */
    OH_IPC_REQUEST_MODE_SYNC = 0,
    /**
     * 异步请求模式。适用于不需要立即获取结果或耗时操作的场景，如大批量数据传输、后台处理等。
     */
    OH_IPC_REQUEST_MODE_ASYNC = 1,
} OH_IPC_RequestMode;

/**
 * @brief IPC消息选项定义，用于配置IPC通信过程中的请求参数。
 *
 * @since 12
 */
#pragma pack(4)
typedef struct {
    /**
     * @brief 消息请求模式，用于指定IPC消息的请求方式。可选择同步模式或异步模式，同步模式适用于需要等待返回结果的场景，异步
     * 模式适用于不需要等待结果的场景。设置同步模式后，调用会阻塞当前线程等待返回结果；设置异步模式后，调用会立即返回，不等
     * 待结果。在C语言中必须显式初始化此成员。推荐初始化为同步模式（当需要获取返回结果时），或异步模式（当不需要返回结果时）。
     *
     * @since 12
     */
    OH_IPC_RequestMode mode;
    /**
     * @brief RPC预留参数，在RPC通信场景下可设置超时时间（单位：秒），该参数对IPC通信无效，使用IPC时可忽略此参数。取值范
     * 围为[0, 4294967295]。在RPC场景下，推荐根据业务需求设置合理的超时时间，避免长时间阻塞。超时后RPC调用会失败并返回超时
     * 错误。在C语言中必须显式初始化此成员，推荐初始化为0。
     *
     * @since 12
     */
    uint32_t timeout;
    /**
     * @brief 保留参数，必须传入NULL。传入非空指针时可能导致接口调用失败或未定义行为。
     *
     * @since 12
     */
    void* reserved;
} OH_IPC_MessageOption;
#pragma pack()

/**
 * @brief IPC消息发送函数，用于Proxy端向远端Stub发送IPC消息请求，支持同步和异步两种通信模式。
 * <br>- 客户端需要跨进程调用服务端能力时，发送请求并获取响应。
 * <br>- 实现客户端与服务端的IPC通信交互。
 * <br>- 调用远端服务的业务接口。
 * <br>- 同步模式适用于需要等待结果的请求，如查询操作；异步模式适用于无需等待结果的请求，如日志上报。
 * <br>- 同步调用会阻塞当前线程，应避免在UI线程中使用，以免造成卡顿。
 * <br>- 异步调用虽然不阻塞线程，但仍需注意调用频率，避免过度占用IPC通道。
 * <br>- 建议在调用前先使用{@link OH_IPCRemoteProxy_IsRemoteDead}检查远端是否存活。
 * <br>- 调用失败时，建议根据返回的错误码进行相应的重试或错误处理。
 * <br>- 频繁的IPC调用会影响性能，建议合理设计通信协议，减少调用次数。
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param proxy OHIPCRemoteProxy对象指针，不能为空。
 * @param code 用户定义的IPC命令字，范围：[0x01, 0x00ffffff]。超出范围时返回OH_IPC_CODE_OUT_OF_RANGE错误码。建议按业务模块
 *     分段定义code值，确保Proxy端和Stub端使用相同的命令字定义。同一服务接口的不同操作使用不同的code值区分。
 * @param data 请求数据对象指针，不能为空。
 * @param reply 响应数据对象指针。同步请求时不能为空，用于存储响应结果；异步请求时可以为空，为空时不存储响应结果。
 * @param option 消息选项指针，用于配置IPC消息发送模式（同步/异步）。当需要使用异步模式或自定义消息选项时传入此参数。异步请
 *     求时必须传入并设置相应的请求模式（OH_IPC_REQUEST_MODE_ASYNC），不传入或传NULL时默认使用同步模式
 *    （OH_IPC_REQUEST_MODE_SYNC）。
 * @return <ul>
 *         <li>发送成功返回{@link OH_IPC_SUCCESS}；</li>
 *         <li>参数不合法时返回{@link OH_IPC_CHECK_PARAM_ERROR}；</li>
 *         <li>远端OHIPCRemoteStub对象死亡返回{@link OH_IPC_DEAD_REMOTE_OBJECT}；</li>
 *         <li>code超出范围返回{@link OH_IPC_CODE_OUT_OF_RANGE}；</li>
 *         <li>其它返回{@link OH_IPC_INNER_ERROR}或用户自定义错误码（范围：[1909000, 1909999]）。</li>
 *         </ul>
 * @since 12
 */
int OH_IPCRemoteProxy_SendRequest(const OHIPCRemoteProxy *proxy, uint32_t code, const OHIPCParcel *data,
    OHIPCParcel *reply, const OH_IPC_MessageOption *option);

/**
 * @brief 从Stub端获取接口描述符。
 * <br>- 接口描述符是Stub对象的唯一标识，用于识别远端服务类型、进行服务版本兼容性检查或者验证远端服务是否实现了特定接口。
 * <br>- 返回的描述符字符串内存由用户提供的allocator分配，用户使用完毕后必须主动释放，否则会造成内存泄漏。
 * <br>- 即使函数调用失败，也需要检查descriptor是否非空并释放。
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param proxy OHIPCRemoteProxy对象指针，不能为空。
 * @param descriptor 用于存储描述符的内存地址，该内存由用户提供的分配器进行内存分配，用户使用完后需要主动释放，不能为空。
 * @param len 写入descriptor的数据长度，包含结束符，不能为空。
 * @param allocator 用户指定的用来分配descriptor的内存分配器，不能为空。
 * @return <ul>
 *         <li>发送成功返回{@link OH_IPC_SUCCESS}；</li>
 *         <li>参数错误返回{@link OH_IPC_CHECK_PARAM_ERROR}；</li>
 *         <li>远端OHIPCRemoteStub对象死亡返回{@link OH_IPC_DEAD_REMOTE_OBJECT}；</li>
 *         <li>内存分配失败返回{@link OH_IPC_MEM_ALLOCATOR_ERROR}；</li>
 *         <li>序列化读失败返回{@link OH_IPC_PARCEL_READ_ERROR}或用户自定义错误码。</li>
 *         </ul>
 * @since 12
 */
int OH_IPCRemoteProxy_GetInterfaceDescriptor(OHIPCRemoteProxy *proxy, char **descriptor, int32_t *len,
    OH_IPC_MemAllocator allocator);

/**
 * @brief 远端{@link OHIPCRemoteStub}对象死亡通知的回调函数类型。
 * <br>- 远端Stub对象所在进程异常退出或被系统杀死时，系统会触发此回调通知客户端。
 * <br>- 回调函数在Binder线程中执行，注意线程安全。回调中不建议进行复杂的IPC操作，避免潜在的死锁风险。
 * <br>- 常用于客户端需要感知服务端异常退出或崩溃、需要在服务端对象死亡时进行资源清理或状态重置以及需要实现服务端存活监控和
 * 故障恢复机制。
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param userData 用户私有数据指针，当需要在死亡通知回调中访问用户自定义数据时传入此参数，不需要访问用户数据时可以不传或
 *     传NULL。为NULL时回调函数中无法访问用户私有数据。
 * @since 12
 */
typedef void (*OH_OnDeathRecipientCallback)(void *userData);

/**
 * @brief {@link OHIPCDeathRecipient}对象销毁回调函数类型。常用于需要在死亡监听对象销毁时释放用户私有数据或需要清理死亡监听
 * 相关的资源。
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param userData 用户私有数据指针，当需要在死亡通知回调中访问用户自定义数据时传入此参数，不需要访问用户数据时可以不传或传
 *     NULL。为NULL时回调函数无法访问用户私有数据。
 * @since 12
 */
typedef void (*OH_OnDeathRecipientDestroyCallback)(void *userData);

/**
 * @brief 创建远端{@link OHIPCRemoteStub}对象死亡通知对象{@link OHIPCDeathRecipient}。用于监听远端Stub对象的死亡状态。常用
 * 于客户端需要监听服务端对象的死亡事件、需要实现服务端异常退出的感知机制以及需要在服务端崩溃时进行故障处理或自动重连。
 * <br>- 死亡回调会在远端Stub对象销毁或进程崩溃时触发，建议在回调中释放相关资源、重置状态、尝试重连。
 * <br>- 死亡回调可能在任意线程执行，需注意线程安全，避免在回调中进行耗时操作。
 * <br>- 建议在回调中不要直接销毁{@link OHIPCDeathRecipient}对象，应在回调外进行销毁操作。
 * <br>- 多个Proxy可以共用同一个{@link OHIPCDeathRecipient}对象，但需确保在销毁前从所有Proxy中移除。
 * <br>- 如果Proxy已死亡，添加死亡监听会立即触发回调，需在添加前做好状态检查。
 * <br>- 建议在应用初始化时创建并添加死亡监听，在应用退出时移除并销毁。
 * <br>- 创建后需要通过{@link OH_IPCRemoteProxy_AddDeathRecipient}添加死亡监听到Proxy对象。
 * <br>- 不再需要监听时，必须先调用{@link OH_IPCRemoteProxy_RemoveDeathRecipient}移除监听。
 * <br>- 移除监听后，必须调用{@link OH_IPCDeathRecipient_Destroy}销毁对象。
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param deathRecipientCallback 远端{@link OHIPCRemoteStub}对象死亡通知的回调处理函数，不能为空。
 * @param destroyCallback 对象销毁回调处理函数。当需要在{@link OHIPCDeathRecipient}对象销毁时执行清理操作（如释放userData
 *     资源）时传入此参数，不需要清理操作时可以不传或传NULL。为NULL时不监听对象销毁事件。
 * @param userData 用户私有数据指针，当需要在死亡通知回调中访问用户自定义数据时传入此参数，不需要访问用户数据时可以不传或传
 *     NULL。为NULL时回调函数无法访问用户私有数据。
 * @return <ul>
 *         <li>成功返回OHIPCDeathRecipient对象指针；失败返回NULL。</li>
 *         </ul>
 * @since 12
 */
OHIPCDeathRecipient* OH_IPCDeathRecipient_Create(OH_OnDeathRecipientCallback deathRecipientCallback,
    OH_OnDeathRecipientDestroyCallback destroyCallback, void *userData);

/**
 * @brief 销毁{@link OHIPCDeathRecipient}对象。常用于不再需要监听远端对象死亡事件以及客户端退出或模块卸载时，清理死亡监听
 * 资源。
 * <br>- 与{@link OH_IPCDeathRecipient_Create}配对使用。
 * <br>- 必须先调用{@link OH_IPCRemoteProxy_RemoveDeathRecipient}从所有Proxy中移除该监听对象。
 * <br>- 死亡监听对象不再需要时销毁。
 * <br>- 未移除监听直接销毁将导致回调异常或内存泄漏。
 * <br>- 若创建时传入了destroyCallback，销毁后会自动触发destroyCallback释放userData。
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param recipient 要销毁的OHIPCDeathRecipient对象指针，不能为空。
 * @since 12
 */
void OH_IPCDeathRecipient_Destroy(OHIPCDeathRecipient *recipient);

/**
 * @brief 向{@link OHIPCRemoteProxy}对象添加死亡监听，用于接收远端{@link OHIPCRemoteStub}对象死亡的回调通知。常用于客户端
 * 启动后，注册服务端死亡监听以便及时感知服务端异常、需要实现服务端故障检测和自动恢复机制以及需要在服务端不可用时及时释放相
 * 关资源或通知用户。
 * <br>- 未移除监听直接销毁对象可能导致回调异常或内存泄漏。
 * <br>- 先调用{@link OH_IPCDeathRecipient_Create}创建监听对象。
 * <br>- 调用{@link OH_IPCRemoteProxy_AddDeathRecipient}添加监听。
 * <br>- 在监听期间，当远端Stub对象死亡时，监听回调会被触发。
 * <br>- 在销毁Proxy或Recipient前，应先调用{@link OH_IPCRemoteProxy_RemoveDeathRecipient}移除监听。
 * <br>- 调用{@link OH_IPCDeathRecipient_Destroy}销毁监听对象。
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param proxy 需要添加死亡通知的OHIPCRemoteProxy对象指针，不能为空。
 * @param recipient 用于接收远程对象死亡通知的死亡对象指针，不能为空。
 * @return <ul>
 *         <li>成功返回{@link OH_IPC_SUCCESS}；</li>
 *         <li>参数错误返回{@link OH_IPC_CHECK_PARAM_ERROR}；</li>
 *         <li>其它返回{@link OH_IPC_INNER_ERROR}。</li>
 *         </ul>
 * @since 12
 */
int OH_IPCRemoteProxy_AddDeathRecipient(OHIPCRemoteProxy *proxy, OHIPCDeathRecipient *recipient);

/**
 * @brief 移除向{@link OHIPCRemoteProxy}对象已经添加的死亡监听。
 * <br>- 常用于不再需要监听远端对象死亡事件时取消注册或切换到其他服务实例时移除旧的死亡监听。
 * <br>- 如果不再需要该监听对象，应调用{@link OH_IPCDeathRecipient_Destroy}销毁。
 * <br>- 未销毁会导致内存泄漏。
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param proxy 需要移除死亡通知的OHIPCRemoteProxy对象指针，不能为空。
 * @param recipient 用于接收远程对象死亡通知的死亡对象指针，不能为空。
 * @return <ul>
 *         <li>成功返回{@link OH_IPC_SUCCESS}；</li>
 *         <li>参数错误返回{@link OH_IPC_CHECK_PARAM_ERROR}；</li>
 *         <li>其它返回{@link OH_IPC_INNER_ERROR}。</li>
 *         </ul>
 * @since 12
 */
int OH_IPCRemoteProxy_RemoveDeathRecipient(OHIPCRemoteProxy *proxy, OHIPCDeathRecipient *recipient);

/**
 * @brief 判断{@link OHIPCRemoteProxy}对象对应的远端{@link OHIPCRemoteStub}对象是否死亡。常用于在发送IPC请求前，主动检查服
 * 务端是否存活、在重连机制中判断是否需要重新建立连接以及在业务逻辑中需要根据服务端存活状态采取不同处理策略。
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param proxy 需要判断远端是否死亡的OHIPCRemoteProxy对象指针，不能为空。
 * @return <ul>
 *         <li>远端{@link OHIPCRemoteStub}对象死亡返回1；否则，返回0。参数非法时（如proxy为NULL），远端
 *         {@link OHIPCRemoteStub}对象不存在视为已死亡，返回1。</li>
 *         </ul>
 * @since 12
 */
int OH_IPCRemoteProxy_IsRemoteDead(const OHIPCRemoteProxy *proxy);

#ifdef __cplusplus
}
#endif

/** @} */
#endif
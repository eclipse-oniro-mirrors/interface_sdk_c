/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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
 * @addtogroup ArkUI_NativeModule
 * @{
 *
 * @brief Provides UI control capabilities of ArkUI on the native side for in-app intelligent
 * agents and UI automation, enabling the injection of control commands into specified UI nodes.
 *
 * @since 26.1.0
 */

/**
 * @file ui_event_injection.h
 *
 * @brief Declares the APIs used by in-app intelligent agents and UI automation to inject control
 * commands into specified UI nodes.
 *
 * @syscap SystemCapability.ArkUI.ArkUI.Full
 * @include <arkui/ui_event_injection.h>
 * @library libace_ndk.z.so
 * @kit ArkUI
 * @since 26.1.0
 */

#ifndef ARKUI_NATIVE_UI_EVENT_INJECTION_H
#define ARKUI_NATIVE_UI_EVENT_INJECTION_H

#include <stdint.h>
#include <stddef.h>

#include "common_type.h"
#include "error_code.h"
#include "ui_json_wrapper.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Enumerates the result codes of UI event injection.
 *
 * This enumeration is shared by all injection APIs, including relaxed interaction injection
 * (non-precise) and precise component-targeted injection. A nonzero result code indicates an
 * execution failure, and its specific value conveys the failure reason.
 *
 * @since 26.1.0
 */
typedef enum {
    /**
     * @brief The injected command was executed successfully.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVE_MODULE_UI_EVENT_INJECTION_RESULT_SUCCESS = 0,
    /**
     * @brief No component or target could be found to respond to the injected command.
     *
     * For example, the click coordinates do not hit any component, or the target required by the
     * execution mode cannot be located.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVE_MODULE_UI_EVENT_INJECTION_RESULT_TARGET_NOT_FOUND = 1,
    /**
     * @brief The command cannot be executed in the current UI context.
     *
     * The command is structurally valid, but its type or execution mode is not supported by the
     * current UI state.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVE_MODULE_UI_EVENT_INJECTION_RESULT_COMMAND_NOT_SUPPORTED = 2,
    /**
     * @brief The injected command was interrupted by a user operation.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVE_MODULE_UI_EVENT_INJECTION_RESULT_INTERRUPTED_BY_USER = 3,
} OH_ArkUI_NativeModule_UIEventInjection_ResultCode;

/**
 * @brief Callback for injection completion.
 *
 * Reports the results of command dispatch and immediate component handling, without waiting for
 * deferred effects or rendering. Each accepted request receives exactly one callback on the originating
 * UI thread after the injection function returns. Callbacks on different UI threads are not globally serialized.
 *
 * @param result [in] Result code of the injection execution. For details, see
 *     {@link OH_ArkUI_NativeModule_UIEventInjection_ResultCode}.
 * @param userData [in] Custom user data pointer supplied during injection. NULL if NULL was supplied.
 *        The framework stores only the pointer value for delivery to this callback. It does not
 *        access the pointed-to data, copy or free that data, or take ownership of it. After the
 *        request is accepted, the caller must keep non-NULL data valid until the callback returns.
 * @since 26.1.0
 */
typedef void (*OH_ArkUI_NativeModule_UIEventInjectionCallback)(
    OH_ArkUI_NativeModule_UIEventInjection_ResultCode result, void *userData);

/**
 * @brief Inject loose interactive commands into the UI asynchronously. This command expresses a high-level interaction intention. (click, content_switch, scroll, backpress, or key), not specific to specific components; The system is based on the mode. This command is carried by the {@link OH_ArkUI_NativeModule_UIJsonWrapper} object created with {@link OH_ArkUI_NativeModule_UIJsonWrapperCreate}. The top-level structure of the command payload is as follows: {"schemaVersion": "< protocol version >", "cmd": {"type": "< command type>","mode": "< execution mode>","action_info":{...}}} The specific parameters of the command are as follows: action_info field optional unless marked as required: - click: mode (optional, defaults to "auto"); action_info. coordinates with x1 and y1 (both required). - content_switch: mode must be "target"; action_info.count must be a positive integer (optional, default 1). action_info.direct (Forward | Backward, optional. Default: Forward); action_info.codices.pos with x and y (required). - scroll: mode (optional, default to auto); action_info.direct ("forward" | "backward" | "left" | "right" | "up" | "down", optional, default" forward"; action_info.mote, non-negative physical pixel value (optional, default to one-third of the window height); action_info. Coordinates where x1 and y1 are required and x2 and y2 are optional. - backpress: no parameter. - key: action_info.code: virtual key code of the key, which must be a valid key code (mandatory). All position coordinates are window-relative, in physical pixels (px). Returns {@link RKUI_ERROR_CODE_PARAM_INVALID} if the required field is missing or the value is out of its valid range. This function is thread-safe, can be called from any thread, does not block the caller, and is not async-signal-safe.
 *
 * @param uiContext [in] Pointer to a UI instance. It must not be NULL.
 * @param command [in] Configured JSON command. It must not be NULL and must remain valid for the
 *     duration of the call. The callee does not retain it.
 * @param callback [in] Optional callback, invoked once when the injected command finishes executing.
 *     It can be NULL.
 * @param userData [in] Custom user data passed to the callback. It can be NULL. The framework does
 *     not take ownership of it; the caller must keep it valid until the callback completes.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} if the command is queued successfully.</li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter is invalid or a required field is missing.</li>
 *     <li>{@link ARKUI_ERROR_CODE_UI_CONTEXT_INVALID} if the UI context is invalid.</li>
 *     </ul>
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIEventInjectRelaxedInteraction(
    ArkUI_ContextHandle uiContext,
    const OH_ArkUI_NativeModule_UIJsonWrapper *command,
    OH_ArkUI_NativeModule_UIEventInjectionCallback callback,
    void *userData);

/**
 * @brief Injects a control command into a target UI node asynchronously.
 *
 * This API provides no cancellation operation or fixed completion timeout. Completion depends on
 * UI-thread task processing. A caller-side wait timeout does not cancel an accepted request.
 * Instance destruction does not cancel completion callbacks for accepted requests.
 *
 * @param uiContext [in] Pointer to a UI instance. Must not be NULL. The caller
 *     must be on the UI thread of this instance; a detected thread violation
 *     triggers a fatal abort. The uniqueId must resolve to a node within this instance.
 *     The pointer must remain valid throughout this function call.
 * @param uniqueId [in] Unique ID of the target node. The framework resolves this ID
 *     to the corresponding node within the uiContext instance.
 * @param command [in] Command data, which cannot be null and is carried by the
 *     {@link OH_ArkUI_NativeModule_UIJsonWrapper} object created by {@link OH_ArkUI_NativeModule_UIJsonWrapperCreate}.
 *     The top-level structure of the command content is as follows: {"schemaVersion": "<ProtocolVersion >", "cmd":
 *     {"type": "< Command Type >", "action_info": {...}}} Supported protocol versions, command types, and action_info
 *     field restrictions and examples. For details, see the API Development Guide. JSON data is copied internally
 *     before the function is returned. Commands owned by the caller can be destroyed after this function is returned.
 * @param callback [in] Completion callback. Must not be NULL. After the request is accepted,
 *     it must remain callable until it returns, even if the caller's wait times out.
 * @param userData [in] Custom user data pointer passed to the callback. Can be NULL.
 *     The data is managed by the caller. After acceptance, non-NULL data must remain valid
 *     until the callback returns, even if the caller's wait times out.
 * @return If {@link ARKUI_ERROR_CODE_NO_ERROR} is returned, the request has been handled and the execution result
 *     is reported through callback.
 *     If other values are returned, the request is rejected, no command is executed, and no callback is triggered.
 *     <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR}Request has been accepted. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} command or callback is NULL, the command data is invalid, or the
 *     command fails to be submitted. </li>
 *     <li>{@link ARKUI_ERROR_CODE_NODE_NOT_FOUND} uniqueId cannot be resolved to a node within a uiContext instance.
 *     </li>
 *     <li>{@link ARKUI_ERROR_CODE_UI_CONTEXT_INVALID} uiContext is NULL, or the corresponding UI instance is being
 *     destroyed or has expired. </li>
 *     <li>{@link ARKUI_ERROR_CODE_COMMAND_UNFINISHED}In the current process, the restriction of the previous command on
 *     subsequent requests has not been removed:
 *     After the command is accepted, this error code is returned for other valid requests in the same process. This
 *     restriction is lifted by the framework before the completion callback is called,
 *     The command can be submitted again within the completion of the callback, but the parameter and UI thread
 *     requirements must still be met. Requests rejected by this error code can be retried after the restriction is
 *     removed,
 *     Admissibility depends on the status of other requests in the process at that time. </li>
 *     </ul>
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIEventInjectCompositeCommand(
    ArkUI_ContextHandle uiContext,
    uint32_t uniqueId,
    const OH_ArkUI_NativeModule_UIJsonWrapper *command,
    OH_ArkUI_NativeModule_UIEventInjectionCallback callback,
    void *userData);

#ifdef __cplusplus
};
#endif

#endif // ARKUI_NATIVE_UI_EVENT_INJECTION_H
/** @} */

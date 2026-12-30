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
 * @brief Provides UI perception capabilities of ArkUI on the native side for in-app intelligent
 * agents and UI automation, enabling observation of user interaction events and hit nodes.
 *
 * @since 26.1.0
 */

/**
 * @file ui_info_collection.h
 *
 * @brief Declares the APIs used by in-app intelligent agents and UI automation to observe UI
 * interaction events and hit nodes.
 *
 * Status-returning functions report errors through ArkUI_ErrorCode. Asynchronous execution results
 * are reported through the documented completion callback. errno is not an error-reporting channel
 * for these APIs; its value after a call is unspecified and must not be used to determine success or failure.
 *
 * @syscap SystemCapability.ArkUI.ArkUI.Full
 * @include <arkui/ui_info_collection.h>
 * @library libace_ndk.z.so
 * @kit ArkUI
 * @since 26.1.0
 */

#ifndef ARKUI_NATIVE_UI_INFO_COLLECTION_H
#define ARKUI_NATIVE_UI_INFO_COLLECTION_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "multimedia/image_framework/image/pixelmap_native.h"

#include "common_type.h"
#include "error_code.h"
#include "ui_json_wrapper.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Defines the types of UI interaction events that can be listened for.
 *
 * Each enumerated value is a bit flag used to construct **eventMask** passed to
 * {@link OH_ArkUI_NativeModule_UIInfoCollectionRegisterInteractionObserver}.
 *
 * @since 26.1.0
 */
typedef enum {
    /**
     * @brief No event.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_UIINFOCOLLECTION_INTERACTION_EVENT_NONE = 0,
    /**
     * @brief Tap gesture.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_UIINFOCOLLECTION_INTERACTION_EVENT_TAP = 1 << 0,
    /**
     * @brief Click.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_UIINFOCOLLECTION_INTERACTION_EVENT_CLICK = 1 << 1,
    /**
     * @brief Long press gesture.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_UIINFOCOLLECTION_INTERACTION_EVENT_LONG_PRESS = 1 << 2,
    /**
     * @brief Pan gesture.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_UIINFOCOLLECTION_INTERACTION_EVENT_PAN = 1 << 3,
    /**
     * @brief Pinch gesture.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_UIINFOCOLLECTION_INTERACTION_EVENT_PINCH = 1 << 4,
    /**
     * @brief Rotation gesture.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_UIINFOCOLLECTION_INTERACTION_EVENT_ROTATION = 1 << 5,
    /**
     * @brief Swipe gesture.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_UIINFOCOLLECTION_INTERACTION_EVENT_SWIPE = 1 << 6,
    /**
     * @brief Unified drag and drop.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_UIINFOCOLLECTION_INTERACTION_EVENT_DRAG = 1 << 7,
    /**
     * @brief Raw touch down or up.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_UIINFOCOLLECTION_INTERACTION_EVENT_TOUCH = 1 << 8
} OH_ArkUI_NativeModule_UIInfoCollection_InteractionEventType;

/**
 * @brief Defines the callback type for receiving perceived interaction events. The callback receives the event data through the borrowed {@link OH_ArkUI_NativeModule_UIJsonWrapper} object and does not take ownership of the object. The object is valid only during the current callback. The callback cannot retain or destroy the object. All position coordinates in the event data are relative to the screen (display) in physical pixels (px). The top level of the event data always contains the schemaVersion field. The top-level structure is {"schemaVersion": "<ProtocolVersion>", "type": "<EventType>", ...}. The following table lists the fields corresponding to each event type. - Tap gestures or tap events: id, point, count, fingers. - Touch and hold gesture: id, point, actualDuration(ms), action ("end"). - Drag gesture: id, point, direction, action ("start" | "end" | "cancel"). - Pinch gesture: id, point (array consisting of [x, y]), fingers, action ("start" | "end" | "cancel"); The scale field is contained only when the value is end. - Rotation gesture: id, point (array consisting of [x, y]), fingers, action ("start" | "end" | "cancel"); The angle field is contained only when the value is end. The unit is degree. - Sliding gesture: id, downPoint (array consisting of [x, y]), upPoint (array consisting of [x, y]), direction, speed, and actualSpeed. - Drag event: action ("start" | "end"); "start" contains id, point, hostName, and actualDuration. The value of end contains point, dropResult ("success" | "fail"), id (target node ID, which is contained only when the operation is successful), and host name. - Touch event: action ("down" | "up"), fingerId, point; If the value is down, the value also contains the ID (hit node ID).
 *
 * @param json [in] Borrowed JSON object, which is valid only during the callback.
 * @param userData [in] User-defined data transferred during registration. The value can be null. The framework does
 *     not take ownership of it, nor does it dereference or release the pointer.
 * @since 26.1.0
 */
typedef void (*OH_ArkUI_NativeModule_UIInfoCollectionInteractionJsonCallback)(
    const OH_ArkUI_NativeModule_UIJsonWrapper *json, void *userData);

/**
 * @brief Registers an observer for UI interaction events.
 *
 * This function is not thread-safe and cannot be called in a non-main thread.
 * The observer receives only the event callbacks of the types specified by **eventMask**. Multiple observers can be
 * registered for the same UI instance.
 * If the same combination of **callback** and **userData** is used for repeated registration, a new independent
 * observer is created and a new registration ID is allocated.
 *
 * When the observer is no longer needed, you must call
 * {@link OH_ArkUI_NativeModule_UIInfoCollectionUnregisterInteractionObserver}
 * to unregister the callback.
 *
 * @param uiContext [in] Pointer to the UI instance, which cannot be null.
 * @param eventMask [in] Bit mask of the event type to be listened on. The value consists of the enumerated values
 *     of {@link OH_ArkUI_NativeModule_UIInfoCollection_InteractionEventType} by bit or. The supported flag bits range
 *     from OH_ARKUI_NATIVEMODULE_UIINFOCOLLECTION_INTERACTION_EVENT_TAP to
 *     OH_ARKUI_NATIVEMODULE_UIINFOCOLLECTION_INTERACTION_EVENT_TOUCH. The bits outside the range are ignored. Returns
 *     {@link ARKUI_ERROR_CODE_PARAM_INVALID} if no supported flags are set.
 * @param registerID [out] Pointer to the watcher registration ID. The value cannot be NULL. The value it points to
 *     does not need to be initialized. If the registration is successful, the registration ID is written. If the
 *     registration fails, the registration ID is set to 0.
 * @param callback [in] Callback function invoked when an event occurs. The value cannot be NULL.
 * @param userData [in] User-defined data transferred to the callback. The value can be NULL. The framework does not
 *     take ownership of it; The caller must ensure that the data remains valid until the watcher logs out.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} Operations succeeded. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} The mandatory pointer parameter is set to **NULL**, or **eventMask**
 *     does not contain any supported flag bits. </li>
 *     <li>{@link ARKUI_ERROR_CODE_UI_CONTEXT_INVALID} The UI context is invalid. </li>
 *     <li>{@link ARKUI_ERROR_CODE_CAPI_INIT_ERROR} API initialization error. </li>
 *     </ul>
 * @mainthread
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIInfoCollectionRegisterInteractionObserver(
    ArkUI_ContextHandle uiContext,
    uint32_t eventMask,
    uint32_t *registerID,
    OH_ArkUI_NativeModule_UIInfoCollectionInteractionJsonCallback callback,
    void *userData);

/**
 * @brief Unregisters an observer for interaction events.
 *
 * After this call is complete, the corresponding callback will not be called.
 *
 * This function is not thread-safe and cannot be called in a non-main thread.
 *
 * @param registerID [in] Registration ID returned when the registration is successful.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} Operations succeeded. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} Invalid registration ID. </li>
 *     <li>{@link ARKUI_ERROR_CODE_CAPI_INIT_ERROR} API initialization error. </li>
 *     </ul>
 * @mainthread
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIInfoCollectionUnregisterInteractionObserver(uint32_t registerID);

/**
 * @brief Declare a UI tree collection request structure.
 *
 * @since 26.1.0
 */
typedef struct OH_ArkUI_NativeModule_UIAgentTreeRequest OH_ArkUI_NativeModule_UIAgentTreeRequest;

/**
 * @brief Enumeration of the collection type of the UI tree.
 *
 * @since 26.1.0
 */
typedef enum {
    /**
     * @brief Collects the full UI tree, including invisible, transparent, off-screen, and blocked nodes.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVE_MODULE_UI_AGENT_TREE_FULL = 0,
    /**
     * @brief Collects the visible tree after visibility, clipping, off-screen, and occlusion filtering.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVE_MODULE_UI_AGENT_TREE_VISIBLE = 1
} OH_ArkUI_NativeModule_UIAgentTreeType;

/**
 * @brief Defines the type of a callback called when an asynchronous JSON tree collection request is complete.
 *
 * Each accepted request triggers the callback only once on the UI thread.
 * The callback receives a non-null JSON object and takes ownership of it only when **errorCode** is set to
 * **ARKUI_ERROR_CODE_NO_ERROR**.
 * The caller must call **OH_ArkUI_NativeModule_UIJsonWrapperDestroy** to release the object.
 *
 * @param context [in] UI context used when a request is initiated.
 * @param requestId [in] Identifier assigned to the accepted request.
 * @param errorCode [in] Request processing result.
 * @param json [in] Immutable JSON result. If the request fails, the value is NULL. If the request succeeds, the
 *     control tree in JSON format is included. The top level of the JSON object contains the schemaVersion field. The
 *     developer must release the object after using it.
 * @param userData [in] Data sent by the invoker to the OH_ArkUI_NativeModule_UIAgentGetTreeJsonAsync. Can be NULL,
 *     indicating that no custom context is provided. The pointer is returned as is, and the framework does not
 *     dereference or release the data it points to. The ownership of the data remains with the caller. The caller must
 *     ensure that the data is valid until the callback is returned.
 * @since 26.1.0
 */
typedef void (*OH_ArkUI_NativeModule_UIAgentJsonCallback)(ArkUI_ContextHandle context, uint64_t requestId, 
    ArkUI_ErrorCode errorCode, OH_ArkUI_NativeModule_UIJsonWrapper *json, void *userData);

/**
 * @brief Creates a UI tree collection request.
 * @param treeType [in] UI tree type, which must be an enumerated value in OH_ArkUI_NativeModule_UIAgentTreeType.
 * @param request [out] Address of the pointer for receiving the created request object. The value cannot be NULL.
 *     When the creation is successful, the request is dereferenced as a non-null pointer and points to a valid
 *     {@link OH_ArkUI_NativeModule_UIAgentTreeRequest} object. The caller has the ownership of the object. After the
 *     object is used, {@link OH_ArkUI_NativeModule_UIAgentTreeRequestDestroy} must be called to release the object. If
 *     the creation fails, the request dereference is NULL and the caller does not need to release the request.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} The request is successfully created. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} The value of **request** is **NULL**, or the value of **treeType** is
 *     not
 *     an enumerated value of {@link OH_ArkUI_NativeModule_UIAgentTreeType}. </li>
 *     <li>{@link ARKUI_ERROR_CODE_RESOURCE_EXHAUSTED} Memory allocation fails. </li>
 *     </ul>
 * @release OH_ArkUI_NativeModule_UIAgentTreeRequestDestroy {request}
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIAgentTreeRequestCreate(OH_ArkUI_NativeModule_UIAgentTreeType treeType,
    OH_ArkUI_NativeModule_UIAgentTreeRequest **request);

/**
 * @brief Destroys a UI tree collection request object.
 *
 * If **NULL** is passed, no operation is performed.
 * @param request [in] Request object to be destroyed.
 * @since 26.1.0
 */
void OH_ArkUI_NativeModule_UIAgentTreeRequestDestroy(OH_ArkUI_NativeModule_UIAgentTreeRequest *request);

/**
 * @brief Sets whether to filter pure layout nodes from the returned UI tree.
 *
 * By default, filtering is disabled. After this option is enabled, the descendant nodes that need to be retained under
 * the filtered node are mounted to the nearest ancestor node that is still retained,
 * and the original relative order is retained.
 *
 * @param request [in] Request object to be configured.
 * @param enabled [in] Indicates whether to filter pure layout nodes.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} The option is set successfully. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} The value of **request** is **NULL**. </li>
 *     </ul>
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIAgentTreeRequestSetFilterPureLayoutNodes(
    OH_ArkUI_NativeModule_UIAgentTreeRequest *request, bool enabled);

/**
 * @brief Sets whether to filter completely occluded nodes from the returned UI tree.
 *
 * By default, filtering is disabled and this option can be enabled only for visible tree collection requests. Enabling
 * occlusion filtering may cause a significant increase in the additional computation required for collection. Use this
 * option based on the complexity of the UI.
 * Disabling this option does not disable visibility filtering, clipping filtering, off-screen node filtering, or fully
 * transparent node filtering.
 *
 * The opacity threshold that the occluding node must meet is set by
 * {@link OH_ArkUI_NativeModule_UIAgentTreeRequestSetOcclusionOpacityThreshold}.
 * Modifying this option does not change the threshold.
 *
 * @param request [in] Request object to be configured, which cannot be null.
 * @param enabled [in] true indicates that occlusion filtering is enabled, and false indicates that occlusion
 *     filtering is disabled.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} The option is set successfully. Setting this parameter to **false** for a
 *     complete tree collection request will also succeed. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} The value of **request** is **NULL**. </li>
 *     <li>{@link ARKUI_ERROR_CODE_ATTRIBUTE_OR_EVENT_NOT_SUPPORTED} **enabled** is set to **true** for a complete tree
 *     collection request.
 *     In this case, the request object remains unchanged. To enable this option, use a visible tree collection request.
 *     </li>
 *     </ul>
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIAgentTreeRequestSetFilterOccludedNodes(
    OH_ArkUI_NativeModule_UIAgentTreeRequest *request, bool enabled);

/**
 * @brief Sets the minimum value of the final opacity that a node must reach when it is used as an occluder in occlusion
 * determination.
 *
 * The default value is **1.0**. This option is supported only for visible tree collection requests.
 * The target node is removed only when the union of the areas of the occluding nodes that meet the threshold condition
 * completely covers the valid visible area of the target node.
 *
 * If occlusion filtering is not enabled using {@link OH_ArkUI_NativeModule_UIAgentTreeRequestSetFilterOccludedNodes},
 * this threshold does not take effect.
 *
 * @param request [in] UI tree collection request.
 * @param threshold [in] Opacity threshold. The value range is [0.0, 1.0].
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} The threshold is set successfully. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} The value of **request** is **NULL**. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_OUT_OF_RANGE} The threshold is out of the valid range. </li>
 *     <li>{@link ARKUI_ERROR_CODE_ATTRIBUTE_OR_EVENT_NOT_SUPPORTED} The request is a complete tree collection request.
 *     </li>
 *     </ul>
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIAgentTreeRequestSetOcclusionOpacityThreshold(
    OH_ArkUI_NativeModule_UIAgentTreeRequest *request, float threshold);

/**
 * @brief Sets whether to collect additional interaction information.
 *
 * By default, collection is disabled. After this option is enabled, the result will contain supported interaction
 * information, such as whether a node is clickable, focusable, or editable.
 * This option does not register an event observer or change the interaction behavior of any node.
 *
 * Disabling this option does not remove the existing fields in the default simplified result.
 * This option is not implicitly enabled for advanced attribute collection, and fields specific to this option are not
 * collected.
 *
 * @param request [in] Request object to be configured, which cannot be null.
 * @param enabled [in] The value true indicates that interaction information is collected. The value false indicates
 *     that interaction information is not collected.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} The option is set successfully. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} The value of **request** is **NULL**. </li>
 *     </ul>
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIAgentTreeRequestSetInteractionInfo(
    OH_ArkUI_NativeModule_UIAgentTreeRequest *request, bool enabled);

/**
 * @brief Sets whether to collect additional accessibility information.
 *
 * By default, collection is disabled. After this option is enabled, the result will contain supported accessibility
 * information, such as accessibility content.
 * This option does not enable the accessibility service or change the behavior of nodes.
 *
 * Disabling this option does not remove the existing fields in the default simplified result.
 * This option is not implicitly enabled for advanced attribute collection, and fields specific to this option are not
 * collected.
 *
 * @param request [in] Request object to be configured, which cannot be null.
 * @param enabled [in] The value true indicates that accessibility information is collected. The value false
 *     indicates that accessibility information is not collected.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} The option is set successfully. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} The value of **request** is **NULL**. </li>
 *     </ul>
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIAgentTreeRequestSetAccessibilityInfo(
    OH_ArkUI_NativeModule_UIAgentTreeRequest *request, bool enabled);

/**
 * @brief Sets whether to collect advanced visual attributes.
 *
 * By default, collection is disabled. After this option is enabled, the result will additionally contain supported
 * attributes that describe the appearance that can be directly perceived,
 * for example, visual style and display status.
 *
 * By default, existing attributes in the simplified result will not be collected again. Regardless of whether the
 * interaction information and accessibility information collection options are enabled,
 * the dedicated fields of these two types of information do not belong to this group of attributes. Internal diagnostic
 * attributes are never included.
 *
 * This option is independent of the advanced functional attribute collection option and does not change the nodes
 * retained in the UI tree.
 *
 * @param request [in] Request object to be configured, which cannot be null.
 * @param enabled [in] The value true indicates that advanced visual attributes are collected. The value false
 *     indicates that advanced visual attributes are not collected.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} The option is set successfully. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} The value of **request** is **NULL**. </li>
 *     </ul>
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIAgentTreeRequestSetCollectVisualProperties(
    OH_ArkUI_NativeModule_UIAgentTreeRequest *request, bool enabled);

/**
 * @brief Sets whether to collect advanced functional attributes.
 *
 * By default, collection is disabled. After this option is enabled, the result will additionally contain supported
 * attributes that describe the component behavior and functional capabilities configured by developers.
 *
 * By default, existing attributes in the simplified result will not be collected again. Regardless of whether the
 * interaction information and accessibility information collection options are enabled,
 * the dedicated fields of these two types of information do not belong to this group of attributes. Internal diagnostic
 * attributes are never included.
 *
 * This option is independent of the advanced visual attribute collection option and does not change the nodes retained
 * in the UI tree.
 *
 * @param request [in] Request object to be configured. The value cannot be null.
 * @param enabled [in] true indicates that advanced function attributes are collected. false indicates that advanced
 *     function attributes are not collected.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} The option is set successfully. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} The value of **request** is **NULL**. </li>
 *     </ul>
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIAgentTreeRequestSetCollectFunctionalProperties(
    OH_ArkUI_NativeModule_UIAgentTreeRequest *request, bool enabled);

/**
 * @brief Collects the UI tree synchronously and returns the result in JSON format.
 *
 * This function must be called on the UI thread. The result can contain a maximum of 5,000 nodes and cannot exceed 5
 * MiB.
 * The size limit is subject to the standard compact format JSON. If the formatted output with indentation and line
 * breaks exceeds 5 MiB, the request fails.
 * Partial JSON data will not be returned.
 *
 * @param context [in] UI context to which the UI tree to be collected belongs.
 * @param request [in] Collection request.
 * @param format [in] JSON output format.
 * @param json [out] Output parameter used to receive an immutable JSON result object. It cannot be NULL and must
 *     point to a valid writable storage space during the invoking. The caller does not need to initialize *json in
 *     advance. If the operation is successful, *json is not NULL, and the top level of the result object contains the
 *     schemaVersion field. The caller has ownership of the resulting object and must call
 *     {@link OH_ArkUI_NativeModule_UIJsonWrapperDestroy} to release the object. In the case of any failure, *json is
 *     set to NULL as long as JSON points to a valid writable storage space, and the caller does not need to release the
 *     result object.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR}. The collection is successful. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID}. The parameter or output format is invalid. </li>
 *     <li>{@link ARKUI_ERROR_CODE_UI_CONTEXT_INVALID} The UI context is invalid. </li>
 *     <li>{@link ARKUI_ERROR_CODE_NODE_ON_INVALID_THREAD}. The method is called on a non-UI thread. </li>
 *     <li>{@link ARKUI_ERROR_CODE_RESULT_TOO_LARGE}. The result exceeds the node quantity or size limit. </li>
 *     <li>{@link ARKUI_ERROR_CODE_RESOURCE_EXHAUSTED} Memory allocation fails. </li>
 *     <li>{@link ARKUI_ERROR_CODE_INTERNAL_ERROR} Other internal errors occur. </li>
 *     </ul>
 * @release ui_json_wrapper/OH_ArkUI_NativeModule_UIJsonWrapperDestroy {json}
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIAgentGetTreeJson(ArkUI_ContextHandle context,
    const OH_ArkUI_NativeModule_UIAgentTreeRequest *request,
    OH_ArkUI_NativeModule_UIJsonFormat format,
    OH_ArkUI_NativeModule_UIJsonWrapper **json);

/**
 * @brief Initiates an asynchronous UI tree collection request and receives the collection result through an
 * asynchronous callback.
 *
 * This function must be called on the UI thread. Before the function returns a result, the request and format are
 * copied.
 * Therefore, the caller can destroy or reuse the request object immediately after the call returns.
 * Each accepted request is completed only once on the UI thread.
 *
 * @param context [in] UI context to which the UI tree to be collected belongs.
 * @param request [in] Collection request.
 * @param format [in] JSON output format.
 * @param callback [in] Callback function invoked when a request is complete. When the request is successful, the
 *     callback obtains the ownership of the JSON object in the JSON parameter. You must call
 *     OH_ArkUI_NativeModule_UIJsonWrapperDestroy to release the object. The top level of the JSON object contains the
 *     schemaVersion field.
 * @param userData [in] Data provided by the caller and transferred to the callback. The value can be NULL,
 *     indicating that the user-defined context is not provided. The framework only saves the pointer value until the
 *     request is complete and returns it as it is. It does not copy, dereference, or release the data pointed to by the
 *     pointer. The data is owned by the caller. The caller must ensure that the data is valid until the callback is
 *     complete. This pointer is not retained when a request is rejected synchronously.
 * @param requestId [out] Output parameter to receive the identifier of the accepted request.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} The request has been accepted. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID}. The parameter or output format is invalid. </li>
 *     <li>{@link ARKUI_ERROR_CODE_UI_CONTEXT_INVALID} The UI context is invalid. </li>
 *     <li>{@link ARKUI_ERROR_CODE_NODE_ON_INVALID_THREAD}. The method is called on a non-UI thread. </li>
 *     <li>{@link ARKUI_ERROR_CODE_COMMAND_UNFINISHED} The previous request has not been completed. </li>
 *     </ul>
 * @release arkui/ui_json_wrapper.h/OH_ArkUI_NativeModule_UIJsonWrapperDestroy {json}
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIAgentGetTreeJsonAsync(ArkUI_ContextHandle context,
    const OH_ArkUI_NativeModule_UIAgentTreeRequest *request,
    OH_ArkUI_NativeModule_UIJsonFormat format,
    OH_ArkUI_NativeModule_UIAgentJsonCallback callback, void *userData, uint64_t *requestId);

/**
 * @brief Collects the text on the current ArkUI page synchronously and outputs the result in JSON format.
 *
 * Each JSON item contains **id** that indicates the integer to identify the control, **rect** that indicates the
 * rectangular area relative to the target window,
 * and **content** that indicates the string representing the text content.
 * After using this function, you must call **OH_ArkUI_NativeModule_UIJsonWrapperDestroy** to release the memory
 * occupied by the result.
 * This function must be called on the UI thread.
 *
 * @param uiContext [in] Context of the target UI instance whose text is to be collected.
 * @param pageText [out] Address of the output pointer for receiving the result object. The value cannot be NULL.
 *     The caller must initialize the pointer to NULL. When the interface is invoked successfully, the address pointed
 *     by the output pointer is a valid {@link OH_ArkUI_NativeModule_UIJsonWrapper} object. The top layer of the JSON
 *     object contains the schemaVersion field for compatibility check. The caller must call
 *     {@link OH_ArkUI_NativeModule_UIJsonWrapperDestroy} to release the object after using it. If the call fails, the
 *     object pointer to which it points is NULL.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} Operations succeeded. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} The value of **pageText** is **NULL**. </li>
 *     <li>{@link ARKUI_ERROR_CODE_UI_CONTEXT_INVALID} The value of **uiContext** is **NULL** or invalid. </li>
 *     <li>{@link ARKUI_ERROR_CODE_CAPI_INIT_ERROR} The native implementation is unavailable. </li>
 *     <li>{@link ARKUI_ERROR_CODE_INTERNAL_ERROR} The current page does not exist, the size of the JSON data cannot be
 *     represented by uint32_t,
 *     or the collection or serialization fails. </li>
 *     </ul>
 * @release ui_json_wrapper/OH_ArkUI_NativeModule_UIJsonWrapperDestroy {pageText}
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIAgentGetPageText(
    ArkUI_ContextHandle uiContext, OH_ArkUI_NativeModule_UIJsonWrapper** pageText);

/**
 * @brief Declare the ArkUI content change event structure.
 * @since 26.1.0
 */
typedef struct OH_ArkUI_NativeModule_UIContentChangeEvent OH_ArkUI_NativeModule_UIContentChangeEvent;

/**
 * @brief UI Content Change Event Type Enumeration
 * @since 26.1.0
 */
typedef enum OH_ArkUI_NativeModule_UIContentChangeEventCategory {
    /**
     * @brief Page switch events, including Navigation, Router, Swiper, and Tabs switchover events.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_EVENT_CATEGORY_PAGE = 1U << 0,
    /**
     * @brief Scroll event.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_EVENT_CATEGORY_SCROLL = 1U << 1,
    /**
     * @brief Overlay events, such as events for modals, menus, or popups.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_EVENT_CATEGORY_OVERLAY = 1U << 2,
    /**
     * @brief All supported event categories.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_EVENT_CATEGORY_ALL = ~0U
} OH_ArkUI_NativeModule_UIContentChangeEventCategory;

/**
 * @brief UI Content Change Event Ignore Enumeration
 * @since 26.1.0
 */
typedef enum OH_ArkUI_NativeModule_UIContentChangeIgnoreType {
    /**
     * @brief Scroll by events.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_CONTENTCHANGE_IGNORE_SCROLLBY = 1U << 0,
    /**
     * @brief Scroll to events.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_CONTENTCHANGE_IGNORE_SCROLLTO = 1U << 1,
    /**
     * @brief Toast events.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_CONTENTCHANGE_IGNORE_TOAST = 1U << 2
} OH_ArkUI_NativeModule_UIContentChangeIgnoreType;

/**
 * @brief Enumerates ArkUI state change event types.
 *
 * @since 26.1.0
 */
typedef enum OH_ArkUI_NativeModule_UIContentChangeEventType {
    /**
     * @brief Start of page change.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_EVENT_PAGE_CHANGE_START = 0,
    /**
     * @brief End of page change
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_EVENT_PAGE_CHANGE_END = 1,
    /**
     * @brief Start of scrolling events
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_EVENT_SCROLL_START = 2,
    /**
     * @brief A scroll interaction and any following inertial scrolling have ended.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_EVENT_SCROLL_END = 3,
    /**
     * @brief An overlay has finished appearing.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_EVENT_OVERLAY_SHOW = 4,
    /**
     * @brief An overlay has finished disappearing.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_EVENT_OVERLAY_HIDE = 5,
    /**
     * @brief A Swiper transition has started.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_EVENT_SWIPER_START = 6,
    /**
     * @brief A Swiper transition has completed, including its transition animation, if any.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_EVENT_SWIPER_END = 7,
    /**
     * @brief The Swiper transition is interrupted, and Swiper springs back to the starting index.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_EVENT_SWIPER_CANCEL = 8,
    /**
     * @brief Tabs Start Event
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_EVENT_TABS_START = 9,
    /**
     * @brief Tabs End Event
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_EVENT_TABS_END = 10,
    /**
     * @brief Cancel the event after the Tabs switch starts. Rebound to the index after the start
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVEMODULE_EVENT_TABS_CANCEL = 11
} OH_ArkUI_NativeModule_UIContentChangeEventType;

/**
 * @brief Defines the type of the callback called when a registered ArkUI status change event is triggered.
 *
 * The callback is executed on the UI thread associated with the UI context specified during registration.
 * The event snapshot cannot be modified and is valid only before the callback returns.
 * ArkUI only borrows **userData** and does not obtain its ownership. ArkUI will not access or release the data pointed
 * to by **userData**.
 *
 * @param event [in] Pointer to the immutable event snapshot.
 * @param userData [in] Pointer transferred during callback registration. The value can be NULL.
 * @since 26.1.0
 */
typedef void (*OH_ArkUI_NativeModule_UIContentChangeEventCallback)(
    const OH_ArkUI_NativeModule_UIContentChangeEvent* event, void* userData);

/**
 * @brief Subscribes to ArkUI status change events of the selected class for a specified UI context.
 *
 * Each successful call creates an independent subscription. The returned subscription ID is non-zero and unique within
 * the UI context.
 * The callback is executed synchronously on the UI thread associated with the UI context.
 * ArkUI only borrows **uiContext** and **userData** and does not release them. If the operation fails, the value
 * pointed to by **subscriptionId** is not changed.
 * This function must be called on the UI thread. Calling it from a non-UI thread will cause the process to terminate.
 *
 * @param uiContext [Input parameter] UI context to be listened for. This handle must remain valid throughout the
 *     subscription period.
 * @param withStart [Input parameter] Indicates whether to report the start event. **true**: The start event is
 *     reported, for example, page switching starts or scrolling starts.
 *     **false**: Only the end event is reported.
 * @param eventMask [Input parameter] Type of the event to be subscribed to.
 *     The value is a bitwise OR combination of the enumerated values of
 *     {@link OH_ArkUI_NativeModule_UIContentChangeEventCategory} and cannot be **0**.
 *     {@link OH_ARKUI_NATIVEMODULE_EVENT_CATEGORY_SCROLL} does not distinguish scrolling subtypes.
 *     To ignore a specific scrolling event, set the corresponding flag bit corresponding to
 *     {@link OH_ARKUI_NATIVEMODULE_CONTENTCHANGE_IGNORE_SCROLLTO} or
 *     {@link OH_ARKUI_NATIVEMODULE_CONTENTCHANGE_IGNORE_SCROLLBY} in **ignoreMask**.
 * @param ignoreMask [Input parameter] Type of the event to be ignored.
 *     The value is a bitwise OR combination of the enumerated values of
 *     {@link OH_ArkUI_NativeModule_UIContentChangeIgnoreType}.
 * @param userData [Input parameter] Custom user data passed to the callback. This pointer can be null. The data
 *     ownership belongs to the caller.
 * @param callback [Input parameter] Callback called when a matching event occurs. The value cannot be **NULL**.
 * @param subscriptionId [Output parameter] Pointer to the subscription ID. A non-zero subscription ID is written
 *     when the operation is successful.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} Operations succeeded. </li>
 *     <li>{@link ARKUI_ERROR_CODE_UI_CONTEXT_INVALID} **uiContext** is set to **NULL** or is no longer active. </li>
 *     <li>{@link ARKUI_ERROR_CODE_CALLBACK_INVALID} The value of **callback** is **NULL**. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} **eventMask** or **subscriptionId** is invalid. </li>
 *     <li>{@link ARKUI_ERROR_CODE_CAPI_INIT_ERROR} The native module has not been initialized. </li>
 *     </ul>
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_RegisterUIContentChangeEvent(
    ArkUI_ContextHandle uiContext, bool withStart, uint32_t eventMask, uint32_t ignoreMask, void* userData, 
    OH_ArkUI_NativeModule_UIContentChangeEventCallback callback,
    uint64_t* subscriptionId);

/**
 * @brief Unsubscribes from the ArkUI status change events that are still valid in a specified UI context.
 *
 * After this function is successfully called, subsequent events will not trigger the callback of the removed
 * subscription, and the caller can then release its **userdata**.
 * Canceling the subscription in the callback does not change the batch of callbacks that are currently being
 * distributed.
 * This function must be called on the UI thread. Calling it from a non-UI thread will cause the process to terminate.
 *
 * @param uiContext [in] UI context to which the subscription belongs.
 * @param subscriptionId [in] Subscription ID that belongs to uiContext and is still valid. It must be a non-zero value.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} Operations succeeded. </li>
 *     <li>{@link ARKUI_ERROR_CODE_UI_CONTEXT_INVALID} **uiContext** is set to **NULL** or is no longer active. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} **subscriptionId** is set to **0**, cannot be identified, or the
 *     corresponding subscription has been removed. </li>
 *     <li>{@link ARKUI_ERROR_CODE_CAPI_INIT_ERROR} The native C API has not been initialized. </li>
 *     </ul>
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UnRegisterUIContentChangeEvent(
    ArkUI_ContextHandle uiContext, uint64_t subscriptionId);

/**
 * @brief Obtains the event type from the ArkUI status change event snapshot.
 *
 * @param event [in] Pointer to the event snapshot, valid only during callback execution.
 * @param type [out] Pointer to receive the event type, which is written when the operation is successful.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} Operations succeeded. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} The value of **event** or **type** is NULL. </li>
 *     </ul>
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIContentChangeEventGetType(
    const OH_ArkUI_NativeModule_UIContentChangeEvent* event, OH_ArkUI_NativeModule_UIContentChangeEventType* type);

/**
 * @brief Obtains the monotonic timestamp of the ArkUI status change event snapshot.
 *
 * The timestamp is recorded when the event is complete. The unit is nanosecond. The monotonic clock is used, which does
 * not represent the calendar time.
 *
 * @param event [in] Pointer to the event snapshot, valid only during callback execution.
 * @param nanoTimestamp [out] Pointer to the monotonous timestamp. The value is written when the operation is
 *     successful. The unit is nanosecond.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} Operations succeeded. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} The value of **event** or **nanoTimestamp** is **NULL**. </li>
 *     </ul>
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIContentChangeEventGetTimestamp(
    const OH_ArkUI_NativeModule_UIContentChangeEvent* event, uint64_t* nanoTimestamp);

/**
 * @brief Obtains the UI context associated with the ArkUI status change event snapshot.
 *
 * The returned handle is a borrowed handle. The caller does not have the ownership of the handle and must not release
 * it or use it after the callback returns.
 *
 * @param event [Input parameter] Pointer to the event snapshot. This parameter is valid only during callback execution.
 * @param uiContext [Output parameter] Pointer to the borrowed UI context handle, which is written when operations
 *     are successful.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} Operations succeeded. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} The value of **event** or **uiContext** is NULL. </li>
 *     </ul>
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIContentChangeEventGetContext(
    const OH_ArkUI_NativeModule_UIContentChangeEvent* event, ArkUI_ContextHandle* uiContext);

/**
 * @brief Obtains the content change event details from the ArkUI status change event snapshot and returns the details
 * as a JSON object.
 *
 * The top layer of the JSON output contains the **schemaVersion** field, as well as the content change type, trigger
 * node, target node, and floating layer type,
 * and specifies whether to contain subtree dump information based on the event type.
 *
 * A page event identifies the target page, a scrolling event identifies the node where scrolling occurs, and a floating
 * layer event identifies the floating layer node and provides the floating layer type, for example, **dialog**.
 * A trigger node is the node that causes the content change and is available in floating layer events and common start
 * and end scenarios.
 * For page events and scrolling events, if the trigger node cannot be provided, the node is **NULL**.
 * If the target node cannot be provided, the operation is still successful, and the returned JSON still contains the
 * **schemaVersion** field.
 * The handles referenced in the JSON object are borrowed handles and must not be released or used after the callback
 * returns.
 *
 * @param event [Input parameter] Pointer to the event snapshot. This parameter is valid only during callback execution.
 * @param json [Output parameter] Output parameter used to receive the {@link OH_ArkUI_NativeModule_UIJsonWrapper}
 *     object that contains the content change event details. The lifecycle is managed by the framework.
 *     The caller must not release this object or continue to use it after the callback exits. If the operation fails,
 *     the pointer is null.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} Operations succeeded. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} The value of **event** or **json** is **NULL**. </li>
 *     </ul>
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIContentChangeEventGetContentChangeEventJson(
    const OH_ArkUI_NativeModule_UIContentChangeEvent* event, const OH_ArkUI_NativeModule_UIJsonWrapper** json);

/**
 * @brief Declares the ArkUI image acquisition result structure.
 * @since 26.1.0
 */
typedef struct OH_ArkUI_NativeModule_ImageCollection OH_ArkUI_NativeModule_ImageCollection;

/**
 * @brief Defines the type of the callback used to return the ArkUI node image collection result.
 *
 * For each accepted request, the framework calls this callback only once on the UI thread. Each non-null
 * **collection** is transferred to the caller. The collection is returned even if some result items fail.
 * The caller must call **OH_ArkUI_NativeModule_ImageCollectionDestroy** to release each non-null collection.
 *
 * The framework returns **userData** as it is without dereferencing the pointer or copying or releasing the object it
 * points to.
 * The caller must ensure that the object remains valid until the callback is complete.
 *
 * @param errorCode [in] Overall processing result of a request.
 *     <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} indicates that all result items are successful. </li>
 *     <li>{@link ARKUI_ERROR_CODE_COLLECTION_PARTIAL_FAILED} indicates that some result items fail to be collected.
 *     </li>
 *     <li>{@link ARKUI_ERROR_CODE_UI_CONTEXT_INVALID} indicates that the associated UI context becomes invalid after
 *     the request is accepted. </li>
 *     <li>{@link ARKUI_ERROR_CODE_RESOURCE_EXHAUSTED} indicates that the collection fails to be allocated. </li>
 *     </ul>
 * @param collection [in] Result set. If all result items are successful or some result items fail, the value is not
 *     NULL. <b>NULL</b> when the UI context is invalid or the set allocation fails.
 * @param userData [in] Context pointer defined by the caller. The value can be NULL.
 * @since 26.1.0
 */
typedef void (*OH_ArkUI_NativeModule_ImageCollectionCallback)(ArkUI_ErrorCode errorCode,
    OH_ArkUI_NativeModule_ImageCollection* collection, void* userData);

/**
 * @brief Asynchronously collects the image corresponding to the specified ArkUI node ID.
 *
 * A single request can contain 1 to 20 unique node IDs.
 * The framework copies the **nodeIds** array before this function returns.
 * If the value of **count** is less than or equal to **0** or greater than **20**, this function returns
 * {@link ARKUI_ERROR_CODE_PARAM_OUT_OF_RANGE}.
 *
 * Each accepted node ID has a corresponding result item in the result collection, even if the node is not found or its
 * image cannot be captured.
 * For an **Image** node, if the source **PixelMap** can be obtained, the complete source **PixelMap** is returned.
 * Otherwise, a snapshot of the rendered content within the node boundary is taken. For a non-**Image** node, a snapshot
 * of the rendered content within the node boundary is also taken.
 * The node does not need to be visible.
 *
 * If the ArkUI node corresponding to the requested node ID cannot be found, the corresponding result item reports
 * <b>ARKUI_ERROR_CODE_NODE_NOT_FOUND</b>. The caller should check the node ID.
 * If the snapshot times out, the corresponding result item reports
 * **<b>ARKUI_ERROR_CODE_COMPONENT_SNAPSHOT_TIMEOUT</b>**. The caller can retry the request.
 * When a result item in the collection is consumed, the error code of the result item can be obtained.
 * If any result item fails, the callback reports {@link ARKUI_ERROR_CODE_COLLECTION_PARTIAL_FAILED}, but the collection
 * is still returned.
 *
 * The caller can call this function from any thread. For each accepted request,
 * the framework calls **callback** only once on the UI thread associated with **context**.
 * If the previous request is not complete, this function returns {@link ARKUI_ERROR_CODE_COMMAND_UNFINISHED}.
 * The caller must wait until the request is complete before submitting the next request.
 *
 * @param context [in] ArkUI context used to process requests, which cannot be NULL</b>.
 * @param nodeIds [in] Pointer to the first element of the node ID array. The array contains <b>count</b> unique
 *     ArkUI node IDs. The pointer cannot be NULL.
 * @param count [in] Number of node IDs. The value ranges from 0 to 20.
 * @param callback [in] Callback function for receiving results. The value cannot be NULL. The callback receives the
 *     result set through its collection parameter. The caller has ownership of each non-empty collection and must call
 *     OH_ArkUI_NativeModule_ImageCollectionDestroy to release it.
 * @param userData [in] Context pointer defined by the invoker, which is transferred to the callback as it is. The
 *     value can be NULL</b>.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} The framework has accepted the request. </li>
 *     <li>{@link ARKUI_ERROR_CODE_UI_CONTEXT_INVALID} The **context** parameter is set to **NULL** or invalid. </li>
 *     <li>{@link ARKUI_ERROR_CODE_CALLBACK_INVALID} The value of **callback** is **NULL**. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} The value of **nodeIds** is **NULL**. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_OUT_OF_RANGE} The value of **count** is less than or equal to **0** or greater
 *     than **20**. </li>
 *     <li>{@link ARKUI_ERROR_CODE_DUPLICATE_NODE_ID} Duplicate node IDs. </li>
 *     <li>{@link ARKUI_ERROR_CODE_COMMAND_UNFINISHED} The previous request has not been completed. </li>
 *     </ul>
 * @release OH_ArkUI_NativeModule_ImageCollectionDestroy {collection}
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_GetImagesByNodeIdAsync(ArkUI_ContextHandle context, const int32_t* nodeIds,
    uint32_t count, OH_ArkUI_NativeModule_ImageCollectionCallback callback, void* userData);

/**
 * @brief Obtains the result corresponding to a specified node ID.
 *
 * For a successful image collection result item, this function transfers the ownership of **PixelMap** to the caller.
 * The caller must call **OH_PixelmapNative_Destroy** to release the object.
 * This function can also obtain the result item for a failed image collection operation. In this case, **outPixelmap**
 * is set to **NULL**,
 * and the error code of the result item is written to **outItemError**. The result corresponding to each node ID in the
 * collection can be obtained only once.
 *
 * When destroying a collection, only the **PixelMap** instances that have not been obtained by the caller are released.
 * The **PixelMap** instances that have been transferred to the caller will not become invalid.
 *
 * The caller must not call this function and other collection operation APIs concurrently for the same collection.
 *
 * @param collection [in] Image set from which the result item is to be obtained. The value cannot be NULL.
 * @param nodeId [in] ID of the ArkUI node corresponding to the result item to be obtained.
 * @param outPixelmap [out] Output parameter for receiving the PixelMap whose ownership has been transferred. The
 *     value cannot be null. The PixelMap pointer to a failed result item is set to NULL.
 * @param outItemError [out] Output parameter for receiving the error code of the result item. The value cannot be NULL.
 *     <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} indicates that the result item is successfully collected. </li>
 *     <li>{@link ARKUI_ERROR_CODE_NODE_NOT_FOUND} indicates that the ArkUI node corresponding to the requested node ID
 *     is not found during image capture. </li>
 *     <li>{@link ARKUI_ERROR_CODE_RESOURCE_EXHAUSTED} indicates that the memory required to generate image results has
 *     failed to be allocated. </li>
 *     <li>{@link ARKUI_ERROR_CODE_COMPONENT_SNAPSHOT_TIMEOUT} indicates that the screenshot times out. </li>
 *     </ul>
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} The result item is successfully obtained, including the result item that
 *     fails to be obtained by image collection. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} The mandatory pointer parameter is set to **NULL**. </li>
 *     <li>{@link ARKUI_ERROR_CODE_COLLECTION_ITEM_NOT_FOUND} **nodeId** does not have a corresponding result item in
 *     the collection. </li>
 *     <li>{@link ARKUI_ERROR_CODE_COLLECTION_ITEM_ALREADY_TAKEN} The result item has been obtained. </li>
 *     </ul>
 * @release multimedia/image_framework/image/OH_PixelmapNative_Destroy {outPixelmap}
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_ImageCollectionTakeItemByNodeId(
    OH_ArkUI_NativeModule_ImageCollection* collection, int32_t nodeId,
    OH_PixelmapNative** outPixelmap, ArkUI_ErrorCode* outItemError);

/**
 * @brief Destroys an image collection and releases the **PixelMap** instances that have not been obtained.
 *
 * The caller must destroy each non-null collection returned by the callback, even if all result items in the collection
 * have been obtained.
 * This function does not release the **PixelMap** instances obtained through
 * **OH_ArkUI_NativeModule_ImageCollectionTakeItemByNodeId**,
 * nor invalidate these instances.
 *
 * The caller must not call this function and other collection operation APIs concurrently for the same collection.
 *
 * @param collection [in] Image set to be destroyed. The value can be NULL. If <b>collection</b> is <b>NULL</b>, no
 *     action is performed.
 * @since 26.1.0
 */
void OH_ArkUI_NativeModule_ImageCollectionDestroy(OH_ArkUI_NativeModule_ImageCollection* collection);

#ifdef __cplusplus
};
#endif

#endif // ARKUI_NATIVE_UI_INFO_COLLECTION_H
/** @} */
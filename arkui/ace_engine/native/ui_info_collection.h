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
 * @brief Defines the callback type for receiving perceived interaction events.
 *
 * The callback receives event data through the borrowed {@link OH_ArkUI_NativeModule_UIJsonWrapper} object
 * without obtaining the ownership of the object. The object is valid only during the callback execution. The callback
 * must not retain or destroy the object.
 * All position coordinates in the event data are relative to the screen (display), in physical pixels (px).
 * The top layer of the event data always contains the **schemaVersion** field.
 * The top layer structure is { "schemaVersion": 1, "type": "<event type>", ... }.
 *
 * The following table lists the fields corresponding to each event type.
 * - Tap gesture or tap event: **id**, **point**, **count**, and **fingers**.
 * - Long press gesture: **id**, **point**, **actualDuration** (in milliseconds), and **action** (**"end"**).
 * - Pan gesture: **id**, **point**, **direction**, and **action** (**"start"** | **"end"** | **"cancel"**).
 * - Pinch gesture: **id**, **point** (an array consisting of [x, y]), **fingers**, and **action** (**"start"** | **"end"** | **"cancel"**).
 *   The **scale** field is included only when **action** is set to **"end"**.
 * - Rotation gesture: **id**, **point** (an array consisting of [x, y]), **fingers**, and **action** (**"start"** | **"end"** | **"cancel"**).
 *   The **angle** field is included only when **action** is set to **"end"**. The unit is degree.
 * - Swipe gesture: **id**, **downPoint** (an array consisting of [x, y]), **upPoint** (an array consisting of [x, y]),
 *   **direction**, **speed**, and **actualSpeed**.
 * - Drag event: **action**(**"start"** | **"end"**); When **action** is set to **"start"**, **id**, **point**,
 * **hostName**, and **actualDuration** are included.
 *   When **action** is set to **"end"**, **point**, **dropResult**(**"success"** | **"fail"**), **id**(ID of the target
 *   node, included only when the operation is successful), and **hostName** are included.
 * - Touch event: **action**(**"down"** | **"up"**), **fingerId**, and **point**; When **action** is set to **"down"**,
 * **id**(ID of the hit node) is also included.
 *
 * @param json [Input parameter] Borrowed JSON object, which is valid only during the execution of this callback.
 * @param userData [Input parameter] Custom user data passed during registration, which can be **NULL**. The
 *     framework does not obtain the ownership of the pointer,
 *     or dereference or release the pointer.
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
 * @param uiContext [Input parameter] Pointer to the UI instance. The value cannot be **NULL**.
 * @param eventMask [Input parameter] Bit mask of the event type to listen for. The value is
 *     a bitwise OR combination of the enumerated values of
 *     {@link OH_ArkUI_NativeModule_UIInfoCollection_InteractionEventType}.
 *     The supported flag bits range from OH_ARKUI_NATIVEMODULE_UIINFOCOLLECTION_INTERACTION_EVENT_TAP to
 *     OH_ARKUI_NATIVEMODULE_UIINFOCOLLECTION_INTERACTION_EVENT_TOUCH. Bits beyond the range will be ignored.
 *     If no supported flag bit is set, {@link ARKUI_ERROR_CODE_PARAM_INVALID} is returned.
 * @param registerID [Output parameter] Pointer to the observer registration ID. The value cannot be **NULL**.
 *     The value pointed to by this parameter does not need to be initialized. When the registration is successful, the
 *     registration ID is written. When the registration fails, the value is set to **0**.
 * @param callback [Input parameter] Callback called when a matching event occurs. The value cannot be **NULL**.
 * @param userData [Input parameter] Custom user data passed to the callback, the value of which can be **NULL**.
 *     The framework does not obtain the ownership of the pointer.
 *     The caller must ensure that the data remains valid until the observer is unregistered.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} Operations succeeded. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} The mandatory pointer parameter is set to **NULL**, or **eventMask**
 *     does not contain any supported flag bits. </li>
 *     <li>{@link ARKUI_ERROR_CODE_UI_CONTEXT_INVALID} The UI context is invalid. </li>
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
 * @param registerID [Input parameter] Registration ID returned when the registration is successful.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} Operations succeeded. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} Invalid registration ID. </li>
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
 * @param context [Input parameter] UI context used for initiating a request.
 * @param requestId [Input parameter] Identifier assigned to the accepted request.
 * @param errorCode [Input parameter] Request processing result.
 * @param json [Input parameter] Immutable JSON result. If the request fails, the value is **NULL**. If the request
 *     is successful, the value contains the control tree represented in the JSON structure.
 *     The top layer of the JSON object contains the **schemaVersion** field. You must release the object after use.
 * @param userData [Input parameter] Data passed by the caller to **OH_ArkUI_NativeModule_UIAgentGetTreeJsonAsync**.
 *     The value can be **NULL**, indicating that no custom context is provided.
 *     The pointer is returned as it is, and the framework does not dereference or release the data it points to.
 *     The ownership of the data remains with the caller, which must ensure that the data remains valid until this
 *     callback returns.
 * @release ui_json_wrapper/OH_ArkUI_NativeModule_UIJsonWrapperDestroy {json}.
 * @since 26.1.0
 */
typedef void (*OH_ArkUI_NativeModule_UIAgentJsonCallback)(ArkUI_ContextHandle context, uint64_t requestId, 
    ArkUI_ErrorCode errorCode, OH_ArkUI_NativeModule_UIJsonWrapper *json, void *userData);

/**
 * @brief Creates a UI tree collection request.
 * @param treeType [Input parameter] UI tree type. The value must be an enumerated value of
 *     **OH_ArkUI_NativeModule_UIAgentTreeType**.
 * @param request [Output parameter] Address of the pointer to the created request object. The value cannot be
 *     **NULL**. If the creation is successful, the request is dereferenced to a non-null pointer that points to a valid
 *     {@link OH_ArkUI_NativeModule_UIAgentTreeRequest} object. The caller has the ownership of the object and must call
 *     {@link OH_ArkUI_NativeModule_UIAgentTreeRequestDestroy} to release the object after use.
 *     If the creation fails, the request is dereferenced to **NULL** and the caller does not need to release it.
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
 * @param request [Input parameter] Request object to be destroyed.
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
 * @param request [Input parameter] Request object to be configured.
 * @param enabled [Input parameter] Indicates whether to filter pure layout nodes.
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
 * @param request [Input parameter] Request object to be configured, the value of which cannot be **NULL**.
 * @param enabled [Input parameter] The value **true** indicates that occlusion filtering is enabled, and **false**
 *     indicates that occlusion filtering is disabled.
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
 * @param request [Input parameter] UI tree collection request.
 * @param threshold [Input parameter] Threshold of opacity. The value range is [0.0, 1.0].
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
 * @param request [Input parameter] Request object to be configured, the value of which cannot be **NULL**.
 * @param enabled [Input parameter] The value **true** indicates that interaction information is collected, and
 *     **false** indicates that interaction information is not collected.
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
 * @param request [Input parameter] Request object to be configured, the value of which cannot be **NULL**.
 * @param enabled [Input parameter] The value **true** indicates that accessibility information is collected, and
 *     **false** indicates that accessibility information is not collected.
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
 * @param request [Input parameter] Request object to be configured, the value of which cannot be **NULL**.
 * @param enabled [Input parameter] The value **true** indicates that advanced visual attributes are collected, and
 *     **false** indicates that advanced visual attributes are not collected.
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
 * @param request [Input parameter] Request object to be configured, the value of which cannot be **NULL**.
 * @param enabled [Input parameter] The value **true** indicates that advanced functional attributes are collected,
 *     and **false** indicates that advanced functional attributes are not collected.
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
 * @param context [Input parameter] UI context to which the UI tree to be collected belongs.
 * @param request [Input parameter] Collection request.
 * @param format [Input parameter] JSON output format.
 * @param json [Output parameter] Output parameter used to receive the immutable JSON result object. The value
 *     cannot be **NULL**,
 *     and must point to writable storage that is valid throughout the call. The caller does not need to initialize
 *     **json** in advance.
 *     On success, the value of **json** is not **NULL**, and the top layer of the result object contains the
 *     **schemaVersion** field. The caller has the ownership of the result object,
 *     and must call {@link OH_ArkUI_NativeModule_UIJsonWrapperDestroy} to release the object.
 *     In case of any failure, as long as **json** points to a valid writable storage space, **json** is set to
 *     **NULL**, and the caller does not need to release the result object.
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
 * @param context [Input parameter] UI context to which the UI tree to be collected belongs.
 * @param request [Input parameter] Collection request.
 * @param format [Input parameter] JSON output format.
 * @param callback [Input parameter] Callback called when the request is complete. When the request is successful,
 *     the callback obtains the ownership of the JSON object.
 *     You must call **OH_ArkUI_NativeModule_UIJsonWrapperDestroy** to release the object.
 *     The top layer of the JSON object contains the **schemaVersion** field.
 * @param userData [Input parameter] Data provided by the caller and passed to the callback. The value can be
 *     **NULL**, indicating that no custom context is provided.
 *     The framework only stores the pointer value until the request is complete and returns it as it is. The framework
 *     does not copy, dereference, or release the data pointed to by the pointer.
 *     The data is owned by the caller, which must ensure that the data remains valid until the completion callback
 *     returns. The pointer is not retained if the request is synchronously rejected.
 * @param requestId [Output parameter] Output parameter for receiving the identifier of an accepted request.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} The request has been accepted. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID}. The parameter or output format is invalid. </li>
 *     <li>{@link ARKUI_ERROR_CODE_UI_CONTEXT_INVALID} The UI context is invalid. </li>
 *     <li>{@link ARKUI_ERROR_CODE_NODE_ON_INVALID_THREAD}. The method is called on a non-UI thread. </li>
 *     <li>{@link ARKUI_ERROR_CODE_COMMAND_UNFINISHED} The previous request has not been completed. </li>
 *     </ul>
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
 * @param uiContext [Input parameter] Context of the target UI instance whose text is to be collected.
 * @param pageText [Output parameter] Address of the output pointer for receiving the result object. The value
 *     cannot be **NULL**. The caller must initialize the pointer to **NULL**.
 *     If the call is successful, the address to which the output pointer points is a valid
 *     {@link OH_ArkUI_NativeModule_UIJsonWrapper} object. The top layer of the JSON object contains
 *     the **schemaVersion** field used for compatibility check. After using this object, the caller must call
 *     {@link OH_ArkUI_NativeModule_UIJsonWrapperDestroy} to release
 *     it. If the call fails, the object pointer is null.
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
 * @param event [Input parameter] Pointer to the immutable event snapshot.
 * @param userData [Input parameter] Pointer passed during callback registration, the value of which can be **NULL**.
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
 * @param uiContext [Input parameter] UI context to which the subscription belongs.
 * @param subscriptionId [Input parameter] ID of a subscription that belongs to the specified UI context and is
 *     still valid. The value must be a non-zero value.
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
 * @param event [Input parameter] Pointer to the event snapshot. This parameter is valid only during callback execution.
 * @param type [Output parameter] Pointer to the event type, which is written when operations are successful.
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
 * @param event [Input parameter] Pointer to the event snapshot. This parameter is valid only during callback execution.
 * @param nanoTimestamp [Output parameter] Pointer to the monotonic timestamp, which is written when operations are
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
 * @param errorCode [Input parameter] Overall processing result of the request.
 *     <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} All result items are successfully collected. </li>
 *     <li>{@link ARKUI_ERROR_CODE_COLLECTION_PARTIAL_FAILED} Some result items fail to be collected. </li>
 *     <li>{@link ARKUI_ERROR_CODE_UI_CONTEXT_INVALID} The associated UI context becomes invalid after the request is
 *     accepted. </li>
 *     <li>{@link ARKUI_ERROR_CODE_RESOURCE_EXHAUSTED} Collection allocation fails. </li>
 *     </ul>
 * @param collection [Input parameter] Result collection. If all result items are successful or some result items
 *     fail, the value is not **NULL**.
 *     If the UI context is invalid or the collection allocation fails, the value is **NULL**.
 * @param userData [Input parameter] Context pointer defined by the caller, the value of which can be **NULL**.
 * @release OH_ArkUI_NativeModule_ImageCollectionDestroy {collection}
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
 * @param context [Input parameter] ArkUI context used to process the request, the value of which cannot be **NULL**.
 * @param nodeIds [Input parameter] Pointer to the first element of the node ID array. The array contains *x*(the
 *     value of **count**) unique ArkUI node IDs.
 *     The pointer cannot be null.
 * @param count [Input parameter] Number of node IDs. The value range is (0, 20].
 * @param callback [Input parameter] Callback used to receive the result. The value cannot be **NULL**.
 * @param userData [Input parameter] Context pointer defined by the caller, which will be passed to the callback
 *     without any modification. The value can be **NULL**.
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
 * @param collection [Input parameter] Image collection from which the result items are to be obtained. The value
 *     cannot be **NULL**.
 * @param nodeId [Input parameter] ID of the ArkUI node corresponding to the result item to be obtained.
 * @param outPixelmap [Output parameter] Output parameter for receiving **PixelMap** whose ownership has been
 *     transferred. The value cannot be **NULL**.
 *     For a failed result item, the **PixelMap** pointer to which the result item points is set to **NULL**.
 * @param outItemError [Output parameter] Output parameter for receiving the error code of the result item. The
 *     value cannot be **NULL**.
 *     <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} The result item is successfully collected. </li>
 *     <li>{@link ARKUI_ERROR_CODE_NODE_NOT_FOUND} The ArkUI node corresponding to the requested node ID is not found
 *     during image collection. </li>
 *     <li>{@link ARKUI_ERROR_CODE_RESOURCE_EXHAUSTED} Memory allocation for generating the image result fails. </li>
 *     <li>{@link ARKUI_ERROR_CODE_COMPONENT_SNAPSHOT_TIMEOUT} The snapshot times out. </li>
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
 * @param collection [Input parameter] Image collection to be destroyed. The value can be **NULL**.
 *     If **collection** is set to **NULL**, no operation is performed.
 * @since 26.1.0
 */
void OH_ArkUI_NativeModule_ImageCollectionDestroy(OH_ArkUI_NativeModule_ImageCollection* collection);

#ifdef __cplusplus
};
#endif

#endif // ARKUI_NATIVE_UI_INFO_COLLECTION_H
/** @} */
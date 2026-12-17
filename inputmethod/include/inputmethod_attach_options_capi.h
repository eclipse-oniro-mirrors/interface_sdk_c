/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
 * @addtogroup InputMethod
 * @{
 *
 * @brief InputMethod provides functions to use input methods.
 *
 * @since 12
 */

/**
 * @file inputmethod_attach_options_capi.h
 *
 * @brief Provides methods for creating, destroying, reading, and writing input method attach option objects, used to
 * manage configuration parameters when an app attaches to an input method.
 *
 * @include <inputmethod/inputmethod_attach_options_capi.h>
 * @library libohinputmethod.so
 * @kit IMEKit
 * @syscap SystemCapability.MiscServices.InputMethodFramework
 * @since 12
 * @version 1.0
 */
#ifndef OHOS_INPUTMETHOD_ATTACH_OPTIONS_CAPI_H
#define OHOS_INPUTMETHOD_ATTACH_OPTIONS_CAPI_H
#include <stdbool.h>
#include "inputmethod_types_capi.h"
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
/**
 * @brief Input method binding option, which is used to carry related configurations when the input method is bound.
 * This is an opaque type. The caller cannot directly access its member variables and can perform operations only
 * through the functions provided in this header file. <br><br>Function: This parameter is a mandatory parameter of
 * {@link OH_InputMethodController_Attach} and {@link OH_InputMethodController_AttachWithUIContext}. It is used to configure the
 * behavior options when the input method is bound, including: <br>- Whether to automatically display the keyboard(
 * showKeyboard) during binding. Controls whether the keyboard pops up immediately after the binding is complete.
 * <br>-Reason for requesting the keyboard(requestKeyboardReason): indicates the scenario reason that triggers the
 * startup of the input method.(e.g., touch click, mouse click, or active application invoking) to help the system
 * optimize the input experience. <br> <br>Application scenario: <br>- showKeyboard=true: applies to the scenario where
 * you need to enter information immediately after the focus is obtained in the text box, for example, the text editing
 * box. After the binding, the keyboard automatically pops up. <br>- showKeyboard=false: applies to scenarios where an
 * interaction channel is established but a keyboard is not required(for example, the search box). After the binding,
 * the keyboard is not displayed, and the ShowKeyboard is used to automatically start the interface. <br>-
 * requestKeyboardReason: This parameter is applicable to the scenario where the reason for triggering the input method
 * needs to be explained to the system, helping the system select an appropriate input policy. <br><br>Relationship with
 * other structures: <br>- InputMethod_AttachOptions is a mandatory parameter of {@link OH_InputMethodController_Attach} and
 * {@link OH_InputMethodController_AttachWithUIContext}. The Attach function requires both InputMethod_TextEditorProxy and
{@link InputMethod_AttachOptions}ons. The requestKeyboardReason parameter in <br>- InputMethod_AttachOptions uses the
 * InputMethod_RequestKeyboardReason enumeration type, which is defined in
 * [inputmethod_types_capi.h](capi-inputmethod-types-capi-h.md). The <br>- {@link OH_InputMethodProxy_ShowTextInput} function
 * also takes InputMethod_AttachOptions as a parameter to re-request the display keyboard in the bound state and specify
 * the reason for the request. <br> <br>Handles and ownership: Only valid handles created by this API or borrowed
 * handles provided by the framework can be used. Only independently created objects can be destroyed. The object
 * provided by the callback and the child object view of TextConfig are borrowed objects. The provider returns
 * IME_ERR_PARAMCHECK for an unregistered or invalid handle. The null parameter still returns an error according to the
 * original rule. <br>Protection boundary: Life cycle check does not guarantee the thread safety of object members, nor
 * does it identify all invalid addresses after address reuse. After the object is destroyed, the pointer should be
 * null. The callback object must not be retained after the callback ends.
 * @since 12
 */
typedef struct InputMethod_AttachOptions InputMethod_AttachOptions;

/**
 * @brief Creates an {@link InputMethod_AttachOptions} instance for simple scenarios where only keyboard visibility
 * needs to be controlled. If you also need to specify the reason for requesting the keyboard, it is recommended that
 * you use {@link OH_AttachOptions_CreateWithRequestKeyboardReason}.
 * <br>Paired calls: This function must be called in pairs with {@link OH_AttachOptions_Destroy}. Objects created by **
 * {@link OH_AttachOptions_Create}** must be destroyed via **{@link OH_AttachOptions_Destroy}**; otherwise, memory leaks will occur.
 * <br>Lifecycle management:
 * <br>
 * <br> - After creation, it can be read multiple times (IsShowKeyboard).
 * <br> - After options are passed to the attach function, the attach function reads configuration information.
 * Once the attach operation completes, options can be destroyed immediately, as the configuration has
 * already been read.
 * <br> - Destroyed options must not be used again.
 *
 * @param showKeyboard Input parameter that indicates whether to show the keyboard upon attachment.
 *     <br>Usage scenarios: Set to **true** for scenarios requiring immediate input after an input box gains focus (for
 *     example, a text‑editing box). Set to **false** for scenarios where an interaction channel is established first
 *     with no keyboard brought up (for example, a search box that brings up the keyboard only after user clicks).
 *     <br>Use effect: When **showKeyboard** is **true**, the keyboard pops up automatically upon successful attachment.
 *     When **showKeyboard** is **false**, the keyboard does not pop up after successful attachment; you need to call *
 *     *{@link OH_InputMethodProxy_ShowKeyboard}** to bring up the keyboard.
 *     <br>Value range: **true** or **false**.
 *     <br>Default value: No default value. You must specify it explicitly.
 *     <br>Value‑setting guideline: Parameter values are determined based on service scenarios. A value of **true**
 *     applies to scenarios requiring immediate input, while a value of **false** applies to scenarios requiring
 *     delayed keyboard display. For the latter, you can call **ShowKeyboard** to bring up the keyboard at a later time.
 * @return Pointer type.
 *     <br>Creation successful: Returns a pointer to the newly created **InputMethod_AttachOptions** instance. The
 *     pointer is valid and can be used for subsequent operations.
 *     <br>Creation failed: Returns **NULL**. Possible causes include full app address space (insufficient memory).
 *     <br>Null check: You must check whether the return value is **NULL** before using it. If **NULL** is returned,
 *     the pointer cannot be used and you should troubleshoot memory conditions or retry later.
 *     <br>Memory management: Memory for the returned pointer is allocated internally by the create function. You need
 *     to release it using **{@link OH_AttachOptions_Destroy}**. Do not use **free()** or other methods to release the memory.
 * @since 12
 */
InputMethod_AttachOptions *OH_AttachOptions_Create(bool showKeyboard);
/**
 * @brief Creates an {@link InputMethod_AttachOptions} instance, specifying both keyboard visibility and the reason for
 * requesting the keyboard. The **requestKeyboardReason** parameter identifies the scenario that triggers the keyboard
 * request, enabling the system to recognize input scenarios and deliver improved user experience.
 * <br>Paired calls: This function must be called in pairs with {@link OH_AttachOptions_Destroy}. The object created by
 * the create function must be destroyed via **{@link OH_AttachOptions_Destroy}**.
 * <br>Lifecycle management: Consistent with **{@link OH_AttachOptions_Create}**. Multiple read operations can be performed
 * after creation. The instance can be destroyed immediately once the attach operation completes.
 *
 * @param showKeyboard Input parameter indicating whether to show the keyboard upon attachment. Its meaning,
 *     functionality, usage scenarios, use effect, value range and value‑setting guideline are consistent with the **
 *     showKeyboard** parameter in **{@link OH_AttachOptions_Create}**.
 * @param requestKeyboardReason Input parameter indicating the reason for requesting keyboard input.
 *     <br>Meaning/Function: Identifies the scenario triggering the keyboard request to help the system recognize input
 *     scenarios and optimize user experience.
 *     <br>Usage scenarios: Used when an app needs to inform the system why the keyboard is brought up. Examples
 *     include distinguishing triggers such as mouse clicks, touch events, or active API calls from the app.
 *     <br>Use effect: The system can adjust input method behaviors according to this reason (for example, selecting an
 *     appropriate keyboard layout or input mode).
 *     <br>Value range: Enum values of **InputMethod_RequestKeyboardReason**, including:
 *     <br>- **IME_REQUEST_REASON_NONE** (**0**): No specific reason.
 *     <br>- **IME_REQUEST_REASON_MOUSE** (**1**): Triggered by a mouse click.
 *     <br>- **IME_REQUEST_REASON_TOUCH** (**2**): Triggered by a touch event.
 *     <br>- **IME_REQUEST_REASON_OTHER** (**20**): Other reasons (such as active API calls initiated by the app).
 *     <br>Value‑setting guideline: The corresponding enumerated value is selected based on the actual trigger scenario.
 *     **IME_REQUEST_REASON_TOUCH** applies to triggers where the user taps an input box, **IME_REQUEST_REASON_MOUSE**
 *     applies to mouse click triggers, and **IME_REQUEST_REASON_OTHER** applies to triggers initiated actively by the
 *     app's internal logic.
 *     <br>Specification constraints: Only the above enum values are supported. Passing other values may lead to
 *     undefined behavior.
 * @return Pointer type.
 *     <br>Creation successful: Returns a pointer to the newly created **InputMethod_AttachOptions** instance.
 *     <br>Creation failed: Returns **NULL**. Possible causes include full app address space (insufficient memory).
 *     <br>Null check: You must check whether the return value is **NULL** before using it. If **NULL** is returned,
 *     the pointer cannot be used.
 *     <br>Memory management: Memory for the returned pointer is allocated internally by the create function. You need
 *     to release it using **{@link OH_AttachOptions_Destroy}**. Do not use **free()** or other methods to release the memory.
 * @since 15
 */
InputMethod_AttachOptions *OH_AttachOptions_CreateWithRequestKeyboardReason(
    bool showKeyboard, InputMethod_RequestKeyboardReason requestKeyboardReason);
/**
 * @brief Destroys an {@link InputMethod_AttachOptions} instance, releasing memory resources allocated by the **
 * {@link OH_AttachOptions_Create}** function. This method is used in pairs with **{@link OH_AttachOptions_Create}** and **
 * {@link OH_AttachOptions_CreateWithRequestKeyboardReason}**.
 * <br>Paired calls: This function must be called in pairs with **{@link OH_AttachOptions_Create}** or **
 * {@link OH_AttachOptions_CreateWithRequestKeyboardReason}**. Each instance created by **{@link OH_AttachOptions_Create}** shall be
 * destroyed by exactly one invocation of **{@link OH_AttachOptions_Destroy}**.
 * <br>Lifecycle management:
 * <br> - After {@link OH_AttachOptions_Destroy} is called, the options pointer becomes invalid and shall not be used further.
 * <br> - {@link OH_AttachOptions_Destroy} cannot be called twice on the same options pointer; otherwise,
 * a double-free error will occur.
 * <br> - It is recommended that you call {@link OH_AttachOptions_Destroy} immediately after a successful attach operation,
 * since configuration information has already been read upon attachment.
 *
 * @param options Input pointer representing the **InputMethod_AttachOptions** instance to be destroyed.
 *     <br>Meaning/Function: Specifies the **AttachOptions** instance to destroy. **{@link OH_AttachOptions_Destroy}** releases
 *     memory occupied by this instance.
 *     <br>Usage scenarios: Called when the **AttachOptions** is no longer required, typically after the attach
 *     operation completes.
 *     <br>Use effect: Memory pointed to by **options** is released, and the pointer becomes invalid.
 *     <br>Null pointer handling: If **options** is **NULL**, **{@link OH_AttachOptions_Destroy}** performs no operation (safe
 *     handling) and will not trigger a crash. However, you are advised to avoid passing **NULL**, as this indicates
 *     unsuccessful handling of failures from **{@link OH_AttachOptions_Create}**.
 *     <br>Memory release responsibility: You are responsible for calling **{@link OH_AttachOptions_Destroy}** at the
 *     appropriate time to release memory.
 * @since 12
 */
void OH_AttachOptions_Destroy(InputMethod_AttachOptions *options);
/**
 * @brief Obtains the value that indicates whether to show the keyboard from {@link InputMethod_AttachOptions}.
 * <br>Preconditions: **options** must be a valid instance created via the **{@link OH_AttachOptions_Create}** function, and **
 * showKeyboard** must point to a valid **bool** variable.
 *
 * @param options Input pointer to the **InputMethod_AttachOptions** instance to be read.
 *     <br>Meaning/Function: Specifies the **AttachOptions** instance from which to read **showKeyboard**.
 *     <br>Null pointer handling: The pointer cannot be **NULL**. Passing **NULL** returns **IME_ERR_NULL_POINTER**.
 *     <br>Preconditions: It must be a valid instance created via the **{@link OH_AttachOptions_Create}** function.
 * @param showKeyboard Output pointer that obtains the value from **InputMethod_AttachOptions** indicating whether to
 *     display the keyboard.
 *     <br>Meaning/Function: Obtains the value of the **showKeyboard** property. **true** indicates that the keyboard
 *     needs to be shown after attachment completes; **false** indicates that the keyboard does not need to be shown
 *     after attachment completes.
 *     <br>Usage scenarios: Used for querying the keyboard display configuration of **AttachOptions**, such as
 *     verifying configurations before attachment or validating settings during debugging.
 *     <br>Null pointer handling: This parameter cannot be **NULL**. Passing **NULL** returns **IME_ERR_NULL_POINTER**.
 *     You need to ensure **showKeyboard** points to a valid **bool** variable.
 *     <br>Memory allocation responsibility: Memory for the **bool** variable is allocated by you. **IsShowKeyboard**
 *     only writes the value and does not allocate memory.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>{@link IME_ERR_OK} - indicates success. * showKeyboard has been assigned the correct Boolean value. </li>
 *     <li>{@link IME_ERR_PARAMCHECK} - The object handle is not registered or invalid. </li>
 *     <li>{@link IME_ERR_NULL_POINTER} - Unexpected null pointer. Indicates that options or showKeyboard is a null
 *     pointer. Before invoking the interface, ensure that the two parameters are correctly initialized.
 *     and not NULL. </li>
 *     <li>** Error handling suggestion: * * If IME_ERR_NULL_POINTER is returned, check whether options and showKeyboard
 *     are valid pointers.
 *     If IME_ERR_OK is returned, *showKeyboard is the correct value. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 12
 */
InputMethod_ErrorCode OH_AttachOptions_IsShowKeyboard(InputMethod_AttachOptions *options, bool *showKeyboard);
/**
 * @brief Obtains the reason for requesting the keyboard from {@link InputMethod_AttachOptions}.
 * <br>Preconditions: **options** must be a valid instance created via **
 * {@link OH_AttachOptions_CreateWithRequestKeyboardReason}** (For instances created via **{@link OH_AttachOptions_Create}**, the
 * default value of **requestKeyboardReason** is **IME_REQUEST_REASON_NONE**). **requestKeyboardReason** must point to
 * a valid variable of **InputMethod_RequestKeyboardReason**.
 *
 * @param options Input pointer to the **InputMethod_AttachOptions** instance whose value is read.
 *     <br>Meaning/Function: Specifies the **AttachOptions** instance from which the **requestKeyboardReason**
 *     attribute is read.
 *     <br>Null pointer handling: Must not be **NULL**. Passing **NULL** returns **IME_ERR_NULL_POINTER**.
 *     <br>Preconditions: Must be a valid instance created through the **
 *     {@link OH_AttachOptions_CreateWithRequestKeyboardReason}** function. If the instance is created through **
 *     {@link OH_AttachOptions_Create}** (rather than **CreateWithRequestKeyboardReason**), the default value of the read **
 *     requestKeyboardReason** is **IME_REQUEST_REASON_NONE**.
 * @param requestKeyboardReason Output pointer, representing the reason for requesting keyboard input.
 *     <br>Meaning/Function: Output parameter used to obtain the enum value of the reason that triggers the input
 *     method to be brought up.
 *     <br>Usage scenarios: Used when querying the request keyboard reason configuration of **AttachOptions**.
 *     <br>Value range: The output value is the {@link InputMethod_RequestKeyboardReason} enum: **
 *     IME_REQUEST_REASON_NONE(0)**, **IME_REQUEST_REASON_MOUSE(1)**, **IME_REQUEST_REASON_TOUCH(2)**, **
 *     IME_REQUEST_REASON_OTHER(20)**.
 *     <br>Null pointer handling: Must not be **NULL**. Passing **NULL** returns **IME_ERR_NULL_POINTER**. You must
 *     ensure that **requestKeyboardReason** points to a valid variable.
 *     <br>Memory allocation responsibility: You allocate the memory for the variable. **GetRequestKeyboardReason**
 *     only writes the value and does not allocate memory.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>{@link IME_ERR_OK} - indicates success. *requestKeyboardReason has been assigned a correct enumeration value.
 *     </li>
 *     <li>{@link IME_ERR_PARAMCHECK} - The object handle is not registered or invalid. </li>
 *     <li>{@link IME_ERR_NULL_POINTER} - Unexpected null pointer. Indicates that options or requestKeyboardReason is a
 *     null pointer. Ensure that the two parameters are used before invoking the interface.
 *     is properly initialized and not NULL. </li>
 *     <li>** Error handling suggestion: * * If IME_ERR_NULL_POINTER is returned, check whether options and
 *     requestKeyboardReason are valid pointers. If IME_ERR_OK is returned,
 *     *requestKeyboardReason indicates the correct value. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>

 * @since 15
 */
InputMethod_ErrorCode OH_AttachOptions_GetRequestKeyboardReason(
    InputMethod_AttachOptions *options, int *requestKeyboardReason);
#ifdef __cplusplus
}
#endif /* __cplusplus */
/** @} */
#endif // OHOS_INPUTMETHOD_ATTACH_OPTIONS_CAPI_H

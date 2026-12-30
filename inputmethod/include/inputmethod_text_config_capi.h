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
 * @file inputmethod_text_config_capi.h
 *
 * @brief Provides methods for creating, destroying, reading, and writing the text box configuration information
 * objects.
 *
 * @include <inputmethod/inputmethod_text_config_capi.h>
 * @library libohinputmethod.so
 * @kit IMEKit
 * @syscap SystemCapability.MiscServices.InputMethodFramework
 * @since 12
 * @version 1.0
 */
#ifndef OHOS_INPUTMETHOD_TEXT_CONFIG_CAPI_H
#define OHOS_INPUTMETHOD_TEXT_CONFIG_CAPI_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <uchar.h>

#include "inputmethod_cursor_info_capi.h"
#include "inputmethod_text_avoid_info_capi.h"
#include "inputmethod_types_capi.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
/**
 * @brief Structure for configuring the text input behavior of the text box. The text box transfers core input rules to
 * the input method framework. The input method framework executes the corresponding input behavior based on the
 * configuration.
 * Input attributes(such as the input type and text format) can meet input requirements in different scenarios and
 * improve user input experience. They are applicable to text input scenarios that require refined control of input
 * behavior.
 * This structure is of the opaque type. The caller cannot directly access its internal members and can perform
 * operations only through the function interface provided by this module.
 * <br>
 * <br>Use of the structure:
 * <br>InputMethod_TextConfig carries the configuration information of the edit box, including the input type, enter key
 * type, pre-screen support, selection range, cursor information, avoidance information, and window.
 * ID, placeholder text, abilityName, etc. The configuration information is stored in the
 * [OH_TextEditorProxy_GetTextConfigFunc](capi-inputmethod-text-editor-proxy-capi-h..
This parameter is used in *md#oh_texteditorproxy_gettextconfigfunc) callback. Developers need to configure config in
 * the callback.
 * Set configuration items. The input method framework adjusts the keyboard layout and input behavior accordingly.
 * <br>
 * <br>Inclusion relationship:
 * <br>InputMethod_TextConfig contains the following substructure information:
 * <br>- [InputMethod_CursorInfo](capi-inputmethod-inputmethod-cursorinfo.md): cursor information, including the cursor
 * position and height.
 * [OH_TextConfig_GetCursorInfo](capi-inputmethod-text-config-capi-h.md#oh_textconfig_getcursorinfo), which is returned
 * by outputting dual pointers
 * Writable borrowing view with embedded cursor information, no new object allocated, no transfer of ownership.
 * <br>- [InputMethod_TextAvoidInfo](capi-inputmethod-inputmethod-textavoidinfo.md): avoidance information, including
 * the location and ruler of the avoidance area.
 * inches. Available via
 * [OH_TextConfig_GetTextAvoidInfo](capi-inputmethod-text-config-capi-h.md#oh_textconfig_gettextavoidinfo)
 * Get, return a writable borrowable view with embedded avoidance information by outputting double pointers, without
 * allocating new objects and transferring ownership.
 * <br>
 * <br>Related functions: <br>
 * <br>- Create/Destroy functions: <br>
 * | Function | Description |
 * | -- | -- |
 * | [OH_TextConfig_Create](capi-inputmethod-text-config-capi-h.md#oh_textconfig_create) | Create a new
 * InputMethod_TextConfig instance.|
 * | [OH_TextConfig_Destroy](capi-inputmethod-text-config-capi-h.md#oh_textconfig_destroy) | Destroy a
 * InputMethod_TextConfig instance.|
 * <br>
 * <br>-Set function (Set*): <br>
 * | Function | Description |
 * | -- | -- |
 * | [OH_TextConfig_SetInputType](capi-inputmethod-text-config-capi-h.md#oh_textconfig_setinputtype) | Set text
 * Type of the text box in the configuration information.|
 * | [OH_TextConfig_SetEnterKeyType](capi-inputmethod-text-config-capi-h.md#oh_textconfig_setenterkeytype) | Set
 * Set the Enter key function type in the text configuration information.|
 * | [OH_TextConfig_SetPreviewTextSupport](capi-inputmethod-text-config-capi-h.
 *md#oh_textconfig_setpreviewtextsupport) | Sets the pre-screen support.|
 * | [OH_TextConfig_SetSelection](capi-inputmethod-text-config-capi-h.md#oh_textconfig_setselection) | Set selected
 *Text Range.|
 * | [OH_TextConfig_SetWindowId](capi-inputmethod-text-config-capi-h.md#oh_textconfig_setwindowid) | Set the window to which the window belongs.
 * window ID.|
 * | [OH_TextConfig_SetPlaceholder](capi-inputmethod-text-config-capi-h.md#oh_textconfig_setplaceholder) | Set
 * Placeholder text information.|
 * | [OH_TextConfig_SetAbilityName](capi-inputmethod-text-config-capi-h.md#oh_textconfig_setabilityname) | Setting
 * abilityName information.|
 * | [OH_TextConfig_SetConsumeKeyEvents](capi-inputmethod-text-config-capi-h.
The *md#oh_textconfig_setconsumekeyevents) | sets whether the edit box has the capability of completely processing
 * letters, characters, and function keys.
The asterisk (*) is placed in the text configuration information. <br/>**Start version: ** 26.0. 0 |
 * <br>
 * <br>-Get function (Get*): <br>
 * | Function | Description |
 * | -- | -- |
 * | [OH_TextConfig_GetInputType](capi-inputmethod-text-config-capi-h.md#oh_textconfig_getinputtype) | Obtain the input.
 *Subrack type.|
 * | [OH_TextConfig_GetEnterKeyType](capi-inputmethod-text-config-capi-h.md#oh_textconfig_getenterkeytype) | Obtain
 * Enter key function type.|
 * | [OH_TextConfig_IsPreviewTextSupported](capi-inputmethod-text-config-capi-h.
 *md#oh_textconfig_ispreviewtextsupported) | Obtains whether pre-screen display is supported.|
 * | [OH_TextConfig_GetCursorInfo](capi-inputmethod-text-config-capi-h.md#oh_textconfig_getcursorinfo) | Obtain the light
 * Label information(Returns a writable borrowable view of the embedded object by outputting a double pointer, without
 * allocating a new object).|
 * | [OH_TextConfig_GetTextAvoidInfo](capi-inputmethod-text-config-capi-h.md#oh_textconfig_gettextavoidinfo) |
 * Obtain avoidance information(Returns a writable borrowed view of an embedded object by outputting a double pointer,
 * without allocating a new object).|
 * | [OH_TextConfig_GetSelection](capi-inputmethod-text-config-capi-h.md#oh_textconfig_getselection) | Obtain the selection
 * Range information.|
 * | [OH_TextConfig_GetWindowId](capi-inputmethod-text-config-capi-h.md#oh_textconfig_getwindowid) | Obtain the window to which the window belongs.
 * window ID.|
 * | [OH_TextConfig_GetPlaceholder](capi-inputmethod-text-config-capi-h.md#oh_textconfig_getplaceholder) | Obtain
 * Placeholder text information.|
 * | [OH_TextConfig_GetAbilityName](capi-inputmethod-text-config-capi-h.md#oh_textconfig_getabilityname) | Obtain
 * abilityName information.|
 * | [OH_TextConfig_GetConsumeKeyEvents](capi-inputmethod-text-config-capi-h.
The *md#oh_textconfig_getconsumekeyevents) | obtains whether the editing box in the text configuration has the capability of completely processing letters, characters, and function keys. <br/>**Start version: ** 26.0. 0 |
 * <br>
 * <br>Handles and ownership: Only valid handles created by this API or borrowed handles provided by the framework can
 * be used. Only independently created objects can be destroyed.
 * The object provided by the callback and the child object view of TextConfig are borrowed objects. The provider
 * returns IME_ERR_PARAMCHECK for unregistered or expired handles,
 * The null parameter still returns an error according to the original rule.
 * <br>Protection boundary: Life cycle check does not guarantee the thread safety of object members, nor does it
 * identify all invalid addresses after address reuse.
 * The pointer should be left empty after the object is destroyed. The callback object must not be retained after the
 * callback ends.
 *
 *
 * @since 12
 */
typedef struct InputMethod_TextConfig InputMethod_TextConfig;

/**
 * @brief Creates an {@link InputMethod_TextConfig} instance.
 *
 * @return If the operation is successful, a pointer to the created {@link InputMethod_TextConfig} instance is returned.
 *     <br>If the operation failed, **NULL** is returned, which may be caused by insufficient application address space.
 * @since 12
 */
InputMethod_TextConfig *OH_TextConfig_Create(void);
/**
 * @brief Destroy a {@link InputMethod_TextConfig} instance. The config pointer cannot be used after being destroyed.
 * You are advised to set the pointer to NULL to avoid misuse. <br> <br> Usage scenario: This function is invoked to
 * release resources when the TextConfig object is no longer needed. <br> <br> Effect: The config object is released and
 * its internal resources are reclaimed. After that, no function can be invoked through the config pointer. <br>
 * <br>Lifecycle Management: used with [OH_TextConfig_Create](#oh_textconfig_create). An instance can be destroyed only
 * once. If the value of config is NULL, the function does not perform any processing. <br>Only independently created
 * objects can be destroyed. Framework callbacks provide borrowed objects that cannot be destroyed even during callback
 * execution. Destroy requests for borrowed or unregistered objects are rejected and logged.
 * @param config Input pointer to the {@link InputMethod_TextConfig} instance to be destroyed. If NULL is input, the
 *     function does not perform any processing and does not break down. The pointer becomes invalid after being
 *     destroyed. You are advised to set it to NULL. Note: The memory of the config parameter provided by the
 *     GetTextConfigFunc callback framework is managed by the framework. After the callback is returned, the memory is
 *     automatically released and cannot be destroyed by calling Destroy inside or outside the callback framework.
 * @since 12
 */
void OH_TextConfig_Destroy(InputMethod_TextConfig *config);

/**
 * @brief Sets the text box type.
 *
 * @param config Pointer to the {@link InputMethod_TextConfig} instance whose value is to be set.
 * @param inputType Input type of the text box.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>IME_ERR_OK = 0: success. </li>
 *     <li>IME_ERR_PARAMCHECK = 401: The object handle is not registered or has expired. </li>
 *     <li>IME_ERR_NULL_POINTER = 12802000: Unexpected null pointer. The value of config is NULL. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 12
 */
InputMethod_ErrorCode OH_TextConfig_SetInputType(InputMethod_TextConfig *config, InputMethod_TextInputType inputType);
/**
 * @brief Sets the Enter key type.
 *
 * @param config Pointer to the {@link InputMethod_TextConfig} instance whose value is to be set.
 * @param enterKeyType Enter key type.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>{@link IME_ERR_OK} - indicates success. </li>
 *     <li>{@link IME_ERR_PARAMCHECK} - The object handle is not registered or invalid. </li>
 *     <li>{@link IME_ERR_NULL_POINTER} - Unexpected null pointer. The value of config is NULL. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 12
 */
InputMethod_ErrorCode OH_TextConfig_SetEnterKeyType(
    InputMethod_TextConfig *config, InputMethod_EnterKeyType enterKeyType);
/**
 * @brief Sets the text preview feature.
 *
 * @param config Pointer to the {@link InputMethod_TextConfig} instance whose value is to be set.
 * @param supported Whether text preview is supported. **true**: Text preview is supported. **false**: Text preview is
 *     not supported.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>{@link IME_ERR_OK} - indicates success. </li>
 *     <li>{@link IME_ERR_PARAMCHECK} - The object handle is not registered or invalid. </li>
 *     <li>{@link IME_ERR_NULL_POINTER} - Unexpected null pointer. The value of config is NULL. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 12
 */
InputMethod_ErrorCode OH_TextConfig_SetPreviewTextSupport(InputMethod_TextConfig *config, bool supported);
/**
 * @brief Sets the selected text area.
 *
 * @param config Pointer to the {@link InputMethod_TextConfig} instance whose value is to be set.
 * @param start Start position of the selected text.
 * @param end End position of the selected text.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>{@link IME_ERR_OK} - indicates success. </li>
 *     <li>{@link IME_ERR_PARAMCHECK} - The object handle is not registered or invalid. </li>
 *     <li>{@link IME_ERR_NULL_POINTER} - Unexpected null pointer. The value of config is NULL. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 12
 */
InputMethod_ErrorCode OH_TextConfig_SetSelection(InputMethod_TextConfig *config, int32_t start, int32_t end);
/**
 * @brief Sets the window ID.
 *
 * @param config Pointer to the {@link InputMethod_TextConfig} instance whose value is to be set.
 * @param windowId Window ID of the application bound to the input method.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>{@link IME_ERR_OK} - indicates success. </li>
 *     <li>{@link IME_ERR_PARAMCHECK} - The object handle is not registered or invalid. </li>
 *     <li>{@link IME_ERR_NULL_POINTER} - Unexpected null pointer. The value of config is NULL. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 12
 */
InputMethod_ErrorCode OH_TextConfig_SetWindowId(InputMethod_TextConfig *config, int32_t windowId);

/**
 * @brief Sets the placeholder text.
 *
 * @param config Pointer to the {@link InputMethod_TextConfig} instance whose value is to be set.
 * @param placeholder Pointer to a UTF-16 encoded double-byte string. If a null pointer is passed, the placeholder text
 *     is an empty string.
 * @param length Number of elements in the memory to which **placeholder** points, including the null character of the
 *     double-byte string.1. If **length** is **0**, the placeholder text is an empty string.2. The maximum length of
 *     UTF-16 encoding is 255 characters (the null character of the string is not included in the count). If the length
 *     exceeds 255 characters, the extra characters will be truncated.
 * @return {@link InputMethod_ErrorCode}:
 *     <ul>
 *     <li>IME_ERR_OK = 0: success. </li>
 *     <li>IME_ERR_PARAMCHECK = 401: The object handle is not registered or has expired. </li>
 *     <li>IME_ERR_NULL_POINTER = 12802000: Unexpected null pointer. The value of config is NULL. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 20
 */
InputMethod_ErrorCode OH_TextConfig_SetPlaceholder(InputMethod_TextConfig *config, const char16_t *placeholder,
    size_t length);

/**
 * @brief Set abilityName in the text configuration information. AbilityName is used to identify the ability to which an
 * edit box belongs. The input method perceives the service scenario of the edit box based on the abilityName.
 * <br>
 * <br>Application scenario: Set the name of the authority to which the edit box belongs in the GetTextConfigFunc
 * callback.
 * <br>
 * <br>Effect after use: After the setting is successful, the input method perceives the service scenario of the edit
 * box based on the setting.
 *
 *
 * @param config Input pointer to the TextConfig instance whose value is to be set. Cannot be NULL.
 * @param abilityName Input pointer to a UTF-16-encoded double-byte string. If the NULL pointer is transferred, the
 *     abilityName is set to a null string. The function reads only this data.
 * @param length Number of UTF-16 characters(excluding the end character) pointed to by the abilityName pointer.
 *     This is an input parameter. Value range: 0–127. 1. If the length is 0, the abilityName is set to an empty string.
 *     2. The maximum length of the UTF-16 code is 127 characters(excluding the end character). If the length exceeds
 *     127 characters, the length will be truncated.
 * @return {@link InputMethod_ErrorCode}:
 *     <ul>
 *     <li>IME_ERR_OK = 0: success. </li>
 *     <li>IME_ERR_PARAMCHECK = 401: The object handle is not registered or has expired. </li>
 *     <li>IME_ERR_NULL_POINTER = 12802000: Unexpected null pointer. The value of config is NULL. </li>
 *     <li>For details about the error codes, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 20
 */
InputMethod_ErrorCode OH_TextConfig_SetAbilityName(InputMethod_TextConfig *config, const char16_t *abilityName,
    size_t length);

/**
 * @brief Set whether the editor supports consuming key events into TextConfig.
 *
 * @param config Represents a pointer to an {@link InputMethod_TextConfig} instance which will be set.
 * @param consumeKeyEvents Indicates whether the editor supports consuming key events.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>{@link IME_ERR_OK} - indicates success. </li>
 *     <li>{@link IME_ERR_PARAMCHECK} - The object handle is not registered or invalid. </li>
 *     <li>{@link IME_ERR_NULL_POINTER} - Unexpected null pointer. The value of config is NULL. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 26.0.0
 */
InputMethod_ErrorCode OH_TextConfig_SetConsumeKeyEvents(InputMethod_TextConfig *config, bool consumeKeyEvents);

/**
 * @brief Obtains the text box type.
 *
 * @param config Pointer to the {@link InputMethod_TextConfig} instance whose value is to be obtained.
 * @param inputType Pointer to the {@link InputMethod_TextInputType} instance. Input type of the text box.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>{@link IME_ERR_OK} - indicates success. </li>
 *     <li>{@link IME_ERR_PARAMCHECK} - The object handle is not registered or invalid. </li>
 *     <li>{@link IME_ERR_NULL_POINTER} - Unexpected null pointer. The value of config or inputType is NULL. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 12
 */
InputMethod_ErrorCode OH_TextConfig_GetInputType(InputMethod_TextConfig *config, InputMethod_TextInputType *inputType);
/**
 * @brief Obtains the Enter key type.
 *
 * @param config Pointer to the {@link InputMethod_TextConfig} instance whose value is to be obtained.
 * @param enterKeyType Pointer to the {@link InputMethod_EnterKeyType} instance. Enter key type of the text box.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>{@link IME_ERR_OK} - indicates success. </li>
 *     <li>{@link IME_ERR_PARAMCHECK} - The object handle is not registered or invalid. </li>
 *     <li>{@link IME_ERR_NULL_POINTER} - Unexpected null pointer. The value of config or enterKeyType is NULL. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 12
 */
InputMethod_ErrorCode OH_TextConfig_GetEnterKeyType(
    InputMethod_TextConfig *config, InputMethod_EnterKeyType *enterKeyType);
/**
 * @brief Obtains whether the text preview feature is supported.
 *
 * @param config Pointer to the {@link InputMethod_TextConfig} instance whose value is to be obtained.
 * @param supported Whether text preview is supported. **true**: Text preview is supported. **false**: Text preview is
 *     not supported.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>{@link IME_ERR_OK} - indicates success. </li>
 *     <li>{@link IME_ERR_PARAMCHECK} - The object handle is not registered or invalid. </li>
 *     <li>{@link IME_ERR_NULL_POINTER} - Unexpected null pointer. The value of config or supported is NULL. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 12
 */
InputMethod_ErrorCode OH_TextConfig_IsPreviewTextSupported(InputMethod_TextConfig *config, bool *supported);
/**
 * @brief Obtains the cursor information in the text configuration information. This interface uses double pointer
 * parameters. The {@link InputMethod_CursorInfo} object is returned from the internal memory allocated by the function.
 * <br>
 * <br>Application scenario: This function is called when you need to read the set cursor information.
 * <br>
 * <br>Effect: After the function is invoked successfully, cursorInfo points to the {@link InputMethod_CursorInfo}
 * object allocated by the function, including the cursor position and height.
 * <br>
 * <br>Memory management: cursorInfo is a dual pointer(output pointer). The function allocates memory to create the
 * {@link InputMethod_CursorInfo} object and returns the {@link InputMethod_CursorInfo} object through this parameter.
 * The returned {@link InputMethod_CursorInfo} object must be released by calling {@link OH_CursorInfo_Destroy} after it
 * is used. Otherwise, memory leakage occurs. Do not use free to directly release the file.
 *
 *
 * @param config [in] Input pointer to the TextConfig instance whose value is to be obtained. Cannot be NULL.
 * @param cursorInfo [out] Output dual pointer, which cannot be NULL. The function internally allocates memory to
 *     create the {@link InputMethod_CursorInfo} instance and returns the {@link InputMethod_CursorInfo} instance
 *     through this double pointer. The returned object must be released by calling {@link OH_CursorInfo_Destroy} after
 *     being used. Do not use free to release the returned object. Otherwise, memory leakage occurs.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>{@link IME_ERR_OK} - indicates success. </li>
 *     <li>{@link IME_ERR_PARAMCHECK} - The object handle is not registered or invalid. </li>
 *     <li>{@link IME_ERR_NULL_POINTER} - Unexpected null pointer. The value of config or cursorInfo is NULL. </li>
 *     <li>For details about the error codes, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 12
 */
InputMethod_ErrorCode OH_TextConfig_GetCursorInfo(InputMethod_TextConfig *config, InputMethod_CursorInfo **cursorInfo);

/**
 * @brief Obtains the avoidance information in the text configuration information. This interface uses double pointer
 * parameters. The {@link InputMethod_TextAvoidInfo} object is returned from the internal memory allocated by the
 * function.
 * <br>
 * <br>Application scenario: This function is invoked when the configured avoidance information needs to be read.
 * <br>
 * <br>Effect after the function is invoked successfully, avoidInfo points to the {@link InputMethod_TextAvoidInfo}
 * object allocated by the function, including the position and size of the avoidance area.
 * <br>
 * <br>Memory management: avoidInfo is a double pointer(output pointer). The function allocates memory to create the
 * {@link InputMethod_TextAvoidInfo} object and returns the object through this parameter.
 * The returned {@link InputMethod_TextAvoidInfo} object must be released by calling {@link OH_TextAvoidInfo_Destroy}
 * after it is used. Otherwise, memory leakage occurs. Do not use free to directly release the file.
 *
 *
 * @param config [in] Input pointer, indicating text configuration information. Cannot be NULL.
 * @param avoidInfo [out] Output dual pointer, which cannot be NULL. The function internally allocates memory to
 *     create the {@link InputMethod_TextAvoidInfo} instance and returns the {@link InputMethod_TextAvoidInfo} instance
 *     through this double pointer. The returned object must be released by calling {@link OH_TextAvoidInfo_Destroy}
 *     after being used. Do not use free to release the returned object. Otherwise, memory leakage occurs.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>{@link IME_ERR_OK} - indicates success. </li>
 *     <li>{@link IME_ERR_PARAMCHECK} - The object handle is not registered or invalid. </li>
 *     <li>{@link IME_ERR_NULL_POINTER} - Unexpected null pointer. The value of config or avoidInfo is NULL. </li>
 *     <li>For details about the error codes, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 12
 */
InputMethod_ErrorCode OH_TextConfig_GetTextAvoidInfo(
    InputMethod_TextConfig *config, InputMethod_TextAvoidInfo **avoidInfo);

/**
 * @brief Obtains the selected text area.
 *
 * @param config Pointer to the {@link InputMethod_TextConfig} instance whose value is to be obtained.
 * @param start Start position of the selected text.
 * @param end End position of the selected text.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>{@link IME_ERR_OK} - indicates success. </li>
 *     <li>{@link IME_ERR_PARAMCHECK} - The object handle is not registered or invalid. </li>
 *     <li>{@link IME_ERR_NULL_POINTER} - Unexpected null pointer. The value of config, start, or end is NULL. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 12
 */
InputMethod_ErrorCode OH_TextConfig_GetSelection(InputMethod_TextConfig *config, int32_t *start, int32_t *end);
/**
 * @brief Obtains the window ID.
 *
 * @param config Pointer to the {@link InputMethod_TextConfig} instance whose value is to be obtained.
 * @param windowId Window ID of the application bound to the input method.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>{@link IME_ERR_OK} - indicates success. </li>
 *     <li>{@link IME_ERR_PARAMCHECK} - The object handle is not registered or invalid. </li>
 *     <li>{@link IME_ERR_NULL_POINTER} - Unexpected null pointer. The value of config or windowId is NULL. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 12
 */
InputMethod_ErrorCode OH_TextConfig_GetWindowId(InputMethod_TextConfig *config, int32_t *windowId);

/**
 * @brief Obtains the placeholder text.
 *
 * @param config [in] Input pointer to the TextConfig instance whose value is to be obtained. Cannot be NULL.
 * @param placeholder [out] Output pointer, which is used to store the placeholder text information. The pointer
 *     memory is allocated and maintained by the caller. The two-step invoking strategy is adopted. For the first time,
 *     NULL can be transferred to obtain the actual length. The second transfer has enough memory allocated to get the
 *     complete content. A maximum of 255 UTF-16 characters(excluding the ending character) are supported. You are
 *     advised to reserve length + 1 element space to contain the ending character.
 * @param length [in/out] Input/output pointer, which is a placeholder for the length of the text information.(Unit:
 *     number of UTF-16 characters, excluding the end character) When used as an input parameter, this parameter
 *     indicates the available memory length to which placeholder points. A maximum of 255 characters are supported.
 *     When used as an output parameter, this parameter indicates the actual length of the placeholder text. Cannot be
 *     NULL.
 * @return {@link InputMethod_ErrorCode}:
 *     <ul>
 *     <li>IME_ERR_OK = 0: success. </li>
 *     <li>IME_ERR_PARAMCHECK = 401: Parameter check failed. The possible cause is that placeholder is null or length is
 *     insufficient. In this case, length is set to the actual length.
 *     The object handle may also be unregistered or invalid. </li>
 *     <li>IME_ERR_NULL_POINTER = 12802000: Unexpected null pointer. The value of config or length is NULL. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 20
 */
InputMethod_ErrorCode OH_TextConfig_GetPlaceholder(InputMethod_TextConfig *config, char16_t *placeholder,
    size_t *length);

/**
 * @brief Obtains the ability name.
 *
 * @param config [in] Input pointer to the TextConfig instance whose value is to be obtained. Cannot be NULL.
 * @param abilityName [out] Output pointer, which is used to store abilityName. The memory of the pointer is
 *     allocated and maintained by the caller. The two-step invoking strategy is adopted. For the first time, NULL can
 *     be transferred to obtain the actual length. The second transfer has enough memory allocated to get the complete
 *     content. A maximum of 127 UTF-16 characters(excluding the ending character) are supported. You are advised to
 *     reserve length+1 element space during allocation.
 * @param length [in/out] Input/output pointer, length of abilityName(Unit: number of UTF-16 characters, excluding
 *     the end character) When this parameter is used as an input parameter, this parameter indicates the available
 *     memory length pointed to by abilityName. A maximum of 127 characters are supported. Actual length of abilityName
 *     when used as an output parameter. Cannot be NULL.
 * @return {@link InputMethod_ErrorCode}:
 *     <ul>
 *     <li>IME_ERR_OK = 0: success. </li>
 *     <li>IME_ERR_PARAMCHECK = 401: The parameter check fails, or the object handle is not registered or invalid. </li>
 *     <li>IME_ERR_NULL_POINTER = 12802000: Unexpected null pointer. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 20
 */
InputMethod_ErrorCode OH_TextConfig_GetAbilityName(InputMethod_TextConfig *config, char16_t *abilityName,
    size_t *length);

/**
 * @brief Get whether the editor supports consuming key events from TextConfig.
 *
 * @param config Represents a pointer to an {@link InputMethod_TextConfig} instance which will be get from.
 * @param consumeKeyEvents Indicates whether the editor supports consuming key events.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>{@link IME_ERR_OK} - indicates success. </li>
 *     <li>{@link IME_ERR_PARAMCHECK} - The object handle is not registered or invalid. </li>
 *     <li>{@link IME_ERR_NULL_POINTER} - Unexpected null pointer. The value of config or consumeKeyEvents is NULL.
 *     </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 26.0.0
 */
InputMethod_ErrorCode OH_TextConfig_GetConsumeKeyEvents(InputMethod_TextConfig *config, bool *consumeKeyEvents);
#ifdef __cplusplus
}
#endif /* __cplusplus */
/** @} */
#endif // OHOS_INPUTMETHOD_TEXT_CONFIG_CAPI_H

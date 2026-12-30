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
 * @brief Structure for configuring the text input behavior of the text input box. The input box transfers core input
 *     rules to the input method framework. The input method framework executes the corresponding input behavior based
 *     on the configuration. You can configure input attributes (such as the input type and text format) to meet input
 *     requirements in different scenarios and improve user input experience. This mode is applicable to text input
 *     scenarios that require refined control of input behavior. This structure is of the opaque type. The caller cannot
 *     directly access its internal members and can perform operations only through the function interface provided by
 *     this module. <br> <br>Function of the structure: <br>InputMethod_TextConfig carries the configuration information
 *     of the edit box. including input type, enter key type, pre-screen support, selection range, cursor information,
 *     avoidance information, window ID, placeholder text, abilityName, etc. The configuration information is used in
 *     the [OH_TextEditorProxy_GetTextConfigFunc](capi-inputmethod-text-editor-proxy-capi-h.
 *     md#oh_texteditorproxy_gettextconfigfunc) callback. Developers need to set configuration items in the config
 *     parameter in the callback. The input method framework adjusts the keyboard layout and input behavior accordingly.
 *     <br><br>InputMethod_TextConfig contains the following substructure information: <br>-
 *     [InputMethod_CursorInfo](capi-inputmethod-inputmethod-cursorinfo.md): cursor information, including the cursor
 *     position and height. This command can be obtained through
 *     [OH_TextConfig_GetCursorInfo](capi-inputmethod-text-config-capi-h.md#oh_textconfig_getcursorinfo). It returns a
 *     writable borrowable view with embedded cursor information by outputting double pointers. No new object is
 *     allocated and no ownership is transferred. <br>-
 *     [InputMethod_TextAvoidInfo](capi-inputmethod-inputmethod-textavoidinfo.md): avoidance information, including the
 *     location and size of the avoidance area. It can be obtained through
 *     [OH_TextConfig_GetTextAvoidInfo](capi-inputmethod-text-config-capi-h.md#oh_textconfig_gettextavoidinfo). The
 *     output double pointer returns a writable borrowable view with embedded avoidance information. No new object is
 *     allocated and no ownership is transferred. <br> <br> Related functions: <br> <br> - Create/Destroy function: <br>
 *     | Function | Description | | -- | -- | |
 *     [OH_TextConfig_Create](capi-inputmethod-text-config-capi-h.md#oh_textconfig_create) | Creates a new
 *     InputMethod_TextConfig instance. | |
 *     [OH_TextConfig_Destroy](capi-inputmethod-text-config-capi-h.md#oh_textconfig_destroy) | Destroys an instance of
 *     InputMethod_TextConfig. | <br> <br>-Setting function (Set*): <br> | Function | Description |
 *     | -- | -- |
 *     | [OH_TextConfig_SetInputType](capi-inputmethod-text-config-capi-h.md#oh_textconfig_setinputtype) | Sets the text box type. |
 *     | [OH_TextConfig_SetEnterKeyType](capi-inputmethod-text-config-capi-h.md#oh_textconfig_setenterkeytype) | Sets the Enter key type. |
 *     | [OH_TextConfig_SetPreviewTextSupport](capi-inputmethod-text-config-capi-h.md#oh_textconfig_setpreviewtextsupport) | Sets whether preview text is supported. |
 *     | [OH_TextConfig_SetSelection](capi-inputmethod-text-config-capi-h.md#oh_textconfig_setselection) | Sets the selected text range. |
 *     | [OH_TextConfig_SetWindowId](capi-inputmethod-text-config-capi-h.md#oh_textconfig_setwindowid) | Sets the window ID. |
 *     | [OH_TextConfig_SetPlaceholder](capi-inputmethod-text-config-capi-h.md#oh_textconfig_setplaceholder) | Sets the placeholder text. |
 *     | [OH_TextConfig_SetAbilityName](capi-inputmethod-text-config-capi-h.md#oh_textconfig_setabilityname) | Sets the ability name. |
 *     | [OH_TextConfig_SetConsumeKeyEvents](capi-inputmethod-text-config-capi-h.md#oh_textconfig_setconsumekeyevents) | Sets whether the editor supports consuming key events. <br/>**Since: ** 26.0.0 | <br> <br>-Get function (Get*):
 *     <br> | Function | Description |
 *     | -- | -- |
 *     | [OH_TextConfig_GetInputType](capi-inputmethod-text-config-capi-h.md#oh_textconfig_getinputtype) | Obtains the text box type. |
 *     | [OH_TextConfig_GetEnterKeyType](capi-inputmethod-text-config-capi-h.md#oh_textconfig_getenterkeytype) | Obtains the Enter key type. |
 *     | [OH_TextConfig_IsPreviewTextSupported](capi-inputmethod-text-config-capi-h.md#oh_textconfig_ispreviewtextsupported) | Obtains whether preview text is supported. |
 *     | [OH_TextConfig_GetCursorInfo](capi-inputmethod-text-config-capi-h.md#oh_textconfig_getcursorinfo) | Obtains the cursor information (returns a writable borrowed view, no new object allocated). |
 *     | [OH_TextConfig_GetTextAvoidInfo](capi-inputmethod-text-config-capi-h.md#oh_textconfig_gettextavoidinfo) | Obtains the avoidance information (returns a writable borrowed view, no new object allocated). |
 *     | [OH_TextConfig_GetSelection](capi-inputmethod-text-config-capi-h.md#oh_textconfig_getselection) | Obtains the selected text range. |
 *     | [OH_TextConfig_GetWindowId](capi-inputmethod-text-config-capi-h.md#oh_textconfig_getwindowid) | Obtains the window ID. |
 *     | [OH_TextConfig_GetPlaceholder](capi-inputmethod-text-config-capi-h.md#oh_textconfig_getplaceholder) | Obtains the placeholder text. |
 *     | [OH_TextConfig_GetAbilityName](capi-inputmethod-text-config-capi-h.md#oh_textconfig_getabilityname) | Obtains the ability name. |
 *     | [OH_TextConfig_GetConsumeKeyEvents](capi-inputmethod-text-config-capi-h.md#oh_textconfig_getconsumekeyevents) | Obtains whether the editor supports consuming key events. <br/>**Since: ** 26.0.0 | <br> <br>Handles and ownership: Only valid
 *     handles created by this API or borrowed handles provided by the framework can be used. Only independently created
 *     objects can be destroyed. The object provided by the callback and the child object view of TextConfig are
 *     borrowed objects. The provider returns IME_ERR_PARAMCHECK for an unregistered or invalid handle. The null
 *     parameter still returns an error according to the original rule. <br>Protection boundary: Lifecycle check does
 *     not guarantee thread safety of object members, nor does it identify all invalid addresses after address reuse.
 *     After the object is destroyed, the pointer should be null. The callback object must not be retained after the
 *     callback ends.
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
 * @param length Number of UTF-16 characters to which **placeholder** points, excluding the null terminator. Value
 *     range: 0 to 255.1. If **length** is **0**, the placeholder text is an empty string.2. The maximum length of
 *     UTF-16 encoding is 255 characters (excluding the null terminator). If the length exceeds 255 characters, the
 *     extra characters will be truncated.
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
 * @brief Sets the ability name.
 *
 * @param config Pointer to the {@link InputMethod_TextConfig} instance whose value is to be set.
 * @param abilityName Pointer to a UTF-16 encoded double-byte string. If a null pointer is passed, the ability name is
 *     an empty string.
 * @param length Number of UTF-16 characters to which **abilityName** points, excluding the null terminator. Value
 *     range: 0 to 127.1. If **length** is **0**, the ability name is set to an empty string.2. The maximum length
 *     of UTF-16 encoding is 127 characters (excluding the null terminator). If the
 *     length exceeds 127 characters, the extra characters will be truncated.
 * @return {@link InputMethod_ErrorCode}:
 *     <ul>
 *     <li>IME_ERR_OK = 0: success. </li>
 *     <li>IME_ERR_PARAMCHECK = 401: The object handle is not registered or has expired. </li>
 *     <li>IME_ERR_NULL_POINTER = 12802000: Unexpected null pointer. The value of config is NULL. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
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
 * @brief Obtains the cursor information in the text configuration information. This API uses a double pointer
 * parameter and allocates memory inside the function to return the {@link InputMethod_CursorInfo} object.
 * <br> <br>Application scenario: This function is called when you need to read the set cursor information.
 * <br> <br> Effect: cursorInfo points to the {@link InputMethod_CursorInfo} object allocated inside the function,
 * which contains information such as the cursor position and height.
 * <br> <br>Memory management: cursorInfo is a double pointer (output pointer). The function allocates memory inside
 * the function to create the {@link InputMethod_CursorInfo} object and returns it through this parameter. The
 * returned {@link InputMethod_CursorInfo} object must be released by calling {@link OH_CursorInfo_Destroy} after use;
 * otherwise, a memory leak will occur. It must not be directly released with free.
 * @param config [in] Input pointer to the TextConfig instance whose value is to be obtained. Cannot be NULL.
 * @param cursorInfo [out] Output dual pointer, which cannot be NULL. Memory is allocated inside the function to create
 *     a {@link InputMethod_CursorInfo} instance and returned through this dual pointer. The returned object must be
 *     released by calling {@link OH_CursorInfo_Destroy} after use. It must not be released directly with free;
 *     otherwise, a memory leak will occur.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>{@link IME_ERR_OK} - indicates success. </li>
 *     <li>{@link IME_ERR_PARAMCHECK} - The object handle is not registered or invalid. </li>
 *     <li>{@link IME_ERR_NULL_POINTER} - Unexpected null pointer. The value of config or cursorInfo is NULL. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
 *     </ul>
 * @since 12
 */
InputMethod_ErrorCode OH_TextConfig_GetCursorInfo(InputMethod_TextConfig *config, InputMethod_CursorInfo **cursorInfo);

/**
 * @brief Obtains the avoidance information in the text configuration information. This API uses a double pointer
 * parameter and allocates memory inside the function to return the {@link InputMethod_TextAvoidInfo} object.
 * <br> <br> Usage scenario: This function is called when you need to read the configured avoidance information.
 * <br> <br> Effect: avoidInfo points to the {@link InputMethod_TextAvoidInfo} object allocated inside the function,
 * which contains information such as the position and size of the avoidance area.
 * <br> <br>Memory management: avoidInfo is a double pointer (output pointer). The function allocates memory inside
 * the function to create the {@link InputMethod_TextAvoidInfo} object and returns it through this parameter. The
 * returned {@link InputMethod_TextAvoidInfo} object must be released by calling {@link OH_TextAvoidInfo_Destroy}
 * after use; otherwise, a memory leak will occur. It must not be directly released with free.
 * @param config [in] Input pointer, indicating text configuration information. Cannot be NULL.
 * @param avoidInfo [out] Output dual pointer, which cannot be NULL. Memory is allocated inside the function to create
 *     a {@link InputMethod_TextAvoidInfo} instance and returned through this dual pointer. The returned object must
 *     be released by calling {@link OH_TextAvoidInfo_Destroy} after use. It must not be released directly with free;
 *     otherwise, a memory leak will occur.
 * @return Returns a specific error code.
 *     <ul>
 *     <li>{@link IME_ERR_OK} - indicates success. </li>
 *     <li>{@link IME_ERR_PARAMCHECK} - The object handle is not registered or invalid. </li>
 *     <li>{@link IME_ERR_NULL_POINTER} - Unexpected null pointer. The value of config or avoidInfo is NULL. </li>
 *     <li>For details about the error code, see {@link InputMethod_ErrorCode}. </li>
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
 * @param config Pointer to the {@link InputMethod_TextConfig} instance whose value is to be obtained.
 * @param placeholder Pointer to the placeholder text. The memory of this pointer is maintained by the caller. A two-step
 *     calling strategy is used: pass NULL in the first call to obtain the actual length, and pass allocated memory of
 *     sufficient size in the second call to obtain the full content. The maximum length is 255 UTF-16 characters
 *     (excluding the null terminator). It is recommended to allocate length+1 elements to include the null terminator.
 * @param length Input/output pointer to the length of the placeholder text (in UTF-16 characters, excluding the null
 *     terminator). As an input parameter, it indicates the available length of the memory to which **placeholder**
 *     points (up to 255 characters). As an output parameter, it indicates the actual length of the placeholder text.
 *     Cannot be NULL.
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
 * @param config Pointer to the {@link InputMethod_TextConfig} instance whose value is to be obtained.
 * @param abilityName Pointer to the ability name. The memory of this pointer is maintained by the caller. A two-step
 *     calling strategy is used: pass NULL in the first call to obtain the actual length, and pass allocated memory of
 *     sufficient size in the second call to obtain the full content. The maximum length is 127 UTF-16 characters
 *     (excluding the null terminator). It is recommended to allocate length+1 elements.
 * @param length Input/output pointer to the length of the ability name (in UTF-16 characters, excluding the null
 *     terminator). As an input parameter, it indicates the available length of the memory to which **abilityName**
 *     points (up to 127 characters). As an output parameter, it indicates the actual length of the ability name.
 *     Cannot be NULL.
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

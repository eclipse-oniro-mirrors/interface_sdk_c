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
 * @brief Defines the shared immutable JSON data object used by the UI perception and control APIs
 * for in-app intelligent agents and UI automation data collection scenarios. JSON is adopted as the
 * mainstream structured format for cross-language and cross-process consumption, as an alternative
 * to a large set of field accessors.
 *
 * @since 26.1.0
 */

/**
 * @file ui_json_wrapper.h
 *
 * @brief Declares the shared JSON data object for APIs such as UI perception and control.
 *
 * Errors are reported through the documented return values. errno is not an error-reporting channel
 * for these APIs; its value after a call is unspecified and must not be used to determine success or failure.
 *
 * These functions may be called from any thread, including the UI thread, within the object's
 * documented lifetime. Read-only queries on the same live object may run concurrently. The caller
 * must serialize destruction with all uses of that object and its borrowed data. Operations on
 * independent objects may run concurrently. These functions do not invoke application callbacks;
 * they may be called from callbacks when the ownership and lifetime requirements are met.
 * They are not async-signal-safe and must not be called from a signal handler.
 * Queries read local memory synchronously; creation and destruction also allocate or free memory.
 * There is no asynchronous completion or cancellation operation, and no maximum allocator latency is guaranteed.
 *
 * @syscap SystemCapability.ArkUI.ArkUI.Full
 * @include <arkui/ui_json_wrapper.h>
 * @library libace_ndk.z.so
 * @kit ArkUI
 * @since 26.1.0
 */

#ifndef ARKUI_NATIVE_UI_JSON_WRAPPER_H
#define ARKUI_NATIVE_UI_JSON_WRAPPER_H

#include <stdint.h>

#include "error_code.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Defines an immutable JSON data object whose internal structure is not exposed to the public. This object
 * stores a JSON character string, which is used to carry UI-aware data transferred by the framework and UI control
 * commands injected by applications. This object does not use reference counting. Copying object pointers only produces
 * borrowed aliases and does not create independent objects or increase ownership. The owner of an object must destroy
 * the object only once. After destruction, all aliases and data pointers are invalid and cannot be used or destroyed
 * again.
 *
 * @since 26.1.0
 */
typedef struct OH_ArkUI_NativeModule_UIJsonWrapper OH_ArkUI_NativeModule_UIJsonWrapper;

/**
 * @brief Creates a JSON data object based on the JSON character string provided by the caller. The string passed in is
 * copied to the object. The caller takes ownership of the created object and must call
 * {@link OH_ArkUI_NativeModule_UIJsonWrapperDestroy} to release the object when it is no longer in use. Pointers
 * returned by copying do not extend the life of the object, nor do they produce a new owner. After the object is
 * destroyed, the pointer and all aliases are invalid and cannot be used or destroyed again. The input string must
 * represent a valid JSON object, and the * input string must represent a valid JSON object. This function only copies
 * the input character string and does not parse or verify the JSON content. The copy is saved as it is. Note: The data
 * string passed in is still owned by the caller. Destroying the JSON-encapsulated object returned by this API does not
 * release the memory pointed to by the data instead of the caller. If the parameter is incorrect, correct the input and
 * try again. When the memory size overflows or memory allocation fails, reduce the input value or release resources
 * before retrying to avoid busy cycles. On failure, ownership of any object is not transferred, and the object pointer
 * to which a valid output parameter points is NULL.
 *
 * @param data [in] Pointer to the UTF-8 encoded JSON string. Cannot be NULL and must remain valid for the duration
 *     of the call. The callee does not retain the pointer, parse or verify the string content, and copies it as-is.
 *     Invalid empty string. At least size bytes must be readable. The input does not need to end with a null character.
 *     The created object appends its own ending null character. The JSON text must not contain embedded null bytes, and
 *     U+0000 should be represented by JSON escape.
 * @param size [in] Number of bytes to copy from data, excluding any terminating null character.
 *     The function copies exactly size bytes without checking the actual string length, then
 *     appends a null terminator to the copy. The value must be greater than 0;
 *     a size of 0 returns {@link ARKUI_ERROR_CODE_PARAM_INVALID}.
 * @param outOwned [out] Receives the created object on success. The caller owns the returned object
 *     and must release it with {@link OH_ArkUI_NativeModule_UIJsonWrapperDestroy}. It must not be
 *     NULL, requires no initialization, and on failure is set to NULL.
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR}Operation succeeded. </li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} data or outOwned is NULL, or size is 0. </li>
 *     <li>{@link ARKUI_ERROR_CODE_INTERNAL_ERROR} The size of the buffer containing the ending null character cannot be
 *     represented on the current schema,
 *     or memory allocation or data replication fails. </li>
 *     </ul>
 * @release ui_json_wrapper/OH_ArkUI_NativeModule_UIJsonWrapperDestroy {outOwned}
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIJsonWrapperCreate(const char *data, uint32_t size,
    OH_ArkUI_NativeModule_UIJsonWrapper **outOwned);

/**
 * @brief Obtains the JSON character string stored in an object. The returned string is read-only and ends with a null
 * character. The memory where the character string is located is owned by the JSON object and is valid until the object
 * is destroyed. The caller must not modify or release the returned string.
 *
 * @param json [in] The JSON data object. It must not be NULL.
 *     The object is borrowed and must remain valid for the entire call. The callee does not retain it.
 * @return <ul>
 *     <li>The borrowed JSON string. The caller must not modify or free it.</li>
 *     <li>NULL if json is NULL.</li>
 *     </ul>
 * @since 26.1.0
 */
const char *OH_ArkUI_NativeModule_UIJsonWrapperGetData(const OH_ArkUI_NativeModule_UIJsonWrapper *json);

/**
 * @brief Obtains the length of a JSON string in bytes. The length returned does not contain the null character at the
 * end. The length of the object is not obtained when NULL is passed. A valid object that has not been destroyed should
 * be provided before retry. Retrying with the same NULL parameter will not succeed. This query does not allocate or
 * release resources.
 *
 * @param json [in] The JSON data object. It must not be NULL.
 *     The object is borrowed and must remain valid for the entire call. The callee does not retain it.
 * @return <ul>
 *     <li>The byte length of the JSON string, excluding the terminating '\0' character.</li>
 *     <li>0 if json is NULL.</li>
 *     </ul>
 * @since 26.1.0
 */
uint32_t OH_ArkUI_NativeModule_UIJsonWrapperGetSize(const OH_ArkUI_NativeModule_UIJsonWrapper *json);

/**
 * @brief Destroys a JSON data object and releases its resources.
 *
 * Passing NULL has no effect. Any pointer returned by
 * {@link OH_ArkUI_NativeModule_UIJsonWrapperGetData} becomes invalid after this call.
 *
 * Note: call this function only on a JSON wrapper object whose ownership you explicitly hold, for
 * example, a wrapper created with {@link OH_ArkUI_NativeModule_UIJsonWrapperCreate}, or a wrapper
 * whose ownership you have explicitly obtained through an ownership transfer function. Do not use
 * this function to release JSON wrapper objects that are constructed and handed out by the system,
 * for example, the object delivered through
 * {@link OH_ArkUI_NativeModule_UIInfoCollectionInteractionJsonCallback}.
 *
 * @param json [in] The JSON data object to destroy. NULL is allowed and has no effect.
 *     The caller must own the object. Destruction invalidates the object and all aliases immediately;
 *     they must not be used or destroyed again. Borrowed objects must not be passed to this function.
 * @since 26.1.0
 */
void OH_ArkUI_NativeModule_UIJsonWrapperDestroy(OH_ArkUI_NativeModule_UIJsonWrapper *json);

/**
 * @brief Enumerated type of the JSON output format.
 *
 * @since 26.1.0
 */
typedef enum {
    /**
     * @brief Produces canonical JSON without unnecessary whitespace.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVE_MODULE_UI_JSON_COMPACT = 0,
    /**
     * @brief Generates JSON with double-space indentation and line breaks.
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVE_MODULE_UI_JSON_PRETTY = 1
} OH_ArkUI_NativeModule_UIJsonFormat;

#ifdef __cplusplus
};
#endif

#endif // ARKUI_NATIVE_UI_JSON_WRAPPER_H
/** @} */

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
 * @addtogroup JSI
 * @{
 *
 * @brief Provides the engine-independent JS interface for light JS applications.
 *
 * Provides the JSI C API for native modules of light JS applications (mini/small systems),
 * including creating and reading JS values, manipulating object properties and arrays,
 * creating and calling JS functions, JSON conversion, TypedArray/ArrayBuffer data exchange,
 * error propagation, and dynamic native module registration.
 * The API is engine independent: no engine specific type, macro or heap semantics is exposed,
 * so native modules remain source and binary compatible when the underlying JS engine evolves.
 *
 * @since 26.1.0
 */

/**
 * @file jsi.h
 *
 * @brief Provides the JSI C API definitions.
 *
 * Provides the JSI C API for light JS applications. All functions must be called on the JS
 * thread only and return a {@link jsi_status}; JavaScript values are returned through output
 * parameters and are owned by the caller until released with {@link jsi_release_value}.
 * @library libjsi.so
 * @kit ArkTS
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */

#ifndef ARKUI_JSI_JSI_H
#define ARKUI_JSI_JSI_H

#include <stdbool.h>  // NOLINT(modernize-deprecated-headers)
#include <stddef.h>   // NOLINT(modernize-deprecated-headers)
#include <stdint.h>   // NOLINT(modernize-deprecated-headers)
#include "jsi_types.h"

#ifndef JSI_EXTERN
#if defined(_WIN32)
#define JSI_EXTERN __declspec(dllexport)
#else
#define JSI_EXTERN __attribute__((visibility("default")))
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Obtains the JSI C API contract version.
 *
 * The version is 1 for the first release and increases when the contract is extended.
 * It describes the C API contract only and never exposes engine information.
 *
 * @param env The JSI environment.
 * @param version Returns the C API contract version.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if env or version is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_version(jsi_env env, uint32_t* version);

/**
 * @brief Obtains the global object of the current JS environment.
 *
 * The returned reference is owned by the caller and must be released with
 * {@link jsi_release_value}.
 *
 * @param env The JSI environment.
 * @param result Returns the global object.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if env or result is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_global(jsi_env env, jsi_value* result);

/**
 * @brief Obtains the undefined value.
 *
 * The returned reference follows the uniform release contract even though the
 * value itself is a singleton.
 *
 * @param env The JSI environment.
 * @param result Returns the undefined value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if env or result is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_undefined(jsi_env env, jsi_value* result);

/**
 * @brief Obtains the null value.
 *
 * The returned reference follows the uniform release contract even though the
 * value itself is a singleton.
 *
 * @param env The JSI environment.
 * @param result Returns the null value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if env or result is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_null(jsi_env env, jsi_value* result);

/**
 * @brief Creates a boolean JavaScript value from a C boolean.
 *
 * @param env The JSI environment.
 * @param value The C boolean.
 * @param result Returns the created boolean value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if env or result is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_boolean(jsi_env env, bool value, jsi_value* result);

/**
 * @brief Creates an empty JavaScript object.
 *
 * The prototype is the engine default object prototype, which is semantically
 * equivalent to the JavaScript literal object.
 *
 * @param env The JSI environment.
 * @param result Returns the created object owned by the caller.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if env or result is NULL;
 *     returns {@link jsi_no_memory} if the allocation failed.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_create_object(jsi_env env, jsi_value* result);

/**
 * @brief Creates an empty JavaScript array of length 0.
 *
 * @param env The JSI environment.
 * @param result Returns the created array owned by the caller.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if env or result is NULL;
 *     returns {@link jsi_no_memory} if the allocation failed.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_create_array(jsi_env env, jsi_value* result);

/**
 * @brief Creates a JavaScript array of the given length.
 *
 * All elements are initialized to undefined. The length must be at least 1 and
 * within the engine array limit; mind the memory footprint on lite devices.
 *
 * @param env The JSI environment.
 * @param length The number of elements, at least 1.
 * @param result Returns the created array.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if length is 0 or beyond the limit, or env/result is NULL;
 *     returns {@link jsi_no_memory} if the allocation failed.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_create_array_with_length(jsi_env env, size_t length, jsi_value* result);

/**
 * @brief Creates a number JavaScript value from a double-precision value.
 *
 * NaN and infinities are supported by this function; use it whenever the value
 * may not fit the integer variants.
 *
 * @param env The JSI environment.
 * @param value The IEEE-754 value.
 * @param result Returns the created number value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if env or result is NULL;
 *     returns {@link jsi_no_memory} if the allocation failed.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_create_number(jsi_env env, double value, jsi_value* result);

/**
 * @brief Creates a number JavaScript value from an int32 without precision loss.
 *
 * @param env The JSI environment.
 * @param value The int32 value.
 * @param result Returns the created number value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if env or result is NULL;
 *     returns {@link jsi_no_memory} if the allocation failed.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_create_int32(jsi_env env, int32_t value, jsi_value* result);

/**
 * @brief Creates a number JavaScript value from a uint32 without precision loss.
 *
 * @param env The JSI environment.
 * @param value The uint32 value, in the range [0, 2^32 - 1].
 * @param result Returns the created number value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if env or result is NULL;
 *     returns {@link jsi_no_memory} if the allocation failed.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_create_uint32(jsi_env env, uint32_t value, jsi_value* result);

/**
 * @brief Creates a number JavaScript value from an int64.
 *
 * Values within the safe integer range (absolute value not greater than 2^53)
 * are represented without precision loss; values beyond the range are represented
 * as the nearest IEEE-754 value and the caller must validate the precision boundary.
 *
 * @param env The JSI environment.
 * @param value The int64 value.
 * @param result Returns the created number value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if env or result is NULL;
 *     returns {@link jsi_no_memory} if the allocation failed.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_create_int64(jsi_env env, int64_t value, jsi_value* result);

/**
 * @brief Creates a JavaScript string from a UTF-8 byte sequence of the given length.
 *
 * The buffer is copied, so the caller keeps ownership of the input. Embedded NUL
 * bytes are preserved by passing the real byte length. Malformed UTF-8 sequences
 * are rejected instead of being silently replaced.
 *
 * @param env The JSI environment.
 * @param str The UTF-8 bytes.
 * @param length The byte length of str, embedded NUL bytes included.
 * @param result Returns the created string value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if str is NULL, the input is not valid UTF-8, or env/result is NULL;
 *     returns {@link jsi_no_memory} if the allocation failed.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_create_string_utf8(jsi_env env, const char* str, size_t length, jsi_value* result);

/**
 * @brief Creates an Error object of the given built-in type, without a code property.
 *
 * Creating an error does not throw it; pass the value to {@link jsi_throw} when needed.
 *
 * @param env The JSI environment.
 * @param type The built-in error type.
 * @param message The error message; NULL creates the error without a message.
 * @param result Returns the created Error value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if type is invalid or env/result is NULL;
 *     returns {@link jsi_no_memory} if the allocation failed.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_create_error(jsi_env env, jsi_errortype type, const char* message, jsi_value* result);

/**
 * @brief Creates an Error object carrying a code property.
 *
 * The code follows the light module error convention (the 201/401/801 family);
 * custom codes are owned by the module. The created error can be inspected on
 * the JavaScript side as error.code and error.message.
 *
 * @param env The JSI environment.
 * @param code The error code carried by the error.
 * @param message The error message; NULL creates the error without a message.
 * @param result Returns the created Error value with the code property set.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if env or result is NULL;
 *     returns {@link jsi_no_memory} if the allocation failed.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_create_error_with_code(jsi_env env, uint32_t code, const char* message, jsi_value* result);

/**
 * @brief Reads the C boolean of a strict boolean JavaScript value.
 *
 * No silent conversion happens: a non-boolean argument is rejected.
 *
 * @param env The JSI environment.
 * @param value The boolean value.
 * @param result Returns the C boolean.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if value is not a boolean or an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_value_bool(jsi_env env, jsi_value value, bool* result);

/**
 * @brief Reads the double of a number JavaScript value.
 *
 * NaN and infinities are returned as-is.
 *
 * @param env The JSI environment.
 * @param value The number value.
 * @param result Returns the IEEE-754 value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if value is not a number or an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_value_double(jsi_env env, jsi_value value, double* result);

/**
 * @brief Reads the int32 of a number JavaScript value within the int32 range.
 *
 * @param env The JSI environment.
 * @param value The number value.
 * @param result Returns the lossless int32 value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if value is not a number, out of the int32 range, or an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_value_int32(jsi_env env, jsi_value value, int32_t* result);

/**
 * @brief Reads the uint32 of a number JavaScript value within the uint32 range.
 *
 * @param env The JSI environment.
 * @param value The number value.
 * @param result Returns the lossless uint32 value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if value is not a number, out of the uint32 range, or an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_value_uint32(jsi_env env, jsi_value value, uint32_t* result);

/**
 * @brief Reads the int64 of a number JavaScript value within the safe integer range.
 *
 * @param env The JSI environment.
 * @param value The number value.
 * @param result Returns the lossless int64 value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if value is not a number, beyond the safe integer range, or an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_value_int64(jsi_env env, jsi_value value, int64_t* result);

/**
 * @brief Reads the UTF-8 bytes of a string JavaScript value using the two-call pattern.
 *
 * Pass a NULL buffer to query the required size first, then allocate and read.
 * The required size includes the terminating NUL. An insufficient buffer is
 * rejected without truncation. The caller owns the buffer.
 *
 * @param env The JSI environment.
 * @param value The string value.
 * @param buf The output buffer; NULL queries the required size only.
 * @param bufSize The capacity of buf in bytes.
 * @param result Returns the required size in bytes including the terminating NUL.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if value is not a string, or buf is non-NULL and bufSize is insufficient.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_value_string_utf8(jsi_env env, jsi_value value, char* buf, size_t bufSize,
    size_t* result);

/**
 * @brief Obtains the refined type of a JavaScript value.
 *
 * The enumeration refines the typeof semantics: null is reported separately and
 * external is reported for values created by {@link jsi_create_external}.
 *
 * @param env The JSI environment.
 * @param value The value to inspect.
 * @param result Returns the value type.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_typeof(jsi_env env, jsi_value value, jsi_valuetype* result);

/**
 * @brief Checks whether a JavaScript value is an array.
 *
 * @param env The JSI environment.
 * @param value The value to inspect.
 * @param result Returns true if the value is an array.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_is_array(jsi_env env, jsi_value value, bool* result);

/**
 * @brief Checks whether a JavaScript value is an ArrayBuffer.
 *
 * @param env The JSI environment.
 * @param value The value to inspect.
 * @param result Returns true if the value is an ArrayBuffer.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_is_array_buffer(jsi_env env, jsi_value value, bool* result);

/**
 * @brief Checks whether a JavaScript value is a TypedArray.
 *
 * Use {@link jsi_get_typed_array_info} to obtain the concrete element type.
 *
 * @param env The JSI environment.
 * @param value The value to inspect.
 * @param result Returns true if the value is a TypedArray.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_is_typed_array(jsi_env env, jsi_value value, bool* result);

/**
 * @brief Checks whether a JavaScript value is an Error instance.
 *
 * This checks the value itself; the environment wide pending state is queried
 * with {@link jsi_is_exception_pending}.
 *
 * @param env The JSI environment.
 * @param value The value to inspect.
 * @param result Returns true if the value is an Error instance.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_is_error(jsi_env env, jsi_value value, bool* result);

/**
 * @brief Reads the built-in error type of an Error instance.
 *
 * @param env The JSI environment.
 * @param error The error value to inspect.
 * @param result Returns the built-in error type.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if error is not an Error instance or an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_error_type(jsi_env env, jsi_value error, jsi_errortype* result);

/**
 * @brief Applies the ECMAScript instanceof semantics.
 *
 * @param env The JSI environment.
 * @param object The object to test.
 * @param constructor The constructor function; it must be a function.
 * @param result Returns the instanceof result.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if constructor is not a function or an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_instanceof(jsi_env env, jsi_value object, jsi_value constructor, bool* result);

/**
 * @brief Applies the ECMAScript === semantics.
 *
 * NaN !== NaN follows the specification.
 *
 * @param env The JSI environment.
 * @param lhs The left operand.
 * @param rhs The right operand.
 * @param result Returns the strict equality result.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_strict_equals(jsi_env env, jsi_value lhs, jsi_value rhs, bool* result);

/**
 * @brief Converts a JavaScript value to a boolean following the ToBoolean semantics.
 *
 * A failed conversion sets a pending exception instead of failing silently.
 *
 * @param env The JSI environment.
 * @param value The value to convert.
 * @param result Returns the converted boolean value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_pending_exception} if the conversion threw.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_coerce_to_bool(jsi_env env, jsi_value value, jsi_value* result);

/**
 * @brief Converts a JavaScript value to a number following the ToNumber semantics.
 *
 * Inputs such as "abc" convert to NaN without throwing; null converts to 0.
 *
 * @param env The JSI environment.
 * @param value The value to convert.
 * @param result Returns the converted number value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_pending_exception} if the conversion threw.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_coerce_to_number(jsi_env env, jsi_value value, jsi_value* result);

/**
 * @brief Converts a JavaScript value to a string following the ToString semantics.
 *
 * Extract the bytes of the result with {@link jsi_get_value_string_utf8}.
 *
 * @param env The JSI environment.
 * @param value The value to convert.
 * @param result Returns the converted string value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_pending_exception} if the conversion threw.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_coerce_to_string(jsi_env env, jsi_value value, jsi_value* result);

/**
 * @brief Reads a named property of a JavaScript object.
 *
 * A missing property yields undefined instead of an error. Getter failures set a
 * pending exception. The returned value is owned by the caller.
 *
 * @param env The JSI environment.
 * @param object The target object.
 * @param key The property name as a string value.
 * @param result Returns the property value, or undefined if absent.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if object is not an object or key is not a string;
 *     returns {@link jsi_pending_exception} if a getter threw.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_property(jsi_env env, jsi_value object, jsi_value key, jsi_value* result);

/**
 * @brief Writes a named property of a JavaScript object.
 *
 * Setter failures and read-only targets set a pending exception.
 *
 * @param env The JSI environment.
 * @param object The target object.
 * @param key The property name as a string value.
 * @param value The property value to write.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if object is not an object or key is not a string;
 *     returns {@link jsi_pending_exception} if a setter threw or the target is read-only.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_set_property(jsi_env env, jsi_value object, jsi_value key, jsi_value value);

/**
 * @brief Checks whether a named property exists, including the prototype chain semantics.
 *
 * This distinguishes an absent property from a property whose value is undefined.
 *
 * @param env The JSI environment.
 * @param object The target object.
 * @param key The property name as a string value.
 * @param result Returns true if the property exists.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if object is not an object or key is not a string;
 *     returns {@link jsi_pending_exception} if a Proxy trap threw.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_has_property(jsi_env env, jsi_value object, jsi_value key, bool* result);

/**
 * @brief Deletes a named property following the ECMAScript delete semantics.
 *
 * Deleting changes the key set, unlike writing undefined. A non-configurable
 * target sets a pending exception.
 *
 * @param env The JSI environment.
 * @param object The target object.
 * @param key The property name as a string value.
 * @param result Returns true if the property was deleted.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if object is not an object or key is not a string;
 *     returns {@link jsi_pending_exception} if the target is not configurable.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_delete_property(jsi_env env, jsi_value object, jsi_value key, bool* result);

/**
 * @brief Defines a named own property on a JavaScript object.
 *
 * A data property can be defined through the value and writable fields, or an
 * accessor property through the getter, setter and corresponding data fields.
 * Only fields whose is_xxx_defined flag is true are applied. The descriptor
 * must not mix data property fields with accessor fields.
 *
 * @param env The JSI environment.
 * @param object The target object.
 * @param key The property name as a string value.
 * @param descriptor The property descriptor; borrowed for the duration of the call.
 * @return Returns {@link jsi_ok} if the property was defined;
 *     returns {@link jsi_invalid_arg} if object is not an object, key is not a string,
 *     descriptor is NULL, or the descriptor mixes data and accessor fields;
 *     returns {@link jsi_no_memory} if the allocation failed;
 *     returns {@link jsi_pending_exception} if defining the property threw.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_define_property(jsi_env env, jsi_value object, jsi_value key,
    const jsi_property_descriptor* descriptor);

/**
 * @brief Reads an indexed property of a JavaScript object.
 *
 * An out-of-range index yields undefined. The returned value is owned by the caller.
 *
 * @param env The JSI environment.
 * @param object The target object.
 * @param index The property index.
 * @param result Returns the element value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if object is not an object or an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_element(jsi_env env, jsi_value object, uint32_t index, jsi_value* result);

/**
 * @brief Writes an indexed property, extending the array length as needed.
 *
 * @param env The JSI environment.
 * @param object The target object.
 * @param index The property index.
 * @param value The element value to write.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if object is not an object or an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_set_element(jsi_env env, jsi_value object, uint32_t index, jsi_value value);

/**
 * @brief Enumerates the own enumerable property names of a JavaScript object.
 *
 * The result is semantically equivalent to Object.keys; traverse it with
 * {@link jsi_get_array_length} and {@link jsi_get_element}. The returned array
 * is owned by the caller.
 *
 * @param env The JSI environment.
 * @param object The target object.
 * @param result Returns the array of property name strings.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if object is not an object or an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_property_names(jsi_env env, jsi_value object, jsi_value* result);

/**
 * @brief Reads the length of a JavaScript array.
 *
 * @param env The JSI environment.
 * @param array The target array.
 * @param result Returns the array length.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if array is not an array or an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_array_length(jsi_env env, jsi_value array, uint32_t* result);

/**
 * @brief Creates a function value implemented by a native callback.
 *
 * Calling the function on the JavaScript side enters the callback on the JS
 * thread with the expanded arguments. To report an error from the callback, call
 * {@link jsi_throw_error} (or {@link jsi_throw}) and return the undefined value.
 *
 * @param env The JSI environment.
 * @param name The function name; NULL creates an anonymous function.
 * @param callback The native callback; must not be NULL.
 * @param data The pointer passed through to the callback; may be NULL.
 * @param result Returns the created function value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if callback is NULL, name is not valid
 *     UTF-8, or result is NULL;
 *     returns {@link jsi_no_memory} if the allocation failed.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_create_function(jsi_env env, const char* name, jsi_callback callback, void* data,
    jsi_value* result);

/**
 * @brief Calls a JavaScript function with the given this value and arguments.
 *
 * A JavaScript exception thrown by the call is reported as
 * {@link jsi_pending_exception} and the result output is invalid in that case.
 * The returned value is owned by the caller.
 *
 * @param env The JSI environment.
 * @param func The function value to call.
 * @param thisArg The this value; pass the undefined value for a plain call.
 * @param args The argument array; may be NULL when argc is 0.
 * @param argc The argument count.
 * @param result Returns the return value of the call.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if func is not a function;
 *     returns {@link jsi_pending_exception} if the call threw.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_call_function(jsi_env env, jsi_value func, jsi_value thisArg, const jsi_value* args,
    size_t argc, jsi_value* result);

/**
 * @brief Constructs a JavaScript object by calling a constructor with the new semantics.
 *
 * A JavaScript exception thrown by the constructor is reported as
 * {@link jsi_pending_exception} and the result output is invalid in that case.
 * The returned value is owned by the caller.
 *
 * @param env The JSI environment.
 * @param constructor The constructor function.
 * @param args The argument array; may be NULL when argc is 0.
 * @param argc The argument count.
 * @param result Returns the constructed object.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if constructor is not a constructor or an argument is NULL;
 *     returns {@link jsi_pending_exception} if the constructor threw.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_call_constructor(jsi_env env, jsi_value constructor, const jsi_value* args,
    size_t argc, jsi_value* result);

/**
 * @brief Marks the given value as the pending exception of the environment.
 *
 * The JavaScript caller observes the exception through try/catch. While an
 * exception is pending, other API functions return {@link jsi_pending_exception}.
 *
 * @param env The JSI environment.
 * @param error The value to throw; an Error value is the conventional choice.
 * @return Returns {@link jsi_ok} if the exception was set.
 *     Returns {@link jsi_invalid_arg} if env or error is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_throw(jsi_env env, jsi_value error);

/**
 * @brief Creates and marks an Error with the given code and message as the pending exception.
 *
 * This is the convenient combination of {@link jsi_create_error_with_code} and
 * {@link jsi_throw}; the JavaScript side observes error.code and error.message.
 *
 * @param env The JSI environment.
 * @param code The error code carried by the error, following the 201/401/801 convention.
 * @param message The error message; NULL creates the error without a message.
 * @return Returns {@link jsi_ok} if the exception was set.
 *     Returns {@link jsi_invalid_arg} if env is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_throw_error(jsi_env env, uint32_t code, const char* message);

/**
 * @brief Checks whether the environment has a pending exception.
 *
 * Check this after calls that can throw before issuing further calls.
 *
 * @param env The JSI environment.
 * @param result Returns true if an exception is pending.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_is_exception_pending(jsi_env env, bool* result);

/**
 * @brief Retrieves and clears the pending exception.
 *
 * Inspecting or swallowing the exception is the caller's responsibility; the
 * environment returns to the non-pending state. The returned value is owned by
 * the caller. When no exception is pending, the result is undefined and the
 * status is {@link jsi_ok}.
 *
 * @param env The JSI environment.
 * @param result Returns the pending exception, or undefined if none is pending.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_and_clear_last_exception(jsi_env env, jsi_value* result);

/**
 * @brief Increments the reference count of a value.
 *
 * Use this to keep a value alive across calls, for example when storing it in a
 * module structure. Pair every acquire with {@link jsi_release_value}. Calling
 * this function on a borrowed handle passed to a callback or module
 * registration function converts the borrow into an owned reference.
 *
 * @param env The JSI environment.
 * @param value The value to keep alive.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_acquire_value(jsi_env env, jsi_value value);

/**
 * @brief Decrements the reference count of a value.
 *
 * Once the count reaches zero the value may be reclaimed and the handle must
 * not be used again. Double release and use after release are undefined
 * behavior guarded by tests. All values must be released before the engine is
 * destroyed. Borrowed handles passed to callbacks and module registration
 * functions must not be released directly; acquire them first when they need
 * to outlive the call.
 *
 * @param env The JSI environment.
 * @param value The value to release.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if an argument is NULL or value is a
 *     borrowed handle.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_release_value(jsi_env env, jsi_value value);

/**
 * @brief Parses a JSON text into a JavaScript value.
 *
 * This is a frequent capability of the light module ecosystem. It follows the
 * JSON grammar only; no code is evaluated. A syntax error sets a pending
 * SyntaxError.
 *
 * @param env The JSI environment.
 * @param text The UTF-8 JSON text.
 * @param result Returns the parsed value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if text is NULL or an argument is NULL;
 *     returns {@link jsi_pending_exception} if the text is malformed JSON.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_json_parse(jsi_env env, const char* text, jsi_value* result);

/**
 * @brief Serializes a JavaScript value to a JSON string following the JSON.stringify semantics.
 *
 * The output is compact, without indentation. Values that cannot be serialized,
 * including cyclic structures, yield undefined without throwing. Extract the
 * bytes of the result with {@link jsi_get_value_string_utf8}.
 *
 * @param env The JSI environment.
 * @param value The value to serialize.
 * @param result Returns the JSON string value, or undefined if the value cannot be serialized.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_json_stringify(jsi_env env, jsi_value value, jsi_value* result);

/**
 * @brief Creates an ArrayBuffer of the given byte length.
 *
 * The byte length must be at least 1. When requested, the underlying data
 * pointer is returned for direct writes that are visible to the JavaScript
 * side; the pointer stays valid for the value lifetime and must not be freed
 * natively.
 *
 * @param env The JSI environment.
 * @param byteLength The number of bytes, at least 1.
 * @param data Returns the underlying data pointer; NULL skips the pointer output.
 * @param result Returns the created ArrayBuffer value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if byteLength is 0 or beyond the limit, or env/result is NULL;
 *     returns {@link jsi_no_memory} if the allocation failed.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_create_array_buffer(jsi_env env, size_t byteLength, void** data, jsi_value* result);

/**
 * @brief Obtains the underlying data pointer and byte length of an ArrayBuffer.
 *
 * The pointer is valid for the value lifetime; out-of-bounds access is the
 * caller's responsibility.
 *
 * @param env The JSI environment.
 * @param arrayBuffer The ArrayBuffer value.
 * @param data Returns the underlying data pointer.
 * @param byteLength Returns the byte length.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if arrayBuffer is not an ArrayBuffer or an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_array_buffer_info(jsi_env env, jsi_value arrayBuffer, void** data,
    size_t* byteLength);

/**
 * @brief Creates a TypedArray of the given element type and element count.
 *
 * The element count must be at least 1; the byte size is the element width
 * multiplied by the count, so mind the memory budget on lite devices.
 *
 * @param env The JSI environment.
 * @param type The element type.
 * @param length The number of elements, at least 1.
 * @param result Returns the created TypedArray value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if type is invalid, length is 0, or env/result is NULL;
 *     returns {@link jsi_no_memory} if the allocation failed.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_create_typed_array(jsi_env env, jsi_typedarraytype type, size_t length, jsi_value* result);

/**
 * @brief Creates a TypedArray view over an existing ArrayBuffer.
 *
 * The view starts at byteOffset bytes from the start of arrayBuffer and spans
 * length elements. The offset and length must stay within the ArrayBuffer byte
 * length. The returned TypedArray keeps the ArrayBuffer alive.
 *
 * @param env The JSI environment.
 * @param type The element type.
 * @param arrayBuffer The backing ArrayBuffer value.
 * @param byteOffset The start offset in bytes within arrayBuffer.
 * @param length The number of elements, at least 1.
 * @param result Returns the created TypedArray value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if type is invalid, arrayBuffer is not an ArrayBuffer,
 *     length is 0, the range exceeds arrayBuffer, or env/result is NULL;
 *     returns {@link jsi_no_memory} if the allocation failed.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_create_typed_array_on_buffer(jsi_env env, jsi_typedarraytype type,
    jsi_value arrayBuffer, size_t byteOffset, size_t length, jsi_value* result);

/**
 * @brief Obtains the element type, element count and data pointer of a TypedArray.
 *
 * The element width follows the reported type, from 1 byte for jsi_int8_array
 * to 8 bytes for jsi_float64_array. The pointer is valid for the value lifetime.
 *
 * @param env The JSI environment.
 * @param typedArray The TypedArray value.
 * @param type Returns the element type.
 * @param length Returns the number of elements.
 * @param data Returns the pointer to the first byte.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if typedArray is not a TypedArray or an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_typed_array_info(jsi_env env, jsi_value typedArray, jsi_typedarraytype* type,
    size_t* length, uint8_t** data);

/**
 * @brief Wraps a native pointer into an external JavaScript value.
 *
 * External values carry handle semantics only and do not participate in
 * JavaScript operations. The finalizer runs when the value is reclaimed; do not
 * perform complex JavaScript operations inside the finalizer.
 *
 * @param env The JSI environment.
 * @param data The native pointer to wrap; must not be NULL.
 * @param finalize The finalizer invoked on reclamation; NULL skips the notification.
 * @param hint The hint pointer passed to the finalizer; may be NULL.
 * @param result Returns the created external value.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if data is NULL or an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_create_external(jsi_env env, void* data, jsi_finalize finalize, void* hint,
    jsi_value* result);

/**
 * @brief Reads back the native pointer wrapped by an external value.
 *
 * @param env The JSI environment.
 * @param value The external value.
 * @param result Returns the wrapped native pointer.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if value is not an external value or an argument is NULL.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_external(jsi_env env, jsi_value value, void** result);

/**
 * @brief Obtains the heap statistics of the JavaScript engine.
 *
 * @param env The JSI environment.
 * @param stats Returns the heap statistics.
 * @return Returns {@link jsi_ok} if the operation succeeded;
 *     returns {@link jsi_invalid_arg} if env or stats is NULL;
 *     returns {@link jsi_generic_failure} if heap statistics are not supported by the engine.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_get_heap_stats(jsi_env env, jsi_heap_stats* stats);

/**
 * @brief Registers a dynamic native module.
 *
 * The module name must match the JavaScript require name, including the .so
 * suffix, and must not be empty, contain a path separator, or lack the .so
 * suffix. A duplicate name is rejected. The registration function is invoked
 * lazily on the first require to construct the exports object; a failing or
 * throwing registration function marks the load as failed and no partially
 * registered module is left behind.
 *
 * @param module The module description.
 * @return Returns {@link jsi_ok} if the module was registered;
 *     returns {@link jsi_invalid_arg} if module is NULL, name is NULL, name is
 *     empty, contains a path separator, or does not end with .so.
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
JSI_EXTERN jsi_status jsi_module_register(const jsi_module* module);

/**
 * @brief Declares a dynamic native module and registers it when the library is loaded.
 *
 * Use this macro exactly once per native module .c or .cpp file. It defines
 * static module data and a constructor that calls {@link jsi_module_register}
 * when the library is dlopened, so no heap allocation happens at registration time.
 *
 * @param modname The module name matching the JavaScript require name, including the .so suffix.
 * @param regfunc The registration function with the signature
 *     jsi_status (*)(jsi_env env, jsi_value exports).
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */
#define JSI_MODULE(modname, regfunc)                                                     \
    static jsi_status regfunc(jsi_env env, jsi_value exports);                           \
    static jsi_module _jsi_module_##regfunc = {(modname), (regfunc)};                    \
    __attribute__((constructor)) static void _jsi_module_ctor_##regfunc(void)           \
    {                                                                                    \
        (void)jsi_module_register(&_jsi_module_##regfunc);                               \
    }

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* ARKUI_JSI_JSI_H */

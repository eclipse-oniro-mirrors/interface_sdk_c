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
 * @file jsi_types.h
 *
 * @brief Provides the JSI API type definitions.
 *
 * Provides the JSI C API type definitions for light JS applications.
 * @library libjsi.so
 * @kit ArkTS
 * @syscap SystemCapability.ArkUI.ArkUI.Jsi
 * @since 26.1.0
 */

#ifndef ARKUI_JSI_JSI_TYPES_H
#define ARKUI_JSI_JSI_TYPES_H

#include <stddef.h>  // NOLINT(modernize-deprecated-headers)
#include <stdint.h>  // NOLINT(modernize-deprecated-headers)
#include <stdbool.h> // NOLINT(modernize-deprecated-headers)

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Represents a JSI environment bound to the JS thread of a light JS application.
 *
 * All JSI C API functions must be called on the JS thread only.
 *
 * @since 26.1.0
 */
typedef struct jsi_env__* jsi_env;

/**
 * @brief Represents an opaque handle to a JavaScript value.
 *
 * The handle is owned by the caller once returned from the API and must be
 * released with {@link jsi_release_value} or kept alive with {@link jsi_acquire_value}.
 *
 * @since 26.1.0
 */
typedef struct jsi_value__* jsi_value;

/**
 * @brief Indicates the status code returned by every JSI C API function.
 *
 * The status is engine independent; a pending exception is reported as
 * {@link jsi_pending_exception} instead of an engine specific error.
 *
 * @since 26.1.0
 */
typedef enum jsi_status {
    /** Operation completed successfully. */
    jsi_ok = 0,
    /** An argument is NULL, of the wrong type, out of range or malformed. */
    jsi_invalid_arg = 1,
    /** A pending exception is already set on the environment and the call was not executed. */
    jsi_pending_exception = 2,
    /** A memory allocation failed and no partially constructed value was produced. */
    jsi_no_memory = 3,
    /** An uncategorized failure, such as a dynamic module load failure. */
    jsi_generic_failure = 4,
} jsi_status;

/**
 * @brief Indicates the JavaScript value type reported by {@link jsi_typeof}.
 *
 * The enumeration refines the ECMAScript typeof semantics: null is reported
 * separately and external is used for values created by {@link jsi_create_external}.
 *
 * @since 26.1.0
 */
typedef enum jsi_valuetype {
    /** The undefined value. */
    jsi_undefined = 0,
    /** The null value. */
    jsi_null = 1,
    /** A boolean value. */
    jsi_boolean = 2,
    /** A number value. */
    jsi_number = 3,
    /** A string value. */
    jsi_string = 4,
    /** An object (including arrays). */
    jsi_object = 5,
    /** A function value. */
    jsi_function = 6,
    /** An external value created by {@link jsi_create_external}. */
    jsi_external = 7,
} jsi_valuetype;

/**
 * @brief Indicates the element type of a TypedArray.
 *
 * @since 26.1.0
 */
typedef enum jsi_typedarraytype {
    /** An Int8Array. */
    jsi_int8_array = 0,
    /** A Uint8Array. */
    jsi_uint8_array = 1,
    /** A Uint8ClampedArray. */
    jsi_uint8clamped_array = 2,
    /** An Int16Array. */
    jsi_int16_array = 3,
    /** A Uint16Array. */
    jsi_uint16_array = 4,
    /** An Int32Array. */
    jsi_int32_array = 5,
    /** A Uint32Array. */
    jsi_uint32_array = 6,
    /** A Float32Array. */
    jsi_float32_array = 7,
    /** A Float64Array. */
    jsi_float64_array = 8,
} jsi_typedarraytype;

/**
 * @brief Indicates the built-in error type created by {@link jsi_create_error}.
 *
 * @since 26.1.0
 */
typedef enum jsi_errortype {
    /** A common Error. */
    jsi_error_common = 0,
    /** An EvalError. */
    jsi_error_eval = 1,
    /** A RangeError. */
    jsi_error_range = 2,
    /** A ReferenceError. */
    jsi_error_reference = 3,
    /** A SyntaxError. */
    jsi_error_syntax = 4,
    /** A TypeError. */
    jsi_error_type = 5,
    /** A URIError. */
    jsi_error_uri = 6,
} jsi_errortype;

/**
 * @brief Declares the callback implemented in C and exposed to JavaScript
 * through {@link jsi_create_function}.
 *
 * The callback is invoked on the JS thread with the expanded argument list:
 * the argument array, the argument count, the this value and the data pointer
 * passed at creation time. The returned value becomes the return value of the
 * JavaScript call; to signal an error, call {@link jsi_throw_error} (or
 * {@link jsi_throw}) and return the undefined value. The env, args and thisArg
 * handles are borrowed and must not be released by the callback. Ownership of
 * the returned handle is transferred to the JS engine; a NULL return value is
 * treated as undefined.
 *
 * @param env The JSI environment the callback runs in.
 * @param args The argument array, of length argc. May be NULL when argc is 0.
 * @param argc The argument count.
 * @param thisArg The this value of the JavaScript call.
 * @param data The data pointer passed to {@link jsi_create_function}. May be NULL.
 * @return The JavaScript return value; ownership is transferred to the engine.
 * @since 26.1.0
 */
typedef jsi_value (*jsi_callback)(jsi_env env, const jsi_value* args, size_t argc,
    jsi_value thisArg, void* data);

/**
 * @brief Declares the finalizer invoked when an external value created by
 * {@link jsi_create_external} is reclaimed.
 *
 * Do not perform complex JavaScript operations inside the finalizer because it
 * runs in a reclamation context.
 *
 * @param env The JSI environment the external value belongs to.
 * @param data The native pointer wrapped by the external value.
 * @param hint The hint pointer passed to {@link jsi_create_external}. May be NULL.
 * @since 26.1.0
 */
typedef void (*jsi_finalize)(jsi_env env, void* data, void* hint);

/**
 * @brief Describes a property to be defined by {@link jsi_define_property}.
 *
 * Only fields whose corresponding is_xxx_defined flag is true are applied.
 * A data property and an accessor property must not be mixed in one descriptor.
 * The value handle is borrowed and must remain valid for the duration of the call.
 *
 * @since 26.1.0
 */
typedef struct jsi_property_descriptor {
    /** True when value is applied as a data property value. */
    bool is_value_defined;
    /** True when writable is applied to the property. */
    bool is_writable_defined;
    /** True when getter is applied as the property getter. */
    bool is_get_defined;
    /** True when setter is applied as the property setter. */
    bool is_set_defined;
    /** True when enumerable is applied to the property. */
    bool is_enumerable_defined;
    /** True when configurable is applied to the property. */
    bool is_configurable_defined;
    /** Whether the data property is writable. */
    bool writable;
    /** Whether the property is enumerable. */
    bool enumerable;
    /** Whether the property is configurable. */
    bool configurable;
    /** The data property value; borrowed and used when is_value_defined is true. */
    jsi_value value;
    /** The native getter callback; used when is_get_defined is true. */
    jsi_callback getter;
    /** The data pointer passed to the getter callback. May be NULL. */
    void* getter_data;
    /** The native setter callback; used when is_set_defined is true. */
    jsi_callback setter;
    /** The data pointer passed to the setter callback. May be NULL. */
    void* setter_data;
} jsi_property_descriptor;

/**
 * @brief Declares the engine heap statistics returned by {@link jsi_get_heap_stats}.
 *
 * @since 26.1.0
 */
typedef struct jsi_heap_stats {
    /** Total heap size in bytes. */
    size_t total_bytes;
    /** Currently allocated bytes. */
    size_t allocated_bytes;
    /** Peak allocated bytes. */
    size_t peak_allocated_bytes;
} jsi_heap_stats;

/**
 * @brief Describes a dynamic native module registered through {@link jsi_module_register}.
 *
 * The name must match the require name used by the JavaScript side, including
 * the .so suffix (for example "libentry.so"). The registration function is
 * invoked lazily on the first require to construct the exports object; env and
 * exports are borrowed for the duration of the call and must not be released
 * by the registration function.
 *
 * @since 26.1.0
 */
typedef struct jsi_module {
    /** Module name matching the JavaScript require name, including the .so suffix. */
    const char* name;
    /** Registration function invoked on the first require to fill in the exports object. */
    jsi_status (*register_func)(jsi_env env, jsi_value exports);
} jsi_module;

#ifdef __cplusplus
}
#endif

#endif /* ARKUI_JSI_JSI_TYPES_H */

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
 * @file oh_types.h
 * @brief Defines platform type aliases for OpenHarmony C APIs.
 * @syscap SystemCapability.Kernel.Core.Lite
 * @include <Kernel/runtime_lite/oh_types.h>
 * @library NA
 * @kit KernelEnhanceKit
 * @since 26.0.1
 *
 * New code should use standard C99 types from <stdint.h> and <stdbool.h>
 * directly (for example int32_t instead of int32, bool instead of boolean).
 * Every alias declared below is deprecated for that reason.
 */

#ifndef OH_TYPES_H
#define OH_TYPES_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Alias of the C99 type int8_t.
 * @since 26.0.1
 * @deprecated since 26.0.1. Use int8_t from <stdint.h> instead.
 */
typedef int8_t int8;
/**
 * @brief Alias of the C99 type int16_t.
 * @since 26.0.1
 * @deprecated since 26.0.1. Use int16_t from <stdint.h> instead.
 */
typedef int16_t int16;
/**
 * @brief Alias of the C99 type int32_t.
 * @since 26.0.1
 * @deprecated since 26.0.1. Use int32_t from <stdint.h> instead.
 */
typedef int32_t int32;
/**
 * @brief Alias of the C99 type int64_t.
 * @since 26.0.1
 * @deprecated since 26.0.1. Use int64_t from <stdint.h> instead.
 */
typedef int64_t int64;
/**
 * @brief Alias of the C99 type uint8_t.
 * @since 26.0.1
 * @deprecated since 26.0.1. Use uint8_t from <stdint.h> instead.
 */
typedef uint8_t uint8;
/**
 * @brief Alias of the C99 type uint16_t.
 * @since 26.0.1
 * @deprecated since 26.0.1. Use uint16_t from <stdint.h> instead.
 */
typedef uint16_t uint16;
/**
 * @brief Alias of the C99 type uint32_t.
 * @since 26.0.1
 * @deprecated since 26.0.1. Use uint32_t from <stdint.h> instead.
 */
typedef uint32_t uint32;
/**
 * @brief Alias of the C99 type uint64_t.
 * @since 26.0.1
 * @deprecated since 26.0.1. Use uint64_t from <stdint.h> instead.
 */
typedef uint64_t uint64;
/**
 * @brief Alias of the C99 type bool.
 * @since 26.0.1
 * @deprecated since 26.0.1. Use bool from <stdbool.h> instead.
 */
typedef bool boolean;

#ifdef __cplusplus
}
#endif

#endif /* OH_TYPES_H */

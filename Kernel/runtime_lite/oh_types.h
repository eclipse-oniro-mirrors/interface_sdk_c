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
 * @since 6.0
 * @deprecated New code should use standard C99 types from <stdint.h> and <stdbool.h> directly
 *             (e.g., int32_t instead of int32, bool instead of boolean).
 */

#ifndef OH_TYPES_H
#define OH_TYPES_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/** @deprecated Use int8_t from <stdint.h> */
typedef int8_t int8;
/** @deprecated Use int16_t from <stdint.h> */
typedef int16_t int16;
/** @deprecated Use int32_t from <stdint.h> */
typedef int32_t int32;
/** @deprecated Use int64_t from <stdint.h> */
typedef int64_t int64;
/** @deprecated Use uint8_t from <stdint.h> */
typedef uint8_t uint8;
/** @deprecated Use uint16_t from <stdint.h> */
typedef uint16_t uint16;
/** @deprecated Use uint32_t from <stdint.h> */
typedef uint32_t uint32;
/** @deprecated Use uint64_t from <stdint.h> */
typedef uint64_t uint64;
/** @deprecated Use bool from <stdbool.h> */
typedef bool boolean;

#ifdef __cplusplus
}
#endif

#endif /* OH_TYPES_H */

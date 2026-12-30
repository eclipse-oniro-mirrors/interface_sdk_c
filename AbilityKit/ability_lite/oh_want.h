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
 * @file oh_want.h
 * @brief Declares the Want object C API for ability invocation.
 * @syscap SystemCapability.Ability.AbilityRuntime.Lite
 * @since 26.1.0
 */

#ifndef OH_WANT_H
#define OH_WANT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ABILITY_BASE_ERROR_CODE_NO_ERROR = 0,
    ABILITY_BASE_ERROR_CODE_PARAM_INVALID = 401,
} AbilityBase_ErrorCode;

typedef struct AbilityBase_Element {
    char *bundleName;
    char *moduleName;
    char *abilityName;
} AbilityBase_Element;

typedef struct AbilityBase_Want AbilityBase_Want;

/**
 * Creates a Want. Lite copies the names and routes by bundle and ability only.
 * @since 26.1.0
 */
AbilityBase_Want* OH_AbilityBase_CreateWant(AbilityBase_Element element);

/**
 * Releases a Want. A null handle returns 401.
 * @since 26.1.0
 */
AbilityBase_ErrorCode OH_AbilityBase_DestroyWant(AbilityBase_Want* want);

/**
 * Replaces the target. An empty element can be filled before starting.
 * @since 26.1.0
 */
AbilityBase_ErrorCode OH_AbilityBase_SetWantElement(AbilityBase_Want* want, AbilityBase_Element element);

/**
 * Copies a parameter. Lite startup requires nonempty keys and values totaling at most 249 bytes per pair.
 * @since 26.1.0
 */
AbilityBase_ErrorCode OH_AbilityBase_SetWantCharParam(AbilityBase_Want* want, const char* key, const char* value);

#ifdef __cplusplus
}
#endif

#endif /* OH_WANT_H */

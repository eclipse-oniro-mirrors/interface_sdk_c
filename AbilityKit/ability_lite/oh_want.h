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
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @since 6.0
 */

#ifndef OH_WANT_H
#define OH_WANT_H

#include "oh_ability.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Creates a new Want object.
 *
 * @return Pointer to the newly created Want object; NULL on failure.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @since 6.0
 */
OH_Want *OH_Want_New(void);

/**
 * @brief Destroys a Want object and frees its resources.
 *
 * @param want Pointer to the Want object to destroy.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @since 6.0
 */
void OH_Want_Delete(OH_Want *want);

/**
 * @brief Sets the element (bundle name + ability name) on a Want.
 *
 * @param want Pointer to the Want object.
 * @param bundleName Bundle name of the target ability.
 * @param abilityName Class name of the target ability.
 * @return {@link OH_ABILITY_ERR_OK} on success, {@link OH_ABILITY_ERR_INVALID_PARAM} for NULL arguments,
 *         or {@link OH_ABILITY_ERR_INTERNAL} if the element cannot be stored.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @since 6.0
 */
OH_AbilityErrCode OH_Want_SetElement(OH_Want *want, const char *bundleName, const char *abilityName);

/**
 * @brief Sets a string parameter on a Want.
 *
 * @param want Pointer to the Want object.
 * @param key Nonempty parameter key.
 * @param value Nonempty value. Key and value together may contain at most 249 bytes, excluding terminators.
 * @return {@link OH_ABILITY_ERR_OK} on success, {@link OH_ABILITY_ERR_INVALID_PARAM} for NULL arguments
 *         or invalid lengths, or {@link OH_ABILITY_ERR_INTERNAL} if the parameter cannot be stored.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @since 6.0
 */
OH_AbilityErrCode OH_Want_SetParam(OH_Want *want, const char *key, const char *value);

/**
 * @brief Clears all parameters and element info from a Want.
 *
 * @param want Pointer to the Want object.
 * @return {@link OH_ABILITY_ERR_OK} on success, or {@link OH_ABILITY_ERR_INVALID_PARAM} for a NULL Want.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @since 6.0
 */
OH_AbilityErrCode OH_Want_Clear(OH_Want *want);

/**
 * @brief Serializes the Want element as #Want;device=...;bundle=...;ability=...;end.
 *
 * String parameters are not included. Element values are not escaped; avoid semicolons in them.
 * @param want Pointer to the Want object.
 * @param uri Output set only on success. Release the string with {@link OH_Want_FreeUri}.
 * @return {@link OH_ABILITY_ERR_OK} on success, {@link OH_ABILITY_ERR_INVALID_PARAM} for NULL arguments,
 *         {@link OH_ABILITY_ERR_NOT_SUPPORTED} on builds without Want URI support (including LiteOS-M),
 *         or {@link OH_ABILITY_ERR_INTERNAL} if serialization fails.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @since 6.0
 */
OH_AbilityErrCode OH_Want_ToUri(const OH_Want *want, char **uri);

/**
 * @brief Frees a URI string previously allocated by OH_Want_ToUri.
 *
 * @param uri The URI string to free, or NULL.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @since 6.0
 */
void OH_Want_FreeUri(char *uri);

/**
 * @brief Replaces a Want with the element described by a Lite Want URI.
 *
 * On builds with URI support, parsing clears the previous contents before validating the URI.
 * @param want Pointer to the Want object to populate.
 * @param uri URI in the format produced by {@link OH_Want_ToUri}.
 * @return {@link OH_ABILITY_ERR_OK} on success, {@link OH_ABILITY_ERR_INVALID_PARAM} for NULL arguments,
 *         {@link OH_ABILITY_ERR_NOT_SUPPORTED} on builds without Want URI support (including LiteOS-M),
 *         or {@link OH_ABILITY_ERR_INTERNAL} if the URI cannot be parsed or copied.
 * @syscap SystemCapability.Ability.AbilityRuntime.Core
 * @since 6.0
 */
OH_AbilityErrCode OH_Want_ParseUri(OH_Want *want, const char *uri);

#ifdef __cplusplus
}
#endif

#endif /* OH_WANT_H */

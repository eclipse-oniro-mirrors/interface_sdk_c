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
 * @file oh_ui_radio.h
 * @brief Defines the C API for the radio button widget.
 *
 * A radio button provides mutually exclusive selection within a named group.
 * Radio buttons sharing the same group name and attached to the same view
 * tree are exclusive: selecting one deselects the others in that group.
 *
 * @syscap SystemCapability.ArkUI.ArkUI.Lite
 * @include <arkui/oh_ui_radio.h>
 * @library libohui_lite.so
 * @kit ArkUI
 * @since 26.0.1
 */

#ifndef OH_UI_RADIO_H
#define OH_UI_RADIO_H

#include "oh_ui_view.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Callback for radio button state changes caused by user interaction.
 *
 * Programmatic changes via {@link OH_UI_Radio_SetChecked} do NOT trigger
 * this callback (consistent with D's EditText_SetText / Toggle_SetState).
 *
 * @param radio [in] Handle of the radio button whose state changed.
 * @param checked [in] True if the radio is now checked, false otherwise.
 * @since 26.0.1
 */
typedef void (*OH_UI_OnRadioChangeCallback)(OH_UI_ViewHandle* radio, boolean checked);

/**
 * @brief Creates a radio button view.
 *
 * @return Pointer to the created handle, or NULL on failure.
 *     Free with {@link OH_UI_View_Delete}.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_Radio_Create(void);

/**
 * @brief Sets the group name of a radio button.
 *
 * Radio buttons with the same group name in the same view tree are
 * mutually exclusive. The groupName pointer is borrowed by the
 * framework for the duration of the call; the caller may free or reuse
 * the buffer after this function returns.
 *
 * @param radio [in] Handle from {@link OH_UI_Radio_Create}.
 * @param groupName [in] Null-terminated group name string.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the group is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if radio is not a radio button
 *         or groupName is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Radio_SetGroup(OH_UI_ViewHandle* radio, const char* groupName);

/**
 * @brief Sets the checked state of a radio button.
 *
 * When set to true, other radio buttons in the same group are deselected.
 * This is a programmatic change and does NOT trigger the
 * {@link OH_UI_OnRadioChangeCallback}.
 *
 * @param radio [in] Handle from {@link OH_UI_Radio_Create}.
 * @param checked [in] True to check, false to uncheck.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the state is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if radio is not a radio button.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Radio_SetChecked(OH_UI_ViewHandle* radio, boolean checked);

/**
 * @brief Gets the checked state of a radio button.
 *
 * @param radio [in] Handle from {@link OH_UI_Radio_Create}.
 * @param checked [out] Receives the checked state.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the state is retrieved.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if radio is not a radio button or checked is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Radio_IsChecked(OH_UI_ViewHandle* radio, boolean* checked);

/**
 * @brief Registers a callback for radio button state changes.
 *
 * Only user-interaction-driven changes trigger the callback; programmatic
 * {@link OH_UI_Radio_SetChecked} does not. Re-registering replaces the
 * prior callback. Pass NULL to unbind.
 *
 * @param radio [in] Handle from {@link OH_UI_Radio_Create}.
 * @param cb [in] The callback function, or NULL to unbind.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is registered or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if radio is not a radio button.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if listener allocation fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Radio_SetOnChangeListener(OH_UI_ViewHandle* radio, OH_UI_OnRadioChangeCallback cb);

#ifdef __cplusplus
}
#endif

#endif /* OH_UI_RADIO_H */

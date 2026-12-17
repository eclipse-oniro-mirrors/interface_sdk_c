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
 * @file oh_ui_digital_clock.h
 * @brief Defines the C API for the digital clock widget.
 *
 * A digital clock displays the system time in 12-hour or 24-hour format,
 * with or without seconds. The clock reads the system time on creation
 * and refreshes every second (in NORMAL mode) via an internal animator.
 * There is no SetTime API &mdash; the time source is the system clock.
 *
 * @syscap SystemCapability.ArkUI.ArkUI.Lite
 * @include <arkui/oh_ui_digital_clock.h>
 * @library libohui_lite.so
 * @kit ArkUI
 * @since 26.0.1
 */

#ifndef OH_UI_DIGITAL_CLOCK_H
#define OH_UI_DIGITAL_CLOCK_H

#include "oh_ui_view.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Digital clock display mode.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief 12-hour format, no seconds.
     * @since 26.0.1
     */
    OH_UI_CLOCK_DISPLAY_12_HOUR_NO_SECONDS = 0,
    /**
     * @brief 24-hour format, no seconds.
     * @since 26.0.1
     */
    OH_UI_CLOCK_DISPLAY_24_HOUR_NO_SECONDS = 1,
    /**
     * @brief 12-hour format with seconds.
     * @since 26.0.1
     */
    OH_UI_CLOCK_DISPLAY_12_HOUR = 2,
    /**
     * @brief 24-hour format with seconds.
     * @since 26.0.1
     */
    OH_UI_CLOCK_DISPLAY_24_HOUR = 3,
} OH_UI_ClockDisplayMode;

/**
 * @brief Creates a digital clock view.
 *
 * The clock initializes from the current system time and starts a
 * per-second refresh animator. The animator is stopped automatically when
 * the clock is deleted.
 *
 * @return Pointer to the created handle, or NULL on failure.
 *     Free with {@link OH_UI_View_Delete}.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_DigitalClock_Create(void);

/**
 * @brief Sets the display mode (12/24 hour, with/without seconds).
 *
 * @param clock [in] Handle from {@link OH_UI_DigitalClock_Create}.
 * @param mode [in] The display mode.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the display mode is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the clock or mode is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_DigitalClock_SetDisplayMode(OH_UI_ViewHandle* clock, OH_UI_ClockDisplayMode mode);

/**
 * @brief Sets the font of the digital clock.
 *
 * @param clock [in] Handle from {@link OH_UI_DigitalClock_Create}.
 * @param fontName [in] Non-NULL font name registered via {@link OH_UI_Font_RegisterFont}.
 * @param fontSize [in] Font size in pixels (1..255).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the font is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the clock, fontName or fontSize is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_DigitalClock_SetFont(OH_UI_ViewHandle* clock, const char* fontName, int32 fontSize);

/**
 * @brief Sets the text color of the digital clock.
 *
 * @param clock [in] Handle from {@link OH_UI_DigitalClock_Create}.
 * @param color [in] Text color in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if clock is not a digital clock.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_DigitalClock_SetColor(OH_UI_ViewHandle* clock, uint32 color);

#ifdef __cplusplus
}
#endif

#endif /* OH_UI_DIGITAL_CLOCK_H */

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
 * @file oh_ui_analog_clock.h
 * @brief Defines the C API for the analog clock widget.
 *
 * An analog clock displays time with hour, minute, and second hands on a
 * clock face. Each hand can be drawn either as an image or as a line.
 * Clock hands are internal parts of the clock, not independent views.
 *
 * @syscap SystemCapability.ArkUI.ArkUI.Lite
 * @include <arkui/oh_ui_analog_clock.h>
 * @library libohui_lite.so
 * @kit ArkUI
 * @since 26.0.1
 */

#ifndef OH_UI_ANALOG_CLOCK_H
#define OH_UI_ANALOG_CLOCK_H

#include "oh_ui_view.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Clock hand type.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Hour hand.
     * @since 26.0.1
     */
    OH_UI_CLOCK_HAND_HOUR = 0,
    /**
     * @brief Minute hand.
     * @since 26.0.1
     */
    OH_UI_CLOCK_HAND_MINUTE = 1,
    /**
     * @brief Second hand.
     * @since 26.0.1
     */
    OH_UI_CLOCK_HAND_SECOND = 2,
} OH_UI_ClockHandType;

/**
 * @brief Clock working mode.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Always on: drawing not updated (power saving).
     * @since 26.0.1
     */
    OH_UI_CLOCK_MODE_ALWAYS_ON = 0,
    /**
     * @brief Normal: drawing updated every second.
     * @since 26.0.1
     */
    OH_UI_CLOCK_MODE_NORMAL = 1,
} OH_UI_ClockWorkMode;

/**
 * @brief Creates an analog clock view.
 *
 * @return Pointer to the created handle, or NULL on failure.
 *     Free with {@link OH_UI_View_Delete}.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_AnalogClock_Create(void);

/**
 * @brief Sets the image used to draw a clock hand.
 *
 * The image is loaded from path via the image cache (the framework copies
 * the image info; the path buffer is only borrowed for the duration of
 * the call). The requested width and height scale the decoded image without
 * changing its stored pixel buffer or stride; the rotation center is relative
 * to the scaled hand image.
 *
 * @param clock [in] Handle from {@link OH_UI_AnalogClock_Create}.
 * @param handType [in] The hand to configure.
 * @param path [in] Null-terminated image file path.
 * @param posX [in] Hand image start X position, relative to the clock.
 * @param posY [in] Hand image start Y position, relative to the clock.
 * @param width [in] Requested positive image width, fitting in int16.
 * @param height [in] Requested positive image height, fitting in int16.
 * @param centerX [in] Rotation center X.
 * @param centerY [in] Rotation center Y.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the hand image is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the clock, hand type, path, image, or dimensions are invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_AnalogClock_SetHandImage(OH_UI_ViewHandle* clock, OH_UI_ClockHandType handType,
    const char* path, int32 posX, int32 posY,
    int32 width, int32 height, int32 centerX, int32 centerY);

/**
 * @brief Sets a line used to draw a clock hand.
 *
 * @param clock [in] Handle from {@link OH_UI_AnalogClock_Create}.
 * @param handType [in] The hand to configure.
 * @param posX [in] Line endpoint X near the rotation center.
 * @param posY [in] Line endpoint Y near the rotation center.
 * @param centerX [in] Rotation center X.
 * @param centerY [in] Rotation center Y.
 * @param color [in] Line color in ARGB format.
 * @param width [in] Line width when pointing to 12 o'clock.
 * @param height [in] Line length (height) when pointing to 12 o'clock.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the hand line is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the clock, hand type, coordinates, or dimensions are invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_AnalogClock_SetHandLine(OH_UI_ViewHandle* clock, OH_UI_ClockHandType handType,
    int32 posX, int32 posY, int32 centerX, int32 centerY,
    uint32 color, uint32 width, uint32 height);

/**
 * @brief Sets the working mode of the analog clock.
 *
 * In {@link OH_UI_CLOCK_MODE_ALWAYS_ON} the clock drawing is not updated
 * (power saving). In {@link OH_UI_CLOCK_MODE_NORMAL} the clock redraws
 * on time changes.
 *
 * @param clock [in] Handle from {@link OH_UI_AnalogClock_Create}.
 * @param mode [in] The working mode.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the working mode is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the clock or mode is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_AnalogClock_SetWorkMode(OH_UI_ViewHandle* clock, OH_UI_ClockWorkMode mode);

/**
 * @brief Sets the time displayed by the analog clock.
 *
 * @param clock [in] Handle from {@link OH_UI_AnalogClock_Create}.
 * @param hour [in] Hour (0-23).
 * @param minute [in] Minute (0-59).
 * @param second [in] Second (0-59).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the time is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the clock or time values are invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_AnalogClock_SetTime(OH_UI_ViewHandle* clock, uint8 hour, uint8 minute, uint8 second);

#ifdef __cplusplus
}
#endif

#endif /* OH_UI_ANALOG_CLOCK_H */

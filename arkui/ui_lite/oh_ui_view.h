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
 * @file oh_ui_view.h
 * @brief Defines the UI framework C API for OpenHarmony Lite devices.
 *
 * This file provides the complete C API for the ArkUI Lite framework,
 * covering view hierarchy, widgets, layout containers, canvas drawing,
 * and animation. Handles returned by Create own their resources; call the
 * corresponding Delete/Destroy function when no longer needed. Borrowed
 * handles must not be destroyed by the caller.
 *
 * @syscap SystemCapability.ArkUI.ArkUI.Lite
 * @include <arkui/oh_ui_view.h>
 * @library libohui_lite.so
 * @kit ArkUI
 * @since 26.0.1
 */

#ifndef OH_UI_VIEW_H
#define OH_UI_VIEW_H

#include "oh_errno.h"
#include "oh_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ===== Error codes ===== */

/**
 * @brief Error codes for UI operations.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Operation succeeded.
     * @since 26.0.1
     */
    OH_UI_ERR_OK = OH_ERR_OK,
    /**
     * @brief Invalid parameter.
     * @since 26.0.1
     */
    OH_UI_ERR_INVALID_PARAM = OH_ERR_INVALID_PARAM,
    /**
     * @brief Operation is not supported.
     * @since 26.0.1
     */
    OH_UI_ERR_NOT_SUPPORTED = OH_ERR_NOT_SUPPORTED,
    /**
     * @brief Out of memory.
     * @since 26.0.1
     */
    OH_UI_ERR_NO_MEMORY = OH_ERR_NO_MEMORY,
    /**
     * @brief Not initialized.
     * @since 26.0.1
     */
    OH_UI_ERR_INIT = OH_ERR_INIT,
    /**
     * @brief Unknown error.
     * @since 26.0.1
     */
    OH_UI_ERR_UNKNOWN = OH_ERR_UNKNOWN,
} OH_UI_ErrCode;

/* ===== Enumerations ===== */

/**
 * @brief Layout direction for flex layout containers.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Main axis is horizontal; items are laid out left to right.
     * @since 26.0.1
     */
    OH_UI_FLEX_DIRECTION_ROW = 0,
    /**
     * @brief Main axis is vertical; items are laid out top to bottom.
     * @since 26.0.1
     */
    OH_UI_FLEX_DIRECTION_COLUMN = 1,
    /**
     * @brief Main axis is horizontal; items are laid out right to left.
     * @since 26.0.1
     */
    OH_UI_FLEX_DIRECTION_ROW_REVERSE = 2,
    /**
     * @brief Main axis is vertical; items are laid out bottom to top.
     * @since 26.0.1
     */
    OH_UI_FLEX_DIRECTION_COLUMN_REVERSE = 3,
} OH_UI_FlexDirection;

/**
 * @brief Alignment enumeration for layout containers.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Aligned to the top start of the container.
     * @since 26.0.1
     */
    OH_UI_ALIGN_TOP_START = 0,
    /**
     * @brief Aligned to the top center of the container.
     * @since 26.0.1
     */
    OH_UI_ALIGN_TOP_CENTER = 1,
    /**
     * @brief Aligned to the top end of the container.
     * @since 26.0.1
     */
    OH_UI_ALIGN_TOP_END = 2,
    /**
     * @brief Aligned to the center start of the container.
     * @since 26.0.1
     */
    OH_UI_ALIGN_CENTER_START = 3,
    /**
     * @brief Centered in the container.
     * @since 26.0.1
     */
    OH_UI_ALIGN_CENTER = 4,
    /**
     * @brief Aligned to the center end of the container.
     * @since 26.0.1
     */
    OH_UI_ALIGN_CENTER_END = 5,
    /**
     * @brief Aligned to the bottom start of the container.
     * @since 26.0.1
     */
    OH_UI_ALIGN_BOTTOM_START = 6,
    /**
     * @brief Aligned to the bottom center of the container.
     * @since 26.0.1
     */
    OH_UI_ALIGN_BOTTOM_CENTER = 7,
    /**
     * @brief Aligned to the bottom end of the container.
     * @since 26.0.1
     */
    OH_UI_ALIGN_BOTTOM_END = 8,
} OH_UI_Align;

/**
 * @brief Flex wrap mode.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Items are laid out in a single line, overflowing the container.
     * @since 26.0.1
     */
    OH_UI_FLEX_WRAP_NO_WRAP = 0,
    /**
     * @brief Items wrap onto multiple lines when the container is full.
     * @since 26.0.1
     */
    OH_UI_FLEX_WRAP_WRAP = 1,
    /**
     * @brief Items wrap onto multiple lines in reverse order.
     * @since 26.0.1
     */
    OH_UI_FLEX_WRAP_WRAP_REVERSE = 2,
} OH_UI_FlexWrap;

/**
 * @brief Flex alignment on the major axis.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Items are packed toward the start of the main axis.
     * @since 26.0.1
     */
    OH_UI_FLEX_ALIGN_START = 0,
    /**
     * @brief Items are packed toward the center of the main axis.
     * @since 26.0.1
     */
    OH_UI_FLEX_ALIGN_CENTER = 1,
    /**
     * @brief Items are packed toward the end of the main axis.
     * @since 26.0.1
     */
    OH_UI_FLEX_ALIGN_END = 2,
    /**
     * @brief Items are evenly distributed with no space at the ends.
     * @since 26.0.1
     */
    OH_UI_FLEX_ALIGN_SPACE_BETWEEN = 3,
    /**
     * @brief Items are evenly distributed with equal space around them.
     * @since 26.0.1
     */
    OH_UI_FLEX_ALIGN_SPACE_AROUND = 4,
    /**
     * @brief Items are evenly distributed with equal space between them and at the ends.
     * @since 26.0.1
     */
    OH_UI_FLEX_ALIGN_SPACE_EVENLY = 5,
} OH_UI_FlexAlign;

/**
 * @brief Text alignment enumeration.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Text is aligned to the left.
     * @since 26.0.1
     */
    OH_UI_TEXT_ALIGN_LEFT = 0,
    /**
     * @brief Text is centered.
     * @since 26.0.1
     */
    OH_UI_TEXT_ALIGN_CENTER = 1,
    /**
     * @brief Text is aligned to the right.
     * @since 26.0.1
     */
    OH_UI_TEXT_ALIGN_RIGHT = 2,
    /**
     * @brief Text is aligned to the top.
     * @since 26.0.1
     */
    OH_UI_TEXT_ALIGN_TOP = 3,
    /**
     * @brief Text is aligned to the bottom.
     * @since 26.0.1
     */
    OH_UI_TEXT_ALIGN_BOTTOM = 4,
} OH_UI_TextAlign;

/**
 * @brief Text direction enumeration (LTR/RTL).
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Left-to-right text direction.
     * @since 26.0.1
     */
    OH_UI_TEXT_DIRECT_LTR = 0,
    /**
     * @brief Right-to-left text direction.
     * @since 26.0.1
     */
    OH_UI_TEXT_DIRECT_RTL = 1,
    /**
     * @brief Mixed text direction.
     * @since 26.0.1
     */
    OH_UI_TEXT_DIRECT_MIXED = 2,
} OH_UI_TextDirect;

/**
 * @brief Line break mode for text widgets.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Clip the overflow text.
     * @since 26.0.1
     */
    OH_UI_LINE_BREAK_MODE_CLIP = 0,
    /**
     * @brief End the overflow text with an ellipsis.
     * @since 26.0.1
     */
    OH_UI_LINE_BREAK_MODE_ELLIPSIS = 1,
    /**
     * @brief Wrap the text at word boundaries.
     * @since 26.0.1
     */
    OH_UI_LINE_BREAK_MODE_WRAP = 2,
    /**
     * @brief Break the text at any character.
     * @since 26.0.1
     */
    OH_UI_LINE_BREAK_MODE_BREAK = 3,
    /**
     * @brief Adapt line breaks to the container.
     * @since 26.0.1
     */
    OH_UI_LINE_BREAK_MODE_ADAPT = 4,
    /**
     * @brief Stretch the last line of the text.
     * @since 26.0.1
     */
    OH_UI_LINE_BREAK_MODE_STRETCH = 5,
    /**
     * @brief Scroll the overflow text as a marquee.
     * @since 26.0.1
     */
    OH_UI_LINE_BREAK_MODE_MARQUEE = 6,
} OH_UI_LineBreakMode;

/**
 * @brief Image resize mode enumeration.
 *
 * Values 0..3 are stable since 6.0 and MUST NOT be renumbered. The values
 * below (NONE / FILL / SCALE_DOWN) are appended additions; see the native
 * UIImageView::ImageResizeMode for the underlying mapping.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Scale the image to fit inside the view while keeping the aspect ratio.
     * @since 26.0.1
     */
    OH_UI_IMAGE_RESIZE_MODE_CONTAIN = 0,
    /**
     * @brief Scale the image to fill the view while keeping the aspect ratio.
     * @since 26.0.1
     */
    OH_UI_IMAGE_RESIZE_MODE_COVER = 1,
    /**
     * @brief Center the image at its original size without scaling.
     * @since 26.0.1
     */
    OH_UI_IMAGE_RESIZE_MODE_CENTER = 2,
    /**
     * @brief Stretch the image to fill the view, ignoring the aspect ratio.
     * @since 26.0.1
     */
    OH_UI_IMAGE_RESIZE_MODE_STRETCH = 3,
    /**
     * @brief No scaling: image drawn at 1:1 from the view origin.
     * @since 26.0.1
     */
    OH_UI_IMAGE_RESIZE_MODE_NONE = 4,
    /**
     * @brief Scale to fill the view, ignoring aspect ratio.
     * @since 26.0.1
     */
    OH_UI_IMAGE_RESIZE_MODE_FILL = 5,
    /**
     * @brief Scale down to fit; never upscale.
     * @since 26.0.1
     */
    OH_UI_IMAGE_RESIZE_MODE_SCALE_DOWN = 6,
} OH_UI_ImageResizeMode;

/**
 * @brief Text input type for edit text widgets.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Accepts any text input.
     * @since 26.0.1
     */
    OH_UI_INPUT_TYPE_NORMAL = 0,
    /**
     * @brief Accepts numeric input.
     * @since 26.0.1
     */
    OH_UI_INPUT_TYPE_NUMBER = 1,
    /**
     * @brief Accepts password input, displayed masked.
     * @since 26.0.1
     */
    OH_UI_INPUT_TYPE_PASSWORD = 2,
} OH_UI_InputType;

/**
 * @brief Paint style for canvas drawing.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Fill the shape.
     * @since 26.0.1
     */
    OH_UI_PAINT_STYLE_FILL = 0,
    /**
     * @brief Stroke the shape outline.
     * @since 26.0.1
     */
    OH_UI_PAINT_STYLE_STROKE = 1,
    /**
     * @brief Fill and stroke the shape.
     * @since 26.0.1
     */
    OH_UI_PAINT_STYLE_FILL_STROKE = 2,
} OH_UI_PaintStyle;

/**
 * @brief Line cap style for canvas drawing.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Flat line end.
     * @since 26.0.1
     */
    OH_UI_CAP_STYLE_BUTT = 0,
    /**
     * @brief Rounded line end.
     * @since 26.0.1
     */
    OH_UI_CAP_STYLE_ROUND = 1,
    /**
     * @brief Squared line end extending past the endpoint.
     * @since 26.0.1
     */
    OH_UI_CAP_STYLE_SQUARE = 2,
} OH_UI_CapStyle;

/**
 * @brief Line join style for canvas drawing.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Mitered line join.
     * @since 26.0.1
     */
    OH_UI_LINE_JOIN_MITER = 0,
    /**
     * @brief Rounded line join.
     * @since 26.0.1
     */
    OH_UI_LINE_JOIN_ROUND = 1,
    /**
     * @brief Bevelled line join.
     * @since 26.0.1
     */
    OH_UI_LINE_JOIN_BEVEL = 2,
} OH_UI_LineJoin;

/**
 * @brief Swipe direction for swipe view.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Horizontal swipe gesture.
     * @since 26.0.1
     */
    OH_UI_SWIPE_DIRECTION_HORIZONTAL = 0,
    /**
     * @brief Vertical swipe gesture.
     * @since 26.0.1
     */
    OH_UI_SWIPE_DIRECTION_VERTICAL = 1,
} OH_UI_SwipeDirection;

/**
 * @brief Swipe view page alignment mode.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Align the swipe action to the start.
     * @since 26.0.1
     */
    OH_UI_SWIPE_ALIGN_START = 0,
    /**
     * @brief Align the swipe action to the center.
     * @since 26.0.1
     */
    OH_UI_SWIPE_ALIGN_CENTER = 1,
    /**
     * @brief Align the swipe action to the end.
     * @since 26.0.1
     */
    OH_UI_SWIPE_ALIGN_END = 2,
} OH_UI_SwipeAlignMode;

/**
 * @brief Sibling alignment anchor for {@link OH_UI_View_AlignToSibling}.
 *
 * The view is aligned to an edge/center of the referenced sibling. The offset
 * is added to the aligned axis (positive = right/down for left/top anchors,
 * right/down for right/bottom anchors per ui_lite semantics).
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Align the sibling to the left.
     * @since 26.0.1
     */
    OH_UI_SIBLING_ALIGN_LEFT = 0,
    /**
     * @brief Align the sibling to the right.
     * @since 26.0.1
     */
    OH_UI_SIBLING_ALIGN_RIGHT = 1,
    /**
     * @brief Align the sibling to the top.
     * @since 26.0.1
     */
    OH_UI_SIBLING_ALIGN_TOP = 2,
    /**
     * @brief Align the sibling to the bottom.
     * @since 26.0.1
     */
    OH_UI_SIBLING_ALIGN_BOTTOM = 3,
    /**
     * @brief Align the sibling horizontally centered.
     * @since 26.0.1
     */
    OH_UI_SIBLING_ALIGN_HOR_CENTER = 4,
    /**
     * @brief Align the sibling vertically centered.
     * @since 26.0.1
     */
    OH_UI_SIBLING_ALIGN_VER_CENTER = 5,
} OH_UI_SiblingAlign;

/**
 * @brief Sibling layout relation for {@link OH_UI_View_LayoutToSibling}.
 *
 * The view is laid out on the named side of the referenced sibling.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Lay out the sibling to the left.
     * @since 26.0.1
     */
    OH_UI_SIBLING_LAYOUT_LEFT = 0,
    /**
     * @brief Lay out the sibling to the right.
     * @since 26.0.1
     */
    OH_UI_SIBLING_LAYOUT_RIGHT = 1,
    /**
     * @brief Lay out the sibling above.
     * @since 26.0.1
     */
    OH_UI_SIBLING_LAYOUT_TOP = 2,
    /**
     * @brief Lay out the sibling below.
     * @since 26.0.1
     */
    OH_UI_SIBLING_LAYOUT_BOTTOM = 3,
} OH_UI_SiblingLayout;

/**
 * @brief Style key enumeration for {@link OH_UI_View_SetStyleEx} and text setters.
 *
 * Mirrors the ui_lite native style keys. Values are stable and match the
 * native enum order; do NOT renumber.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Background color style.
     * @since 26.0.1
     */
    OH_UI_STYLE_BACKGROUND_COLOR = 0,
    /**
     * @brief Background opacity style.
     * @since 26.0.1
     */
    OH_UI_STYLE_BACKGROUND_OPA = 2,
    /**
     * @brief Border radius style.
     * @since 26.0.1
     */
    OH_UI_STYLE_BORDER_RADIUS = 3,
    /**
     * @brief Border color style.
     * @since 26.0.1
     */
    OH_UI_STYLE_BORDER_COLOR = 4,
    /**
     * @brief Border opacity style.
     * @since 26.0.1
     */
    OH_UI_STYLE_BORDER_OPA = 5,
    /**
     * @brief Border width style.
     * @since 26.0.1
     */
    OH_UI_STYLE_BORDER_WIDTH = 6,
    /**
     * @brief Left padding style.
     * @since 26.0.1
     */
    OH_UI_STYLE_PADDING_LEFT = 7,
    /**
     * @brief Right padding style.
     * @since 26.0.1
     */
    OH_UI_STYLE_PADDING_RIGHT = 8,
    /**
     * @brief Top padding style.
     * @since 26.0.1
     */
    OH_UI_STYLE_PADDING_TOP = 9,
    /**
     * @brief Bottom padding style.
     * @since 26.0.1
     */
    OH_UI_STYLE_PADDING_BOTTOM = 10,
    /**
     * @brief Text color style.
     * @since 26.0.1
     */
    OH_UI_STYLE_TEXT_COLOR = 13,
    /**
     * @brief Text font style.
     * @since 26.0.1
     */
    OH_UI_STYLE_TEXT_FONT = 14,
    /**
     * @brief Line spacing style.
     * @since 26.0.1
     */
    OH_UI_STYLE_LINE_SPACE = 15,
    /**
     * @brief Letter spacing style.
     * @since 26.0.1
     */
    OH_UI_STYLE_LETTER_SPACE = 16,
    /**
     * @brief Line height style.
     * @since 26.0.1
     */
    OH_UI_STYLE_LINE_HEIGHT = 17,
    /**
     * @brief Line color style.
     * @since 26.0.1
     */
    OH_UI_STYLE_LINE_COLOR = 21,
    /**
     * @brief Line width style.
     * @since 26.0.1
     */
    OH_UI_STYLE_LINE_WIDTH = 22,
    /**
     * @brief Line opacity style.
     * @since 26.0.1
     */
    OH_UI_STYLE_LINE_OPA = 23,
    /**
     * @brief Line cap style.
     * @since 26.0.1
     */
    OH_UI_STYLE_LINE_CAP = 24,
} OH_UI_StyleKey;

/**
 * @brief Cap style for progress bar stroke ends (and paint lines).
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief No cap.
     * @since 26.0.1
     */
    OH_UI_CAP_NONE = 0,
    /**
     * @brief Round cap.
     * @since 26.0.1
     */
    OH_UI_CAP_ROUND = 1,
} OH_UI_CapType;

/**
 * @brief Key event state delivered to {@link OH_UI_OnKeyEventListener}.
 *
 * Matches the ui_lite InputDevice state convention: 1 = press, 0 = release.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Key is released.
     * @since 26.0.1
     */
    OH_UI_KEY_STATE_RELEASE = 0,
    /**
     * @brief Key is pressed.
     * @since 26.0.1
     */
    OH_UI_KEY_STATE_PRESS = 1,
} OH_UI_KeyState;

/**
 * @brief Animation easing curve type.
 *
 * Covers the standard easing functions provided by the ui_lite engine.
 * The naming follows the CSS/standard convention.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Linear easing.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_LINEAR = 0,
    /**
     * @brief Ease-in curve with a slow start.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN = 1,
    /**
     * @brief Ease-out curve with a slow end.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_OUT = 2,
    /**
     * @brief Ease-in-out curve with a slow start and end.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_OUT = 3,
    /**
     * @brief Quadratic ease-in curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_QUAD = 4,
    /**
     * @brief Quadratic ease-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_OUT_QUAD = 5,
    /**
     * @brief Quadratic ease-in-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_OUT_QUAD = 6,
    /**
     * @brief Cubic ease-in curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_CUBIC = 7,
    /**
     * @brief Cubic ease-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_OUT_CUBIC = 8,
    /**
     * @brief Cubic ease-in-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_OUT_CUBIC = 9,
    /**
     * @brief Quartic ease-in curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_QUART = 10,
    /**
     * @brief Quartic ease-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_OUT_QUART = 11,
    /**
     * @brief Quartic ease-in-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_OUT_QUART = 12,
    /**
     * @brief Quintic ease-in curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_QUINT = 13,
    /**
     * @brief Quintic ease-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_OUT_QUINT = 14,
    /**
     * @brief Quintic ease-in-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_OUT_QUINT = 15,
    /**
     * @brief Sinusoidal ease-in curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_SINE = 16,
    /**
     * @brief Sinusoidal ease-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_OUT_SINE = 17,
    /**
     * @brief Sinusoidal ease-in-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_OUT_SINE = 18,
    /**
     * @brief Exponential ease-in curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_EXPO = 19,
    /**
     * @brief Exponential ease-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_OUT_EXPO = 20,
    /**
     * @brief Exponential ease-in-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_OUT_EXPO = 21,
    /**
     * @brief Bounce ease-in curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_BOUNCE = 22,
    /**
     * @brief Bounce ease-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_OUT_BOUNCE = 23,
    /**
     * @brief Bounce ease-in-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_OUT_BOUNCE = 24,
    /**
     * @brief Back ease-in curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_BACK = 25,
    /**
     * @brief Back ease-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_OUT_BACK = 26,
    /**
     * @brief Back ease-in-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_OUT_BACK = 27,
    /**
     * @brief Circular ease-in curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_CIRC = 28,
    /**
     * @brief Circular ease-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_OUT_CIRC = 29,
    /**
     * @brief Circular ease-in-out curve.
     * @since 26.0.1
     */
    OH_UI_EASING_CURVE_EASE_IN_OUT_CIRC = 30,
} OH_UI_EasingCurve;

/**
 * @brief Animation state.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Animation is idle.
     * @since 26.0.1
     */
    OH_UI_ANIMATION_STATE_IDLE = 0,
    /**
     * @brief Animation is running.
     * @since 26.0.1
     */
    OH_UI_ANIMATION_STATE_RUNNING = 1,
    /**
     * @brief Animation is paused.
     * @since 26.0.1
     */
    OH_UI_ANIMATION_STATE_PAUSED = 2,
    /**
     * @brief Animation is stopped.
     * @since 26.0.1
     */
    OH_UI_ANIMATION_STATE_STOPPED = 3,
} OH_UI_AnimationState;

/**
 * @brief Dialog button type.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Positive button.
     * @since 26.0.1
     */
    OH_UI_DIALOG_BUTTON_POSITIVE = 0,
    /**
     * @brief Negative button.
     * @since 26.0.1
     */
    OH_UI_DIALOG_BUTTON_NEGATIVE = 1,
    /**
     * @brief Neutral button.
     * @since 26.0.1
     */
    OH_UI_DIALOG_BUTTON_NEUTRAL = 2,
} OH_UI_DialogButtonType;

/* ===== Opaque types ===== */

/**
 * @brief Opaque handle for a UI view instance.
 * @since 26.0.1
 */
typedef struct OH_UI_ViewHandle OH_UI_ViewHandle;

/**
 * @brief Opaque handle for a Paint object used by canvas drawing operations.
 * @since 26.0.1
 */
typedef struct OH_UI_Paint OH_UI_Paint;

/**
 * @brief Opaque handle for an Animator instance.
 * @since 26.0.1
 */
typedef struct OH_UI_Animator OH_UI_Animator;

/* ===== Callback types ===== */

/**
 * @brief Callback for view click events.
 *
 * @param view [in] Handle of the view that was clicked.
 * @since 26.0.1
 */
typedef void (*OH_UI_OnClickCallback)(OH_UI_ViewHandle* view);

/**
 * @brief Callback for value change events (slider, checkbox, toggle, edit text).
 *
 * @param view [in] Handle of the view whose value changed.
 * @since 26.0.1
 */
typedef void (*OH_UI_OnChangeCallback)(OH_UI_ViewHandle* view);

/**
 * @brief Callback for picker selection events.
 *
 * @param view [in] Handle of the picker view.
 * @param index [in] The newly selected item index.
 * @since 26.0.1
 */
typedef void (*OH_UI_OnSelectedCallback)(OH_UI_ViewHandle* view, int32 index);

/**
 * @brief Callback for swipe view page change events.
 *
 * @param view [in] Handle of the swipe view.
 * @param currentPage [in] The current page index after swiping.
 * @since 26.0.1
 */
typedef void (*OH_UI_OnSwipeCallback)(OH_UI_ViewHandle* view, int32 currentPage);

/**
 * @brief Callback for scroll state change events.
 *
 * @param view [in] Handle of the scrollable view.
 * @param state [in] 0=scroll idle, 1=scroll dragging, 2=scroll flinging.
 * @since 26.0.1
 */
typedef void (*OH_UI_OnScrollCallback)(OH_UI_ViewHandle* view, int32 state);

/**
 * @brief Callback for slider value change events.
 *
 * @param view [in] Handle of the slider view.
 * @param value [in] The current slider value.
 * @since 26.0.1
 */
typedef void (*OH_UI_OnSliderCallback)(OH_UI_ViewHandle* view, int32 value);

/**
 * @brief Callback invoked when an animator stops.
 *
 * @param animator [in] Handle of the animator that stopped.
 * @since 26.0.1
 */
typedef void (*OH_UI_AnimatorStopCallback)(OH_UI_Animator* animator);

/**
 * @brief Per-frame callback for custom property animation.
 *
 * Called every frame while the animator is running. Use this to implement
 * custom property animations (position, opacity, color, etc.) on any view.
 *
 * @param animator [in] Handle of the animator.
 * @param view [in] Handle of the target view bound to the animator.
 * @param elapsedMs [in] Elapsed time since the animator started, in milliseconds.
 * @since 26.0.1
 */
typedef void (*OH_UI_AnimatorFrameCallback)(OH_UI_Animator* animator, OH_UI_ViewHandle* view, uint32 elapsedMs);

/**
 * @brief Callback for list adapter to get a view item at the given index.
 *
 * @param index [in] The item index.
 * @param userData [in] User data passed to OH_UI_List_SetAdapter.
 * @return Pointer to the view handle for the item, or NULL on failure.
 * @since 26.0.1
 */
typedef OH_UI_ViewHandle* (*OH_UI_AdapterGetItemCallback)(int32 index, void* userData);

/**
 * @brief Callback for list adapter to get the total item count.
 *
 * @param userData [in] User data passed to OH_UI_List_SetAdapter.
 * @return Total number of items.
 * @since 26.0.1
 */
typedef int32 (*OH_UI_AdapterGetCountCallback)(void* userData);

/**
 * @brief Callback for dialog button click events.
 *
 * @param dialog [in] Handle of the dialog.
 * @param buttonType [in] The button type that was clicked.
 * @since 26.0.1
 */
typedef void (*OH_UI_DialogButtonCallback)(OH_UI_ViewHandle* dialog, OH_UI_DialogButtonType buttonType);

/**
 * @brief Callback for physical key events delivered to the root view.
 *
 * @param view [in] Handle of the focused view at dispatch time (may be the root).
 *     The handle is borrowed for this callback only. Do not retain it, delete it,
 *     or change its view id through this temporary handle.
 * @param keyId [in] Key identifier (Linux evdev KEY_* code, e.g. 28=Enter, 30=A).
 * @param state [in] Key state: 1 = press ({@link OH_UI_KEY_STATE_PRESS}),
 *     0 = release ({@link OH_UI_KEY_STATE_RELEASE}).
 * @since 26.0.1
 */
typedef void (*OH_UI_OnKeyEventListener)(OH_UI_ViewHandle* view, uint16 keyId, uint16 state);

/* ===== View base operations ===== */

/**
 * @brief Creates a view instance.
 *
 * @return Pointer to the created view handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_View_Create(void);

/**
 * @brief Destroys a view instance and releases its resources.
 *
 * @param view [in] Pointer to the view handle to destroy.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the view is destroyed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is NULL, temporary or already being deleted.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_Delete(OH_UI_ViewHandle* view);

/**
 * @brief Sets the position of a view.
 *
 * @param view [in] Pointer to the view handle.
 * @param x [in] Horizontal position offset.
 * @param y [in] Vertical position offset.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the position is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetPosition(OH_UI_ViewHandle* view, int32 x, int32 y);

/**
 * @brief Sets the size of a view.
 *
 * @param view [in] Pointer to the view handle.
 * @param width [in] Width of the view.
 * @param height [in] Height of the view.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the size is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetSize(OH_UI_ViewHandle* view, int32 width, int32 height);

/**
 * @brief Sets the visibility of a view.
 *
 * @param view [in] Pointer to the view handle.
 * @param visible [in] True to make the view visible, false to hide it.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if visibility is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetVisible(OH_UI_ViewHandle* view, boolean visible);

/**
 * @brief Adds a child view to a parent view.
 *
 * @param parent [in] Pointer to the parent view handle.
 * @param child [in] Pointer to the child view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the child is added.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if a handle is invalid, the parent is not
 *         a view group, the child already has a parent, or adding it would create a cycle.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_AddChild(OH_UI_ViewHandle* parent, OH_UI_ViewHandle* child);

/**
 * @brief Removes a child view from a parent view.
 *
 * @param parent [in] Pointer to the parent view handle.
 * @param child [in] Pointer to the child view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the child is removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if a handle is invalid, the parent is not
 *         a view group, or the child does not belong to that parent.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_RemoveChild(OH_UI_ViewHandle* parent, OH_UI_ViewHandle* child);

/**
 * @brief Registers a click callback on a view.
 *
 * @param view [in] Pointer to the view handle.
 * @param callback [in] The click callback function.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is registered or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if registering the callback fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetOnClick(OH_UI_ViewHandle* view, OH_UI_OnClickCallback callback);

/**
 * @brief Sets the background color of a view.
 *
 * @param view [in] Pointer to the view handle.
 * @param color [in] Color value in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the background color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetBackgroundColor(OH_UI_ViewHandle* view, uint32 color);

/**
 * @brief Sets the padding of a view.
 *
 * @param view [in] Pointer to the view handle.
 * @param left [in] Left padding in pixels.
 * @param top [in] Top padding in pixels.
 * @param right [in] Right padding in pixels.
 * @param bottom [in] Bottom padding in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the padding is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetPadding(OH_UI_ViewHandle* view, int32 left, int32 top, int32 right, int32 bottom);

/* ===== Root view operations ===== */

/**
 * @brief Gets the singleton root view instance.
 *
 * @return Pointer to the root view handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_RootView_GetInstance(void);

/**
 * @brief Marks the root view as needing redraw.
 *
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the root view is invalidated.</li>
 *         <li>{@link OH_UI_ERR_INIT} if the root view is unavailable.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_RootView_Invalidate(void);

/* ===== Label operations ===== */

/**
 * @brief Creates a label view.
 *
 * @return Pointer to the created label handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_Label_Create(void);

/**
 * @brief Sets the text content of a label.
 *
 * @param label [in] Pointer to the label view handle.
 * @param text [in] Null-terminated text string.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the label is invalid or text is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_SetText(OH_UI_ViewHandle* label, const char* text);

/**
 * @brief Sets the text color of a label.
 *
 * @param label [in] Pointer to the label view handle.
 * @param color [in] Color value in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the label is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_SetTextColor(OH_UI_ViewHandle* label, uint32 color);

/**
 * @brief Sets the font of a label.
 *
 * @param label [in] Pointer to the label view handle.
 * @param fontName [in] Null-terminated font name string (e.g., "Roboto").
 * @param fontSize [in] Font size in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the font is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the label is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_SetFont(OH_UI_ViewHandle* label, const char* fontName, int32 fontSize);

/**
 * @brief Sets the font size of a label.
 *
 * @param label [in] Pointer to the label view handle.
 * @param fontSize [in] Font size in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the font size is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the label is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_SetFontSize(OH_UI_ViewHandle* label, int32 fontSize);

/**
 * @brief Sets the text alignment of a label.
 *
 * @param label [in] Pointer to the label view handle.
 * @param align [in] The text alignment mode.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the alignment is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the label is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_SetAlign(OH_UI_ViewHandle* label, OH_UI_TextAlign align);

/**
 * @brief Sets the line break mode of a label.
 *
 * @param label [in] Pointer to the label view handle.
 * @param mode [in] The line break mode.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the line break mode is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the label is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_SetLineBreakMode(OH_UI_ViewHandle* label, OH_UI_LineBreakMode mode);

/**
 * @brief Gets the text content of a label.
 *
 * The text is truncated if needed and NUL-terminated when the buffer is valid.
 *
 * @param label [in] Pointer to the label view handle.
 * @param text [out] Output buffer to receive the text.
 * @param size [in] Size of the output buffer in bytes.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text is copied.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the label or buffer is invalid,
 *         size is zero, or copying fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_GetText(OH_UI_ViewHandle* label, char* text, uint32 size);

/**
 * @brief Gets the rendered width of the label text.
 *
 * @param label [in] Pointer to the label view handle.
 * @param width [out] Output pointer to receive the text width in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the width is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the label or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_GetTextWidth(OH_UI_ViewHandle* label, int32* width);

/**
 * @brief Gets the rendered height of the label text.
 *
 * @param label [in] Pointer to the label view handle.
 * @param height [out] Output pointer to receive the text height in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the height is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the label or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_GetTextHeight(OH_UI_ViewHandle* label, int32* height);

/**
 * @brief Sets the vertical alignment of a label.
 *
 * @param label [in] Pointer to the label view handle.
 * @param align [in] The vertical text alignment mode.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the vertical alignment is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the label is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_SetVerticalAlign(OH_UI_ViewHandle* label, OH_UI_TextAlign align);

/**
 * @brief Sets the text direction (LTR/RTL) of a label.
 *
 * @param label [in] Pointer to the label view handle.
 * @param direct [in] The text direction.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text direction is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the label or direction is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_SetDirect(OH_UI_ViewHandle* label, OH_UI_TextDirect direct);

/**
 * @brief Sets the marquee scroll speed of a label.
 *
 * Only effective when line break mode is OH_UI_LINE_BREAK_MODE_MARQUEE.
 *
 * @param label [in] Pointer to the label view handle.
 * @param speed [in] Scroll speed in pixels per frame.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the speed is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the label is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_SetRollSpeed(OH_UI_ViewHandle* label, uint16 speed);

/* ===== Button operations ===== */

/**
 * @brief Creates a button view.
 *
 * @return Pointer to the created button handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_Button_Create(void);

/**
 * @brief Sets the text content of a button.
 *
 * @param button [in] Pointer to the button view handle.
 * @param text [in] Null-terminated text string.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the button is invalid or text is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Button_SetText(OH_UI_ViewHandle* button, const char* text);

/**
 * @brief Disables a button (makes it non-interactive and visually dimmed).
 *
 * @param button [in] Pointer to the button view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the button is disabled.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the button is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Button_Disable(OH_UI_ViewHandle* button);

/**
 * @brief Enables a button (restores interactivity).
 *
 * @param button [in] Pointer to the button view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the button is enabled.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the button is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Button_Enable(OH_UI_ViewHandle* button);

/**
 * @brief Sets the images for an image-based button.
 *
 * When set, the button displays images instead of text.
 *
 * @param button [in] Pointer to the button view handle.
 * @param defaultPath [in] Null-terminated path for the default (released) state image.
 * @param triggeredPath [in] Null-terminated path for the triggered (pressed) state image.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the image paths are set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the button is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Button_SetImageSrc(OH_UI_ViewHandle* button, const char* defaultPath, const char* triggeredPath);

/* ===== Image operations ===== */

/**
 * @brief Creates an image view.
 *
 * @return Pointer to the created image handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_Image_Create(void);

/**
 * @brief Sets the image source path.
 *
 * @param image [in] Pointer to the image view handle.
 * @param path [in] Null-terminated file path string of the image resource.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the source is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the image is invalid or path is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Image_SetSource(OH_UI_ViewHandle* image, const char* path);

/**
 * @brief Sets the resize mode of an image view.
 *
 * @param image [in] Pointer to the image view handle.
 * @param mode [in] The resize mode.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the resize mode is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the image is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Image_SetResizeMode(OH_UI_ViewHandle* image, OH_UI_ImageResizeMode mode);

/**
 * @brief Enables or disables auto-sizing to match the image dimensions.
 *
 * When enabled, the image view automatically resizes to fit the source image.
 *
 * @param image [in] Pointer to the image view handle.
 * @param autoEnable [in] True to enable auto-sizing, false to disable.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if auto-sizing is configured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the image is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Image_SetAutoEnable(OH_UI_ViewHandle* image, boolean autoEnable);

/* ===== TextureMapper operations ===== */

/**
 * @brief Creates a texture mapper view for scale/rotate animations.
 *
 * The mapper starts with no texture; supply one via
 * {@link OH_UI_TextureMapper_SetSource} (declared in oh_ui_core_ext.h) after
 * creation. The Create(void) signature is preserved for source compatibility.
 *
 * @return Pointer to the created texture mapper handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_TextureMapper_Create(void);

/**
 * @brief Sets the scale factor of a texture mapper (animation end state).
 *
 * @param mapper [in] Pointer to the texture mapper view handle.
 * @param scaleX [in] Horizontal scale factor (1.0 = original).
 * @param scaleY [in] Reserved; this implementation only applies scaleX.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the end scale is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the mapper is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TextureMapper_SetScale(OH_UI_ViewHandle* mapper, float scaleX, float scaleY);

/**
 * @brief Sets the start scale factor for a texture mapper animation.
 *
 * @param mapper [in] Pointer to the texture mapper view handle.
 * @param scaleX [in] Horizontal start scale factor.
 * @param scaleY [in] Reserved; this implementation only applies scaleX.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the start scale is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the mapper is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TextureMapper_SetScaleStart(OH_UI_ViewHandle* mapper, float scaleX, float scaleY);

/**
 * @brief Sets the rotation angle of a texture mapper (animation end state).
 *
 * @param mapper [in] Pointer to the texture mapper view handle.
 * @param angle [in] Rotation angle in degrees.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the end angle is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the mapper is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TextureMapper_SetRotate(OH_UI_ViewHandle* mapper, float angle);

/**
 * @brief Sets the start rotation angle for a texture mapper animation.
 *
 * @param mapper [in] Pointer to the texture mapper view handle.
 * @param angle [in] Start rotation angle in degrees.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the start angle is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the mapper is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TextureMapper_SetRotateStart(OH_UI_ViewHandle* mapper, float angle);

/**
 * @brief Sets the animation duration for a texture mapper.
 *
 * @param mapper [in] Pointer to the texture mapper view handle.
 * @param durationMs [in] Duration in milliseconds.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the duration is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the mapper is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TextureMapper_SetDurationTime(OH_UI_ViewHandle* mapper, uint32 durationMs);

/**
 * @brief Sets the animation delay for a texture mapper.
 *
 * @param mapper [in] Pointer to the texture mapper view handle.
 * @param delayMs [in] Delay before animation starts, in milliseconds.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the delay is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the mapper is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TextureMapper_SetDelayTime(OH_UI_ViewHandle* mapper, uint32 delayMs);

/**
 * @brief Sets the pivot point for scale/rotate transformations.
 *
 * @param mapper [in] Pointer to the texture mapper view handle.
 * @param pivotX [in] Horizontal pivot position (0.0-1.0 of view width).
 * @param pivotY [in] Vertical pivot position (0.0-1.0 of view height).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the pivot is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the mapper is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TextureMapper_SetPivot(OH_UI_ViewHandle* mapper, float pivotX, float pivotY);

/**
 * @brief Sets the easing curve for a texture mapper animation.
 *
 * @param mapper [in] Pointer to the texture mapper view handle.
 * @param curve [in] The easing curve type.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the easing curve is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the mapper is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TextureMapper_SetEasingCurve(OH_UI_ViewHandle* mapper, OH_UI_EasingCurve curve);

/**
 * @brief Starts the texture mapper animation.
 *
 * @param mapper [in] Pointer to the texture mapper view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the animation is started.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the mapper is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TextureMapper_Start(OH_UI_ViewHandle* mapper);

/**
 * @brief Cancels the running texture mapper animation.
 *
 * @param mapper [in] Pointer to the texture mapper view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the animation is cancelled.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the mapper is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TextureMapper_Cancel(OH_UI_ViewHandle* mapper);

/**
 * @brief Resets the texture mapper to its initial state.
 *
 * @param mapper [in] Pointer to the texture mapper view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the mapper is reset.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the mapper is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TextureMapper_Reset(OH_UI_ViewHandle* mapper);

/* ===== List operations ===== */

/**
 * @brief Creates a list view.
 *
 * @return Pointer to the created list handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_List_Create(void);

/**
 * @brief Sets the scroll direction of a list.
 *
 * Reverse directions map to their non-reverse equivalents.
 *
 * @param list [in] Pointer to the list view handle.
 * @param direction [in] The scroll direction.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the direction is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the list or direction is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_SetDirection(OH_UI_ViewHandle* list, OH_UI_FlexDirection direction);

/**
 * @brief Adds a child item view to a list.
 *
 * @param list [in] Pointer to the list view handle.
 * @param item [in] Pointer to the item view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the item is added.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if a handle is invalid or an adapter is bound.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_AddItem(OH_UI_ViewHandle* list, OH_UI_ViewHandle* item);

/**
 * @brief Sets the adapter for dynamic list content.
 *
 * The adapter provides items on demand via callbacks instead of pre-populating
 * all children. Once set, the static AddItem interface is disabled for this list.
 *
 * @param list [in] Pointer to the list view handle.
 * @param getItem [in] Callback to get a view item at the given index.
 * @param getCount [in] Callback to get the total item count.
 * @param userData [in] User data passed to the callbacks.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the adapter is bound.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the list or callbacks are invalid,
 *         an adapter is already bound, or adapter state cannot be allocated.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_SetAdapter(OH_UI_ViewHandle* list,
    OH_UI_AdapterGetItemCallback getItem, OH_UI_AdapterGetCountCallback getCount, void* userData);

/**
 * @brief Scrolls the list to the item at the given index.
 *
 * @param list [in] Pointer to the list view handle.
 * @param index [in] Target item index.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if scrolling is requested.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the list is invalid or index is outside 0..65535.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_ScrollTo(OH_UI_ViewHandle* list, int32 index);

/**
 * @brief Scrolls the list by a relative offset.
 *
 * Only the offset on the list's current scroll axis is used.
 *
 * @param list [in] Pointer to the list view handle.
 * @param offsetX [in] Horizontal scroll offset in pixels.
 * @param offsetY [in] Vertical scroll offset in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if scrolling is requested.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the list is invalid or the selected
 *         offset is outside signed 16-bit range.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_ScrollBy(OH_UI_ViewHandle* list, int32 offsetX, int32 offsetY);

/**
 * @brief Sets whether the list loops when reaching the end.
 *
 * @param list [in] Pointer to the list view handle.
 * @param loop [in] True to enable looping, false to disable.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if looping is configured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the list is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_SetLoopState(OH_UI_ViewHandle* list, boolean loop);

/**
 * @brief Sets the selected item position in a list.
 *
 * @param list [in] Pointer to the list view handle.
 * @param position [in] The selected item index.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the selected position is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the list is invalid or position is outside 0..65535.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_SetSelectPosition(OH_UI_ViewHandle* list, int32 position);

/**
 * @brief Removes all items from a list.
 *
 * Do not call this on an adapter-bound list; use OH_UI_View_Delete instead.
 *
 * @param list [in] Pointer to the list view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the items are removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the list is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_RemoveAll(OH_UI_ViewHandle* list);

/**
 * @brief Registers a callback for list scroll state changes.
 *
 * @param list [in] Pointer to the list view handle.
 * @param callback [in] The scroll state change callback.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the listener is configured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the list is invalid or listener
 *         state cannot be allocated.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_SetScrollStateListener(OH_UI_ViewHandle* list, OH_UI_OnScrollCallback callback);

/**
 * @brief Refreshes the list content (re-queries the adapter or re-lays out children).
 *
 * @param list [in] Pointer to the list view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the list is refreshed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the list is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_RefreshList(OH_UI_ViewHandle* list);

/**
 * @brief Enables or disables auto-alignment after scrolling.
 *
 * @param list [in] Pointer to the list view handle.
 * @param enable [in] True to enable auto-alignment.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if auto-alignment is configured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the list is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_EnableAutoAlign(OH_UI_ViewHandle* list, boolean enable);

/**
 * @brief Sets the auto-alignment animation duration.
 *
 * @param list [in] Pointer to the list view handle.
 * @param timeMs [in] Duration in milliseconds.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the duration is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the list is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_SetAutoAlignTime(OH_UI_ViewHandle* list, uint16 timeMs);

/**
 * @brief Sets the visibility of the horizontal scroll bar.
 *
 * @param list [in] Pointer to the list view handle.
 * @param visible [in] True to show the horizontal scroll bar.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if horizontal scroll bar visibility is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the list is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_SetXScrollBarVisible(OH_UI_ViewHandle* list, boolean visible);

/**
 * @brief Sets the visibility of the vertical scroll bar.
 *
 * @param list [in] Pointer to the list view handle.
 * @param visible [in] True to show the vertical scroll bar.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if vertical scroll bar visibility is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the list is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_SetYScrollBarVisible(OH_UI_ViewHandle* list, boolean visible);

/* ===== FlexLayout operations ===== */

/**
 * @brief Creates a flex layout container.
 *
 * @return Pointer to the created flex layout handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_FlexLayout_Create(void);

/**
 * @brief Sets the direction of a flex layout container.
 *
 * @param layout [in] Pointer to the flex layout view handle.
 * @param direction [in] The flex direction.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the direction is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the layout is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_FlexLayout_SetDirection(OH_UI_ViewHandle* layout, OH_UI_FlexDirection direction);

/**
 * @brief Sets the alignment of children on the cross axis.
 *
 * @param layout [in] Pointer to the flex layout view handle.
 * @param align [in] The alignment mode.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if alignment is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the layout or alignment is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_FlexLayout_SetAlign(OH_UI_ViewHandle* layout, OH_UI_Align align);

/**
 * @brief Sets the alignment of children on the main axis.
 *
 * @param layout [in] Pointer to the flex layout view handle.
 * @param align [in] The flex alignment mode.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if main-axis alignment is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the layout is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_FlexLayout_SetMajorAxisAlign(OH_UI_ViewHandle* layout, OH_UI_FlexAlign align);

/**
 * @brief Sets the alignment of children on the secondary (cross) axis.
 *
 * @param layout [in] Pointer to the flex layout view handle.
 * @param align [in] The flex alignment mode.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if cross-axis alignment is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the layout is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_FlexLayout_SetSecondaryAxisAlign(OH_UI_ViewHandle* layout, OH_UI_FlexAlign align);

/**
 * @brief Sets the wrap mode of a flex layout container.
 *
 * Wrap-reverse maps to ordinary wrap on this backend.
 *
 * @param layout [in] Pointer to the flex layout view handle.
 * @param wrap [in] The flex wrap mode.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if wrap mode is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the layout is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_FlexLayout_SetFlexWrap(OH_UI_ViewHandle* layout, OH_UI_FlexWrap wrap);

/* ===== GridLayout operations ===== */

/**
 * @brief Creates a grid layout container.
 *
 * @return Pointer to the created grid layout handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_GridLayout_Create(void);

/**
 * @brief Sets the number of rows in a grid layout.
 *
 * @param layout [in] Pointer to the grid layout view handle.
 * @param rows [in] Number of rows.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the row count is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the layout is invalid or rows is outside 1..65535.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_GridLayout_SetRows(OH_UI_ViewHandle* layout, int32 rows);

/**
 * @brief Sets the number of columns in a grid layout.
 *
 * @param layout [in] Pointer to the grid layout view handle.
 * @param cols [in] Number of columns.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the column count is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the layout is invalid or cols is outside 1..65535.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_GridLayout_SetCols(OH_UI_ViewHandle* layout, int32 cols);

/* ===== Canvas and Paint operations ===== */

/**
 * @brief Creates a canvas view for custom 2D drawing.
 *
 * @return Pointer to the created canvas handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_Canvas_Create(void);

/* -- Paint operations -- */

/**
 * @brief Creates a Paint object for canvas drawing.
 *
 * @return Pointer to the created paint, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_Paint* OH_UI_Paint_Create(void);

/**
 * @brief Destroys a Paint object and releases its resources.
 *
 * @param paint [in] Pointer to the paint to destroy.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the paint is destroyed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if paint is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Paint_Delete(OH_UI_Paint* paint);

/**
 * @brief Sets the stroke color of a paint.
 *
 * @param paint [in] Pointer to the paint.
 * @param color [in] Color value in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the stroke color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if paint is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Paint_SetColor(OH_UI_Paint* paint, uint32 color);

/**
 * @brief Sets the fill color of a paint.
 *
 * @param paint [in] Pointer to the paint.
 * @param color [in] Color value in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the fill color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if paint is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Paint_SetFillColor(OH_UI_Paint* paint, uint32 color);

/**
 * @brief Sets the stroke width of a paint.
 *
 * @param paint [in] Pointer to the paint.
 * @param width [in] Stroke width in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the stroke width is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if paint is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Paint_SetStrokeWidth(OH_UI_Paint* paint, float width);

/**
 * @brief Sets the paint style (fill, stroke, or both).
 *
 * @param paint [in] Pointer to the paint.
 * @param style [in] The paint style.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the style is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if paint is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Paint_SetStyle(OH_UI_Paint* paint, OH_UI_PaintStyle style);

/**
 * @brief Sets the line cap style of a paint.
 *
 * @param paint [in] Pointer to the paint.
 * @param cap [in] The line cap style.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the line-cap feature is enabled and cap is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if paint is NULL or cap is invalid
 *         when the line-cap feature is enabled.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if line caps are disabled in the product.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Paint_SetCapStyle(OH_UI_Paint* paint, OH_UI_CapStyle cap);

/**
 * @brief Sets the line join style of a paint.
 *
 * @param paint [in] Pointer to the paint.
 * @param lineJoin [in] The line join style.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the line-join feature is enabled and join is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if paint is NULL or lineJoin is invalid
 *         when the line-join feature is enabled.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if line joins are disabled in the product.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Paint_SetLineJoin(OH_UI_Paint* paint, OH_UI_LineJoin lineJoin);

/**
 * @brief Sets the opacity of a paint.
 *
 * @param paint [in] Pointer to the paint.
 * @param opacity [in] Opacity value (0 = fully transparent, 255 = fully opaque).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if opacity is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if paint is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Paint_SetOpacity(OH_UI_Paint* paint, uint8 opacity);

/* -- Canvas draw operations -- */

/**
 * @brief Draws a line on the canvas.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @param paint [in] Pointer to the paint for styling.
 * @param x1 [in] Start point X coordinate.
 * @param y1 [in] Start point Y coordinate.
 * @param x2 [in] End point X coordinate.
 * @param y2 [in] End point Y coordinate.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the line is drawn.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas or paint is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_DrawLine(OH_UI_ViewHandle* canvas, OH_UI_Paint* paint,
    int32 x1, int32 y1, int32 x2, int32 y2);

/**
 * @brief Draws a rectangle on the canvas.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @param paint [in] Pointer to the paint for styling.
 * @param x [in] Left edge X coordinate.
 * @param y [in] Top edge Y coordinate.
 * @param width [in] Width of the rectangle.
 * @param height [in] Height of the rectangle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the rectangle is drawn.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas or paint is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_DrawRect(OH_UI_ViewHandle* canvas, OH_UI_Paint* paint,
    int32 x, int32 y, int32 width, int32 height);

/**
 * @brief Draws a circle on the canvas.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @param paint [in] Pointer to the paint for styling.
 * @param cx [in] Center X coordinate.
 * @param cy [in] Center Y coordinate.
 * @param radius [in] Radius of the circle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the circle is drawn.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas or paint is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_DrawCircle(OH_UI_ViewHandle* canvas, OH_UI_Paint* paint,
    int32 cx, int32 cy, int32 radius);

/**
 * @brief Draws an arc on the canvas.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @param paint [in] Pointer to the paint for styling.
 * @param cx [in] Center X coordinate.
 * @param cy [in] Center Y coordinate.
 * @param radius [in] Radius of the arc.
 * @param startAngle [in] Start angle in degrees (3 o'clock = 0).
 * @param endAngle [in] End angle in degrees.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the arc is drawn.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas or paint is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_DrawArc(OH_UI_ViewHandle* canvas, OH_UI_Paint* paint,
    int32 cx, int32 cy, int32 radius, float startAngle, float endAngle);

/**
 * @brief Draws a sector (pie slice) on the canvas.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @param paint [in] Pointer to the paint for styling.
 * @param cx [in] Center X coordinate.
 * @param cy [in] Center Y coordinate.
 * @param radius [in] Radius of the sector.
 * @param startAngle [in] Start angle in degrees.
 * @param endAngle [in] End angle in degrees.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the sector is drawn.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas or paint is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_DrawSector(OH_UI_ViewHandle* canvas, OH_UI_Paint* paint,
    int32 cx, int32 cy, int32 radius, float startAngle, float endAngle);

/**
 * @brief Draws a cubic Bezier curve on the canvas.
 *
 * On this backend the initial point is the current path position; x1 and y1
 * are ignored. The second and third points provide the control points.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @param paint [in] Pointer to the paint for styling.
 * @param x1 [in] X coordinate of the first control point.
 * @param y1 [in] Y coordinate of the first control point.
 * @param x2 [in] X coordinate of the second control point.
 * @param y2 [in] Y coordinate of the second control point.
 * @param x3 [in] X coordinate of the third control point.
 * @param y3 [in] Y coordinate of the third control point.
 * @param x4 [in] X coordinate of the end point.
 * @param y4 [in] Y coordinate of the end point.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the curve is drawn.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas or paint is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_DrawCurve(OH_UI_ViewHandle* canvas, OH_UI_Paint* paint,
    int32 x1, int32 y1, int32 x2, int32 y2, int32 x3, int32 y3, int32 x4, int32 y4);

/**
 * @brief Draws text on the canvas.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @param paint [in] Pointer to the paint for styling.
 * @param text [in] Null-terminated text string.
 * @param x [in] X coordinate of the text origin.
 * @param y [in] Y coordinate of the text baseline.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text is drawn.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas, paint or text is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_DrawLabel(OH_UI_ViewHandle* canvas, OH_UI_Paint* paint,
    const char* text, int32 x, int32 y);

/**
 * @brief Draws text on the canvas with a maximum width constraint.
 *
 * The native canvas receives maxWidth as an unsigned 16-bit value.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @param paint [in] Pointer to the paint for styling.
 * @param text [in] Null-terminated text string.
 * @param x [in] X coordinate of the text origin.
 * @param y [in] Y coordinate of the text baseline.
 * @param maxWidth [in] Maximum width in pixels (0 = no limit).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text is drawn.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas, paint or text is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_DrawLabelWithWidth(OH_UI_ViewHandle* canvas, OH_UI_Paint* paint,
    const char* text, int32 x, int32 y, int32 maxWidth);

/**
 * @brief Draws an image on the canvas.
 *
 * This operation is not implemented on the current backend.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @param paint [in] Pointer to the paint for styling.
 * @param path [in] Null-terminated file path of the image resource.
 * @param x [in] X coordinate of the image top-left corner.
 * @param y [in] Y coordinate of the image top-left corner.
 * @return {@link OH_UI_ERR_NOT_SUPPORTED} on this backend, regardless of arguments.
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_DrawImage(OH_UI_ViewHandle* canvas, OH_UI_Paint* paint,
    const char* path, int32 x, int32 y);

/* -- Canvas path operations -- */

/**
 * @brief Begins a new path on the canvas.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if a path is begun.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_BeginPath(OH_UI_ViewHandle* canvas);

/**
 * @brief Moves the current path position to the specified point.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @param x [in] X coordinate.
 * @param y [in] Y coordinate.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the path position is moved.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_MoveTo(OH_UI_ViewHandle* canvas, int32 x, int32 y);

/**
 * @brief Adds a line segment from the current position to the specified point.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @param x [in] End point X coordinate.
 * @param y [in] End point Y coordinate.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the segment is added.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_LineTo(OH_UI_ViewHandle* canvas, int32 x, int32 y);

/**
 * @brief Adds an arc to the path, connecting with a line to the arc start.
 *
 * On this backend x1 and y1 specify the center; x2 and y2 are ignored.
 * The native path adds a full circle with the given radius.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @param x1 [in] X coordinate of the arc center.
 * @param y1 [in] Y coordinate of the arc center.
 * @param x2 [in] Ignored on this backend; reserved for API compatibility.
 * @param y2 [in] Ignored on this backend; reserved for API compatibility.
 * @param radius [in] Radius of the arc.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the arc is added.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_ArcTo(OH_UI_ViewHandle* canvas, int32 x1, int32 y1, int32 x2, int32 y2, float radius);

/**
 * @brief Closes the current path by drawing a line to the path start.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the path is closed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_ClosePath(OH_UI_ViewHandle* canvas);

/**
 * @brief Strokes or fills the current path using the specified paint.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @param paint [in] Pointer to the paint for styling.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the path is drawn.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas or paint is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_DrawPath(OH_UI_ViewHandle* canvas, OH_UI_Paint* paint);

/* -- Canvas other operations -- */

/**
 * @brief Clears the entire canvas.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the canvas is cleared.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_Clear(OH_UI_ViewHandle* canvas);

/**
 * @brief Fills the current path with the fill color from the paint.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @param paint [in] Pointer to the paint for fill color.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the path is filled.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas or paint is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_FillPath(OH_UI_ViewHandle* canvas, OH_UI_Paint* paint);

/**
 * @brief Saves the current canvas state (transform, clip, etc.).
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the canvas state is saved.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_Save(OH_UI_ViewHandle* canvas);

/**
 * @brief Restores the most recently saved canvas state.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the canvas state is restored.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_Restore(OH_UI_ViewHandle* canvas);

/**
 * @brief Measures the width of text as it would be drawn on the canvas.
 *
 * Text is measured with the framework default font; the paint only provides
 * style information and does not affect the measured width.
 *
 * @param canvas [in] Pointer to the canvas view handle.
 * @param paint [in] Pointer to the paint; validated but not used for the
 *     measurement.
 * @param text [in] Null-terminated text string to measure.
 * @param width [out] Output pointer to receive the measured width in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the width is measured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the canvas, paint, text or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Canvas_MeasureText(OH_UI_ViewHandle* canvas, OH_UI_Paint* paint,
    const char* text, float* width);

/* ===== Animator operations ===== */

/**
 * @brief Creates an animator instance.
 *
 * @return Pointer to the created animator, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_Animator* OH_UI_Animator_Create(void);

/**
 * @brief Destroys an animator instance and releases its resources.
 *
 * @param animator [in] Pointer to the animator to destroy.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the animator is destroyed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if animator is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Animator_Delete(OH_UI_Animator* animator);

/**
 * @brief Binds the animator to a target view.
 *
 * @param animator [in] Pointer to the animator.
 * @param view [in] Pointer to the target view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the target is bound.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the animator or view is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating the bound animator fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Animator_SetTarget(OH_UI_Animator* animator, OH_UI_ViewHandle* view);

/**
 * @brief Starts the animator.
 *
 * @param animator [in] Pointer to the animator.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the animator is started.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the animator is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Animator_Start(OH_UI_Animator* animator);

/**
 * @brief Stops the animator.
 *
 * @param animator [in] Pointer to the animator.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the animator is stopped.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the animator is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Animator_Stop(OH_UI_Animator* animator);

/**
 * @brief Pauses the running animator.
 *
 * @param animator [in] Pointer to the animator.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the animator is paused.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the animator is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Animator_Pause(OH_UI_Animator* animator);

/**
 * @brief Resumes a paused animator.
 *
 * @param animator [in] Pointer to the animator.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the animator is resumed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the animator is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Animator_Resume(OH_UI_Animator* animator);

/**
 * @brief Sets the duration of the animator.
 *
 * @param animator [in] Pointer to the animator.
 * @param durationMs [in] Duration in milliseconds.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the duration is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the animator is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Animator_SetDuration(OH_UI_Animator* animator, uint32 durationMs);

/**
 * @brief Sets whether the animator repeats.
 *
 * @param animator [in] Pointer to the animator.
 * @param repeat [in] True to repeat, false to play once.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the repeat mode is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the animator is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Animator_SetRepeat(OH_UI_Animator* animator, boolean repeat);

/**
 * @brief Requests an easing curve for the generic animator.
 *
 * @param animator [in] Pointer to the animator.
 * @param curve [in] The easing curve type.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} for valid arguments; frame callbacks report elapsed time.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the animator or curve is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Animator_SetEasingCurve(OH_UI_Animator* animator, OH_UI_EasingCurve curve);

/**
 * @brief Gets the current state of the animator.
 *
 * @param animator [in] Pointer to the animator.
 * @param state [out] Output pointer to receive the animation state.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the state is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the animator or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Animator_GetState(OH_UI_Animator* animator, OH_UI_AnimationState* state);

/**
 * @brief Gets the total duration of the animator.
 *
 * @param animator [in] Pointer to the animator.
 * @param timeMs [out] Output pointer to receive the duration in milliseconds.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the duration is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the animator or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Animator_GetTime(OH_UI_Animator* animator, uint32* timeMs);

/**
 * @brief Registers a callback invoked when the animator stops.
 *
 * @param animator [in] Pointer to the animator.
 * @param callback [in] The stop callback function.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is set or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the animator is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Animator_SetStopCallback(OH_UI_Animator* animator, OH_UI_AnimatorStopCallback callback);

/**
 * @brief Registers a per-frame callback for custom property animation.
 *
 * Called every frame while the animator is running. Use this to implement
 * custom animations (position, opacity, color transitions, etc.) on any view.
 *
 * @param animator [in] Pointer to the animator.
 * @param callback [in] The per-frame callback function, or NULL to remove.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is set or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the animator is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating callback or animator state fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Animator_SetFrameCallback(OH_UI_Animator* animator, OH_UI_AnimatorFrameCallback callback);

/* ===== Picker operations ===== */

/**
 * @brief Creates a picker view.
 *
 * @return Pointer to the created picker handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_Picker_Create(void);

/**
 * @brief Sets the text item list of a picker.
 *
 * @param picker [in] Pointer to the picker view handle.
 * @param items [in] Array of null-terminated item strings.
 * @param count [in] Number of items in the array.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the copied item strings are installed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the picker, items or count is invalid, or copying an item fails.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating the item array or a string fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Picker_SetItems(OH_UI_ViewHandle* picker, const char* items[], uint32 count);

/**
 * @brief Sets the numeric range of a picker.
 *
 * @param picker [in] Pointer to the picker view handle.
 * @param start [in] Start value of the range.
 * @param end [in] End value of the range.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the numeric range is passed to the picker.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Picker_SetRange(OH_UI_ViewHandle* picker, int32 start, int32 end);

/**
 * @brief Sets the selected item index of a picker.
 *
 * @param picker [in] Pointer to the picker view handle.
 * @param index [in] The selected item index.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the selection is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Picker_SetSelected(OH_UI_ViewHandle* picker, int32 index);

/**
 * @brief Gets the selected item index of a picker.
 *
 * @param picker [in] Pointer to the picker view handle.
 * @param index [out] Output pointer to receive the selected index.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the selection is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the picker or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Picker_GetSelected(OH_UI_ViewHandle* picker, int32* index);

/**
 * @brief Sets the text color of a picker (highlight/selected item color).
 *
 * @param picker [in] Pointer to the picker view handle.
 * @param color [in] Color value in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the selected-item color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Picker_SetTextColor(OH_UI_ViewHandle* picker, uint32 color);

/**
 * @brief Sets the background (unselected) text color of a picker.
 *
 * @param picker [in] Pointer to the picker view handle.
 * @param color [in] Color value in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the background text color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Picker_SetBackgroundColor(OH_UI_ViewHandle* picker, uint32 color);

/**
 * @brief Sets the highlight font of the selected item in a picker.
 *
 * @param picker [in] Pointer to the picker view handle.
 * @param fontName [in] Null-terminated font name string.
 * @param fontSize [in] Font size in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the highlight font is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Picker_SetHighlightFont(OH_UI_ViewHandle* picker, const char* fontName, int32 fontSize);

/**
 * @brief Sets the background (unselected) font of a picker.
 *
 * @param picker [in] Pointer to the picker view handle.
 * @param fontName [in] Null-terminated font name string.
 * @param fontSize [in] Font size in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the background font is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Picker_SetBackgroundFont(OH_UI_ViewHandle* picker, const char* fontName, int32 fontSize);

/**
 * @brief Registers a callback for picker selection changes.
 *
 * @param picker [in] Pointer to the picker view handle.
 * @param callback [in] The selection change callback.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is registered or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the picker or listener state is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating listener state fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Picker_SetOnSelectedListener(OH_UI_ViewHandle* picker, OH_UI_OnSelectedCallback callback);

/**
 * @brief Sets whether the picker loops when reaching the end.
 *
 * @param picker [in] Pointer to the picker view handle.
 * @param loop [in] True to enable looping, false to disable.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if looping is configured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Picker_SetLoopState(OH_UI_ViewHandle* picker, boolean loop);

/**
 * @brief Sets the item height of a picker.
 *
 * @param picker [in] Pointer to the picker view handle.
 * @param height [in] Item height in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the item height is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the picker is invalid or height is outside 1..32767.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Picker_SetItemHeight(OH_UI_ViewHandle* picker, int32 height);

/**
 * @brief Sets the drag acceleration level of a picker.
 *
 * @param picker [in] Pointer to the picker view handle.
 * @param level [in] Acceleration level (higher = faster drag response).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the drag acceleration is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Picker_SetDragACCLevel(OH_UI_ViewHandle* picker, uint16 level);

/**
 * @brief Sets the swipe acceleration level of a picker.
 *
 * @param picker [in] Pointer to the picker view handle.
 * @param level [in] Acceleration level (higher = faster swipe response).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the swipe acceleration is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Picker_SetSwipeACCLevel(OH_UI_ViewHandle* picker, uint16 level);

/**
 * @brief Sets the rebound size of a picker.
 *
 * @param picker [in] Pointer to the picker view handle.
 * @param size [in] Rebound size in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the rebound size is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Picker_SetReboundSize(OH_UI_ViewHandle* picker, uint16 size);

/**
 * @brief Sets the auto-alignment animation duration of a picker.
 *
 * @param picker [in] Pointer to the picker view handle.
 * @param timeMs [in] Duration in milliseconds.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the auto-align duration is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Picker_SetAutoAlignTime(OH_UI_ViewHandle* picker, uint16 timeMs);

/**
 * @brief Sets the blank size at top/bottom of a picker.
 *
 * @param picker [in] Pointer to the picker view handle.
 * @param size [in] Blank size in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the blank size is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Picker_SetScrollBlankSize(OH_UI_ViewHandle* picker, uint16 size);

/**
 * @brief Clears all values from a picker.
 *
 * @param picker [in] Pointer to the picker view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the values are cleared.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Picker_ClearValues(OH_UI_ViewHandle* picker);

/* ===== Slider operations ===== */

/**
 * @brief Creates a slider view.
 *
 * @return Pointer to the created slider handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_Slider_Create(void);

/**
 * @brief Sets the range of a slider.
 *
 * @param slider [in] Pointer to the slider view handle.
 * @param min [in] Minimum value.
 * @param max [in] Maximum value.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the range is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the slider is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Slider_SetRange(OH_UI_ViewHandle* slider, int32 min, int32 max);

/**
 * @brief Sets the current value of a slider.
 *
 * @param slider [in] Pointer to the slider view handle.
 * @param value [in] The value to set.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the value is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the slider is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Slider_SetValue(OH_UI_ViewHandle* slider, int32 value);

/**
 * @brief Gets the current value of a slider.
 *
 * @param slider [in] Pointer to the slider view handle.
 * @param value [out] Output pointer to receive the current value.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the value is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the slider or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Slider_GetValue(OH_UI_ViewHandle* slider, int32* value);

/**
 * @brief Sets the knob color of a slider.
 *
 * @param slider [in] Pointer to the slider view handle.
 * @param color [in] Color value in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the knob color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the slider is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Slider_SetKnobColor(OH_UI_ViewHandle* slider, uint32 color);

/**
 * @brief Sets the track color of a slider.
 *
 * @param slider [in] Pointer to the slider view handle.
 * @param color [in] Color value in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the slider color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the slider is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Slider_SetSliderColor(OH_UI_ViewHandle* slider, uint32 color);

/**
 * @brief Registers a callback for slider value changes.
 *
 * @param slider [in] Pointer to the slider view handle.
 * @param callback [in] The value change callback.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is registered or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the slider is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating listener state fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Slider_SetOnChangeListener(OH_UI_ViewHandle* slider, OH_UI_OnSliderCallback callback);

/**
 * @brief Sets the knob width of a slider.
 *
 * @param slider [in] Pointer to the slider view handle.
 * @param width [in] Knob width in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the knob width is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the slider is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Slider_SetKnobWidth(OH_UI_ViewHandle* slider, int32 width);

/**
 * @brief Sets the knob radius of a slider.
 *
 * @param slider [in] Pointer to the slider view handle.
 * @param radius [in] Knob radius in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the knob radius is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the slider is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Slider_SetKnobRadius(OH_UI_ViewHandle* slider, int32 radius);

/**
 * @brief Sets the knob image of a slider.
 *
 * @param slider [in] Pointer to the slider view handle.
 * @param path [in] Null-terminated file path of the knob image.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the knob image is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the slider is invalid or path is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Slider_SetKnobImage(OH_UI_ViewHandle* slider, const char* path);

/**
 * @brief Sets the track images of a slider.
 *
 * @param slider [in] Pointer to the slider view handle.
 * @param bgPath [in] Null-terminated file path for the background track image.
 * @param fgPath [in] Null-terminated file path for the foreground (filled) track image.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the slider images are set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the slider is invalid or either path is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Slider_SetSliderImage(OH_UI_ViewHandle* slider, const char* bgPath, const char* fgPath);

/**
 * @brief Registers a callback invoked when the slider drag is released.
 *
 * @param slider [in] Pointer to the slider view handle.
 * @param callback [in] The release callback function.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is registered or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the slider is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating listener state fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Slider_SetOnReleaseCallback(OH_UI_ViewHandle* slider, OH_UI_OnSliderCallback callback);

/* ===== EditText operations ===== */

/**
 * @brief Creates an edit text view.
 *
 * @return Pointer to the created edit text handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_EditText_Create(void);

/**
 * @brief Sets the text content of an edit text view.
 *
 * @param editText [in] Pointer to the edit text view handle.
 * @param text [in] Null-terminated text string.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the edit text is invalid or text is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_EditText_SetText(OH_UI_ViewHandle* editText, const char* text);

/**
 * @brief Sets the hint text of an edit text view.
 *
 * @param editText [in] Pointer to the edit text view handle.
 * @param hint [in] Null-terminated hint string.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the hint is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the edit text is invalid or hint is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_EditText_SetHint(OH_UI_ViewHandle* editText, const char* hint);

/**
 * @brief Sets the font of an edit text view.
 *
 * @param editText [in] Pointer to the edit text view handle.
 * @param fontName [in] Null-terminated font name string.
 * @param fontSize [in] Font size in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the font is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the edit text is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_EditText_SetFont(OH_UI_ViewHandle* editText, const char* fontName, int32 fontSize);

/**
 * @brief Sets the input type of an edit text view.
 *
 * NUMBER is recorded wrapper-side so that {@link OH_UI_EditText_GetInputType}
 * (declared in oh_ui_core_ext.h) reads it back distinctly from NORMAL. On this
 * baseline the native framework only models TEXT/PASSWORD, so NUMBER maps to
 * the text input method at runtime (documented limitation); the wrapper-side
 * record keeps the two enumerable values distinguishable for the getter.
 *
 * @param editText [in] Pointer to the edit text view handle.
 * @param inputType [in] The input type.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the input type is recorded.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the edit text is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_EditText_SetInputType(OH_UI_ViewHandle* editText, OH_UI_InputType inputType);

/**
 * @brief Sets the maximum text length of an edit text view.
 *
 * @param editText [in] Pointer to the edit text view handle.
 * @param maxLength [in] Maximum number of characters.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the maximum length is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the edit text is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_EditText_SetMaxLength(OH_UI_ViewHandle* editText, int32 maxLength);

/**
 * @brief Sets the text color of an edit text view.
 *
 * @param editText [in] Pointer to the edit text view handle.
 * @param color [in] Color value in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the edit text is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_EditText_SetTextColor(OH_UI_ViewHandle* editText, uint32 color);

/**
 * @brief Sets the placeholder (hint) text color of an edit text view.
 *
 * @param editText [in] Pointer to the edit text view handle.
 * @param color [in] Color value in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the placeholder color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the edit text is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_EditText_SetPlaceholderColor(OH_UI_ViewHandle* editText, uint32 color);

/**
 * @brief Gets the text content of an edit text view.
 *
 * The output is truncated when necessary and NUL-terminated for a valid buffer.
 *
 * @param editText [in] Pointer to the edit text view handle.
 * @param text [out] Output buffer to receive the text.
 * @param size [in] Size of the output buffer in bytes.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text is copied.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the edit text or output buffer
 *         is invalid, size is zero, or copying fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_EditText_GetText(OH_UI_ViewHandle* editText, char* text, uint32 size);

/**
 * @brief Registers a callback for edit text content changes.
 *
 * @param editText [in] Pointer to the edit text view handle.
 * @param callback [in] The text change callback.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is registered or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the edit text or listener state is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating listener state fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_EditText_SetOnChangeListener(OH_UI_ViewHandle* editText, OH_UI_OnChangeCallback callback);

/**
 * @brief Sets the cursor color of an edit text view.
 *
 * @param editText [in] Pointer to the edit text view handle.
 * @param color [in] Color value in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the cursor color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the edit text is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_EditText_SetCursorColor(OH_UI_ViewHandle* editText, uint32 color);

/**
 * @brief Sets the cursor position of an edit text view.
 *
 * @param editText [in] Pointer to the edit text view handle.
 * @param index [in] Character index for the cursor position.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the cursor index is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the edit text is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_EditText_SetCursorIndex(OH_UI_ViewHandle* editText, uint32 index);

/**
 * @brief Gets the cursor position of an edit text view.
 *
 * @param editText [in] Pointer to the edit text view handle.
 * @param index [out] Output pointer to receive the cursor character index.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the cursor index is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the edit text or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_EditText_GetCursorIndex(OH_UI_ViewHandle* editText, uint32* index);

/**
 * @brief Inserts text at the current cursor position.
 *
 * @param editText [in] Pointer to the edit text view handle.
 * @param text [in] Null-terminated text string to insert.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text is inserted.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the edit text is invalid or text is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_EditText_InsertText(OH_UI_ViewHandle* editText, const char* text);

/**
 * @brief Deletes characters backward from the current cursor position.
 *
 * @param editText [in] Pointer to the edit text view handle.
 * @param length [in] Number of characters to delete.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if text is deleted.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the edit text is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_EditText_DeleteBackward(OH_UI_ViewHandle* editText, uint32 length);

/**
 * @brief Gets the focus state of an edit text view.
 *
 * @param editText [in] Pointer to the edit text view handle.
 * @param focus [out] Output pointer to receive the focus state (true = focused).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the focus state is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the edit text or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_EditText_GetIsFocus(OH_UI_ViewHandle* editText, boolean* focus);

/* ===== Dialog operations ===== */

/**
 * @brief Creates a dialog.
 *
 * @return Pointer to the created dialog handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_Dialog_Create(void);

/**
 * @brief Shows a dialog.
 *
 * @param dialog [in] Pointer to the dialog view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the dialog is shown.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the dialog is invalid.</li>
 *         <li>{@link OH_UI_ERR_UNKNOWN} if the native Show call did not create a visible window.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if window support is disabled.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Dialog_Show(OH_UI_ViewHandle* dialog);

/**
 * @brief Dismisses a dialog.
 *
 * @param dialog [in] Pointer to the dialog view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the dialog is dismissed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the dialog is invalid.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if window support is disabled.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Dialog_Dismiss(OH_UI_ViewHandle* dialog);

/**
 * @brief Sets the title of a dialog.
 *
 * @param dialog [in] Pointer to the dialog view handle.
 * @param title [in] Null-terminated title string.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the title is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the dialog is invalid or title is NULL.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if window support is disabled.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Dialog_SetTitle(OH_UI_ViewHandle* dialog, const char* title);

/**
 * @brief Sets the body text of a dialog (simple text content).
 *
 * Custom content views are not supported by the current lite dialog backend.
 *
 * @param dialog [in] Pointer to the dialog view handle.
 * @param text [in] Null-terminated body text string.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the dialog is invalid or text is NULL.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if window support is disabled.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Dialog_SetText(OH_UI_ViewHandle* dialog, const char* text);

/**
 * @brief Sets the content view of a dialog.
 *
 * @param dialog [in] Pointer to the dialog view handle.
 * @param content [in] Pointer to the content view handle.
 * @return {@link OH_UI_ERR_NOT_SUPPORTED}; custom content is not implemented.
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Dialog_SetContent(OH_UI_ViewHandle* dialog, OH_UI_ViewHandle* content);

/**
 * @brief Sets a button on a dialog.
 *
 * @param dialog [in] Pointer to the dialog view handle.
 * @param buttonType [in] The button type (positive, negative, or neutral).
 * @param text [in] Null-terminated button text.
 * @param callback [in] Button click callback.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the button is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the dialog, text or button type is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating its callback listener fails.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if window support is disabled.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Dialog_SetButton(OH_UI_ViewHandle* dialog, OH_UI_DialogButtonType buttonType,
    const char* text, OH_UI_DialogButtonCallback callback);

/**
 * @brief Enables or disables auto-cancel for a dialog.
 *
 * @param dialog [in] Pointer to the dialog view handle.
 * @param autoCancel [in] True to dismiss the dialog when tapping outside.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if auto-cancel is configured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the dialog is invalid.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if window support is disabled.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Dialog_EnableAutoCancel(OH_UI_ViewHandle* dialog, boolean autoCancel);

/**
 * @brief Sets the color of a dialog button.
 *
 * @param dialog [in] Pointer to the dialog view handle.
 * @param buttonType [in] The button type to color.
 * @param color [in] Color value in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the button color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the dialog or button type is invalid.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if window support is disabled.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Dialog_SetButtonColor(OH_UI_ViewHandle* dialog, OH_UI_DialogButtonType buttonType, uint32 color);

/**
 * @brief Registers a callback for dialog cancel (outside-tap or back-press).
 *
 * @param dialog [in] Pointer to the dialog view handle.
 * @param callback [in] The cancel callback function.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is set or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the dialog is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating its callback listener fails.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if window support is disabled.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Dialog_SetOnCancelListener(OH_UI_ViewHandle* dialog, OH_UI_OnClickCallback callback);

/* ===== Checkbox operations ===== */

/**
 * @brief Creates a checkbox view.
 *
 * @return Pointer to the created checkbox handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_Checkbox_Create(void);

/**
 * @brief Sets the checked state of a checkbox.
 *
 * @param checkbox [in] Pointer to the checkbox view handle.
 * @param checked [in] True to check, false to uncheck.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the checked state is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the checkbox is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Checkbox_SetChecked(OH_UI_ViewHandle* checkbox, boolean checked);

/**
 * @brief Gets the checked state of a checkbox.
 *
 * @param checkbox [in] Pointer to the checkbox view handle.
 * @param checked [out] Output pointer to receive the checked state.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the checked state is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the checkbox or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Checkbox_IsChecked(OH_UI_ViewHandle* checkbox, boolean* checked);

/**
 * @brief Sets the images for checked and unchecked states of a checkbox.
 *
 * @param checkbox [in] Pointer to the checkbox view handle.
 * @param checkedPath [in] Null-terminated path for the checked state image.
 * @param uncheckedPath [in] Null-terminated path for the unchecked state image.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the image paths are set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the checkbox is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Checkbox_SetImages(OH_UI_ViewHandle* checkbox, const char* checkedPath, const char* uncheckedPath);

/**
 * @brief Registers a callback for checkbox state changes.
 *
 * @param checkbox [in] Pointer to the checkbox view handle.
 * @param callback [in] The state change callback.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is set or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the checkbox or listener state is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating listener state fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Checkbox_SetOnChangeListener(OH_UI_ViewHandle* checkbox, OH_UI_OnChangeCallback callback);

/**
 * @brief Sets the selected state color of a checkbox.
 *
 * @param checkbox [in] Pointer to the checkbox view handle.
 * @param color [in] Color value in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the selected-state color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the checkbox is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Checkbox_SetSelectedStateColor(OH_UI_ViewHandle* checkbox, uint32 color);

/* ===== Toggle operations ===== */

/**
 * @brief Creates a toggle button view.
 *
 * @return Pointer to the created toggle handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_Toggle_Create(void);

/**
 * @brief Sets the state of a toggle button.
 *
 * This is a PROGRAMMATIC state change: it does NOT trigger the change
 * callback registered via {@link OH_UI_Toggle_SetOnChangeListener} (declared
 * in oh_ui_core_ext.h), consistent with EditText_SetText not firing its
 * change listener. Only user-interaction flips invoke the callback.
 *
 * @param toggle [in] Pointer to the toggle view handle.
 * @param state [in] True for ON, false for OFF.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the state is set without notifying change listeners.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the toggle is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Toggle_SetState(OH_UI_ViewHandle* toggle, boolean state);

/**
 * @brief Gets the state of a toggle button.
 *
 * @param toggle [in] Pointer to the toggle view handle.
 * @param state [out] Output pointer to receive the toggle state.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the state is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the toggle or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Toggle_GetState(OH_UI_ViewHandle* toggle, boolean* state);

/**
 * @brief Enables or disables RTL layout for a toggle button.
 *
 * @param toggle [in] Pointer to the toggle view handle.
 * @param enable [in] True to enable RTL layout.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if right-to-left rendering is configured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the toggle is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Toggle_EnableRtl(OH_UI_ViewHandle* toggle, boolean enable);

/* ===== SwipeView operations ===== */

/**
 * @brief Creates a swipe view for page navigation.
 *
 * @return Pointer to the created swipe view handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_SwipeView_Create(void);

/**
 * @brief Sets the swipe direction of a swipe view.
 *
 * @param swipeView [in] Pointer to the swipe view handle.
 * @param direction [in] The swipe direction.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the direction is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the swipe view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_SwipeView_SetDirection(OH_UI_ViewHandle* swipeView, OH_UI_SwipeDirection direction);

/**
 * @brief Adds a page view to a swipe view.
 *
 * @param swipeView [in] Pointer to the swipe view handle.
 * @param page [in] Pointer to the page view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the page is added.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if a handle is invalid, the page
 *         already has a parent, or adding it creates a cycle.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_SwipeView_AddPage(OH_UI_ViewHandle* swipeView, OH_UI_ViewHandle* page);

/**
 * @brief Sets the current page index of a swipe view.
 *
 * @param swipeView [in] Pointer to the swipe view handle.
 * @param index [in] The target page index.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the current page is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the swipe view is invalid or index is outside 0..65535.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_SwipeView_SetCurrentPage(OH_UI_ViewHandle* swipeView, int32 index);

/**
 * @brief Gets the current page index of a swipe view.
 *
 * @param swipeView [in] Pointer to the swipe view handle.
 * @param index [out] Output pointer to receive the current page index.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the current page is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the swipe view or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_SwipeView_GetCurrentPage(OH_UI_ViewHandle* swipeView, int32* index);

/**
 * @brief Sets whether the swipe view loops when reaching the last page.
 *
 * @param swipeView [in] Pointer to the swipe view handle.
 * @param loop [in] True to enable looping, false to disable.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if looping is configured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the swipe view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_SwipeView_SetLoopState(OH_UI_ViewHandle* swipeView, boolean loop);

/**
 * @brief Registers a callback for swipe page changes.
 *
 * @param swipeView [in] Pointer to the swipe view handle.
 * @param callback [in] The page change callback.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is set or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the swipe view or listener state is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating listener state fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_SwipeView_SetOnSwipeListener(OH_UI_ViewHandle* swipeView, OH_UI_OnSwipeCallback callback);

/**
 * @brief Sets the blank space between pages in a swipe view.
 *
 * @param swipeView [in] Pointer to the swipe view handle.
 * @param size [in] Blank size in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the blank size is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the swipe view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_SwipeView_SetBlankSize(OH_UI_ViewHandle* swipeView, uint16 size);

/**
 * @brief Sets the page switch animation duration.
 *
 * @param swipeView [in] Pointer to the swipe view handle.
 * @param timeMs [in] Duration in milliseconds.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the animation duration is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the swipe view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_SwipeView_SetAnimatorTime(OH_UI_ViewHandle* swipeView, uint16 timeMs);

/**
 * @brief Inserts a page after the specified existing page.
 *
 * @param swipeView [in] Pointer to the swipe view handle.
 * @param afterPage [in] Pointer to the existing page to insert after, or NULL to insert at the beginning.
 * @param newPage [in] Pointer to the new page view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the page is inserted.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if a handle is invalid, newPage
 *         has a parent, afterPage is not this swipe view's child, or insertion creates a cycle.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_SwipeView_InsertPage(OH_UI_ViewHandle* swipeView, OH_UI_ViewHandle* afterPage,
    OH_UI_ViewHandle* newPage);

/**
 * @brief Removes a page from a swipe view.
 *
 * @param swipeView [in] Pointer to the swipe view handle.
 * @param page [in] Pointer to the page view handle to remove.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the page is removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the swipe view or page is invalid or the page is not its child.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_SwipeView_RemovePage(OH_UI_ViewHandle* swipeView, OH_UI_ViewHandle* page);

/**
 * @brief Sets the page alignment mode.
 *
 * @param swipeView [in] Pointer to the swipe view handle.
 * @param mode [in] The alignment mode.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the alignment mode is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the swipe view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_SwipeView_SetAlignMode(OH_UI_ViewHandle* swipeView, OH_UI_SwipeAlignMode mode);

/* ===== ScrollView operations ===== */

/**
 * @brief Creates a scroll view.
 *
 * @return Pointer to the created scroll view handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_ScrollView_Create(void);

/**
 * @brief Scrolls the scroll view by a relative offset.
 *
 * @param scrollView [in] Pointer to the scroll view handle.
 * @param offsetX [in] Horizontal scroll offset in pixels.
 * @param offsetY [in] Vertical scroll offset in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if scrolling is requested.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the scroll view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ScrollView_ScrollBy(OH_UI_ViewHandle* scrollView, int32 offsetX, int32 offsetY);

/**
 * @brief Enables or disables horizontal scrolling.
 *
 * @param scrollView [in] Pointer to the scroll view handle.
 * @param enabled [in] True to enable horizontal scrolling.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if horizontal scrolling is configured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the scroll view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ScrollView_SetHorizontalScrollEnabled(OH_UI_ViewHandle* scrollView, boolean enabled);

/**
 * @brief Enables or disables vertical scrolling.
 *
 * @param scrollView [in] Pointer to the scroll view handle.
 * @param enabled [in] True to enable vertical scrolling.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if vertical scrolling is configured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the scroll view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ScrollView_SetVerticalScrollEnabled(OH_UI_ViewHandle* scrollView, boolean enabled);

/**
 * @brief Registers a callback for scroll state changes.
 *
 * @param scrollView [in] Pointer to the scroll view handle.
 * @param callback [in] The scroll state change callback.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is set or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the scroll view or listener state is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating listener state fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ScrollView_SetOnScrollListener(OH_UI_ViewHandle* scrollView, OH_UI_OnScrollCallback callback);

/**
 * @brief Gets the horizontal scroll enabled state.
 *
 * @param scrollView [in] Pointer to the scroll view handle.
 * @param enabled [out] Output pointer to receive the state.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the horizontal state is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the scroll view or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ScrollView_GetHorizontalScrollState(OH_UI_ViewHandle* scrollView, boolean* enabled);

/**
 * @brief Gets the vertical scroll enabled state.
 *
 * @param scrollView [in] Pointer to the scroll view handle.
 * @param enabled [out] Output pointer to receive the state.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the vertical state is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the scroll view or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ScrollView_GetVerticalScrollState(OH_UI_ViewHandle* scrollView, boolean* enabled);

/**
 * @brief Scroll bar side for {@link OH_UI_ScrollView_SetScrollBarSide} and
 *     {@link OH_UI_List_SetScrollBarSide}.
 *
 * LEFT/RIGHT select which vertical edge the scroll bar is drawn on (rectangular
 * screens). Values are stable and must not be reordered.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Scroll bar is on the left side.
     * @since 26.0.1
     */
    OH_UI_SCROLL_BAR_SIDE_LEFT = 0,
    /**
     * @brief Scroll bar is on the right side.
     * @since 26.0.1
     */
    OH_UI_SCROLL_BAR_SIDE_RIGHT = 1,
} OH_UI_ScrollBarSide;

/**
 * @brief Sets which side the scroll bar is drawn on.
 *
 * @param scrollView [in] Scroll view handle.
 * @param side [in] Scroll bar side.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the side is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if scrollView or side is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ScrollView_SetScrollBarSide(OH_UI_ViewHandle* scrollView, OH_UI_ScrollBarSide side);

/**
 * @brief Sets the scroll bar center used on circular screens.
 *
 * Only takes effect when the screen shape is circular (the bar is drawn as an
 * arc centered at this point). On rectangular screens this is ignored.
 *
 * @param scrollView [in] Scroll view handle.
 * @param x [in] Center X coordinate.
 * @param y [in] Center Y coordinate.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the center is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if scrollView is invalid or x/y is
 *         outside signed 16-bit range.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ScrollView_SetScrollBarCenter(OH_UI_ViewHandle* scrollView, int32 x, int32 y);

/**
 * @brief Gets the scroll bar width in pixels.
 *
 * Returns the configured indicator width. A value of 0 means the default width
 * is in effect (the native fallback).
 *
 * @param scrollView [in] Scroll view handle.
 * @param width [out] Output: scroll bar width in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the width is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if scrollView is invalid or width is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ScrollView_GetScrollBarWidth(OH_UI_ViewHandle* scrollView, uint32* width);

/* ===== SurfaceView operations ===== */

/**
 * @brief Creates a surface view for custom rendering.
 *
 * @return Pointer to the created surface view handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_SurfaceView_Create(void);

/**
 * @brief Gets the native surface pointer from a surface view.
 *
 * @param surfaceView [in] Pointer to the surface view handle.
 * @return Pointer to the native surface, or NULL on failure.
 * @since 26.0.1
 */
void* OH_UI_SurfaceView_GetSurface(OH_UI_ViewHandle* surfaceView);

/* ===== View: sibling relative positioning (gap #1) ===== */

/**
 * @brief Sets the string ID used to reference a view from siblings.
 *
 * The wrapper owns a stable copy of id; the caller may free its buffer
 * after the call. Passing NULL clears the id. The id must remain stable for
 * the view's lifetime so other views can locate it via AlignToSibling /
 * LayoutToSibling.
 *
 * @param view [in] Pointer to the view handle.
 * @param id [in] Null-terminated view id string, or NULL to clear.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the ID is set or cleared.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid or copying the ID fails.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating the ID copy fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetViewId(OH_UI_ViewHandle* view, const char* id);

/**
 * @brief Aligns a view to an edge/center of a sibling identified by its id.
 *
 * Wraps UIView::AlignLeftToSibling / AlignRightToSibling / AlignTopToSibling /
 * AlignBottomToSibling / AlignHorCenterToSibling / AlignVerCenterToSibling.
 * Returns an error (does NOT silently succeed) when view has no parent,
 * the sibling siblingId cannot be found, or align is invalid.
 *
 * @param view [in] Pointer to the view handle to position.
 * @param align [in] Sibling alignment anchor.
 * @param siblingId [in] Id of the sibling to align to (must have been set via
 *     {@link OH_UI_View_SetViewId} on a sibling that shares the
 *     same parent).
 * @param offset [in] Extra offset applied on the aligned axis (signed).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the view is aligned.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if arguments are invalid, the
 *         offset is outside signed 16-bit range, or a direct sibling is missing.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if storing a stable sibling ID fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_AlignToSibling(OH_UI_ViewHandle* view, OH_UI_SiblingAlign align,
                                        const char* siblingId, int32 offset);

/**
 * @brief Lays out a view on a side of a sibling identified by its id.
 *
 * Wraps UIView::LayoutLeftToSibling / LayoutRightToSibling /
 * LayoutTopToSibling / LayoutBottomToSibling. Returns an error (does NOT
 * silently succeed) when view has no parent, the sibling siblingId
 * cannot be found, or layout is invalid.
 *
 * @param view [in] Pointer to the view handle to position.
 * @param layout [in] Sibling layout relation.
 * @param siblingId [in] Id of the sibling to lay out relative to.
 * @param offset [in] Extra offset applied on the layout axis (signed).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the view is laid out.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if arguments are invalid, the
 *         offset is outside signed 16-bit range, or a direct sibling is missing.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if storing a stable sibling ID fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_LayoutToSibling(OH_UI_ViewHandle* view, OH_UI_SiblingLayout layout,
                                         const char* siblingId, int32 offset);

/* ===== View: component-level invalidate (gap #3) ===== */

/**
 * @brief Marks the whole view as dirty and schedules a repaint.
 *
 * @param view [in] Pointer to the view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the view is invalidated.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_Invalidate(OH_UI_ViewHandle* view);

/**
 * @brief Marks a sub-rectangle of a view as dirty and schedules a repaint.
 *
 * The rectangle is expressed in <b>view-local coordinates</b> (origin at the
 * view's top-left, before ancestor padding/border). The wrapper converts it
 * to root coordinates using UIView::GetOrigRect() (which includes ancestor
 * offsets + padding + border), then clamps it to the view's own rect and to
 * ancestor content rects (the native path intersects with each ancestor's
 * GetContentRect()). Negative width/height are rejected. Zero width/height
 * is a no-op success. Overflow beyond the view is clamped, NOT enlarged.
 *
 * This does NOT replace {@link OH_UI_View_Invalidate} for full-view redraws;
 * it is intended for local/low-overdraw updates.
 *
 * @param view [in] Pointer to the view handle.
 * @param x [in] Local x offset (>=0 expected; clamped to view rect).
 * @param y [in] Local y offset (>=0 expected; clamped to view rect).
 * @param w [in] Width in pixels (negative rejected; zero = no-op).
 * @param h [in] Height in pixels (negative rejected; zero = no-op).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} on repaint or a clamped/zero-area no-op.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid or w/h is negative.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if the view or an ancestor is transformed.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_InvalidateRect(OH_UI_ViewHandle* view, int32 x, int32 y, int32 w, int32 h);

/* ===== View: generic style setter (gap #6 base) ===== */

/**
 * @brief Sets a style key on any view and triggers a refresh.
 *
 * For text-bearing views (Label/EditText) the native override already
 * re-measures. For other views this calls Invalidate after the setter.
 * Supported keys are defined by OH_UI_StyleKey.
 *
 * @param view [in] Pointer to the view handle.
 * @param key [in] Style key.
 * @param value [in] Style value (color is ARGB uint32 packed into int64).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the style is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view or style key is invalid.</li>
 *         </ul>
 * @see OH_UI_StyleKey
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetStyleEx(OH_UI_ViewHandle* view, OH_UI_StyleKey key, int64 value);

/* ===== View: focus + key dispatch (gap #9) ===== */

/**
 * @brief Sets whether a view can take focus.
 *
 * @param view [in] Pointer to the view handle.
 * @param focusable [in] True to make the view focusable.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if focusability is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetFocusable(OH_UI_ViewHandle* view, boolean focusable);

/**
 * @brief Queries whether a view is focusable.
 *
 * @param view [in] Pointer to the view handle.
 * @param focusable [out] Output pointer to receive the focusable state.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if focusability is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_IsFocusable(OH_UI_ViewHandle* view, boolean* focusable);

/**
 * @brief Requests focus for a view.
 *
 * Performs a pre-check (focusable + visible) and uses the native FocusManager
 * bool result. Returns an error (does NOT silently succeed) for non-focusable
 * or hidden views.
 *
 * @param view [in] Pointer to the view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if focus is requested.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid, hidden or not focusable.</li>
 *         <li>{@link OH_UI_ERR_INIT} if the focus manager is unavailable.</li>
 *         <li>{@link OH_UI_ERR_UNKNOWN} if the focus manager rejects the request.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_RequestFocus(OH_UI_ViewHandle* view);

/**
 * @brief Registers a physical key event listener on the root view.
 *
 * The wrapper keeps a snapshot of callback (replacing any prior listener
 * safely). Pass NULL to clear. The listener receives the live focused view
 * (via FocusManager) at dispatch time; if no view has focus, the root view
 * is passed. The view handle in the callback is a stack temporary — callers
 * must NOT call {@link OH_UI_View_Delete} or {@link OH_UI_View_SetViewId} on
 * it. Real key delivery depends on the platform input driver (Hi3516 evdev /
 * Qt simulator). On the Qt simulator the key id is a Linux evdev code mapped
 * from the Qt key.
 *
 * @param callback [in] Key event callback, or NULL to clear.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the listener is set or cleared.</li>
 *         <li>{@link OH_UI_ERR_INIT} if the root view is unavailable.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_RootView_SetOnKeyEventListener(OH_UI_OnKeyEventListener callback);

/**
 * @brief Clears the physical key event listener installed on the root view.
 *
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the listener is cleared.</li>
 *         <li>{@link OH_UI_ERR_INIT} if the root view is unavailable.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_RootView_ClearOnKeyEventListener(void);

/* ===== Runtime font registration (gap #2) ===== */

/**
 * @brief Sets the search directory for vector (TTF) fonts.
 *
 * The path is normalized: if it does not end with '/' a trailing '/' is
 * appended, because the vector backend concatenates dir + ttfName directly.
 * Returns the native result; an inaccessible directory may only be detected
 * later by {@link OH_UI_Font_RegisterFont} when FT_New_Face fails.
 *
 * @param path [in] Directory path containing TTF files, null-terminated.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the path is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if path is NULL or empty, or the native call fails.</li>
 *         <li>{@link OH_UI_ERR_INIT} if the vector font backend is unavailable.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Font_SetFontPath(const char* path);

/**
 * @brief Registers a TTF font by file name for runtime use.
 *
 * The wrapper keeps a stable copy of ttfName (the native vector backend
 * BORROWS the pointer; the copy is retained until unregister or process
 * exit). Returns failure if the font engine is not initialized or the file
 * cannot be opened (FT_New_Face failure) -- never silently OK.
 *
 * @param ttfName [in] File name only (no path), e.g. "DejaVuSans.ttf".
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the font is registered.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if ttfName is NULL.</li>
 *         <li>{@link OH_UI_ERR_INIT} if the vector font backend is unavailable.</li>
 *         <li>{@link OH_UI_ERR_UNKNOWN} if registration cannot open the font.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Font_RegisterFont(const char* ttfName);

/**
 * @brief Unregisters a previously registered TTF font.
 *
 * Releases the native FT_Face. The wrapper's stable copy is retained to
 * avoid dangling references from still-live label text; callers should
 * unregister before the labels using the font are deleted if strict cleanup
 * is required.
 *
 * @param ttfName [in] File name previously passed to {@link OH_UI_Font_RegisterFont}.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the font is unregistered.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if ttfName is NULL or not registered.</li>
 *         <li>{@link OH_UI_ERR_INIT} if the vector font backend is unavailable.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Font_UnregisterFont(const char* ttfName);

/* ===== Progress widget (gaps #4, #8) ===== */

/**
 * @brief Creates a linear (box) progress bar.
 *
 * @return Pointer to the created view handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_BoxProgress_Create(void);

/**
 * @brief Creates a circular progress indicator.
 *
 * @return Pointer to the created view handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_CircleProgress_Create(void);

/**
 * @brief Sets the current value of a progress bar (box or circle).
 *
 * When a step > 1 has been configured via {@link OH_UI_Progress_SetStep}
 * (declared in oh_ui_core_ext.h), the displayed value is quantized down to
 * the nearest step multiple (relative to rangeMin) so that, e.g., step=10 and
 * value=15 render as 10. When no step is configured (default step 1) this call
 * keeps its original 6.0 behavior unchanged.
 *
 * @param progress [in] Handle from {@link OH_UI_BoxProgress_Create} or
 *     {@link OH_UI_CircleProgress_Create}.
 * @param value [in] Current value, clamped to [rangeMin, rangeMax].
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the value is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the progress view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Progress_SetValue(OH_UI_ViewHandle* progress, int32 value);

/**
 * @brief Sets the value range of a progress bar.
 *
 * @param progress [in] Progress handle.
 * @param rangeMax [in] Inclusive maximum.
 * @param rangeMin [in] Inclusive minimum.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the range is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the progress view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Progress_SetRange(OH_UI_ViewHandle* progress, int32 rangeMax, int32 rangeMin);

/**
 * @brief Gets the current value of a progress bar.
 *
 * @param progress [in] Progress handle.
 * @param value [out] Output pointer.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the value is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the progress view or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Progress_GetValue(OH_UI_ViewHandle* progress, int32* value);

/**
 * @brief Sets the outer radius of a circular progress indicator.
 *
 * @param progress [in] Circle progress handle.
 * @param radius [in] Outer radius in pixels (must be > 0).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the radius is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if progress is not circular or
 *         radius is outside 1..65535.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_CircleProgress_SetRadius(OH_UI_ViewHandle* progress, int32 radius);

/**
 * @brief Sets the center position of a circular progress indicator.
 *
 * Without this call the circle is anchored at the view's top-left and only
 * the bottom-right quarter arc is visible. x / y are the center
 * coordinates relative to the view origin. Triggers an invalidate.
 *
 * @param progress [in] Circle progress handle.
 * @param x [in] Center X.
 * @param y [in] Center Y.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the center is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if progress is not circular or
 *         x/y is outside signed 16-bit range.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_CircleProgress_SetCenterPosition(OH_UI_ViewHandle* progress, int32 x, int32 y);

/**
 * @brief Sets the foreground (fill) color of a progress bar.
 *
 * For box progress this maps to the foreground background-color style; for
 * circle progress to the foreground line-color style. color is ARGB.
 *
 * @param progress [in] Progress handle.
 * @param color [in] ARGB color value.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the foreground color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the progress view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Progress_SetColor(OH_UI_ViewHandle* progress, uint32 color);

/**
 * @brief Sets the track (background) color of a progress bar.
 *
 * @param progress [in] Progress handle.
 * @param color [in] ARGB color value.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the background color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the progress view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Progress_SetBackgroundColor(OH_UI_ViewHandle* progress, uint32 color);

/**
 * @brief Sets the cap style (stroke end shape) of a progress bar.
 *
 * Mainly affects circle progress round-headed arcs.
 *
 * @param progress [in] Progress handle.
 * @param cap [in] Cap type.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the cap type is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the progress view or cap type is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Progress_SetCapType(OH_UI_ViewHandle* progress, OH_UI_CapType cap);

/**
 * @brief Sets the border radius (rounded corners) of a box progress bar.
 *
 * Applies to both background (track) and foreground (fill). For circle
 * progress this has no visual effect.
 *
 * @param progress [in] Progress handle.
 * @param radius [in] Corner radius in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the border radius is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the progress view is invalid or radius is negative.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Progress_SetBorderRadius(OH_UI_ViewHandle* progress, int32 radius);

/**
 * @brief Sets the foreground opacity of a progress bar.
 *
 * @param progress [in] Progress handle.
 * @param opacity [in] Opacity 0..255.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the opacity is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the progress view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Progress_SetOpacity(OH_UI_ViewHandle* progress, uint8 opacity);

/**
 * @brief Low-level setter: sets a raw style key on the progress background (track).
 *
 * @param progress [in] Progress handle.
 * @param key [in] Style key ({@link OH_UI_StyleKey}).
 * @param value [in] Style value.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the background style is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the progress view or style key is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Progress_SetBackgroundStyle(OH_UI_ViewHandle* progress, OH_UI_StyleKey key, int64 value);

/**
 * @brief Low-level setter: sets a raw style key on the progress foreground (fill).
 *
 * @param progress [in] Progress handle.
 * @param key [in] Style key ({@link OH_UI_StyleKey}).
 * @param value [in] Style value.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the foreground style is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the progress view or style key is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Progress_SetForegroundStyle(OH_UI_ViewHandle* progress, OH_UI_StyleKey key, int64 value);

/* ===== TimePicker widget (gap #5) ===== */

/**
 * @brief Creates a time picker (hour:minute[:second]) view.
 *
 * Default item height is 50 px (non-zero) so the wheel is non-blank.
 *
 * @return Pointer to the created view handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_TimePicker_Create(void);

/**
 * @brief Sets the selected time of a time picker.
 *
 * @param timePicker [in] Time picker handle.
 * @param value [in] Time string "HH:MM" or "HH:MM:SS" (when seconds enabled).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the selection is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the time picker or value is invalid,
 *         or the native picker rejects the value.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TimePicker_SetSelected(OH_UI_ViewHandle* timePicker, const char* value);

/**
 * @brief Sets the item (row) height of a time picker.
 *
 * Can be called after items are populated; it rebuilds the child pickers and
 * preserves the selected value. Rejects height outside 1..32767.
 *
 * @param timePicker [in] Time picker handle.
 * @param height [in] Row height in pixels (1..32767).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the height is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the time picker is invalid or
 *         height is outside 1..32767.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TimePicker_SetItemHeight(OH_UI_ViewHandle* timePicker, int32 height);

/**
 * @brief Sets the text colors of a time picker.
 *
 * @param timePicker [in] Time picker handle.
 * @param backgroundColor [in] Non-highlighted (top/bottom) text color, ARGB.
 * @param highlightColor [in] Highlighted (center) text color, ARGB.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text colors are set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the time picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TimePicker_SetTextColor(OH_UI_ViewHandle* timePicker, uint32 backgroundColor,
                                            uint32 highlightColor);

/**
 * @brief Sets the non-highlighted font of a time picker.
 *
 * @param timePicker [in] Time picker handle.
 * @param fontName [in] Font name (file name registered via {@link OH_UI_Font_RegisterFont}).
 * @param fontSize [in] Font size.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the background font is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the time picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TimePicker_SetBackgroundFont(OH_UI_ViewHandle* timePicker, const char* fontName, int32 fontSize);

/**
 * @brief Sets the highlighted (center) font of a time picker.
 *
 * @param timePicker [in] Time picker handle.
 * @param fontName [in] Font name.
 * @param fontSize [in] Font size.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the highlight font is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the time picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TimePicker_SetHighlightFont(OH_UI_ViewHandle* timePicker, const char* fontName, int32 fontSize);

/**
 * @brief Enables/disables the seconds column of a time picker.
 *
 * @param timePicker [in] Time picker handle.
 * @param enable [in] True to show seconds.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if seconds are configured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the time picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TimePicker_EnableSecond(OH_UI_ViewHandle* timePicker, boolean enable);

/**
 * @brief Sets whether a column of the time picker loops.
 *
 * @param timePicker [in] Time picker handle.
 * @param pickerType [in] 0=hour, 1=minute, 2=second.
 * @param loop [in] True to loop.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if looping is configured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the time picker is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TimePicker_SetLoopState(OH_UI_ViewHandle* timePicker, uint8 pickerType, boolean loop);

/**
 * @brief Registers a callback for time picker selection changes.
 *
 * @param timePicker [in] Time picker handle.
 * @param callback [in] The selection callback.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is set or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the time picker or listener state is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating listener state fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TimePicker_SetOnSelectedListener(OH_UI_ViewHandle* timePicker, OH_UI_OnSelectedCallback callback);

/* ===== Text style keys (gap #6) ===== */

/**
 * @brief Sets a style key on a label and triggers re-measure.
 *
 * Use {@link OH_UI_STYLE_LINE_HEIGHT}, {@link OH_UI_STYLE_LINE_SPACE},
 * {@link OH_UI_STYLE_LETTER_SPACE} for the new text metrics. The native
 * UILabel::SetStyle override already calls RefreshLabel().
 *
 * @param label [in] Label handle.
 * @param key [in] Style key.
 * @param value [in] Style value.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the style is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the label or style key is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_SetStyle(OH_UI_ViewHandle* label, OH_UI_StyleKey key, int64 value);

/**
 * @brief Sets a style key on an edit text and triggers re-measure.
 *
 * @param editText [in] EditText handle.
 * @param key [in] Style key.
 * @param value [in] Style value.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the style is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the edit text or style key is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_EditText_SetStyle(OH_UI_ViewHandle* editText, OH_UI_StyleKey key, int64 value);

/**
 * @brief Packed pixel layout. Rows are contiguous with no padding.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief 32-bit ARGB pixel format.
     * @since 26.0.1
     */
    OH_UI_PIXEL_ARGB8888 = 0,
    /**
     * @brief 32-bit XRGB pixel format.
     * @since 26.0.1
     */
    OH_UI_PIXEL_XRGB8888 = 1,
    /**
     * @brief 24-bit RGB pixel format.
     * @since 26.0.1
     */
    OH_UI_PIXEL_RGB888 = 2,
    /**
     * @brief 16-bit RGB565 pixel format.
     * @since 26.0.1
     */
    OH_UI_PIXEL_RGB565 = 3,
    /**
     * @brief 16-bit ARGB1555 pixel format.
     * @since 26.0.1
     */
    OH_UI_PIXEL_ARGB1555 = 4,
    /**
     * @brief 16-bit ARGB4444 pixel format.
     * @since 26.0.1
     */
    OH_UI_PIXEL_ARGB4444 = 5,
} OH_UI_PixelFormat;

/**
 * @brief Source type of an image view.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief No image source is set.
     * @since 26.0.1
     */
    OH_UI_IMAGE_SOURCE_UNKNOWN = 0,
    /**
     * @brief Image loaded from a file.
     * @since 26.0.1
     */
    OH_UI_IMAGE_SOURCE_FILE = 1,
    /**
     * @brief Image backed by bitmap data.
     * @since 26.0.1
     */
    OH_UI_IMAGE_SOURCE_BITMAP = 2,
} OH_UI_ImageSourceType;

/**
 * @brief Dimensions and pixel format of an image.
 * @since 26.0.1
 */
typedef struct {
    /**
     * @brief Image width in pixels.
     * @since 26.0.1
     */
    uint16 width;
    /**
     * @brief Image height in pixels.
     * @since 26.0.1
     */
    uint16 height;
    /**
     * @brief Packed pixel format.
     * @since 26.0.1
     */
    OH_UI_PixelFormat format;
} OH_UI_ImageHeader;

/**
 * @brief Replaces the image source with a copy of a packed bitmap.
 * @param image [in] Image view to update.
 * @param header [in] Dimensions and pixel format of the packed bitmap.
 * @param pixels [in] Source pixel data to copy.
 * @param size [in] Size of the source pixel data in bytes.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} on success.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the handle, header, pixel data or byte count is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocation or image storage fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Image_SetBitmap(OH_UI_ViewHandle* image, const OH_UI_ImageHeader* header,
    const uint8* pixels, uint32 size);
/**
 * @brief Retrieves dimensions and pixel format of the current decoded source.
 * @param image [in] Image view to inspect.
 * @param header [out] Receives the decoded image information.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if dimensions and format are obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the image or output pointer is invalid.</li>
 *         <li>{@link OH_UI_ERR_UNKNOWN} if the image dimensions are zero.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if the decoded pixel format is unsupported.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Image_GetHeader(OH_UI_ViewHandle* image, OH_UI_ImageHeader* header);
/**
 * @brief Gets the current image source type.
 * @param image [in] Image view to inspect.
 * @param type [out] Receives the current source type.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the source type is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if image or type is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Image_GetSourceType(OH_UI_ViewHandle* image, OH_UI_ImageSourceType* type);
/**
 * @brief Decodes or inspects a file without creating or displaying a view.
 * @param path [in] Path to the image file.
 * @param header [out] Receives the decoded image information.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the file header is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if path is empty or NULL, or header is NULL.</li>
 *         <li>{@link OH_UI_ERR_UNKNOWN} if decoding fails or the image dimensions are zero.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if the decoded pixel format is unsupported.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Image_PreParse(const char* path, OH_UI_ImageHeader* header);
/**
 * @brief Sets the PNG edge smoothing radius for the next decode.
 * @param image [in] Image view to update.
 * @param radius [in] Edge smoothing radius.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the radius is applied.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if image is not an image view.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if PNG smoothing is disabled in the product.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Image_SetEdgeSmoothRadius(OH_UI_ViewHandle* image, uint16 radius);

/**
 * @brief Text measurement result; ellipsisOffset is a UTF-8 byte offset or UINT32_MAX if not truncated.
 * @since 26.0.1
 */
typedef struct {
    /**
     * @brief Measured width in pixels.
     * @since 26.0.1
     */
    int16 width;
    /**
     * @brief Measured height in pixels.
     * @since 26.0.1
     */
    int16 height;
    /**
     * @brief Number of lines in the layout.
     * @since 26.0.1
     */
    uint16 lineCount;
    /**
     * @brief UTF-8 byte offset of the ellipsis, or UINT32_MAX when not truncated.
     * @since 26.0.1
     */
    uint32 ellipsisOffset;
} OH_UI_TextLayout;

/**
 * @brief Selects the equivalent fixed, wrap, stretch or adapt line break mode.
 * @param label [in] Label view handle.
 * @param expandWidth [in] Whether the label expands horizontally.
 * @param expandHeight [in] Whether the label expands vertically.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if expansion is configured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_SetExpand(OH_UI_ViewHandle* label, boolean expandWidth, boolean expandHeight);
/**
 * @brief Measures in the given content box without resizing or changing the label.
 * @param label [in] Label view handle.
 * @param width [in] Positive width of the content box in pixels.
 * @param height [in] Positive height of the content box in pixels.
 * @param layout [out] Receives the measured dimensions, line count and ellipsis offset.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text is measured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label or layout is invalid, or
 *         width or height is not positive.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_MeasureText(OH_UI_ViewHandle* label, int16 width, int16 height, OH_UI_TextLayout* layout);
/**
 * @brief Performs a native first-line hit test and returns a Unicode character index.
 * @param label [in] Label view handle.
 * @param x [in] Nonnegative horizontal position in pixels.
 * @param index [out] Receives the character index.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the index is retrieved.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} for an invalid label, x or index.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if the text direction is not left-to-right.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_GetLetterIndex(OH_UI_ViewHandle* label, int16 x, uint16* index);
/**
 * @brief Measures the x advance of a Unicode character range in the content box.
 * @param label [in] Label view handle.
 * @param start [in] First Unicode character index.
 * @param count [in] Number of Unicode characters to measure.
 * @param x [out] Receives the horizontal advance in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the advance is measured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label or x is invalid, or the
 *         character range exceeds the text length.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_GetPositionByLetterIndex(OH_UI_ViewHandle* label, uint16 start, uint16 count, uint16* x);
/**
 * @brief Selects a font from the product's language font table.
 * @param label [in] Label view handle.
 * @param fontId [in] Valid font ID in the product's font table.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the font ID is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label or fontId is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_SetFontId(OH_UI_ViewHandle* label, uint16 fontId);
/**
 * @brief Reads the resolved renderer font ID (which may differ from a language table ID).
 * @param label [in] Label view handle.
 * @param fontId [out] Receives the renderer font ID.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the font ID is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label or fontId is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_GetFontId(OH_UI_ViewHandle* label, uint16* fontId);
/**
 * @brief Resolves a font name and size to a renderer font ID.
 * @param name [in] Nonempty font name.
 * @param size [in] Positive font size.
 * @param fontId [out] Receives the renderer font ID.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the font ID is resolved.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if an argument is invalid.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if the named font is unavailable.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Font_GetId(const char* name, uint8 size, uint16* fontId);
/**
 * @brief Enables or disables baseline support for the label text.
 * @param label [in] Label view handle.
 * @param enabled [in] Whether baseline alignment is enabled.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the setting is applied.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_SetSupportBaseline(OH_UI_ViewHandle* label, boolean enabled);
/**
 * @brief Enables or disables removal of trailing spaces in the label text.
 * @param label [in] Label view handle.
 * @param enabled [in] Whether trailing spaces are eliminated.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the setting is applied.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_SetEliminateTrailingSpaces(OH_UI_ViewHandle* label, boolean enabled);
/**
 * @brief Reads the measured width of the label's meta text in pixels.
 * @param label [in] Label view handle.
 * @param width [out] Receives the measured text width in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the width is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label or width is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_GetMetaTextWidth(OH_UI_ViewHandle* label, int16* width);
/**
 * @brief Scales the label font size by a positive ratio.
 * @param label [in] Label view handle.
 * @param ratio [in] Positive font scale factor.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the scale is applied.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label is invalid or ratio is not positive.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if font scaling is not compiled in.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_SetFontSizeScale(OH_UI_ViewHandle* label, float ratio);

/**
 * @brief Which side of the arc carries the text.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Arc text follows the inner side of the arc.
     * @since 26.0.1
     */
    OH_UI_ARC_TEXT_INSIDE = 0,
    /**
     * @brief Arc text follows the outer side of the arc.
     * @since 26.0.1
     */
    OH_UI_ARC_TEXT_OUTSIDE = 1,
} OH_UI_ArcTextOrientation;

/**
 * @brief Creates an arc label; destroy it with OH_UI_View_Delete.
 * @return Pointer to the new arc label, or NULL if allocation or adoption fails.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_ArcLabel_Create(void);
/**
 * @brief Sets the text displayed by the arc label.
 * @param label [in] Arc label view handle.
 * @param text [in] Non-null text string.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label or text is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ArcLabel_SetText(OH_UI_ViewHandle* label, const char* text);
/**
 * @brief Sets the arc label font by name and size.
 * @param label [in] Arc label view handle.
 * @param name [in] Non-null font name.
 * @param size [in] Positive font size.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the font is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label or name is invalid, or size is zero.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ArcLabel_SetFont(OH_UI_ViewHandle* label, const char* name, uint8 size);
/**
 * @brief Selects a font for the arc label by renderer font ID.
 * @param label [in] Arc label view handle.
 * @param fontId [in] Valid font ID in the product's font table.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the font ID is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label or fontId is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ArcLabel_SetFontId(OH_UI_ViewHandle* label, uint16 fontId);
/**
 * @brief Sets the center point of the arc text.
 * @param label [in] Arc label view handle.
 * @param x [in] Horizontal center position in pixels.
 * @param y [in] Vertical center position in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the center is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ArcLabel_SetCenter(OH_UI_ViewHandle* label, int16 x, int16 y);
/**
 * @brief Sets the radius of the arc that carries the text.
 * @param label [in] Arc label view handle.
 * @param radius [in] Positive arc radius in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the radius is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label is invalid or radius is zero.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ArcLabel_SetRadius(OH_UI_ViewHandle* label, uint16 radius);
/**
 * @brief Sets the start and end angles of the arc text.
 * @param label [in] Arc label view handle.
 * @param start [in] Start angle in degrees.
 * @param end [in] End angle in degrees.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the angles are set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ArcLabel_SetAngle(OH_UI_ViewHandle* label, int16 start, int16 end);
/**
 * @brief Sets which side of the arc carries the text.
 * @param label [in] Arc label view handle.
 * @param orientation [in] Arc text orientation.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the orientation is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label or orientation is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ArcLabel_SetOrientation(OH_UI_ViewHandle* label, OH_UI_ArcTextOrientation orientation);
/**
 * @brief Starts the arc label scroll animation.
 * @param label [in] Arc label view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the animation is started.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ArcLabel_Start(OH_UI_ViewHandle* label);
/**
 * @brief Stops the arc label scroll animation.
 * @param label [in] Arc label view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the animation is stopped.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ArcLabel_Stop(OH_UI_ViewHandle* label);
/**
 * @brief Sets the scroll speed of the arc label.
 * @param label [in] Arc label view handle.
 * @param speed [in] Positive scroll speed.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the speed is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label is invalid or speed is zero.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ArcLabel_SetRollSpeed(OH_UI_ViewHandle* label, uint16 speed);
/**
 * @brief Sets how many times the arc label text scrolls.
 * @param label [in] Arc label view handle.
 * @param count [in] Scroll repeat count.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the count is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if label is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ArcLabel_SetRollCount(OH_UI_ViewHandle* label, uint16 count);

/* ===== F component group: RepeatButton / LabelButton / ExtendImageView / Axis ===== */

/**
 * @brief Creates a repeat button.
 *
 * A repeat button continuously fires click events while pressed and held.
 * Destroy it with {@link OH_UI_View_Delete}. The base button API
 * ({@link OH_UI_Button_SetImageSrc}, {@link OH_UI_Button_Disable},
 * {@link OH_UI_Button_Enable}) applies to it.
 *
 * @return Pointer to the created handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_RepeatButton_Create(void);

/**
 * @brief Sets the interval between two consecutive click events of a repeat button.
 *
 * @param button [in] Handle from {@link OH_UI_RepeatButton_Create}.
 * @param interval [in] Interval in engine ticks.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the interval is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the button is invalid or interval is zero.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_RepeatButton_SetInterval(OH_UI_ViewHandle* button, uint16 interval);

/**
 * @brief Obtains the interval between two consecutive click events of a repeat button.
 *
 * @param button [in] Handle from {@link OH_UI_RepeatButton_Create}.
 * @param interval [out] Output pointer to receive the interval.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the interval is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the button or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_RepeatButton_GetInterval(OH_UI_ViewHandle* button, uint16* interval);

/**
 * @brief Creates a label button (a button that renders a text label).
 *
 * Destroy it with {@link OH_UI_View_Delete}. The base button API applies to it.
 *
 * @return Pointer to the created handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_LabelButton_Create(void);

/**
 * @brief Sets the label text of a label button.
 *
 * @param button [in] Handle from {@link OH_UI_LabelButton_Create}.
 * @param text [in] Null-terminated text string.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the button is invalid or text is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_LabelButton_SetText(OH_UI_ViewHandle* button, const char* text);

/**
 * @brief Obtains the label text of a label button.
 *
 * @param button [in] Handle from {@link OH_UI_LabelButton_Create}.
 * @param text [out] Output buffer to receive the text.
 * @param size [in] Size of the output buffer in bytes.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text is copied.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the button or buffer is invalid,
 *         size is zero or too small, or copying fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_LabelButton_GetText(OH_UI_ViewHandle* button, char* text, uint32 size);

/**
 * @brief Sets the position of the label relative to the button holding it.
 *
 * @param button [in] Handle from {@link OH_UI_LabelButton_Create}.
 * @param x [in] Horizontal offset of the label.
 * @param y [in] Vertical offset of the label.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the label position is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the button is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_LabelButton_SetLabelPosition(OH_UI_ViewHandle* button, int16 x, int16 y);

/**
 * @brief Sets the text alignment of a label button's label.
 *
 * @param button [in] Handle from {@link OH_UI_LabelButton_Create}.
 * @param align [in] The text alignment mode.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if alignment is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the button or alignment is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_LabelButton_SetAlign(OH_UI_ViewHandle* button, OH_UI_TextAlign align);

/**
 * @brief Sets the text direction (LTR/RTL) of a label button's label.
 *
 * @param button [in] Handle from {@link OH_UI_LabelButton_Create}.
 * @param direct [in] The text direction.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if text direction is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the button or direction is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_LabelButton_SetDirect(OH_UI_ViewHandle* button, OH_UI_TextDirect direct);

/**
 * @brief Sets a single label style key on a label button.
 *
 * Mirrors {@link OH_UI_View_SetStyleEx}; the value is applied to the label's
 * own style (not the button background).
 *
 * @param button [in] Handle from {@link OH_UI_LabelButton_Create}.
 * @param key [in] Style key.
 * @param value [in] Style value.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the label style is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the button or style key is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_LabelButton_SetLabelStyle(OH_UI_ViewHandle* button, OH_UI_StyleKey key, int64 value);

/**
 * @brief Sets the text color of a label button's label.
 *
 * @param button [in] Handle from {@link OH_UI_LabelButton_Create}.
 * @param color [in] Color value in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the text color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the button is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_LabelButton_SetTextColor(OH_UI_ViewHandle* button, uint32 color);

/**
 * @brief Sets the font of a label button's label.
 *
 * @param button [in] Handle from {@link OH_UI_LabelButton_Create}.
 * @param name [in] Null-terminated font name string.
 * @param size [in] Font size in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the font is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the button or name is invalid or size is zero.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_LabelButton_SetFont(OH_UI_ViewHandle* button, const char* name, uint8 size);

/**
 * @brief Creates an extend image view.
 *
 * An extend image view behaves like {@link OH_UI_Image_Create} but additionally
 * supports binding a canvas ({@link OH_UI_ExtendImageView_SetCanvas}) for
 * composite drawing (e.g. GIF over a canvas). Destroy it with
 * {@link OH_UI_View_Delete}. The base image API
 * ({@link OH_UI_Image_SetResizeMode}, {@link OH_UI_Image_SetAutoEnable}) applies.
 *
 * @return Pointer to the created handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_ExtendImageView_Create(void);

/**
 * @brief Sets the image source path of an extend image view.
 *
 * @param image [in] Handle from {@link OH_UI_ExtendImageView_Create}.
 * @param path [in] Null-terminated file path of the image resource.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the source is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the image is invalid or path is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ExtendImageView_SetSource(OH_UI_ViewHandle* image, const char* path);

/**
 * @brief Replaces the image source of an extend image view with a copy of a
 *     packed bitmap.
 *
 * Ownership follows {@link OH_UI_Image_SetBitmap}: the pixel buffer is deep
 * copied and owned by the view for its lifetime.
 *
 * @param image [in] Handle from {@link OH_UI_ExtendImageView_Create}.
 * @param header [in] Pixel layout descriptor.
 * @param pixels [in] Packed pixel data.
 * @param size [in] Size of the pixel data in bytes.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the bitmap is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the image, header or pixel data is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if copying or storing the bitmap runs out of memory.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ExtendImageView_SetBitmap(OH_UI_ViewHandle* image, const OH_UI_ImageHeader* header,
    const uint8* pixels, uint32 size);

/**
 * @brief Binds a canvas view to an extend image view for composite drawing.
 *
 * The binding is non-owning: the canvas handle remains owned by the caller and
 * is NOT destroyed when the image view is destroyed. Before destroying the
 * canvas, the caller MUST unbind it by passing NULL, otherwise the image view
 * would hold a dangling pointer.
 *
 * @param image [in] Handle from {@link OH_UI_ExtendImageView_Create}.
 * @param canvas [in] Canvas view handle to bind, or NULL to unbind a previously
 *     bound canvas.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the canvas is bound or unbound.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the image is invalid or the non-NULL canvas is not a canvas.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ExtendImageView_SetCanvas(OH_UI_ViewHandle* image, OH_UI_ViewHandle* canvas);

/**
 * @brief Creates an X axis view for use with a chart.
 *
 * Destroy it with {@link OH_UI_View_Delete}. The shared axis setters
 * ({@link OH_UI_Axis_SetMarkNum}, {@link OH_UI_Axis_SetMarkInterval},
 * {@link OH_UI_Axis_SetLineColor}, {@link OH_UI_Axis_SetDataRange},
 * {@link OH_UI_Axis_SetEnableReverse}) apply to both X and Y axes.
 *
 * @return Pointer to the created handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_XAxis_Create(void);

/**
 * @brief Creates a Y axis view for use with a chart.
 *
 * Destroy it with {@link OH_UI_View_Delete}. The shared axis setters apply.
 *
 * @return Pointer to the created handle, or NULL on failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_YAxis_Create(void);

/**
 * @brief Sets the number of scale marks on an axis.
 *
 * @param axis [in] Handle from {@link OH_UI_XAxis_Create} or {@link OH_UI_YAxis_Create}.
 * @param count [in] Number of scale marks.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the mark count is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the axis is invalid, count is zero
 *         or exceeds the axis screen dimension.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Axis_SetMarkNum(OH_UI_ViewHandle* axis, uint16 count);

/**
 * @brief Sets the interval between scale marks on an axis.
 *
 * @param axis [in] Handle from {@link OH_UI_XAxis_Create} or {@link OH_UI_YAxis_Create}.
 * @param interval [in] Mark interval.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the interval is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the axis is invalid or interval is not finite and positive.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Axis_SetMarkInterval(OH_UI_ViewHandle* axis, float interval);

/**
 * @brief Sets the line color of an axis.
 *
 * @param axis [in] Handle from {@link OH_UI_XAxis_Create} or {@link OH_UI_YAxis_Create}.
 * @param color [in] Color value in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the line color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the axis is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Axis_SetLineColor(OH_UI_ViewHandle* axis, uint32 color);

/**
 * @brief Sets the data range of an axis.
 *
 * The maximum value must be greater than the minimum value; otherwise the call
 * fails with {@link OH_UI_ERR_INVALID_PARAM}.
 *
 * @param axis [in] Handle from {@link OH_UI_XAxis_Create} or {@link OH_UI_YAxis_Create}.
 * @param min [in] Minimum value.
 * @param max [in] Maximum value.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the range is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the axis is invalid or native SetDataRange rejects the range.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Axis_SetDataRange(OH_UI_ViewHandle* axis, uint16 min, uint16 max);

/**
 * @brief Enables or disables reverse direction of an axis.
 *
 * Maps to the native UIAxis::EnableReverse.
 *
 * @param axis [in] Handle from {@link OH_UI_XAxis_Create} or {@link OH_UI_YAxis_Create}.
 * @param enable [in] True to enable reverse, false to disable.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if reverse mode is configured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the axis is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Axis_SetEnableReverse(OH_UI_ViewHandle* axis, boolean enable);

#ifdef __cplusplus
}
#endif

#include "oh_ui_analog_clock.h"
#include "oh_ui_chart.h"
#include "oh_ui_core_ext.h"
#include "oh_ui_digital_clock.h"
#include "oh_ui_image_animator.h"
#include "oh_ui_list_ext.h"
#include "oh_ui_qrcode.h"
#include "oh_ui_radio.h"
#include "oh_ui_spannable.h"
#include "oh_ui_tabs.h"
#include "oh_ui_video.h"

#endif /* OH_UI_VIEW_H */

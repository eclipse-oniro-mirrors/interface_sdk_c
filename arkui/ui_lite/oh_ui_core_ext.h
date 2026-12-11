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
 * @file oh_ui_core_ext.h
 * @brief ArkUI Lite C API core extensions: view touch/long-press/drag events,
 *     global capabilities (screen size / point injection / FPS log),
 *     parent-container alignment, toggle change callback, progress
 *     step/direction, and single-point supplements (TimePicker read-back,
 *     EditText input-type getter, one-shot move/resize animation,
 *     TextureMapper source, view border convenience setters).
 *
 * This header only declares symbols added on top of {@link oh_ui_view.h}.
 * It is a pure extension: applications that already include "oh_ui_view.h"
 * keep compiling unchanged. The already-published 240 OH_UI_* symbols are
 * not redefined here.
 *
 * Design conventions (identical to oh_ui_view.h):
 * - Types use oh_types.h aliases (int32 / uint32 / uint16 / boolean).
 * - Colors are packed ARGB uint32 (alpha<<24 | red<<16 | green<<8 | blue).
 * - Callbacks carry NO userData (matches the existing OH_UI_OnChangeCallback
 *   style). Pass NULL to unregister.
 * - Create returns a handle or NULL; getters use out-params + OH_UI_ErrCode.
 * - Lifecycle: Create/Destroy are symmetric; borrowed pointers are documented.
 *
 * @syscap SystemCapability.ArkUI.ArkUI.Lite
 * @include <arkui/oh_ui_core_ext.h>
 * @library libohui_lite.so
 * @kit ArkUI
 * @since 26.0.1
 */

#ifndef OH_UI_CORE_EXT_H
#define OH_UI_CORE_EXT_H

#include "oh_ui_view.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Touch phase delivered to {@link OH_UI_OnTouchCallback}.
 *
 * Values are stable and match the native press/release/cancel sequence.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Touch press phase.
     * @since 26.0.1
     */
    OH_UI_TOUCH_PHASE_PRESS = 0,
    /**
     * @brief Touch release phase.
     * @since 26.0.1
     */
    OH_UI_TOUCH_PHASE_RELEASE = 1,
    /**
     * @brief Touch cancel phase.
     * @since 26.0.1
     */
    OH_UI_TOUCH_PHASE_CANCEL = 2,
} OH_UI_TouchPhase;

/**
 * @brief Touch callback: coordinates are screen coordinates (same unit as
 *     {@link OH_UI_View_SetPosition}).
 *
 * @param view [in] Borrowed handle of the view that received the touch. Do not
 *     delete it inside the callback.
 * @param phase [in] Press / release / cancel.
 * @param x [in] Screen x coordinate.
 * @param y [in] Screen y coordinate.
 * @since 26.0.1
 */
typedef void (*OH_UI_OnTouchCallback)(OH_UI_ViewHandle* view, OH_UI_TouchPhase phase, int32 x, int32 y);

/**
 * @brief Long-press callback: triggered once after the framework long-press
 *     threshold (~800ms) is reached. Coordinates are screen coordinates.
 *
 * @param view [in] Borrowed handle of the view.
 * @param x [in] Screen x coordinate.
 * @param y [in] Screen y coordinate.
 * @since 26.0.1
 */
typedef void (*OH_UI_OnLongPressCallback)(OH_UI_ViewHandle* view, int32 x, int32 y);

/**
 * @brief Drag phase delivered to {@link OH_UI_OnDragCallback}.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Drag has started.
     * @since 26.0.1
     */
    OH_UI_DRAG_PHASE_START = 0,
    /**
     * @brief Drag is in progress.
     * @since 26.0.1
     */
    OH_UI_DRAG_PHASE_DRAG = 1,
    /**
     * @brief Drag has ended.
     * @since 26.0.1
     */
    OH_UI_DRAG_PHASE_END = 2,
} OH_UI_DragPhase;

/**
 * @brief Drag direction. Values match the native DragEvent direction codes
 *     (0=L->R, 1=R->L, 2=T->B, 3=B->T) so example code is inter-operable.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Drag from left to right.
     * @since 26.0.1
     */
    OH_UI_DRAG_DIR_LEFT_TO_RIGHT = 0,
    /**
     * @brief Drag from right to left.
     * @since 26.0.1
     */
    OH_UI_DRAG_DIR_RIGHT_TO_LEFT = 1,
    /**
     * @brief Drag from top to bottom.
     * @since 26.0.1
     */
    OH_UI_DRAG_DIR_TOP_TO_BOTTOM = 2,
    /**
     * @brief Drag from bottom to top.
     * @since 26.0.1
     */
    OH_UI_DRAG_DIR_BOTTOM_TO_TOP = 3,
} OH_UI_DragDirection;

/**
 * @brief Drag callback.
 *
 * Only delivered for views on which {@link OH_UI_View_SetDraggable} has been
 * called with draggable=true (framework semantics). dx/dy are the incremental
 * delta of THIS drag step (current minus last position), signed.
 *
 * @param view [in] Borrowed handle of the view being dragged.
 * @param phase [in] START / DRAG / END.
 * @param direction [in] Dominant direction of the whole drag gesture.
 * @param dx [in] Incremental x delta of this step.
 * @param dy [in] Incremental y delta of this step.
 * @since 26.0.1
 */
typedef void (*OH_UI_OnDragCallback)(OH_UI_ViewHandle* view, OH_UI_DragPhase phase,
                                     OH_UI_DragDirection direction, int32 dx, int32 dy);

/**
 * @brief Screen-space coordinates and step delta from one drag event, in pixels.
 * @since 26.0.1
 */
typedef struct {
    /**
     * @brief Current drag phase.
     * @since 26.0.1
     */
    OH_UI_DragPhase phase;
    /**
     * @brief Current drag direction.
     * @since 26.0.1
     */
    OH_UI_DragDirection direction;
    /**
     * @brief Current pointer X coordinate.
     * @since 26.0.1
     */
    int32 currentX;
    /**
     * @brief Current pointer Y coordinate.
     * @since 26.0.1
     */
    int32 currentY;
    /**
     * @brief Drag start X coordinate.
     * @since 26.0.1
     */
    int32 startX;
    /**
     * @brief Drag start Y coordinate.
     * @since 26.0.1
     */
    int32 startY;
    /**
     * @brief Previous pointer X coordinate.
     * @since 26.0.1
     */
    int32 lastX;
    /**
     * @brief Previous pointer Y coordinate.
     * @since 26.0.1
     */
    int32 lastY;
    /**
     * @brief Pointer X coordinate from two samples ago.
     * @since 26.0.1
     */
    int32 preLastX;
    /**
     * @brief Pointer Y coordinate from two samples ago.
     * @since 26.0.1
     */
    int32 preLastY;
    /**
     * @brief Horizontal delta since the previous sample.
     * @since 26.0.1
     */
    int32 dx;
    /**
     * @brief Vertical delta since the previous sample.
     * @since 26.0.1
     */
    int32 dy;
} OH_UI_DragEventInfo;

/**
 * @brief Receives the absolute coordinates of a drag step.
 * @param view [in] Borrowed view handle.
 * @param event [in] Borrowed drag data, valid during the callback. Copy it to retain the samples.
 * @since 26.0.1
 */
typedef void (*OH_UI_OnDragCallbackEx)(OH_UI_ViewHandle* view, const OH_UI_DragEventInfo* event);

/**
 * @brief Registers a touch listener on a view.
 *
 * Registering a touch listener does NOT suppress {@link OH_UI_View_SetOnClick};
 * click and touch are independent listener slots and both fire when applicable.
 * Pass NULL to unregister. Re-registration replaces the previous callback
 * (idempotent).
 *
 * @param view [in] View handle.
 * @param cb [in] Touch callback, or NULL to remove.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is registered or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if registering the callback fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetOnTouchListener(OH_UI_ViewHandle* view, OH_UI_OnTouchCallback cb);

/**
 * @brief Registers a long-press listener on a view.
 *
 * Pass NULL to unregister. Re-registration replaces the previous callback.
 * Does not affect click or touch listeners.
 *
 * @param view [in] View handle.
 * @param cb [in] Long-press callback, or NULL to remove.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is registered or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if registering the callback fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetOnLongPressListener(OH_UI_ViewHandle* view, OH_UI_OnLongPressCallback cb);

/**
 * @brief Registers a drag listener on a view.
 *
 * The callback is only delivered while the view is draggable
 * ({@link OH_UI_View_SetDraggable}). Pass NULL to unregister.
 *
 * @param view [in] View handle.
 * @param cb [in] Drag callback, or NULL to remove.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is registered or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if registering the callback fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetOnDragListener(OH_UI_ViewHandle* view, OH_UI_OnDragCallback cb);


/**
 * @brief Registers a drag callback carrying screen-space coordinates.
 *
 * Enable dragging with OH_UI_View_SetDraggable. The original drag callback runs first
 * when both callbacks are registered. Each registration can be cleared independently.
 *
 * @param view [in] View handle.
 * @param cb [in] Callback, or NULL to unregister it.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is registered or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if registering the callback fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetOnDragListenerEx(OH_UI_ViewHandle* view, OH_UI_OnDragCallbackEx cb);

/**
 * @brief Enables or disables dragging for a view.
 *
 * Matches framework UIView::SetDraggable semantics: setting draggable=true
 * clears the dragParentInstead flag. Drag events are only delivered to views
 * with draggable=true.
 *
 * @param view [in] View handle.
 * @param draggable [in] True to make the view draggable.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if dragging is configured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetDraggable(OH_UI_ViewHandle* view, boolean draggable);

/**
 * @brief When true, drag gestures on this view are forwarded to its parent
 *     instead of consumed here (framework UIView::SetDragParentInstead).
 *
 * @param view [in] View handle.
 * @param dragParentInstead [in] True to forward drags to the parent.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if drag forwarding is configured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetDragParentInstead(OH_UI_ViewHandle* view, boolean dragParentInstead);

/**
 * @brief Obtains the screen size in logical pixels (the same unit used by
 *     {@link OH_UI_View_SetPosition} / {@link OH_UI_View_SetSize}).
 *
 * @param width [out] Output pointer for screen width.
 * @param height [out] Output pointer for screen height.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the screen size is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if either output pointer is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_GetScreenSize(int32* width, int32* height);

/**
 * @brief Enables or disables the render FPS log.
 *
 * On the window backend, the renderer measures successful buffer submissions
 * and emits one "RenderFPS: x.xx" line per sample of at least one second.
 * Idle periods produce no samples. A gap longer than one second restarts
 * the measurement with the next successful submission.
 *
 * @param enable [in] True to enable, false to disable.
 * @since 26.0.1
 */
void OH_UI_EnableFPSLog(boolean enable);

/**
 * @brief One injected pointer sample.
 * @since 26.0.1
 */
typedef struct {
    /**
     * @brief Screen x coordinate.
     * @since 26.0.1
     */
    int32 x;
    /**
     * @brief Screen y coordinate.
     * @since 26.0.1
     */
    int32 y;
    /**
     * @brief Raw input state: 1 = press, 0 = release.
     * @since 26.0.1
     */
    int32 state;
} OH_UI_PointData;

/**
 * @brief Injects a sequence of pointer samples for test/automation.
 *
 * Samples go through the native pointer dispatcher and view hit-testing.
 * On the window backend, the window bound to the application root view
 * receives the samples. Call on the UI thread.
 *
 * Injection requires a debug build (ENABLE_DEBUG).
 *
 * @param points [in] Array of samples copied during the call. Each coordinate
 *     must fit a signed 16-bit integer, and each state must be 0 or 1.
 * @param count [in] Number of samples, greater than zero.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if all samples are injected.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if samples are invalid or the queue rejects the event.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if injection is unavailable or the
 *         application root view has no window on the window backend.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating the sample array fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_InjectPointEvent(const OH_UI_PointData* points, uint16 count);

/**
 * @brief Nine-grid alignment within the parent's content rect.
 *
 * Values are stable (0..8) and match the SRC enum order so example code is
 * inter-operable.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Aligned to the top start of the parent.
     * @since 26.0.1
     */
    OH_UI_ALIGN_IN_PARENT_TOP_START = 0,
    /**
     * @brief Aligned to the top center of the parent.
     * @since 26.0.1
     */
    OH_UI_ALIGN_IN_PARENT_TOP_CENTER = 1,
    /**
     * @brief Aligned to the top end of the parent.
     * @since 26.0.1
     */
    OH_UI_ALIGN_IN_PARENT_TOP_END = 2,
    /**
     * @brief Aligned to the center start of the parent.
     * @since 26.0.1
     */
    OH_UI_ALIGN_IN_PARENT_CENTER_START = 3,
    /**
     * @brief Centered in the parent.
     * @since 26.0.1
     */
    OH_UI_ALIGN_IN_PARENT_CENTER = 4,
    /**
     * @brief Aligned to the center end of the parent.
     * @since 26.0.1
     */
    OH_UI_ALIGN_IN_PARENT_CENTER_END = 5,
    /**
     * @brief Aligned to the bottom start of the parent.
     * @since 26.0.1
     */
    OH_UI_ALIGN_IN_PARENT_BOTTOM_START = 6,
    /**
     * @brief Aligned to the bottom center of the parent.
     * @since 26.0.1
     */
    OH_UI_ALIGN_IN_PARENT_BOTTOM_CENTER = 7,
    /**
     * @brief Aligned to the bottom end of the parent.
     * @since 26.0.1
     */
    OH_UI_ALIGN_IN_PARENT_BOTTOM_END = 8,
} OH_UI_AlignInParent;

/**
 * @brief Aligns a view within its parent's content rect (one-shot geometry).
 *
 * This is a ONE-TIME position calculation against the current parent content
 * rect, NOT a persistent layout constraint. Subsequent parent or child size
 * changes do NOT re-flow the view. Call again to re-align.
 *
 * @param view [in] View handle. Must have a parent. The RootView itself is
 *     rejected (it has no parent).
 * @param align [in] Nine-grid anchor.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the view is aligned.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid, has no
 *         parent, is the root, or align is out of range.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetAlignInParent(OH_UI_ViewHandle* view, OH_UI_AlignInParent align);

/**
 * @brief Toggle state change callback.
 *
 * Invoked only on USER-interaction flips (click). Programmatic state changes
 * via {@link OH_UI_Toggle_SetState} do NOT trigger this callback (consistent
 * with EditText_SetText not firing its change listener).
 *
 * @param view [in] Borrowed handle of the toggle.
 * @param state [in] New state (true = ON).
 * @since 26.0.1
 */
typedef void (*OH_UI_OnToggleChangeCallback)(OH_UI_ViewHandle* view, boolean state);

/**
 * @brief Registers a callback invoked when the toggle is flipped by the user.
 *
 * Pass NULL to unregister. Re-registration replaces the previous callback.
 *
 * @param toggle [in] Toggle handle from {@link OH_UI_Toggle_Create}.
 * @param cb [in] Callback, or NULL to remove.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is registered or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if toggle is not a toggle view.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if registering the callback fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Toggle_SetOnChangeListener(OH_UI_ViewHandle* toggle, OH_UI_OnToggleChangeCallback cb);

/**
 * @brief Progress fill direction (BoxProgress only).
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Progress grows from left to right.
     * @since 26.0.1
     */
    OH_UI_PROGRESS_DIR_LEFT_TO_RIGHT = 0,
    /**
     * @brief Progress grows from right to left.
     * @since 26.0.1
     */
    OH_UI_PROGRESS_DIR_RIGHT_TO_LEFT = 1,
    /**
     * @brief Progress grows from top to bottom.
     * @since 26.0.1
     */
    OH_UI_PROGRESS_DIR_TOP_TO_BOTTOM = 2,
    /**
     * @brief Progress grows from bottom to top.
     * @since 26.0.1
     */
    OH_UI_PROGRESS_DIR_BOTTOM_TO_TOP = 3,
} OH_UI_ProgressDirection;

/**
 * @brief Sets the quantization step of a progress bar.
 *
 * When a step > 1 is configured, {@link OH_UI_Progress_SetValue} quantizes the
 * displayed value down to the nearest step multiple (relative to rangeMin) so
 * that, e.g., step=10 and value=15 render as 10. When no step is configured
 * (default step 1), {@link OH_UI_Progress_SetValue} keeps its original
 * behavior unchanged. Calling SetStep also immediately re-quantizes the
 * current displayed value.
 *
 * Applies to both BoxProgress and CircleProgress (both inherit
 * UIAbstractProgress::SetStep).
 *
 * @param progress [in] Progress handle.
 * @param step [in] Step value (must be > 0).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the step is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if progress is invalid or step is zero.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Progress_SetStep(OH_UI_ViewHandle* progress, uint32 step);

/**
 * @brief Sets the fill direction of a BoxProgress.
 *
 * @param progress [in] Box progress handle.
 * @param direction [in] Fill direction.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the fill direction is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if progress is invalid or not a BoxProgress.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if progress is a CircleProgress.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Progress_SetDirection(OH_UI_ViewHandle* progress, OH_UI_ProgressDirection direction);

/**
 * @brief Sets the fill direction of a Slider.
 *
 * A UISlider is a UIBoxProgress subclass and inherits its four-direction fill
 * support ({@link OH_UI_ProgressDirection}). The default direction is
 * LEFT_TO_RIGHT.
 *
 * @param slider [in] Slider handle from {@link OH_UI_Slider_Create}.
 * @param direction [in] Fill direction.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the fill direction is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if slider is not a slider view.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Slider_SetDirection(OH_UI_ViewHandle* slider, OH_UI_ProgressDirection direction);

/**
 * @brief Gets the fill direction of a Slider.
 *
 * @param slider [in] Slider handle from {@link OH_UI_Slider_Create}.
 * @param direction [out] Receives the current fill direction.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the fill direction is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if slider is invalid or direction is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Slider_GetDirection(OH_UI_ViewHandle* slider, OH_UI_ProgressDirection* direction);

/**
 * @brief Reads back the currently selected time of a TimePicker as
 *     "hour:minute[:second]" (seconds present only when enabled via
 *     {@link OH_UI_TimePicker_EnableSecond}).
 *
 * The reported length (outLen, when non-NULL) ALWAYS includes the
 * terminating NUL, so a buffer of exactly outLen bytes is sufficient.
 * A zero bufLen is permitted when buf is NULL to query the required length.
 *
 * @param timePicker [in] Time picker handle.
 * @param buf [out] Output buffer, or NULL to only query the required length.
 * @param bufLen [in] Capacity of buf in bytes (ignored when buf is NULL).
 * @param outLen [out] Required length INCLUDING the NUL terminator. May be
 *     NULL if only writing into buf.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the value is copied or the length queried.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if timePicker is invalid, buf is
 *         too small, or copying fails; no partial value is written to buf.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TimePicker_GetSelected(OH_UI_ViewHandle* timePicker, char* buf, uint32 bufLen, uint32* outLen);

/**
 * @brief Gets the input type previously set via
 *     {@link OH_UI_EditText_SetInputType}.
 *
 * Because the native framework only models TEXT/PASSWORD, NUMBER is tracked
 * wrapper-side so that a value set as NUMBER reads back as NUMBER
 * (distinguishable from NORMAL); the runtime keyboard for NUMBER falls back
 * to the text input method on this baseline (documented limitation).
 *
 * @param editText [in] EditText handle.
 * @param type [out] Receives the input type.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the input type is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if editText is invalid or type is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_EditText_GetInputType(OH_UI_ViewHandle* editText, OH_UI_InputType* type);

/**
 * @brief Runs a one-shot LINEAR position animation to (x, y) over ms
 *     milliseconds.
 *
 * The animator is created internally and bound to view; it is cancelled
 * automatically if the view is deleted mid-animation, and is cleaned up on
 * completion or replacement. A subsequent MoveTo/ResizeTo cancels any in-fly
 * one-shot on the same view. ms == 0 snaps to the target immediately
 * (no animator).
 *
 * @param view [in] View handle.
 * @param x [in] Target x coordinate.
 * @param y [in] Target y coordinate.
 * @param ms [in] Duration in milliseconds.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the animation is started or position set immediately.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid or ms is zero
 *         and the target position is outside signed 16-bit coordinates.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating animation state or the animator fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Animator_MoveTo(OH_UI_ViewHandle* view, int32 x, int32 y, uint32 ms);

/**
 * @brief Runs a one-shot LINEAR size animation to (w, h) over ms.
 *
 * Same lifecycle contract as {@link OH_UI_Animator_MoveTo}.
 *
 * @param view [in] View handle.
 * @param w [in] Target width.
 * @param h [in] Target height.
 * @param ms [in] Duration in milliseconds.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the animation is started or size set immediately.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid or ms is zero
 *         and a target dimension is outside 0..32767.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating animation state or the animator fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Animator_ResizeTo(OH_UI_ViewHandle* view, int32 w, int32 h, uint32 ms);

/**
 * @brief Sets the texture image source of a TextureMapper.
 *
 * TextureMapper is an ImageView subclass; this exposes the image source so a
 * mapper created via {@link OH_UI_TextureMapper_Create}(void) can be given a
 * texture without reconstructing it. The existing Create(void) signature is
 * preserved for compatibility.
 *
 * @param mapper [in] TextureMapper handle.
 * @param path [in] Null-terminated image file path (borrowed during the call; the
 *     native view copies/decodes it).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the source is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if mapper is invalid or path is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_TextureMapper_SetSource(OH_UI_ViewHandle* mapper, const char* path);

/**
 * @brief Convenience setter: rounded corner radius of any view.
 *
 * Delegates to {@link OH_UI_View_SetStyleEx} with
 * {@link OH_UI_STYLE_BORDER_RADIUS}.
 *
 * @param view [in] View handle.
 * @param radius [in] Corner radius in pixels (>= 0).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the radius is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid or radius is negative.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetBorderRadius(OH_UI_ViewHandle* view, int32 radius);

/**
 * @brief Convenience setter: border width of any view.
 *
 * Delegates to {@link OH_UI_View_SetStyleEx} with
 * {@link OH_UI_STYLE_BORDER_WIDTH}.
 *
 * @param view [in] View handle.
 * @param width [in] Border width in pixels (>= 0).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the width is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid or width is negative.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetBorderWidth(OH_UI_ViewHandle* view, int32 width);

/**
 * @brief Screen shape reported by {@link OH_UI_Screen_GetShape}.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Rectangular screen.
     * @since 26.0.1
     */
    OH_UI_SCREEN_RECTANGLE = 0,
    /**
     * @brief Circular screen.
     * @since 26.0.1
     */
    OH_UI_SCREEN_CIRCLE = 1,
} OH_UI_ScreenShape;

/**
 * @brief Opaque owned screenshot. Release it with {@link OH_UI_Screen_FreeBitmap}.
 * @since 26.0.1
 */
typedef struct OH_UI_ScreenBitmap OH_UI_ScreenBitmap;

/**
 * @brief Gets the screen shape.
 * @param shape [out] Receives the current screen shape; must not be NULL.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the shape is obtained.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if shape is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Screen_GetShape(OH_UI_ScreenShape* shape);

/**
 * @brief Captures the screen if a platform capture backend is available.
 * @param bitmap [out] Receives an owned screenshot on success; must not be NULL.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if a screenshot was captured.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if bitmap is NULL.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if the screenshot object cannot be allocated.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if capture fails or no pixel data is available.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Screen_Capture(OH_UI_ScreenBitmap** bitmap);

/**
 * @brief Gets pixels owned by the screenshot, valid until it is freed.
 * @param bitmap [in] Screenshot returned by OH_UI_Screen_Capture.
 * @param header [out] Receives the image dimensions and pixel format.
 * @param pixels [out] Receives a borrowed pointer to the screenshot pixels.
 * @param size [out] Receives the pixel data size in bytes.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} on success.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if any argument is NULL.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if the captured pixel format is unsupported.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ScreenBitmap_GetData(const OH_UI_ScreenBitmap* bitmap, OH_UI_ImageHeader* header,
    const uint8** pixels, uint32* size);

/**
 * @brief Frees a screenshot returned by {@link OH_UI_Screen_Capture}.
 * @param bitmap [in] Screenshot to free; NULL is accepted.
 * @since 26.0.1
 */
void OH_UI_Screen_FreeBitmap(OH_UI_ScreenBitmap* bitmap);

/**
 * @brief Opaque periodic timer.
 * @since 26.0.1
 */
typedef struct OH_UI_Timer OH_UI_Timer;

/**
 * @brief Callback invoked by a periodic timer.
 * @param timer [in] Timer that triggered the callback.
 * @param userData [in] Caller-provided data from OH_UI_Timer_Create.
 * @since 26.0.1
 */
typedef void (*OH_UI_TimerCallback)(OH_UI_Timer* timer, void* userData);

/**
 * @brief Starts a periodic timer that runs on the graphics task loop, independent of animations.
 *     Create and Delete must run on that same UI thread. Callbacks may delete timers.
 *     periodMs must be positive. The first callback is eligible after one period.
 * @param periodMs [in] Positive timer period in milliseconds.
 * @param callback [in] Callback to invoke on each period; must not be NULL.
 * @param userData [in] Opaque caller data passed to the callback; may be NULL.
 * @return Pointer to the new timer, or NULL if arguments are invalid or allocation fails.
 * @since 26.0.1
 */
OH_UI_Timer* OH_UI_Timer_Create(uint32 periodMs, OH_UI_TimerCallback callback, void* userData);

/**
 * @brief Deletes a timer on the UI thread.
 * @param timer [in] Timer to delete; NULL is accepted.
 * @since 26.0.1
 */
void OH_UI_Timer_Delete(OH_UI_Timer* timer);

/**
 * @brief Rotates the view by angle degrees about the pivot in pixels.
 * @param view [in] View handle.
 * @param angle [in] Signed angle in degrees.
 * @param pivotX [in] Horizontal pivot in pixels.
 * @param pivotY [in] Vertical pivot in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the view is rotated.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view or pivot coordinates are invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_Rotate(OH_UI_ViewHandle* view, int16 angle, float pivotX, float pivotY);

/**
 * @brief Applies axis scale factors about a pivot in pixels.
 * @param view [in] View handle.
 * @param scaleX [in] Finite horizontal scale factor.
 * @param scaleY [in] Finite vertical scale factor.
 * @param pivotX [in] Horizontal pivot in pixels.
 * @param pivotY [in] Vertical pivot in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the view is scaled.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view, scale factors or pivot coordinates are invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_Scale(OH_UI_ViewHandle* view, float scaleX, float scaleY, float pivotX, float pivotY);

/**
 * @brief Translates the view by the specified pixel offsets.
 * @param view [in] View handle.
 * @param x [in] Horizontal offset in pixels.
 * @param y [in] Vertical offset in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the view is translated.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_Translate(OH_UI_ViewHandle* view, int16 x, int16 y);

/**
 * @brief Restores the untransformed rectangle.
 * @param view [in] View handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the transform is reset.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_ResetTransform(OH_UI_ViewHandle* view);

/**
 * @brief Sets the view opacity.
 * @param view [in] View handle.
 * @param opacity [in] Opacity from 0 (transparent) to 255 (opaque).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if opacity is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetOpacity(OH_UI_ViewHandle* view, uint8 opacity);

/**
 * @brief Sets the stacking order among sibling views.
 * @param view [in] View handle.
 * @param index [in] Z index. A larger value draws above a smaller one.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the z-index is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetZIndex(OH_UI_ViewHandle* view, int16 index);

/**
 * @brief Sets the camera distance used by perspective transforms.
 * @param view [in] View handle.
 * @param distance [in] Positive camera distance in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the camera distance is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view is invalid or distance is not positive.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetCameraDistance(OH_UI_ViewHandle* view, int16 distance);

/**
 * @brief Sets the width using the parent width at the time of the call.
 * @param view [in] View handle.
 * @param ratio [in] Ratio strictly between 0 and 1. The parent dimension must exceed 1 pixel.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the width ratio is applied.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view or ratio is invalid
 *         or the parent width is at most one pixel.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetWidthPercent(OH_UI_ViewHandle* view, float ratio);

/**
 * @brief Sets the height using the parent height at the time of the call.
 * @param view [in] View handle.
 * @param ratio [in] Ratio strictly between 0 and 1. The parent dimension must exceed 1 pixel.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the height ratio is applied.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view or ratio is invalid
 *         or the parent height is at most one pixel.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetHeightPercent(OH_UI_ViewHandle* view, float ratio);

/**
 * @brief Sets the horizontal position using the parent width at the time of the call.
 * @param view [in] View handle.
 * @param ratio [in] Ratio strictly between 0 and 1. The parent dimension must exceed 1 pixel.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the horizontal ratio is applied.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view or ratio is invalid
 *         or the parent width is at most one pixel.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetXPercent(OH_UI_ViewHandle* view, float ratio);

/**
 * @brief Sets the vertical position using the parent height at the time of the call.
 * @param view [in] View handle.
 * @param ratio [in] Ratio strictly between 0 and 1. The parent dimension must exceed 1 pixel.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the vertical ratio is applied.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view or ratio is invalid
 *         or the parent height is at most one pixel.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetYPercent(OH_UI_ViewHandle* view, float ratio);

/**
 * @brief Replaces the transform using a column-major 4 by 4 matrix.
 * @param view [in] View handle.
 * @param matrix [in] Array of finite matrix values, copied within this call.
 * @param count [in] Must be 16.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the matrix is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view or matrix is invalid,
 *         count is not 16, or a value is non-finite.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetTransformMatrix(OH_UI_ViewHandle* view, const float* matrix, uint32 count);

/**
 * @brief A linear gradient color stop.
 * @since 26.0.1
 */
typedef struct {
    /**
     * @brief ARGB color in 0xAARRGGBB form.
     * @since 26.0.1
     */
    uint32 color;
    /**
     * @brief Normalized offset from 0 to 1.
     * @since 26.0.1
     */
    float offset;
} OH_UI_GradientStop;

/**
 * @brief Sets or clears the linear gradient background.
 * @param view [in] View handle.
 * @param angle [in] CSS angle in degrees. Zero points up and 90 points right.
 * @param stops [in] 2 to 16 stops in non-descending offset order. Use NULL and count 0 to clear.
 * @param count [in] Number of stops. The caller retains ownership of the array.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the gradient is set or cleared.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view, angle, stops, count
 *         or stop offsets are invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if gradient allocation or color-stop storage fails.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if component gradients are disabled.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_View_SetLinearGradient(OH_UI_ViewHandle* view, float angle,
    const OH_UI_GradientStop* stops, uint32 count);


#ifdef __cplusplus
}
#endif

#endif /* OH_UI_CORE_EXT_H */

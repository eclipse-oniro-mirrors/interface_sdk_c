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
 * @file oh_ui_image_animator.h
 * @brief Defines the C API for the image animator widget.
 *
 * An image animator cycles through a sequence of images at a specified
 * interval to create a frame animation.
 *
 * @syscap SystemCapability.ArkUI.ArkUI.Lite
 * @include <arkui/oh_ui_image_animator.h>
 * @library libohui_lite.so
 * @kit ArkUI
 * @since 26.0.1
 */

#ifndef OH_UI_IMAGE_ANIMATOR_H
#define OH_UI_IMAGE_ANIMATOR_H

#include "oh_ui_view.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Describes a single frame in an image animator sequence.
 * @since 26.0.1
 */
typedef struct {
    /**
     * @brief Image file path (borrow: caller keeps it alive while the animator is in use).
     * @since 26.0.1
     */
    const char* path;
    /**
     * @brief Image start X position, relative to the animator view.
     * @since 26.0.1
     */
    int32 x;
    /**
     * @brief Image start Y position, relative to the animator view.
     * @since 26.0.1
     */
    int32 y;
    /**
     * @brief Image width in pixels.
     * @since 26.0.1
     */
    int32 width;
    /**
     * @brief Image height in pixels.
     * @since 26.0.1
     */
    int32 height;
} OH_UI_ImageAnimatorItem;

/**
 * @brief Creates an image animator view.
 *
 * @return Pointer to the created handle, or NULL on failure.
 *     Free with {@link OH_UI_View_Delete}.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_ImageAnimator_Create(void);

/**
 * @brief Sets the image sequence for the animator.
 *
 * Both the images array and the path strings within each item are
 * <b>borrowed</b>: the caller must keep them alive until the animator is
 * stopped or destroyed. The wrapper retains an internal copy of the
 * converted frame structure for the animator's lifetime.
 *
 * @param animator [in] Handle from {@link OH_UI_ImageAnimator_Create}.
 * @param images [in] Array of image animator items; keep the paths alive while in use.
 * @param count [in] Number of items in the array (1..255).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the frames are set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view, array, count or any frame is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if frame storage cannot be allocated.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ImageAnimator_SetImages(OH_UI_ViewHandle* animator,
    const OH_UI_ImageAnimatorItem* images, uint32 count);

/**
 * @brief Sets the frame update interval.
 *
 * @param animator [in] Handle from {@link OH_UI_ImageAnimator_Create}.
 * @param ms [in] Interval between frames in milliseconds (0..65535).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the interval is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the view or interval is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ImageAnimator_SetUpdateTime(OH_UI_ViewHandle* animator, uint32 ms);

/**
 * @brief Sets whether the animator repeats infinitely.
 *
 * @param animator [in] Handle from {@link OH_UI_ImageAnimator_Create}.
 * @param repeat [in] True for infinite repeat, false for a fixed number of plays.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the repeat setting is applied.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if animator is not an image animator.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ImageAnimator_SetRepeat(OH_UI_ViewHandle* animator, boolean repeat);

/**
 * @brief Sets the number of playback times.
 *
 * Only effective when {@link OH_UI_ImageAnimator_SetRepeat} was called with
 * false.
 *
 * @param animator [in] Handle from {@link OH_UI_ImageAnimator_Create}.
 * @param times [in] Number of times to play (default 1).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the count is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if animator is not an image animator.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ImageAnimator_SetRepeatTimes(OH_UI_ViewHandle* animator, uint32 times);

/**
 * @brief Starts the animator.
 *
 * @param animator [in] Handle from {@link OH_UI_ImageAnimator_Create}.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the animator is started.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if animator is not an image animator.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ImageAnimator_Start(OH_UI_ViewHandle* animator);

/**
 * @brief Stops the animator.
 *
 * @param animator [in] Handle from {@link OH_UI_ImageAnimator_Create}.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the animator is stopped.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if animator is not an image animator.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_ImageAnimator_Stop(OH_UI_ViewHandle* animator);

#ifdef __cplusplus
}
#endif

#endif /* OH_UI_IMAGE_ANIMATOR_H */

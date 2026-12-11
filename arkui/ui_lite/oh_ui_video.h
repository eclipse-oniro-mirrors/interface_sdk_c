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
 * @file oh_ui_video.h
 * @brief Video component C API for ArkUI Lite.
 *
 * Provides video playback wrapped over the native UIVideo component. The
 * rendering pipeline shares the SurfaceView surface; playback control is
 * delegated to the lite media player.
 *
 * Feature gate:
 * This component is compiled only when the video feature
 * (ui_lite_enable_video_component_config / ENABLE_VIDEO_COMPONENT) is enabled
 * in the ui_lite build. On targets without the feature:
 * - {@link OH_UI_Video_Create} returns NULL.
 * - Every other OH_UI_Video_* API returns {@link OH_UI_ERR_INVALID_PARAM}
 *   when called with a NULL handle.
 *
 * Seek:
 * Seek is intentionally not provided (the underlying UIVideo has no seek
 * capability exposed through this wrapper).
 *
 * Listener ordering:
 * {@link OH_UI_Video_SetEventListener} may be called before or after
 * {@link OH_UI_Video_SetSource}. When called before SetSource, the listener is
 * stored and re-applied internally after the player is prepared so that media
 * callbacks are forwarded correctly.
 *
 * @syscap SystemCapability.ArkUI.ArkUI.Lite
 * @include <arkui/oh_ui_video.h>
 * @library libohui_lite.so
 * @kit ArkUI
 * @since 26.0.1
 */

#ifndef OH_UI_VIDEO_H
#define OH_UI_VIDEO_H

#include "oh_ui_view.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Video event listener callbacks (no userData, D ABI convention).
 *
 * Set the whole struct at once via {@link OH_UI_Video_SetEventListener}.
 * A NULL function pointer member disables that specific notification.
 * Passing a NULL listener struct pointer clears all callbacks.
 * @since 26.0.1
 */
typedef struct {
    /**
     * @brief Called when playback completes; view is the video handle.
     * @param view [in] The video handle.
     * @since 26.0.1
     */
    void (*onComplete)(OH_UI_ViewHandle* view);
    /**
     * @brief Called on playback error: (view, errorType, errorCode).
     *     A synchronous source setup or preparation failure reports errorType 0
     *     and OH_UI_ERR_INVALID_PARAM as errorCode.
     * @param view [in] The video handle.
     * @param errorType [in] The error type.
     * @param errorCode [in] The error code.
     * @since 26.0.1
     */
    void (*onError)(OH_UI_ViewHandle* view, int32 errorType, int32 errorCode);
} OH_UI_VideoEventListener;

/**
 * @brief Creates a video view.
 *
 * @return Pointer to the created video view handle, or NULL when the video
 *     feature is not compiled in or on allocation failure.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_Video_Create(void);

/**
 * @brief Sets the media source path.
 *
 * The path is copied internally (caller may free its buffer immediately after
 * the call returns). Internally calls SetSrc + Prepare so that subsequent
 * Play/Pause/Stop operate on a prepared player.
 *
 * @param video [in] Video view handle from {@link OH_UI_Video_Create}.
 * @param path [in] Null-terminated file path (copy semantics).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the source is prepared.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if an argument is invalid or preparation fails,
 *         including when video is disabled in the product.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if copying the source path fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Video_SetSource(OH_UI_ViewHandle* video, const char* path);

/**
 * @brief Starts (or resumes) playback.
 *
 * @param video [in] Video view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if playback starts.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the handle is invalid or playback fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Video_Play(OH_UI_ViewHandle* video);

/**
 * @brief Pauses playback.
 *
 * @param video [in] Video view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if playback pauses.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the handle is invalid or pause fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Video_Pause(OH_UI_ViewHandle* video);

/**
 * @brief Stops playback and resets the position to the start.
 *
 * @param video [in] Video view handle.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if playback stops.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the handle is invalid or stop fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Video_Stop(OH_UI_ViewHandle* video);

/**
 * @brief Reads the current playback position.
 *
 * @param video [in] Video view handle.
 * @param ms [out] Receives the position in milliseconds.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the position is retrieved.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if an argument is invalid or the position cannot be read.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Video_GetCurrentTime(OH_UI_ViewHandle* video, int64* ms);

/**
 * @brief Reads the total media duration.
 *
 * @param video [in] Video view handle.
 * @param ms [out] Receives the duration in milliseconds.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the duration is retrieved.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if an argument is invalid or the duration cannot be read.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Video_GetDuration(OH_UI_ViewHandle* video, int64* ms);

/**
 * @brief Sets the left/right channel volume.
 *
 * Values outside [0.0, 1.0] are clamped to the valid range; the call still
 * returns {@link OH_UI_ERR_OK} after clamping.
 *
 * @param video [in] Video view handle.
 * @param left [in] Left channel volume (0.0 - 1.0, clamped).
 * @param right [in] Right channel volume (0.0 - 1.0, clamped).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the volume is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the handle is invalid or setting the volume fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Video_SetVolume(OH_UI_ViewHandle* video, float left, float right);

/**
 * @brief Sets the video event listener (idempotent replacement).
 *
 * Replaces any previously set listener. Passing NULL clears all callbacks.
 * May be called before or after {@link OH_UI_Video_SetSource}; the wrapper
 * re-applies the listener after the player is prepared so callbacks forward.
 *
 * @param video [in] Video view handle.
 * @param listener [in] Listener struct to copy, or NULL to clear callbacks.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the listener is set or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if video is not a video view.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if listener allocation fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Video_SetEventListener(OH_UI_ViewHandle* video, const OH_UI_VideoEventListener* listener);

#ifdef __cplusplus
}
#endif

#endif /* OH_UI_VIDEO_H */

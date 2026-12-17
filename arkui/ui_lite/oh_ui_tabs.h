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
 * @file oh_ui_tabs.h
 * @brief Defines the C API for the tabs container widget.
 *
 * Tabs is a wrapper-composed component (ui_lite has no UITabs class):
 * a horizontal label bar on top of an embedded swipe-view page area.
 * The label bar and the page area stay synchronized in both directions
 * &mdash; clicking a label switches the page, and swiping the page area
 * updates the highlighted label.
 *
 * Pages added via {@link OH_UI_Tabs_AddTab} are caller-owned: when the
 * tabs handle is deleted the pages are detached (removed from the swipe
 * view) but NOT deleted. The caller is responsible for deleting pages
 * that are no longer needed.
 *
 * @syscap SystemCapability.ArkUI.ArkUI.Lite
 * @include <arkui/oh_ui_tabs.h>
 * @library libohui_lite.so
 * @kit ArkUI
 * @since 26.0.1
 */

#ifndef OH_UI_TABS_H
#define OH_UI_TABS_H

#include "oh_ui_view.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Callback for tab selection changes.
 *
 * Invoked for both programmatic switches (via {@link OH_UI_Tabs_SetCurrentTab})
 * and swipe gestures. The callback receives the newly selected tab index.
 *
 * @param tabs [in] Handle of the tabs container.
 * @param index [in] The newly selected tab index (0-based).
 * @since 26.0.1
 */
typedef void (*OH_UI_OnTabChangeCallback)(OH_UI_ViewHandle* tabs, int32 index);

/**
 * @brief Creates a tabs container.
 *
 * @return Pointer to the created handle, or NULL on failure.
 *     Free with {@link OH_UI_View_Delete}.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_Tabs_Create(void);

/**
 * @brief Appends a tab with a label and a page content view.
 *
 * The label is copied internally by the label view; the caller may free
 * the string after the call. The page remains caller-owned: the tabs
 * container detaches (but does not delete) the page when the tabs handle
 * is destroyed.
 *
 * @param tabs [in] Handle from {@link OH_UI_Tabs_Create}.
 * @param label [in] Null-terminated tab label text.
 * @param page [in] Handle of the page content view (caller-owned).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the tab is appended.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if an argument or page relationship is invalid.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating the label or listener fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Tabs_AddTab(OH_UI_ViewHandle* tabs, const char* label, OH_UI_ViewHandle* page);

/**
 * @brief Sets the tab bar height in pixels.
 *
 * @param tabs [in] Handle from {@link OH_UI_Tabs_Create}.
 * @param height [in] Tab bar height in pixels (1..32767).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the height is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if tabs or height is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Tabs_SetTabBarHeight(OH_UI_ViewHandle* tabs, int32 height);

/**
 * @brief Sets the tab bar background color.
 *
 * @param tabs [in] Handle from {@link OH_UI_Tabs_Create}.
 * @param color [in] Background color in ARGB format (alpha<<24 | red<<16 | green<<8 | blue).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if tabs is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Tabs_SetTabBarColor(OH_UI_ViewHandle* tabs, uint32 color);

/**
 * @brief Switches to the tab at the given index.
 *
 * Updates both the page area and the label bar highlight. Triggers the
 * {@link OH_UI_OnTabChangeCallback} if registered.
 *
 * @param tabs [in] Handle from {@link OH_UI_Tabs_Create}.
 * @param index [in] Target tab index (0-based). Must be < the number of tabs added.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the tab is selected.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if tabs or index is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Tabs_SetCurrentTab(OH_UI_ViewHandle* tabs, int32 index);

/**
 * @brief Gets the current tab index.
 *
 * @param tabs [in] Handle from {@link OH_UI_Tabs_Create}.
 * @param index [out] Receives the current tab index.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the tab index is retrieved.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if tabs or index is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Tabs_GetCurrentTab(OH_UI_ViewHandle* tabs, int32* index);

/**
 * @brief Sets the swipe page-switch animation duration.
 *
 * @param tabs [in] Handle from {@link OH_UI_Tabs_Create}.
 * @param ms [in] Duration in milliseconds (0..65535).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the duration is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if tabs or ms is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Tabs_SetSwipeAnimatorTime(OH_UI_ViewHandle* tabs, uint32 ms);

/**
 * @brief Registers a callback for tab selection changes.
 *
 * Re-registering replaces the prior callback. Pass NULL to unbind.
 *
 * @param tabs [in] Handle from {@link OH_UI_Tabs_Create}.
 * @param cb [in] The callback function, or NULL to unbind.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is registered or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if tabs is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Tabs_SetOnTabChangeListener(OH_UI_ViewHandle* tabs, OH_UI_OnTabChangeCallback cb);

#ifdef __cplusplus
}
#endif

#endif /* OH_UI_TABS_H */

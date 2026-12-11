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
 * @file oh_ui_list_ext.h
 * @brief Defines the extended C API for the list widget.
 *
 * This header declares the G-12/G-13 list extensions: scroll position
 * events (top/bottom/end) and the V2 recycler adapter contract. The
 * legacy {@link OH_UI_List_SetAdapter} (declared in oh_ui_view.h) and
 * {@link OH_UI_List_SetScrollStateListener} are kept unchanged; the new
 * APIs coexist with them on the same list handle.
 *
 * @syscap SystemCapability.ArkUI.ArkUI.Lite
 * @include <arkui/oh_ui_list_ext.h>
 * @library libohui_lite.so
 * @kit ArkUI
 * @since 26.0.1
 */

#ifndef OH_UI_LIST_EXT_H
#define OH_UI_LIST_EXT_H

#include "oh_ui_view.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ===== G-12: List scroll position events ===== */

/**
 * @brief Enumerates list scroll position events.
 *
 * Used by {@link OH_UI_OnListScrollCallback}. TOP and BOTTOM fire once
 * per reach; END fires when the scroll comes to rest (after drag or
 * fling). Values are fixed and must not be reordered.
 *
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Scrolling reached the top (first item index 0 visible).
     * @since 26.0.1
     */
    OH_UI_LIST_SCROLL_TOP = 0,
    /**
     * @brief Scrolling reached the bottom (last item visible).
     * @since 26.0.1
     */
    OH_UI_LIST_SCROLL_BOTTOM = 1,
    /**
     * @brief Scrolling came to rest.
     * @since 26.0.1
     */
    OH_UI_LIST_SCROLL_END = 2,
} OH_UI_ListScrollEvent;

/**
 * @brief Callback for list scroll position events.
 *
 * @param list [in] Handle of the list view. Borrowed for the duration of the
 *     callback; do not delete or retain.
 * @param event [in] The scroll event ({@link OH_UI_ListScrollEvent}).
 * @param index [in] For TOP/BOTTOM: the index of the first/last visible item.
 *     For END: the index of the item at the select position
 *     (may be -1 if no position is preset).
 * @since 26.0.1
 */
typedef void (*OH_UI_OnListScrollCallback)(OH_UI_ViewHandle* list, OH_UI_ListScrollEvent event, int32 index);

/**
 * @brief Registers a callback for list scroll position events.
 *
 * Coexists with {@link OH_UI_List_SetScrollStateListener}: both may be
 * bound on the same list simultaneously. Re-registering replaces the
 * prior callback. Pass NULL to unbind.
 *
 * @param list [in] Handle from {@link OH_UI_List_Create}.
 * @param cb [in] The callback, or NULL to unbind.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the callback is registered or removed.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the list or listener state is
 *         invalid or allocation fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_SetOnScrollListener(OH_UI_ViewHandle* list, OH_UI_OnListScrollCallback cb);

/* ===== G-13: V2 recycler adapter contract ===== */

/**
 * @brief Recycler adapter callback table.
 *
 * Binds C callbacks to the framework list recycler ({@link UIList}).
 * The list creates/reuses item views on demand, pops scrolled-out items
 * into a scrap pool, and restores them on reverse scrolling, with
 * native fling/inertia.
 *
 * Ownership contract (the wrapper OWNS every item view handed out):
 * - getView with reusable == NULL: create and return a NEW unparented
 *   item view (position/size set by the callback; the list places it).
 *   The application must NOT delete this view later and must NOT route it
 *   through its own teardown registry: list teardown releases every item
 *   through the wrapper. Child views created inside the item stay
 *   application-owned (they are detached, not deleted, when the item is
 *   released).
 * - getView with reusable != NULL: refill the SAME view for index
 *   (update content, e.g. label texts) and return the reusable handle.
 *   Returning any other handle fails the call (the offered view is
 *   discarded and a new one is created).
 * - releaseView: called right before the wrapper destroys an item view
 *   (list teardown or adapter measurement). Lets the app free per-item
 *   state. May be NULL.
 * - getCount must stay consistent while the list is alive; item views
 *   must have a fixed geometry per index (recycling relies on it).
 *
 * Constraints: one adapter per list (re-binding via either
 * {@link OH_UI_List_SetAdapter} or {@link OH_UI_List_SetAdapterV2}
 * returns {@link OH_UI_ERR_INVALID_PARAM}); {@link OH_UI_List_AddItem}
 * is rejected while an adapter is bound.
 *
 * @since 26.0.1
 */
typedef struct {
    /**
     * @brief Returns the number of data items.
     *
     * Must stay stable while the list is alive. Values above 65535 are
     * clamped by the wrapper to 65535.
     *
     * @param list [in] Handle of the list view. Borrowed for the call.
     * @return The number of items.
     * @since 26.0.1
     */
    uint16 (*getCount)(OH_UI_ViewHandle* list);

    /**
     * @brief Creates (reusable == NULL) or refills
     *     (reusable != NULL) the item view for index.
     *
     * See the ownership contract above.
     *
     * @param list [in] Handle of the list view. Borrowed for the call.
     * @param reusable [in,out] A previously-handed-out view to refill, or NULL to
     *     create a new one. When non-NULL, MUST be returned
     *     as-is (same handle).
     * @param index [in] The item index to bind the view to.
     * @return The item view handle, or NULL on failure (the list will
     *     stop filling).
     * @since 26.0.1
     */
    OH_UI_ViewHandle* (*getView)(OH_UI_ViewHandle* list, OH_UI_ViewHandle* reusable, int32 index);

    /**
     * @brief Called right before the wrapper destroys an item view.
     *
     * Use to free per-item state. The view handle is borrowed for the
     * call and is destroyed immediately after. May be NULL.
     *
     * @param list [in] Handle of the list view. Borrowed for the call.
     * @param view [in] Handle of the item view about to be destroyed.
     * @since 26.0.1
     */
    void (*releaseView)(OH_UI_ViewHandle* list, OH_UI_ViewHandle* view);

    /**
     * @brief Optional: item height in pixels (vertical list measurement).
     *
     * When NULL, the wrapper creates a probe view via getView to measure.
     *
     * @param list [in] Handle of the list view. Borrowed for the call.
     * @param index [in] The item index.
     * @return The item height in pixels, or 0 to fall back to probing.
     * @since 26.0.1
     */
    int32 (*getItemHeight)(OH_UI_ViewHandle* list, int32 index);

    /**
     * @brief Optional: item width in pixels (horizontal list measurement).
     *
     * When NULL, the wrapper creates a probe view via getView to measure.
     *
     * @param list [in] Handle of the list view. Borrowed for the call.
     * @param index [in] The item index.
     * @return The item width in pixels, or 0 to fall back to probing.
     * @since 26.0.1
     */
    int32 (*getItemWidth)(OH_UI_ViewHandle* list, int32 index);
} OH_UI_ListAdapterV2;

/**
 * @brief Binds a V2 recycler adapter to the list.
 *
 * The adapter struct is borrowed: it must stay valid while the list
 * handle is alive. The list takes ownership of every item view handed
 * out through getView; the application must not delete them.
 *
 * @param list [in] Handle from {@link OH_UI_List_Create}.
 * @param adapter [in] Pointer to the adapter callback table. Must remain valid
 *     for the list's lifetime.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the adapter is bound.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if list or adapter callbacks are
 *         invalid, an adapter is already bound, or adapter state cannot be allocated.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_SetAdapterV2(OH_UI_ViewHandle* list, const OH_UI_ListAdapterV2* adapter);

/* ===== G-14  List scroll bar side / center / width ===== */

/**
 * @brief Sets which side the list scroll bar is drawn on.
 *
 * @param list [in] Handle from {@link OH_UI_List_Create}.
 * @param side [in] Scroll bar side ({@link OH_UI_ScrollBarSide}).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the side is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if list or side is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_SetScrollBarSide(OH_UI_ViewHandle* list, OH_UI_ScrollBarSide side);

/**
 * @brief Sets the list scroll bar center used on circular screens.
 *
 * Only takes effect when the screen shape is circular. On rectangular screens
 * this is ignored.
 *
 * @param list [in] Handle from {@link OH_UI_List_Create}.
 * @param x [in] Center X coordinate within int16 range.
 * @param y [in] Center Y coordinate within int16 range.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the center is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if list is invalid or x/y is outside
 *         signed 16-bit range.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_SetScrollBarCenter(OH_UI_ViewHandle* list, int32 x, int32 y);

/**
 * @brief Gets the list scroll bar width in pixels.
 *
 * Returns the configured indicator width. A value of 0 means the default width
 * is in effect.
 *
 * @param list [in] Handle from {@link OH_UI_List_Create}.
 * @param width [out] Receives the scroll bar width in pixels.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the width is retrieved.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if list is not a list view or width is NULL.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_List_GetScrollBarWidth(OH_UI_ViewHandle* list, uint32* width);

#ifdef __cplusplus
}
#endif

#endif /* OH_UI_LIST_EXT_H */

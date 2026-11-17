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
 * @addtogroup ArkUI_NativeModule
 * @{
 *
 * @brief ArkUI Scroll related enums on the native side.
 *
 * @since 12
 */

/**
 * @file scroll.h
 *
 * @brief Defines the enumerations related to the **Scroll** component, such as the scrolling direction, edge effect,
 * scrollbar state, content clipping, nested scrolling, scrolling state, and scrolling source, which are used to
 * configure and listen for the behavior of the **Scroll** component and related scrollable components.
 *
 * @library libace_ndk.z.so
 * @syscap SystemCapability.ArkUI.ArkUI.Full
 * @kit ArkUI
 * @since 12
 */

#ifndef ARKUI_NATIVE_NODE_ATTRIBUTES_SCROLL_SCROLL_H
#define ARKUI_NATIVE_NODE_ATTRIBUTES_SCROLL_SCROLL_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Enumerates the effects used at the edges of the component when the boundary of the scrollable content is
 * reached. The default value is **ARKUI_EDGE_EFFECT_NONE** for the **Grid**, **Scroll**, and **WaterFlow** components,
 * and **ARKUI_EDGE_EFFECT_SPRING** for the **List** component.
 *
 * @since 12
 */
typedef enum {
    /**
     * Spring effect. When at one of the edges, the component can move beyond the bounds based on the initial speed or
     * through touches, and produces a bounce effect when the user releases their finger.
     */
    ARKUI_EDGE_EFFECT_SPRING = 0,

    /**
     * Fade effect. When at one of the edges, the component produces a fade effect.
     */
    ARKUI_EDGE_EFFECT_FADE,

    /**
     * No effect when the component is at one of the edges.
     */
    ARKUI_EDGE_EFFECT_NONE,
} ArkUI_EdgeEffect;

/**
 * @brief Enumerates the scrollbar states of the **TextArea** and **TextEditor** components.
 *
 * @since 22
 */
typedef enum {
    /**
     * Not displayed.
     */
    ARKUI_BAR_STATE_OFF = 0,

    /**
     * Displayed on demand (The scrollbar is displayed when being touched and disappears 2 seconds later.)
     */
    ARKUI_BAR_STATE_AUTO = 1,

    /**
     * Always displayed.
     */
    ARKUI_BAR_STATE_ON = 2,
} ArkUI_BarState;

/**
 * @brief Enumerates the edges for which the effect takes effect when the boundary of the scrollable content is reached.
 *
 * @since 18
 */
typedef enum {
    /**
     * Start edge.
     */
    ARKUI_EFFECT_EDGE_START = 1,

    /**
     * End edge.
     */
    ARKUI_EFFECT_EDGE_END = 2,
} ArkUI_EffectEdge;

/**
 * @brief Enumerates the scrolling directions of the {@link Scroll} component.
 *
 * @since 12
 */
typedef enum {
    /**
     * Vertical scrolling only.
     */
    ARKUI_SCROLL_DIRECTION_VERTICAL = 0,

    /**
     * Horizontal scrolling only.
     */
    ARKUI_SCROLL_DIRECTION_HORIZONTAL,

    /**
     * Scrolling disabled.
     */
    ARKUI_SCROLL_DIRECTION_NONE = 3,

    /**
     * Free scrolling. This value supports both vertical and horizontal scrolling, and is available only in the
     * **Scroll** component.
     *
     * @since 20
     */
    ARKUI_SCROLL_DIRECTION_FREE = 4,
} ArkUI_ScrollDirection;

/**
 * @brief Enumerates the alignment modes of list items when scrolling ends.
 *
 * @since 12
 */
typedef enum {
    /**
     * No alignment mode.
     */
    ARKUI_SCROLL_SNAP_ALIGN_NONE = 0,

    /**
     * The first item in the view is aligned at the start of the list.
     */
    ARKUI_SCROLL_SNAP_ALIGN_START,

    /**
     * The middle items in the view are aligned in the center of the list.
     */
    ARKUI_SCROLL_SNAP_ALIGN_CENTER,

    /**
     * The last item in the view is aligned at the end of the list.
     */
    ARKUI_SCROLL_SNAP_ALIGN_END,
} ArkUI_ScrollSnapAlign;

/**
 * @brief Enumerates scroll snap animation speeds for list components.
 *
 * @since 22
 */
typedef enum {
    /**
     * Normal scroll snap animation speed.
     */
    ARKUI_SCROLL_SNAP_ANIMATION_NORMAL = 0,

    /**
     * Slow scroll snap animation speed.
     */
    ARKUI_SCROLL_SNAP_ANIMATION_SLOW = 1,
} ArkUI_ScrollSnapAnimationSpeed;

/**
 * @brief Enumerates the scrollbar display modes.
 *
 * @since 12
 */
typedef enum {
    /**
     * Not displayed.
     */
    ARKUI_SCROLL_BAR_DISPLAY_MODE_OFF = 0,

    /**
     * Displayed when the screen is touched and hidden after 2s.
     */
    ARKUI_SCROLL_BAR_DISPLAY_MODE_AUTO,

    /**
     * Always displayed.
     */
    ARKUI_SCROLL_BAR_DISPLAY_MODE_ON,
} ArkUI_ScrollBarDisplayMode;

/**
 * @brief Enumerates the content clipping modes of scrollable components.
 *
 * @since 18
 */
typedef enum {
    /**
     * Clip to the content area only.
     */
    ARKUI_CONTENT_CLIP_MODE_CONTENT_ONLY = 0,

    /**
     * Clip to the component's boundary area.
     */
    ARKUI_CONTENT_CLIP_MODE_BOUNDARY,

    /**
     * Clip to the {@link safe area} configured for the component.
     */
    ARKUI_CONTENT_CLIP_MODE_SAFE_AREA,
} ArkUI_ContentClipMode;

/**
 * @brief Enumerates nested scrolling modes.
 *
 * @since 12
 */
typedef enum {
    /**
     * The scrolling is contained within the component, and no scroll chaining occurs, that is, the parent component
     * does not scroll when the component scrolling reaches the boundary.
     */
    ARKUI_SCROLL_NESTED_MODE_SELF_ONLY = 0,

    /**
     * The component scrolls first, and when it hits the boundary, the parent component scrolls. When the parent
     * component hits the boundary, its edge effect is displayed. If no edge effect is specified for the parent
     * component, the edge effect of the child component is displayed instead.
     */
    ARKUI_SCROLL_NESTED_MODE_SELF_FIRST,

    /**
     * The parent component scrolls first, and when it hits the boundary, the component scrolls. When the component
     * hits the boundary, its edge effect is displayed. If no edge effect is specified for the component, the edge
     * effect of the parent component is displayed instead.
     */
    ARKUI_SCROLL_NESTED_MODE_PARENT_FIRST,
    /**
     * The component and its parent component scroll at the same time. When both the component and its parent component
     * hit the boundary, the edge effect of the component is displayed. If no edge effect is specified for the
     * component, the edge effect of the parent component is displayed instead.
     */
    ARKUI_SCROLL_NESTED_MODE_PARALLEL,
} ArkUI_ScrollNestedMode;

/**
 * @brief Enumerates the edges to which the component scrolls.
 *
 * @since 12
 */
typedef enum {
    /**
     * Top edge in the vertical direction.
     */
    ARKUI_SCROLL_EDGE_TOP = 0,

    /**
     * Bottom edge in the vertical direction.
     */
    ARKUI_SCROLL_EDGE_BOTTOM,

    /**
     * Start position in the horizontal direction.
     */
    ARKUI_SCROLL_EDGE_START,

    /**
     * End position in the horizontal direction.
     */
    ARKUI_SCROLL_EDGE_END,
} ArkUI_ScrollEdge;

/**
 * @brief Enumerates how the list item to scroll to is aligned with the container.
 *
 * @since 12
 */
typedef enum {
    /**
     * The start edge of the list item is flush with the start edge of the container.
     */
    ARKUI_SCROLL_ALIGNMENT_START = 0,

    /**
     * The list item is centered along the main axis of the container.
     */
    ARKUI_SCROLL_ALIGNMENT_CENTER,

    /**
     * The end edge of the list item is flush with the end edge of the container.
     */
    ARKUI_SCROLL_ALIGNMENT_END,

    /**
     * The list item is automatically aligned. If the item is fully contained within the display area, no adjustment is
     * performed. Otherwise, the item is aligned so that its start or end edge is flush with the start or end edge of
     * the container, whichever requires a shorter scrolling distance.
     */
    ARKUI_SCROLL_ALIGNMENT_AUTO,
} ArkUI_ScrollAlignment;

/**
 * @brief Enumerates the scrolling states.
 *
 * @since 12
 */
typedef enum {
    /**
     * Idle. The container enters this state when an API in the controller is used to scroll the container or when the
     * scrollbar is dragged.
     */
    ARKUI_SCROLL_STATE_IDLE = 0,

    /**
     * Scrolling. The container enters this state when the user drags the container to scroll.
     */
    ARKUI_SCROLL_STATE_SCROLL,

    /**
     * Inertial scrolling. The container enters this state when inertial scrolling occurs or when the container bounces
     * back after being released from a fling.
     */
    ARKUI_SCROLL_STATE_FLING,
} ArkUI_ScrollState;

/**
 * @brief Enumerates scroll sources.
 *
 * @since 12
 */
typedef enum {
    /**
     * Finger dragging.
     */
    ARKUI_SCROLL_SOURCE_DRAG = 0,

    /**
     * Inertia scrolling after finger dragging.
     */
    ARKUI_SCROLL_SOURCE_FLING,

    /**
     * {@link EdgeEffect.Spring} for boundary crossing.
     */
    ARKUI_SCROLL_SOURCE_EDGE_EFFECT,

    /**
     * User input other than dragging, such as mouse wheel and keyboard events.
     */
    ARKUI_SCROLL_SOURCE_OTHER_USER_INPUT,

    /**
     * Scrollbar dragging.
     */
    ARKUI_SCROLL_SOURCE_SCROLL_BAR,

    /**
     * Inertial scrolling after scrollbar dragging.
     */
    ARKUI_SCROLL_SOURCE_SCROLL_BAR_FLING,

    /**
     * Scrolling by the scroll controller (without animation).
     */
    ARKUI_SCROLL_SOURCE_SCROLLER,

    /**
     * Scrolling by the scroll controller (with animation).
     */
    ARKUI_SCROLL_SOURCE_ANIMATION,
} ArkUI_ScrollSource;

/**
 * @brief Enumerates per-call optimizations for animated scrolling to an item index.
 *
 * The mode takes effect only during animated scrolling. Omitting it uses
 * <b>OH_ARKUI_FAST_SCROLL_MODE_NONE</b> and the component's original behavior.
 * Set `.value[4].i32` of {@link NODE_LIST_SCROLL_TO_INDEX}, {@link NODE_GRID_SCROLL_TO_INDEX}, or
 * {@link NODE_WATER_FLOW_SCROLL_TO_INDEX} to the required mode.
 * The setting is valid only when `.value[1].i32` is <b>1</b>. <b>WaterFlow</b> additionally requires
 * the {@link ARKUI_WATER_FLOW_LAYOUT_MODE_SLIDING_WINDOW} layout mode.
 * <b>List</b>, <b>Grid</b>, and <b>WaterFlow</b> in the sliding window layout mode support this optimization.
 * Retained items include those in the viewports at the start and end of the animation,
 * items needed to determine the target's actual layout, and spanning items that overlap the target viewport.
 *
 * > **NOTE**
 * >
 * > - When the scroll distance is large and a jump is triggered, the component usually scrolls
 * >   continuously for about 2 screens from the start position, then jumps to a position about
 * >   2 screens away from the final stop position and continues scrolling to the final position.
 * >   One screen refers to the length of the visible area of the scrollable component in the
 * >   scroll direction.
 * > - Skipping creation or measurement applies only to the skipped scroll path. Child components
 * >   required by the two continuous scrolling segments before and after the skip are still created
 * >   and measured on demand. The actual range also depends on the alignment, extra offset, child
 * >   component size, and other factors, and is not fixed at 4 screens.
 * > - Fast scrolling does not guarantee that every child component along the scroll path is
 * >   traversed and displayed.
 * > - If an undefined value is passed to `.value[4].i32`, it is handled as
 * >   <b>OH_ARKUI_FAST_SCROLL_MODE_NONE</b>, and fast scroll optimization is not enabled. The
 * >   remaining scroll parameters still take effect according to the original rules.
 *
 * For <b>Grid</b>, the row and column spans of the target item and intermediate items may be unknown when the
 * scroll starts. <b>OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE</b> may create intermediate GridItem components to
 * obtain this information. <b>OH_ARKUI_FAST_SCROLL_MODE_SKIP_CREATE_AND_MEASURE</b> requires complete and accurate
 * span information to be provided in advance through {@link ArkUI_GridLayoutOptions}, as described below.
 * The requirement does not apply to <b>OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE</b> or
 * <b>OH_ARKUI_FAST_SCROLL_MODE_NONE</b>.
 *
 * For <b>OH_ARKUI_FAST_SCROLL_MODE_SKIP_CREATE_AND_MEASURE</b>, configure complete row and column spans
 * through {@link ArkUI_GridLayoutOptions} before requesting the scroll if any uncreated item's spans are unknown.
 * The information must be available before the corresponding item is created.
 * Configure irregular indexes with {@link OH_ArkUI_GridLayoutOptions_SetIrregularIndexes} and their spans with
 * {@link OH_ArkUI_GridLayoutOptions_RegisterGetIrregularSizeByIndexCallback}, following those APIs' requirements.
 * For custom positioning, follow the position and span requirements of
 * {@link OH_ArkUI_GridLayoutOptions_RegisterGetRectByIndexCallback}.
 * Apply the options through {@link NODE_GRID_LAYOUT_OPTIONS} before setting {@link NODE_GRID_SCROLL_TO_INDEX}.
 * Include every spanning item whose row or column occupancy affects the target position, even if the item
 * is outside the target viewport. Providing only the target's spans is insufficient. Every span must match
 * the actual content. This requirement concerns row and column occupancy, not measured pixel sizes.
 *
 * This mode supports only inputs that meet this span requirement. No scrolling result is guaranteed for
 * missing or inconsistent spans. The mode does not automatically fall back to another mode.
 * The scroll request does not synchronously report arrival or a missing-span error.
 * <b>OH_ARKUI_FAST_SCROLL_MODE_NONE</b> and <b>OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE</b> do not add this requirement.
 *
 * @since 26.1.0
 */
typedef enum {
    /**
     * Disables fast scroll optimization for this call and uses the component's original scrolling behavior.
     * @since 26.1.0
     */
    OH_ARKUI_FAST_SCROLL_MODE_NONE = 0,
    /**
     * Skips measuring intermediate items that displayed content and the target's actual layout do not require.
     * The component may create intermediate items to determine which rows and columns they occupy.
     * This mode applies to a multi-column <b>List</b> that contains both <b>ListItem</b> and <b>ListItemGroup</b>,
     * where the item types determine the row position of the target index.
     * For <b>Grid</b>, intermediate GridItem components may be created to determine their row and column spans.
     * @since 26.1.0
     */
    OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE = 1,
    /**
     * Skips creation and measurement of intermediate items not needed for displayed content
     * or the target's actual layout.
     * Do not use this mode for a multi-column <b>List</b> that contains both <b>ListItem</b> and
     * <b>ListItemGroup</b>; use <b>OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE</b> instead.
     * <b>WaterFlow</b> in the sliding window layout mode is recommended to use this mode. In that layout mode,
     * WaterFlow locates the target FlowItem without intermediate child components, while
     * <b>OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE</b> still creates intermediate child components along the path,
     * causing extra creation overhead.
     * For <b>Grid</b>, if the row or column spans of the target item or intermediate items are unknown, provide
     * complete and accurate spans through {@link ArkUI_GridLayoutOptions} in advance. Otherwise, the scroll
     * result is not guaranteed and the mode does not automatically fall back to another mode.
     * @since 26.1.0
     */
    OH_ARKUI_FAST_SCROLL_MODE_SKIP_CREATE_AND_MEASURE = 2
} OH_ArkUI_FastScrollMode;

#ifdef __cplusplus
}
#endif

#endif // ARKUI_NATIVE_NODE_ATTRIBUTES_SCROLL_SCROLL_H
/** @} */

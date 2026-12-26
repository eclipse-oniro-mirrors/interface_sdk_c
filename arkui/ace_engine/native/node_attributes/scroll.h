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
 * @brief The optional optimization mode is invoked each time the enumeration scrolls to the specified index.
 *
 * This mode only works in scrolling of the driving picture. When this mode is omitted, OH_ARKUI_FAST_SCROLL_MODE_NONE
 * is used to retain the original behavior of the component.
 * via {@link NODE_LIST_SCROLL_TO_INDEX}, {@link NODE_GRID_SCROLL_TO_INDEX}, or {@link NODE_WATER_FLOW_SCROLL_TO_INDEX}
 * .value[4].i32 Sets the desired mode.
 * This parameter is valid only when.value[1].i32 is set to 1. WaterFlow also requires the
 * {@link ARKUI_WATER_FLOW_LAYOUT_MODE_SLIDING_WINDOW} layout mode.
 * This optimization is supported by List, Grid, and WaterFlow with sliding window layout mode.
 * Retained sub-items include sub-assemblies in the viewport at the beginning and end of the animation, sub-assemblies
 * needed to determine the actual layout of the target, and cross-row and cross-column items that intersect the target
 * viewport.
 *
 * > **Note: * *
 * >
 * > - When the scrolling distance is large and the jump is triggered, the system usually scrolls continuously from
 * > the starting position for about 2 screens, then jumps to a position about 2 screens from the final stop position,
 * > and continues to scroll to the final position. A screen refers to the length of the visible area of the scrolling
 * > component in the scrolling direction.
 * > - Skip creation or measurement only for the above skipped scroll path; Subcomponents that need to be displayed in
 * > two consecutive scrolls are still created and measured as needed. The actual creation and measurement range is
 * > also affected by factors such as alignment, extra offset, and subassembly size, and is not fixed to 4 screens.
 * > - Fast scrolling does not guarantee that every subcomponent on the scroll path is traversed and displayed.
 * > - When a value that is not defined in this enumeration is transferred to.value[4].i32, the
 * > OH_ARKUI_FAST_SCROLL_MODE_NONE is used. Fast scrolling optimization is not enabled. Other scrolling parameters
 * > still take effect according to the original rules.
 *
 * For Grid, cross-row and cross-column information for target and intermediate items may not be determined at the
 * beginning of the scrolling. OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE can create intermediate GridItems on demand to
 * obtain this information;
 * OH_AKUI_FAST_SCroll_MODE_SKIP_CREATE_AND_MEASURE requires complete and accurate span information to be provided in
 * advance via {@link ARKUI_WATER_FLOW_LAYOUT_MODE_SLIDING_WINDOW}, as detailed below.
 * This requirement does not apply to OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE and OH_ARKUI_FAST_SCROLL_MODE_NONE.
 *
 * When using OH_ARKUI_FAST_SCROLL_MODE_SKIP_CREATE_AND_MEASURE, if there are children that have not been created and
 * have an unknown span, you need to pass the
 * {@link ArkUI_GridLayoutOptions} Configure the complete row/column span to ensure that the information can be obtained
 * before the corresponding subitem is created.
 * Configure the irregular subitem index through {@link OH_ArkUI_GridLayoutOptions_SetIrregularIndexes},
 * Provide their spans via {@link OH_ArkUI_GridLayoutOptions_RegisterGetIrregularSizeByIndexCallback} and comply with
 * the requirements of these interfaces;
 * Custom positioning is subject to the location and span requirements of
 * {@link OH_ArkUI_GridLayoutOptions_RegisterGetRectByIndexCallback}.
 * Apply the configuration through {@link OH_ArkUI_GridLayoutOptions_RegisterGetRectByIndexCallback}, and then set {@link NODE_GRID_LAYOUT_OPTIONS}.
 * Span information should cover all row and column items that occupy rows and columns that affect the target position,
 * including intermediate items outside the target viewport; Do not only provide the span of the target item, and each
 * span must be consistent with the actual content. This requirement is specific to the occupied row and column, and
 * does not require that the measured pixel size be known in advance.
 *
 * This mode only supports inputs that meet the above span prerequisites. When a span is missing or inconsistent with
 * the actual content, scrolling results are not guaranteed and are not automatically demoted to another mode. Rollover
 * requests do not synchronously return arrival results or span missing errors.
 * OH_ARKUI_FAST_SCroll_MODE_NONE and OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE do not add the above span requirements.
 *
 *
 * @since 26.1.0
 */
typedef enum {
    /**
     * In this call, fast scrolling optimization is not enabled and the original scrolling behavior of the component is
     * used.
     *
     * @since 26.1.0
     */
    OH_ARKUI_FAST_SCROLL_MODE_NONE = 0,

    /**
     * Skip the measurement of the intermediate subcomponents that are not required for the actual display and determine
     * the actual layout of the target. An assembly can create an intermediate subassembly to confirm the row and column
     * it occupies. This method is applicable to the scenario where both ListItem and ListItemGroup exist in a
     * multi-column list. ListItem occupies a column in a row, and ListItemGroup occupies an entire row. The row where
     * the target index is located needs to be determined based on the subcomponent type. For Grid, you can create an
     * intermediate GridItem as needed to confirm its cross-row or cross-column information.
     *
     * @since 26.1.0
     */
    OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE = 1,

    /**
     * Skip the creation and measurement of intermediate subassemblies that are not required for the actual display and
     * to determine the actual layout of the target. This function is not applicable to the scenario where both ListItem
     * and ListItemGroup exist in a multi-column list. In this scenario, use OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE.
     * This mode is recommended for WaterFlow that uses the sliding window layout mode. In this layout mode, the
     * WaterFlow does not depend on intermediate subcomponents for locating a target FlowItem, but the
     * OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE still creates intermediate subcomponents along the way, which causes
     * unnecessary creation overhead. For Grid, if the cross-row and cross-column information of the target item or
     * intermediate item is not determined, provide complete and accurate span information in advance through
     * {@link ArkUI_GridLayoutOptions}. Otherwise, scrolling to the target position is not guaranteed and will not automatically degrade to
     * another mode.
     *
     * @since 26.1.0
     */
    OH_ARKUI_FAST_SCROLL_MODE_SKIP_CREATE_AND_MEASURE = 2
} OH_ArkUI_FastScrollMode;

#ifdef __cplusplus
}
#endif

#endif // ARKUI_NATIVE_NODE_ATTRIBUTES_SCROLL_SCROLL_H
/** @} */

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
 * @brief ArkUI在Native侧的Scroll相关枚举。
 *
 * @since 12
 */

/**
 * @file scroll.h
 *
 * @brief 提供滚动方向、边缘效果、滚动条状态、内容裁剪、嵌套滚动、滚动状态和滚动来源等枚举，用于配置和监听Scroll组件及相关可滚动组件的行为。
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
 * @brief 定义边缘滑动效果枚举值。Grid、Scroll、WaterFlow组件默认值为ARKUI_EDGE_EFFECT_NONE，List组件默认值为ARKUI_EDGE_EFFECT_SPRING。
 *
 * @since 12
 */
typedef enum {
    /** 弹性物理动效，滑动到边缘后可以根据初始速度或通过触摸事件继续滑动一段距离，松手后回弹。*/
    ARKUI_EDGE_EFFECT_SPRING = 0,

    /** 阴影效果，滑动到边缘后会有圆弧状的阴影。*/
    ARKUI_EDGE_EFFECT_FADE,

    /** 滑动到边缘后无效果。*/
    ARKUI_EDGE_EFFECT_NONE
} ArkUI_EdgeEffect;

/**
 * @brief 定义文本控制滚动条状态枚举值。
 *
 * @since 22
 */
typedef enum {
    /** 不显示。 */
    ARKUI_BAR_STATE_OFF = 0,

    /** 按需显示（在触摸时显示滚动条，2秒后自动消失）。 */
    ARKUI_BAR_STATE_AUTO = 1,

    /** 常驻显示。 */
    ARKUI_BAR_STATE_ON = 2
} ArkUI_BarState;

/**
 * @brief 定义边缘效果生效边缘的方向枚举值。
 *
 * @since 18
 */
typedef enum {
    /** 起始边生效。*/
    ARKUI_EFFECT_EDGE_START = 1,

    /** 末尾边生效。*/
    ARKUI_EFFECT_EDGE_END = 2
} ArkUI_EffectEdge;

/**
 * @brief 定义{@link Scroll}组件排列方向枚举值。
 *
 * @since 12
 */
typedef enum {
    /** 仅支持竖直方向滚动。*/
    ARKUI_SCROLL_DIRECTION_VERTICAL = 0,

    /** 仅支持水平方向滚动。*/
    ARKUI_SCROLL_DIRECTION_HORIZONTAL,

    /** 禁止滚动。*/
    ARKUI_SCROLL_DIRECTION_NONE = 3,

    /**
     * 自由滚动，支持竖直和水平方向滚动，仅在Scroll组件中可用。
     * @since 20
     */
    ARKUI_SCROLL_DIRECTION_FREE = 4
} ArkUI_ScrollDirection;

/**
 * @brief 定义列表项滚动结束对齐效果枚举值。
 *
 * @since 12
 */
typedef enum {
    /** 默认无列表滚动对齐效果。*/
    ARKUI_SCROLL_SNAP_ALIGN_NONE = 0,

    /** 视图中的第一项将在列表的开头对齐。*/
    ARKUI_SCROLL_SNAP_ALIGN_START,

    /** 视图中的中间项将在列表中心对齐。*/
    ARKUI_SCROLL_SNAP_ALIGN_CENTER,

    /** 视图中的最后一项将在列表末尾对齐。*/
    ARKUI_SCROLL_SNAP_ALIGN_END
} ArkUI_ScrollSnapAlign;

/**
 * @brief 列表限位滚动动画速度。
 *
 * @since 22
 */
typedef enum {
    /** 限位滚动动画速度正常。 */
    ARKUI_SCROLL_SNAP_ANIMATION_NORMAL = 0,

    /** 限位滚动动画速度慢。*/
    ARKUI_SCROLL_SNAP_ANIMATION_SLOW = 1
} ArkUI_ScrollSnapAnimationSpeed;

/**
 * @brief  定义滚动条状态枚举值。
 *
 * @since 12
 */
typedef enum {
    /** 不显示。 */
    ARKUI_SCROLL_BAR_DISPLAY_MODE_OFF = 0,

    /** 按需显示(触摸时显示，2s后消失)。*/
    ARKUI_SCROLL_BAR_DISPLAY_MODE_AUTO,

    /** 常驻显示。 */
    ARKUI_SCROLL_BAR_DISPLAY_MODE_ON
} ArkUI_ScrollBarDisplayMode;

/**
 * @brief 定义滚动容器的内容层裁剪区域枚举值。
 *
 * @since 18
 */
typedef enum {
    /** 按内容区裁剪。 */
    ARKUI_CONTENT_CLIP_MODE_CONTENT_ONLY = 0,

    /** 按组件区域裁剪。 */
    ARKUI_CONTENT_CLIP_MODE_BOUNDARY,

    /**
     * 按组件配置的{@link safe area}裁剪。
     */
    ARKUI_CONTENT_CLIP_MODE_SAFE_AREA
} ArkUI_ContentClipMode;

/**
 * @brief 定义嵌套滚动选项。
 *
 * @since 12
 */
typedef enum {
    /** 只自身滚动，不与父组件联动。 */
    ARKUI_SCROLL_NESTED_MODE_SELF_ONLY = 0,

    /** 自身先滚动，自身滚动到边缘以后父组件滚动。父组件滚动到边缘以后，如果父组件有边缘效果，则父组件触发边缘效果，否则子组件触发边缘效果。*/
    ARKUI_SCROLL_NESTED_MODE_SELF_FIRST,

    /** 父组件先滚动，父组件滚动到边缘以后自身滚动。自身滚动到边缘后，如果有边缘效果，会触发自身的边缘效果，否则触发父组件的边缘效果。*/
    ARKUI_SCROLL_NESTED_MODE_PARENT_FIRST,
    /** 自身和父组件同时滚动，自身和父组件都到达边缘以后，如果自身有边缘效果，则自身触发边缘效果，否则父组件触发边缘效果。 */
    ARKUI_SCROLL_NESTED_MODE_PARALLEL
} ArkUI_ScrollNestedMode;

/**
 * @brief 定义滚动到的边缘位置。
 *
 * @since 12
 */
typedef enum {
    /** 竖直方向上边缘。*/
    ARKUI_SCROLL_EDGE_TOP = 0,

    /** 竖直方向下边缘。*/
    ARKUI_SCROLL_EDGE_BOTTOM,

    /** 水平方向起始位置。*/
    ARKUI_SCROLL_EDGE_START,

    /** 水平方向末尾位置。*/
    ARKUI_SCROLL_EDGE_END
} ArkUI_ScrollEdge;

/**
 * @brief 滚动到具体item时的对齐方式。
 *
 * @since 12
 */
typedef enum {
    /** 首部对齐。指定item首部与容器首部对齐。*/
    ARKUI_SCROLL_ALIGNMENT_START = 0,

    /** 居中对齐。指定item主轴方向居中对齐于容器。*/
    ARKUI_SCROLL_ALIGNMENT_CENTER,

    /** 尾部对齐。指定item尾部与容器尾部对齐。*/
    ARKUI_SCROLL_ALIGNMENT_END,

    /** 自动对齐。若指定item完全处于显示区，不做调整。否则依照滑动距离最短的原则，将指定item首部对齐或尾部对齐于容器，使指定item完全处于显示区。 */
    ARKUI_SCROLL_ALIGNMENT_AUTO
} ArkUI_ScrollAlignment;

/**
 * @brief 定义当前滚动状态。
 *
 * @since 12
 */
typedef enum {
    /** 空闲状态。使用控制器提供的方法控制滚动时触发，拖动滚动条滚动时触发。*/
    ARKUI_SCROLL_STATE_IDLE = 0,

    /** 滚动状态。使用手指拖动容器滚动时触发。*/
    ARKUI_SCROLL_STATE_SCROLL,

    /** 惯性滚动状态。快速划动松手后进行惯性滚动和划动到边缘回弹时触发。*/
    ARKUI_SCROLL_STATE_FLING
} ArkUI_ScrollState;

/**
 * @brief 定义滚动来源枚举值。
 *
 * @since 12
 */
typedef enum {
    /** 手指拖动。*/
    ARKUI_SCROLL_SOURCE_DRAG = 0,

    /** 手指拖动后的惯性滚动。*/
    ARKUI_SCROLL_SOURCE_FLING,

    /**
     * 在过界时执行{@link EdgeEffect.Spring}边缘特效。
     */
    ARKUI_SCROLL_SOURCE_EDGE_EFFECT,

    /** 除了拖动以外的其他用户输入，如鼠标滚轮、键盘事件等。*/
    ARKUI_SCROLL_SOURCE_OTHER_USER_INPUT,

    /** 拖动滚动条。*/
    ARKUI_SCROLL_SOURCE_SCROLL_BAR,

    /** 拖动滚动条后的惯性滚动。*/
    ARKUI_SCROLL_SOURCE_SCROLL_BAR_FLING,

    /** 滚动控制器引起的无动画的滚动。*/
    ARKUI_SCROLL_SOURCE_SCROLLER,

    /** 滚动控制器引起的带动画的滚动。*/
    ARKUI_SCROLL_SOURCE_ANIMATION
} ArkUI_ScrollSource;

/**
 * @brief 枚举滚动到指定索引时每次调用可选的优化模式。
 *
 * 该模式仅在带动画的滚动中生效。省略该模式时使用OH_ARKUI_FAST_SCROLL_MODE_NONE，保持组件原有行为。
 * 通过{@link NODE_LIST_SCROLL_TO_INDEX}、{@link NODE_GRID_SCROLL_TO_INDEX}或{@link NODE_WATER_FLOW_SCROLL_TO_INDEX}的
 * .value[4].i32设置所需模式。
 * 仅当.value[1].i32为1时生效。WaterFlow还需使用{@link ARKUI_WATER_FLOW_LAYOUT_MODE_SLIDING_WINDOW}布局模式。
 * List、Grid以及采用滑动窗口布局模式的WaterFlow支持此优化。
 * 保留的子项包括动画开始和结束时视口内的子组件、确定目标实际布局所需的子组件，以及与目标视口相交的跨行跨列项。
 *
 * > **说明：**
 * >
 * > - 当滚动距离较大且触发跳跃时，通常先从起始位置连续滚动约2屏，再跳到距离最终停靠位置约2屏的位置，继续滚动至最终位置。一屏指滚动组件可视区域在滚动方向上的长度。
 * > - 跳过创建或测量只针对上述被跳过的滚动路径；前后两段连续滚动中需要显示的子组件仍会按需创建和测量。实际创建和测量的范围还受对齐方式、额外偏移量和子组件大小等因素影响，并非固定为4屏。
 * > - 快速滚动不保证遍历并显示滚动路径上的每一个子组件。
 * > - 向.value[4].i32传入本枚举未定义的值时，按OH_ARKUI_FAST_SCROLL_MODE_NONE处理，不启用快速滚动优化，其余滚动参数仍按原有规则生效。
 *
 * 对于Grid，目标项和中间项的跨行、跨列信息在滚动开始时可能尚未确定。OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE可按需创建中间GridItem以获取这些信息；
 * OH_ARKUI_FAST_SCROLL_MODE_SKIP_CREATE_AND_MEASURE需通过{@link ArkUI_GridLayoutOptions}提前提供完整、准确的跨度信息，详见下文。
 * 该要求不适用于OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE和OH_ARKUI_FAST_SCROLL_MODE_NONE。
 *
 * 使用OH_ARKUI_FAST_SCROLL_MODE_SKIP_CREATE_AND_MEASURE时，如果存在尚未创建且跨度未知的子项，需在请求滚动前通过
 * {@link ArkUI_GridLayoutOptions}配置完整的行列跨度，确保相应子项创建前可获取这些信息。
 * 通过{@link OH_ArkUI_GridLayoutOptions_SetIrregularIndexes}配置不规则子项索引，
 * 通过{@link OH_ArkUI_GridLayoutOptions_RegisterGetIrregularSizeByIndexCallback}提供其跨度，并遵循这些接口的要求；
 * 自定义定位需遵循{@link OH_ArkUI_GridLayoutOptions_RegisterGetRectByIndexCallback}的位置和跨度要求。
 * 先通过{@link NODE_GRID_LAYOUT_OPTIONS}应用配置，再设置{@link NODE_GRID_SCROLL_TO_INDEX}。
 * 跨度信息需覆盖所有占用行列会影响目标位置的跨行跨列项，包括目标视口外的中间项；不能只提供目标项的跨度，且每个跨度需与实际内容一致。该要求针对占用的行列，不要求预先知道测量后的像素尺寸。
 *
 * 此模式仅支持满足上述跨度前提的输入。跨度缺失或与实际内容不一致时，不保证滚动结果，且不会自动降级为其他模式。滚动请求不会同步返回到达结果或跨度缺失错误。
 * OH_ARKUI_FAST_SCROLL_MODE_NONE和OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE不增加上述跨度要求。
 *
 * @since 26.1.0
 */
typedef enum {
    /**
     * 本次调用不启用快速滚动优化，使用组件原有的滚动行为。
     *
     * @since 26.1.0
     */
    OH_ARKUI_FAST_SCROLL_MODE_NONE = 0,

    /**
     * 跳过实际显示及确定目标实际布局不需要的中间子组件的测量。组件可创建中间子组件以确认其占用的行列。
     * 适用于多列List中同时存在ListItem和ListItemGroup的场景：ListItem占一行中的一列，ListItemGroup占满一整行，需要根据子组件类型确定目标索引所在行。
     * 对于Grid，可按需创建中间GridItem以确认其跨行或跨列信息。
     *
     * @since 26.1.0
     */
    OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE = 1,

    /**
     * 跳过实际显示及确定目标实际布局不需要的中间子组件的创建和测量。
     * 不适用于多列List中同时存在ListItem和ListItemGroup的场景，该场景请使用OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE。
     * 采用滑动窗口布局模式的WaterFlow建议使用此模式。在该布局模式下，WaterFlow定位目标FlowItem不依赖中间子组件，
     * 而OH_ARKUI_FAST_SCROLL_MODE_SKIP_MEASURE仍会创建沿途的中间子组件，带来多余的创建开销。
     * 对于Grid，如果目标项或中间项的跨行、跨列信息尚未确定，需通过{@link ArkUI_GridLayoutOptions}提前提供完整、准确的跨度信息；否则不保证滚动到目标位置，且不会自动降级为其他模式。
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
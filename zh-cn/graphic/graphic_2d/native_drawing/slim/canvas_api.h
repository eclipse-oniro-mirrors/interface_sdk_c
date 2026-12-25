/*
 * Copyright (c) 2026-2026 Huawei Device Co., Ltd.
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
 * @addtogroup Canvas
 * @{
 *
 * @brief 提供画布2D图形渲染能力。
 *
 * @since 26.1.0
 */

/**
 * @file canvas_api.h
 *
 * @brief 画布2D图形渲染API。
 *
 * 定义用于2D图形操作的画布渲染API。
 * 提供画布创建与销毁、路径绘制、形状填充、
 * 文本渲染、图像处理等功能。
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing.Slim
 * @include <slim/canvas_api.h>
 * @library libnative_drawing_canvas.so
 * @kit ArkGraphics2D
 * @since 26.1.0
 */

#ifndef SLIM_CANVAS_API_H
#define SLIM_CANVAS_API_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 画布API返回的错误码枚举。
 * @since 26.1.0
 */
typedef enum OH_Canvas_ErrorCode {
    /**
     * @brief 操作成功。
     * - 仅用作状态返回值。
     * @since 26.1.0
     */
    OH_CANVAS_SUCCESS = 0,
    /**
     * @brief 画布参数无效。
     * @since 26.1.0
     */
    OH_CANVAS_ERROR_INVALID_PARAM = 401
} OH_Canvas_ErrorCode;

/**
 * @brief 触摸事件类型枚举。
 *
 * 定义可在画布上检测到的触摸事件类型。
 * 用于处理用户触摸交互，如按下、移动和释放。
 * @since 26.1.0
 */
typedef enum OH_Canvas_TouchType {
    /**
     * @brief 触摸按下事件，表示手指已触摸屏幕。
     * @since 26.1.0
     */
    OH_CANVAS_TOUCH_PRESS = 0,

    /**
     * @brief 触摸长按事件，表示手指已在屏幕上持续按压一段时间。
     * @since 26.1.0
     */
    OH_CANVAS_TOUCH_LONG_PRESS = 1,

    /**
     * @brief 触摸开始事件，表示触摸交互已开始。
     * @since 26.1.0
     */
    OH_CANVAS_TOUCH_START = 2,

    /**
     * @brief 触摸移动事件，表示手指正在屏幕上移动。
     * @since 26.1.0
     */
    OH_CANVAS_TOUCH_MOVE = 3,

    /**
     * @brief 触摸结束事件，表示手指已离开屏幕。
     * @since 26.1.0
     */
    OH_CANVAS_TOUCH_END = 4,

    /**
     * @brief 触摸释放事件，表示触摸交互已结束。
     * @since 26.1.0
     */
    OH_CANVAS_TOUCH_RELEASE = 5,

    /**
     * @brief 触摸取消事件，表示触摸交互已被取消。
     * @since 26.1.0
     */
    OH_CANVAS_TOUCH_CANCEL = 6,

    /**
     * @brief 未知触摸事件，用于无法确定事件类型的情况。
     * @since 26.1.0
     */
    OH_CANVAS_TOUCH_UNKNOWN = 7
} OH_Canvas_TouchType;

/**
 * @brief 旋转表冠事件类型枚举。
 *
 * 定义可穿戴设备的旋转表冠事件类型。
 * 用于处理来自手表表冠或旋转表圈的旋转输入。
 * @since 26.1.0
 */
typedef enum OH_Canvas_RotateType {
    /**
     * @brief 旋转开始事件，表示旋转交互已开始。
     * @since 26.1.0
     */
    OH_CANVAS_ROTATE_START = 0,

    /**
     * @brief 旋转移动事件，表示已检测到旋转运动。
     * @since 26.1.0
     */
    OH_CANVAS_ROTATE_MOVE = 1,

    /**
     * @brief 旋转结束事件，表示旋转交互已结束。
     * @since 26.1.0
     */
    OH_CANVAS_ROTATE_END = 2,

    /**
     * @brief 未知旋转事件，用于无法确定事件类型的情况。
     * @since 26.1.0
     */
    OH_CANVAS_ROTATE_UNKNOWN = 3
} OH_Canvas_RotateType;

/**
 * @brief 线段端点样式枚举。
 *
 * 定义画布上绘制线段的端点样式。
 * 定义画布上绘制线段的端点样式。
 * 定义画布上绘制线段的端点样式。
 * 用于控制线段端点的外观。
 * @since 26.1.0
 */
typedef enum OH_Canvas_LineCapType {
    /**
     * @brief 平头线帽，线端点无额外装饰。
     * @since 26.1.0
     */
    OH_CANVAS_LINE_CAP_BUTT = 0,

    /**
     * @brief 方形线帽，线端点以方形延伸。
     * @since 26.1.0
     */
    OH_CANVAS_LINE_CAP_SQUARE = 1,

    /**
     * @brief 圆形线帽，线端点以圆形延伸。
     * @since 26.1.0
     */
    OH_CANVAS_LINE_CAP_ROUND = 2,

    /**
     * @brief 最大线帽类型，用于边界检查。
     * 该值不是有效的输入参数。
     * @since 26.1.0
     */
    OH_CANVAS_LINE_CAP_MAX = 3
} OH_Canvas_LineCapType;

/**
 * @brief 线段连接样式枚举。
 *
 * 定义画布上两条线段连接的样式。
 * 用于控制线段拐角的外观。
 * @since 26.1.0
 */
typedef enum OH_Canvas_LineJoinType {
    /**
     * @brief 尖角连接，线段拐角延伸为尖角。
     * @since 26.1.0
     */
    OH_CANVAS_LINE_JOIN_MITER = 0,

    /**
     * @brief 圆角连接，线段拐角以圆弧填充。
     * @since 26.1.0
     */
    OH_CANVAS_LINE_JOIN_ROUND = 1,

    /**
     * @brief 斜角连接，线段拐角以平边填充。
     * @since 26.1.0
     */
    OH_CANVAS_LINE_JOIN_BEVEL = 2,

    /**
     * @brief 最大线段连接类型，用于边界检查。
     * 该值不是有效的输入参数。
     * @since 26.1.0
     */
    OH_CANVAS_LINE_JOIN_MAX = 3
} OH_Canvas_LineJoinType;

/**
 * @brief 混合模式枚举。
 *
 * 定义画布上图像合成的混合模式。
 * 用于控制源颜色和目标颜色的组合方式。
 * @since 26.1.0
 */
typedef enum OH_Canvas_BlendType {
    /**
     * @brief 无混合模式，不应用任何合成。
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_NONE = 0,

    /**
     * @brief 源颜色替换目标颜色，忽略目标颜色的alpha。
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_SRC = 1,

    /**
     * @brief 源颜色通过alpha混合合成到目标颜色之上。
     * 这是默认的混合模式。
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_SRC_OVER = 2,

    /**
     * @brief 目标颜色覆盖源颜色。
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_DST_OVER = 3,

    /**
     * @brief 仅显示源颜色与目标的交集部分。
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_SRC_IN = 4,

    /**
     * @brief 仅显示目标颜色与源颜色的交集部分。
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_DST_IN = 5,

    /**
     * @brief 仅显示源颜色与目标的非交集部分。
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_SRC_OUT = 6,

    /**
     * @brief 仅显示目标与源颜色的非交集部分。
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_DST_OUT = 7,

    /**
     * @brief 最大混合类型，用于边界检查。
     * 该值不是有效的输入参数。
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_MAX = 8
} OH_Canvas_BlendType;

/**
 * @brief 文本对齐枚举。
 *
 * 定义在画布上渲染文本的对齐方式。
 * 用于控制文本的水平和垂直定位。
 * @since 26.1.0
 */
typedef enum OH_Canvas_TextAlign {
    /**
     * @brief 左对齐，文本与左边缘对齐。
     * @since 26.1.0
     */
    OH_CANVAS_TEXT_ALIGN_LEFT = 0,

    /**
     * @brief 右对齐，文本与右边缘对齐。
     * @since 26.1.0
     */
    OH_CANVAS_TEXT_ALIGN_RIGHT = 1,

    /**
     * @brief 居中对齐，文本水平居中。
     * @since 26.1.0
     */
    OH_CANVAS_TEXT_ALIGN_CENTER = 2,

    /**
     * @brief 顶部对齐，文本与上边缘对齐。
     * @since 26.1.0
     */
    OH_CANVAS_TEXT_ALIGN_TOP = 3,

    /**
     * @brief 底部对齐，文本与下边缘对齐。
     * @since 26.1.0
     */
    OH_CANVAS_TEXT_ALIGN_BOTTOM = 4,

    /**
     * @brief 最大文本对齐类型，用于边界检查。
     * 该值不是有效的输入参数。
     * @since 26.1.0
     */
    OH_CANVAS_TEXT_ALIGN_MAX = 5
} OH_Canvas_TextAlign;

/**
 * @brief 定义文本尺寸。
 *
 * 定义用于文本渲染的宽度和高度。
 * 用于获取文本在画布上占据的尺寸。
 * @since 26.1.0
 */
typedef struct OH_Canvas_TextSize {
    /**
     * @brief 文本宽度，以像素为单位。
     * @since 26.1.0
     */
    int32_t width;

    /**
     * @brief 文本高度，以像素为单位。
     * @since 26.1.0
     */
    int32_t height;
} OH_Canvas_TextSize;

/**
 * @brief 定义画布图像信息结构体。
 *
 * 用于在画布操作中传递图像数据。
 * 此结构体是不透明的。使用OH_Canvas_LoadImagePath或OH_Canvas_CreateImageData
 * 创建实例，并使用OH_Canvas_FreeImageData释放实例。
 * @since 26.1.0
 */
typedef struct OH_Canvas_ImageInfo OH_Canvas_ImageInfo;

/**
 * @brief 用于画布绘制操作的矩形结构体。
 * 用于指定具有位置和尺寸的矩形区域。
 * @since 26.1.0
 */
typedef struct OH_Canvas_Rect {
    /**
     * @brief 矩形左上角的 X 坐标，单位为像素，相对于画布左上角。
     * @since 26.1.0
     */
    int16_t x;

    /**
     * @brief 矩形左上角的Y坐标，单位为像素，相对于画布左上角。
     * @since 26.1.0
     */
    int16_t y;

    /**
     * @brief 矩形宽度，以像素为单位。
     * @since 26.1.0
     */
    uint16_t width;

    /**
     * @brief 矩形高度，以像素为单位。
     * @since 26.1.0
     */
    uint16_t height;
} OH_Canvas_Rect;

/**
 * @brief 画布回调类型枚举。
 *
 * 定义可由画布事件触发的回调类型。
 * 用于识别不同的事件类型并将其分发给相应的处理函数。
 * @since 26.1.0
 */
typedef enum OH_Canvas_CallbackType {
    /**
     * @brief Tick事件回调。
     *
     * 每16.67毫秒（约60Hz）作为中断回调触发。
     * 当画布框架需要通知应用层通用状态变更、触发初始化逻辑或执行内部状态同步时触发。
     * 所有绘制调度都应在此回调中执行。
     * @since 26.1.0
     */
    OH_CANVAS_CALLBACK_TICK_EVENT = 0,

    /**
     * @brief 触摸事件回调。
     * 当用户在画布区域内产生触摸交互（如按下、移动、释放和长按）时触发。
     * @since 26.1.0
     */
    OH_CANVAS_CALLBACK_TOUCH = 1,

    /**
     * @brief 旋转事件回调。
     * 当旋转表冠或旋转表圈被旋转时触发。
     * @since 26.1.0
     */
    OH_CANVAS_CALLBACK_ROTATE = 2,

    /**
     * @brief 最大回调类型，用于边界检查。
     * 该值不是有效的输入参数。
     * @since 26.1.0
     */
    OH_CANVAS_CALLBACK_MAX = 3
} OH_Canvas_CallbackType;

/**
 * @brief 创建画布句柄。
 *
 * 分配并初始化一个新的画布渲染上下文。
 * 此函数非线程安全；不应在多个线程中并发使用同一个画布句柄。
 * 调用者在多线程访问同一个画布句柄时必须确保互斥。
 * @param componentId [in] 唯一组件标识符字符串。
 *     用于标识画布所属的业务组件或视图实例。
 *
 *     - 编码：必须为UTF-8编码字符串。
 *     - 长度限制：该字符串的最大有效长度不得超过255个字符（不包括空终止符 '\0'）。
 *     - 示例值："TextView_01"、"CustomView_Main" 和 "Chart_Canvas_1"。
 *     - 如果传入NULL，框架返回无效句柄（0）；如果超过255个字符的长度限制，框架将进行截断。
 *       以上两种情况均可能导致节点挂载不正确。
 *     > **注意：**
 *     >
 *     >    传入的字符串指针在调用此函数后会被框架内部拷贝。
 *     >    调用者之后无需维护该字符串的生命周期。
 *     >
 * @param invokeCallbackName [in] 画布事件回调的函数名。
 *     - 当画布事件（如触摸和旋转）发生时，框架将使用该函数名调用用户侧回调。
 *     - 指定的函数必须在用户侧已注册。
 *     - 编码：必须为UTF-8编码字符串。
 *     - 长度限制：该字符串的最大有效长度不得超过
 *       255个字符（不包括空终止符 '\0'）。
 *     - 如果传入NULL，框架将不会触发任何事件回调。
 *     > **注意：**
 *     >
 *     >    生命周期语义与componentId相同（内部拷贝）。
 *     >
 *     - 名称解析：函数在运行时按名称解析。它必须导出且对框架可见
 *      （例如，不得声明为static、被剥离或被链接器隐藏）。函数名是
 *      运行时契约的一部分，必须在各版本间保持稳定；重命名或删除
 *      它会破坏回调投递。函数签名必须与下述一致；
 *      签名不匹配将导致未定义行为。
 *     - 回调函数签名：
 *
 *      int32_t HandleCanvasEvent(uint32_t callbackType,
 *                                   uint32_t eventType,
 *                                   uint8_t *buffer,
 *                                   uint32_t bufferLen);
 *     - 回调类型参数（callbackType）：必须是 <b>OH_CANVAS_CALLBACK_TICK_EVENT</b>、
 *        <b>OH_CANVAS_CALLBACK_TOUCH</b>、<b>OH_CANVAS_CALLBACK_ROTATE</b> 之一。其他值为未定义。
 *     - 事件类型参数（eventType）：
 *      - TICK_EVENT：周期事件下此参数无有效含义，回调实现无需读取。
 *      - TOUCH: 触摸事件下此参数为触摸事件枚举。
 *      - ROTATE：旋转事件下此参数为旋转事件枚举。
 *     - 缓冲区参数（buffer）：
 *      - TICK_EVENT：该事件下此参数无有效含义，回调实现无需读取。
 *      - TOUCH：数据缓冲区指针（uint8_t*）。缓冲区按4字节对齐。
 *        每个点为两个IEEE 754单精度浮点数 {x, y}，采用本机字节序。
 *        - 当触摸事件为OH_CANVAS_TOUCH_MOVE时，缓冲区参数包含移动前后的2个点的位置{前一个点, 当前点}。
 *        - 其他触摸事件，缓冲区参数仅包含当前点位置{当前点}。
 *      - ROTATE：数据缓冲区指针（uint8_t*）。缓冲区按4字节对齐。存储旋转角度值（int16_t），采用本机字节序。
 *      > **注意：**
 *      >
 *      >    缓冲区由系统管理。用户无需分配或释放。
 *      >    但数据仅在回调期间有效。如需保留数据，
 *      >    必须立即拷贝到自己的内存中。
 *      >
 *     - 缓冲区长度参数（bufferLen）：
 *      - TICK_EVENT：该事件下此参数无有效含义，回调实现无需读取。
 *      - TOUCH：数据缓冲区长度
 *      - ROTATE：该事件下此参数无有效含义，回调实现无需读取。
 *      - 回调函数返回值：框架当前不读取该返回值，不影响控制流
 *        但按接口约定应返回 0（表示正常完成），以便与同类回调签名保持一致并兼容未来可能的错误上报。
 *      - canvas实例上下文：回调不接收用户数据指针。要区分
 *       多个画布实例，请使用传给此函数的invokeCallbackName。
 * @param offScreenRender [in] 是否使用离屏渲染。
 *     - <b>true</b>：创建离屏渲染上下文（离屏画布），内容不直接显示在屏幕上，
 *       通常用于离屏绘制、图像合成或截图场景。
 *     - <b>false</b>：创建普通在屏渲染上下文（默认行为），内容直接渲染到显示表面。
 * @return 成功时返回画布句柄，失败时返回无效句柄（0）。
 *     此处的0是无效句柄值，不是OH_Canvas_ErrorCode。
 *     可能的失败原因包括内存不足。
 * @release OH_Canvas_DestroyHandle {return}
 * @since 26.1.0
 */
uint32_t OH_Canvas_CreateHandle(const char *componentId, const char *invokeCallbackName, bool offScreenRender);

/**
 * @brief 销毁画布句柄。
 *
 * 调用后，画布句柄变为无效，不得再次使用。
 * 在调用此函数之前，应先释放通过OH_Canvas_GetImageData获取的图像数据
 * （通过OH_Canvas_FreeImageData）。FreeImageData仅使
 * OH_Canvas_ImageInfo对象失效；它不会影响画布。
 * @param canvas [in] 要销毁的画布句柄。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 *         建议在调用此函数前确保canvas有效。
 * @see OH_Canvas_CreateHandle
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_DestroyHandle(uint32_t canvas);

/**
 * @brief 将填充样式设置为指定颜色值（ARGB格式）的纯色。
 * 此配置对所有后续填充操作生效。
 *
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param color [in] ARGB格式颜色值，格式为0xAARRGGBB。例如0xFFFF0000表示不透明
 *              红色。默认填充颜色为0xFF000000（不透明黑色）。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 *         调用成功时，填充样式将被更新。
 *         如果canvas为0或无效，函数行为未定义或可能触发断言
 *         （取决于底层实现约束）。
 *         建议确保传入有效的画布句柄。
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_FillStyle_Color(uint32_t canvas, uint32_t color);

/**
 * @brief 将描边样式设置为指定颜色值（ARGB格式）的纯色。
 * 此配置对所有后续描边操作生效。
 *
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param color [in] ARGB格式颜色值，格式为0xAARRGGBB。例如0xFFFF0000表示不透明
 *              红色。默认描边颜色为0xFF000000（不透明黑色）。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 *         调用成功时，描边样式将被更新。
 *         如果canvas为0或无效，函数行为未定义或可能触发断言
 *         （取决于底层实现约束）。
 *         建议确保传入有效的画布句柄。
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_StrokeStyle_Color(uint32_t canvas, uint32_t color);

/**
 * @brief 设置线宽。此配置对所有后续描边操作生效。
 *
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param width [in] 线宽，以像素为单位。默认值为2。推荐范围为1到100。
 *              超出此范围的行为未定义。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 *         调用成功时，描边线宽将更新为指定值。
 *         如果canvas为0或无效，函数行为未定义或可能触发断言
 *         （取决于底层实现约束）。
 *         建议确保传入有效的画布句柄。
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetLineWidth(uint32_t canvas, uint16_t width);

/**
 * @brief 设置线帽样式，定义描边操作中线段端点的外观。
 * 此配置对所有后续描边操作生效。
 *
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param cap [in] 线帽样式枚举值。默认值为OH_CANVAS_LINE_CAP_BUTT。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 *         调用成功时，线帽样式会被更新。
 *         如果canvas为0或无效，函数行为未定义或可能触发断言
 *         （取决于底层实现约束）。
 *         建议确保传入有效的画布句柄。
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetLineCap(uint32_t canvas, OH_Canvas_LineCapType cap);

/**
 * @brief 设置线段连接样式，控制描边操作中线段拐角的外观。
 * 此配置对所有后续描边操作生效。
 *
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param join [in] 线段连接样式枚举值。默认使用OH_CANVAS_LINE_JOIN_ROUND连接。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 *         调用成功时，线段连接样式会被更新。
 *         如果canvas为0或无效，函数行为未定义或可能触发断言
 *         （取决于底层实现约束）。
 *         建议确保传入有效的画布句柄。
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetLineJoin(uint32_t canvas, OH_Canvas_LineJoinType join);

/**
 * @brief 配置尖角连接的斜接限制值。当线段连接的角度
 * 超过此限制值时，将转换为斜角连接。
 * 此配置对所有后续描边操作生效。
 *
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param limit [in] 斜接限制值。推荐范围为1到10。默认值为10。
 *        超出此范围的值不会被校验，可能导致未定义行为。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 *         调用成功时，斜接限制值会被更新。
 *         如果canvas为0或无效，函数行为未定义或可能触发断言
 *         （取决于底层实现约束）。
 *         建议确保传入有效的画布句柄。
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetMiterLimit(uint32_t canvas, float limit);

/**
 * @brief 构建矩形路径。
 * 坐标原点位于画布左上角，X轴向右为正，Y轴向下为正。
 * 如果需要填充，还必须调用OH_Canvas_Fill函数；
 * 如果需要描边，必须调用OH_Canvas_Stroke函数。
 *
 * @param canvas [in] 画布句柄，不能为0。
 * @param rect [in] 包含构建区域坐标和尺寸的矩形结构。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_BuildRect(uint32_t canvas, OH_Canvas_Rect rect);

/**
 * @brief 使用当前填充样式绘制并填充指定的矩形区域。
 * 坐标原点位于画布左上角，X 轴向右为正，Y 轴向下为正。
 *
 * @param canvas [in] 画布句柄，不能为0。
 * @param rect [in] 包含填充区域坐标和尺寸的矩形结构。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_FillRect(uint32_t canvas, OH_Canvas_Rect rect);

/**
 * @brief 使用当前描边样式绘制矩形轮廓。
 * 坐标原点位于画布左上角，X 轴向右为正，Y 轴向下为正。
 *
 * @param canvas [in] 画布句柄，不能为0。
 * @param rect [in] 包含描边区域坐标和尺寸的矩形结构。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_StrokeRect(uint32_t canvas, OH_Canvas_Rect rect);

/**
 * @brief 清除矩形区域。将矩形内的像素设置为画布背景色。
 * 坐标原点位于画布左上角，X 轴向右为正，Y 轴向下为正。
 *
 * @param canvas [in] 画布句柄，不能为0。
 * @param rect [in] 包含清除区域坐标和尺寸的矩形结构。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_ClearRect(uint32_t canvas, OH_Canvas_Rect rect);

/**
 * @brief 填充当前路径。
 *
 * 使用当前填充样式填充当前路径的内部，包括
 * 非零填充规则和奇偶填充规则。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_BeginPath
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Fill(uint32_t canvas);

/**
 * @brief 描边当前路径。
 *
 * 使用当前描边样式描边当前路径的轮廓。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_BeginPath
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Stroke(uint32_t canvas);

/**
 * @brief 开始新路径，清除之前累积的所有路径数据。
 * 在构建新形状之前，使用此函数重置当前路径。
 *
 * @param canvas [in] 画布句柄，其值不能为0。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_ClosePath
 * @see OH_Canvas_Fill
 * @see OH_Canvas_Stroke
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_BeginPath(uint32_t canvas);

/**
 * @brief 关闭当前路径。
 * 通过绘制一条直线回到起点来关闭当前子路径。
 *
 * @param canvas [in] 画布句柄，其值不能为0。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_BeginPath
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_ClosePath(uint32_t canvas);

/**
 * @brief 将画笔移动到指定坐标，而不绘制线段。
 * 后续绘制操作将从此点开始。
 * 坐标原点位于画布左上角，X 轴向右为正，Y 轴向下为正。
 *
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param x [in] 目标X坐标，相对于画布左上角。
 * @param y [in] 目标Y坐标，相对于画布左上角。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_LineTo
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_MoveTo(uint32_t canvas, float x, float y);

/**
 * @brief 从当前点绘制一条直线到指定坐标。
 * 坐标原点位于画布左上角，X 轴向右为正，Y 轴向下为正。
 *
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param x [in] 目标X坐标，相对于画布左上角。
 * @param y [in] 目标Y坐标，相对于画布左上角。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_MoveTo
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_LineTo(uint32_t canvas, float x, float y);

/**
 * @brief 绘制二次贝塞尔曲线。
 *
 * 从当前画笔位置绘制一条二次贝塞尔曲线到终点。
 * 曲线形状由指定的控制点决定。
 * 坐标原点位于画布左上角，X 轴向右为正，Y 轴向下为正。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param cpx [in] 控制点X坐标，相对于画布左上角。
 * @param cpy [in] 控制点Y坐标，相对于画布左上角。
 * @param x [in] 终点X坐标，相对于画布左上角。
 * @param y [in] 终点Y坐标，相对于画布左上角。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_QuadraticCurveTo(uint32_t canvas, float cpx, float cpy, float x, float y);

/**
 * @brief 绘制三次贝塞尔曲线。
 *
 * 此函数从当前画笔位置绘制一条曲线到终点。曲线形状由
 * 两个指定的控制点决定。
 * 坐标原点位于画布左上角，X 轴向右为正，Y 轴向下为正。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param cp1x [in] 第一个控制点X坐标，相对于画布左上角。
 * @param cp1y [in] 第一个控制点Y坐标，相对于画布左上角。
 * @param cp2x [in] 第二个控制点X坐标，相对于画布左上角。
 * @param cp2y [in] 第二个控制点Y坐标，相对于画布左上角。
 * @param x [in] 终点X坐标，相对于画布左上角。
 * @param y [in] 终点Y坐标，相对于画布左上角。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_BezierCurveTo(uint32_t canvas, float cp1x, float cp1y, float cp2x, float cp2y, float x,
                                            float y);

/**
 * @brief 绘制一条与当前点到两个指定点连线相切的弧线。
 *
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param x1 [in] 第一个点的X坐标，相对于画布左上角。
 * @param y1 [in] 第一个点的Y坐标，相对于画布左上角。
 * @param x2 [in] 第二个点的X坐标，相对于画布左上角。
 * @param y2 [in] 第二个点的Y坐标，相对于画布左上角。
 * @param radius [in] 弧线半径，以像素为单位。值必须大于0且不得超过
 *               画布高度。否则，函数返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_ArcTo(uint32_t canvas, float x1, float y1, float x2, float y2, float radius);

/**
 * @brief 使用指定的圆心、半径和角度范围绘制圆弧。
 *
 * 坐标原点位于画布左上角，X 轴向右为正，Y 轴向下为正。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param x [in] 圆心X坐标，相对于画布左上角。
 * @param y [in] 圆心Y坐标，相对于画布左上角。
 * @param r [in] 弧线半径，以像素为单位。值必须大于0且不得超过
 *               画布高度。否则，函数返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @param start [in] 起始角度（弧度），从X轴正方向开始测量。
 * @param end [in] 结束角度（弧度），从X轴正方向开始测量。
 * @param anticlockwise [in] 是否逆时针绘制弧线。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Arc(uint32_t canvas, float x, float y, float r, float start, float end,
                                  bool anticlockwise);

/**
 * @brief 缩放画布坐标系。
 * 此函数仅影响后续绘制操作，不会改变已绘制的内容。
 * 默认缩放中心为原点 (0, 0)。如需更改中心，请先调用OH_Canvas_Translate。
 *
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param scaleX [in] X轴缩放因子。值1.0表示不缩放，小于1.0
 *               表示缩小，大于1.0表示放大。
 * @param scaleY [in] Y轴缩放因子。值1.0表示不缩放，小于1.0
 *               表示缩小，大于1.0表示放大。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_Rotate
 * @see OH_Canvas_Translate
 * @see OH_Canvas_Transform
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Scale(uint32_t canvas, float scaleX, float scaleY);

/**
 * @brief 旋转画布。
 *
 * 按指定角度顺时针旋转画布。默认旋转中心为画布原点 (0, 0)。
 * 如需更改中心，请先调用OH_Canvas_Translate。
 * 所有后续绘制操作都基于此旋转后的坐标系。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param angle [in] 旋转角度（弧度），顺时针方向。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_Scale
 * @see OH_Canvas_Translate
 * @see OH_Canvas_Transform
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Rotate(uint32_t canvas, float angle);

/**
 * @brief 平移画布。
 *
 * 对画布应用平移变换。在实际使用中，通常用于更改变换方法的中心点。
 * 所有后续绘制操作都基于此平移后的坐标系。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param x [in] X轴平移距离，以像素为单位。正值向右移动，负值向左移动。
 * @param y [in] Y轴平移距离，以像素为单位。正值向下移动，负值向上移动。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_Scale
 * @see OH_Canvas_Rotate
 * @see OH_Canvas_Transform
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Translate(uint32_t canvas, float x, float y);

/**
 * @brief 对画布应用2D仿射变换矩阵。
 *
 * 变换遵循列向量约定，p' = M * p（矩阵左乘点向量）。
 * 本函数将当前变换矩阵 M_old 更新为 M = M_old * M_new（右乘累积），
 * 由于矩阵乘法从右向左作用于点，故 M_new 先作用，M_old 后作用。
 * 连续调用 N 次（依次传入 M1, M2, ..., MN）时，最终矩阵为
 * M1 * M2 * ... * MN，作用顺序为：MN 最先，M1 最后。
 *
 * 变换矩阵格式（行主序，参数按下列位置填入）：
 * | scaleX  shearX  translateX |
 * | shearY  scaleY  translateY |
 * | 0       0       1          |
 *
 * 示例1（缩放+平移）：现有平移 x+10，新缩放为2，
 * 则 x=0 的点最终位于10（先缩放 0*2=0，再 +10）。
 *
 * 示例2（含剪切）：现有平移 x+10，新剪切 shearX=1，
 * 则 x=0,y=1 的点先经剪切变为 (1,1)，再平移为 (11,1)。
 * 剪切与缩放同属 M_new 的线性部分，在同一矩阵内一次性作用，
 * 不存在"先缩放后剪切"的先后之分。
 *
 * @param canvas [in] 画布句柄，不能为0。
 * @param scaleX [in] 水平缩放因子。
 * @param shearX [in] 水平剪切因子。
 * @param shearY [in] 垂直剪切因子。
 * @param scaleY [in] 垂直缩放因子。
 * @param translateX [in] 水平平移距离。
 * @param translateY [in] 垂直平移距离。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_SetTransform
 * @see OH_Canvas_Save
 * @see OH_Canvas_Restore
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Transform(uint32_t canvas, float scaleX, float shearX, float shearY, float scaleY,
                                        float translateX, float translateY);

/**
 * @brief 重置画布变换矩阵。
 *
 * 与OH_Canvas_Transform不同，此函数会完全重置现有变换，
 * 而OH_Canvas_Transform会累积变换。
 *
 * 变换矩阵格式（行主序）：
 * | scaleX  shearX  translateX |
 * | shearY  scaleY  translateY |
 * | 0       0       1          |
 *
 * @param canvas [in] 画布句柄，不能为0。
 * @param scaleX [in] 水平缩放因子。
 * @param shearX [in] 水平剪切因子。
 * @param shearY [in] 垂直剪切因子。
 * @param scaleY [in] 垂直缩放因子。
 * @param translateX [in] 水平平移距离。
 * @param translateY [in] 垂直平移距离。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_Transform
 * @see OH_Canvas_Save
 * @see OH_Canvas_Restore
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetTransform(uint32_t canvas, float scaleX, float shearX, float shearY, float scaleY,
                                           float translateX, float translateY);

/**
 * @brief 设置画布的字体样式。
 *
 * 此函数用于为后续文本渲染操作配置字体。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param fontName [in] 字体名称。可以是系统字体或在系统中注册的自定义字体。如果此
 *                 参数为NULL或空字符串，函数返回OH_CANVAS_ERROR_INVALID_PARAM。
 *                 支持的系统字体名称及对应语言：
 *                    - 简体中文和繁体中文：HarmonyOSHans-Medium.ttf
 *                    - 英文：HarmonyOSCondensed-Regular.ttf
 *        - 编码：必须为UTF-8编码字符串。
 * @param fontSize [in] 字体大小，以像素为单位。取值范围为0到255。
 *        大于255的值会被截断为255。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_FillText
 * @see OH_Canvas_StrokeText
 * @see OH_Canvas_MeasureText
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetFont(uint32_t canvas, const char *fontName, uint32_t fontSize);

/**
 * @brief 设置文本对齐方式。
 *
 * 为文本渲染配置水平和垂直对齐方式。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param horizontalAlign [in] 水平对齐方式。必须是
 *        {@link OH_CANVAS_TEXT_ALIGN_LEFT}、{@link OH_CANVAS_TEXT_ALIGN_CENTER}
 *        或 {@link OH_CANVAS_TEXT_ALIGN_RIGHT} 之一。传入其他枚举值会导致函数返回OH_CANVAS_ERROR_INVALID_PARAM。
 *        默认方式为左对齐。
 * @param verticalAlign [in] 垂直对齐方式。必须是
 *        {@link OH_CANVAS_TEXT_ALIGN_TOP}、{@link OH_CANVAS_TEXT_ALIGN_CENTER}
 *        或 {@link OH_CANVAS_TEXT_ALIGN_BOTTOM} 之一。传入其他枚举值会导致函数返回OH_CANVAS_ERROR_INVALID_PARAM。
 *        默认方式为顶部对齐。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetTextAlign(uint32_t canvas, OH_Canvas_TextAlign horizontalAlign,
                                           OH_Canvas_TextAlign verticalAlign);

/**
 * @brief 使用当前字体和填充样式在指定画布坐标处渲染填充文本。
 *
 * 坐标原点位于画布左上角，X 轴向右为正，Y 轴向下为正。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param text [in] 要填充的文本内容，不能为NULL或空。
 *        - 长度限制：文本字符串不能超过4,096字节。更长的文本会被截断为4,096字节。
 *        - 编码：必须为UTF-8编码字符串。
 * @param x [in] 文本左上角的X坐标，相对于画布左上角。
 * @param y [in] 文本左上角的Y坐标，相对于画布左上角。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_SetFont
 * @see OH_Canvas_StrokeText
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_FillText(uint32_t canvas, const char *text, int16_t x, int16_t y);

/**
 * @brief 使用当前字体和描边样式在指定画布坐标处渲染描边文本。
 *
 * 坐标原点位于画布左上角，X 轴向右为正，Y 轴向下为正。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param text [in] 要描边的文本内容，不能为NULL或空。
 *        - 长度限制：文本字符串不能超过4,096字节。更长的文本会被截断为4,096字节。
 *        - 编码：必须为UTF-8编码字符串。
 * @param x [in] 文本左上角的X坐标，相对于画布左上角。
 * @param y [in] 文本左上角的Y坐标，相对于画布左上角。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_SetFont
 * @see OH_Canvas_FillText
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_StrokeText(uint32_t canvas, const char *text, int16_t x, int16_t y);

/**
 * @brief 测量文本的宽度和高度。
 *
 * 使用当前字体计算指定文本的尺寸。
 *
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param text [in] 要测量的文本内容，不能为NULL或空。
 *        - 长度限制：不能超过4,096字节。更长的文本会被截断为4,096字节。
 *        - 编码：必须为UTF-8编码字符串。
 * @return 测量得到的文本尺寸，以像素为单位。
 *         如果参数无效（例如canvas为0，或text为NULL或空），
 *         返回的宽度/高度未指定，不得使用。
 * @see OH_Canvas_TextSize
 * @since 26.1.0
 */
OH_Canvas_TextSize OH_Canvas_MeasureText(uint32_t canvas, const char *text);

/**
 * @brief 从指定文件路径加载图像数据，并自动分配所需的内存空间。
 *
 * 读取图像文件并返回OH_Canvas_ImageInfo对象。
 * OH_Canvas_ImageInfo是不透明类型；其内部布局不暴露。
 * 使用相应的访问器API获取图像头信息和像素数据。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param imagePath [in] 图像文件路径。路径可以是绝对路径。值不能为NULL。
 *        - 长度限制：超过4096个字符的路径在加载前会被截断为4096个字符。
 *        - 编码：必须为UTF-8编码字符串。
 * @return 操作成功时返回包含图像数据的OH_Canvas_ImageInfo结构体；
 *         操作失败时返回NULL。返回的结构体归调用者所有，必须使用
 *         同一个画布通过OH_Canvas_FreeImageData释放。
 * @release OH_Canvas_FreeImageData  {return}
 * @since 26.1.0
 */
OH_Canvas_ImageInfo *OH_Canvas_LoadImagePath(uint32_t canvas, const char *imagePath);

/**
 * @brief 绘制图像。使用图像的原始尺寸在指定画布坐标处渲染图像。
 *
 * 坐标原点位于画布左上角，X 轴向右为正，Y 轴向下为正。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param image [in] 要绘制的图像。必须有效且已成功加载。只能在创建它的画布上绘制，
 *              不能跨画布共享。如果此参数为NULL，函数返回
 *             OH_CANVAS_ERROR_INVALID_PARAM。
 * @param dx [in] 目标X坐标，相对于画布左上角。
 * @param dy [in] 目标Y坐标，相对于画布左上角。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_DrawImage_Size
 * @see OH_Canvas_DrawImage_Area
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_DrawImage_Position(uint32_t canvas, const OH_Canvas_ImageInfo *image, int16_t dx,
                                                 int16_t dy);

/**
 * @brief 在指定画布坐标处渲染图像，并缩放以适应目标尺寸。
 *
 * 坐标原点位于画布左上角，X 轴向右为正，Y 轴向下为正。
 * @param canvas [in] 画布句柄，不能为0。
 * @param image [in] 要绘制的图像。必须有效且已成功加载。只能在创建它的画布上绘制，
 *              不能跨画布共享。如果此参数为NULL，函数返回
 *              OH_CANVAS_ERROR_INVALID_PARAM。
 * @param dstRect [in] 目标矩形，指定位置和尺寸。如果区域超出
 *                画布边界，会被裁剪到实际画布尺寸。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_DrawImage_Position
 * @see OH_Canvas_DrawImage_Area
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_DrawImage_Size(uint32_t canvas, const OH_Canvas_ImageInfo *image, OH_Canvas_Rect dstRect);

/**
 * @brief 在指定的画布渲染区域渲染图像的指定矩形区域，
 * 将图像区域缩放以适应目标尺寸。
 *
 * 坐标原点位于画布左上角，X 轴向右为正，Y 轴向下为正。
 * @param canvas [in] 画布句柄，不能为0。
 * @param image [in] 要绘制的图像。必须有效且已成功加载。只能在创建它的画布上绘制，
 *              不能跨画布共享。如果此参数为NULL，函数返回
 *              OH_CANVAS_ERROR_INVALID_PARAM。
 * @param srcRect [in] 源矩形，指定要绘制的图像区域。如果区域超出
 *                图像边界，会被裁剪到实际图像尺寸。
 * @param dstRect [in] 目标矩形，指定画布位置和尺寸。如果区域超出
 *                画布边界，会被裁剪到实际画布尺寸。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_DrawImage_Position
 * @see OH_Canvas_DrawImage_Size
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_DrawImage_Area(uint32_t canvas, const OH_Canvas_ImageInfo *image, OH_Canvas_Rect srcRect,
                                             OH_Canvas_Rect dstRect);

/**
 * @brief 创建图像数据。
 *
 * 分配具有指定尺寸的新图像数据缓冲区。
 * 图像数据初始化为透明黑色。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param width [in] 图像宽度，以像素为单位。推荐范围为1到600。
 *        超出此范围可能导致内存分配失败。
 * @param height [in] 图像高度，以像素为单位。推荐范围为1到600。
 *        超出此范围可能导致内存分配失败。
 * @return 操作成功时返回包含图像数据的OH_Canvas_ImageInfo结构体；
 *          操作失败时返回NULL，例如内存不足或画布无效。
 * @release OH_Canvas_FreeImageData  {return}
 * @since 26.1.0
 */
OH_Canvas_ImageInfo *OH_Canvas_CreateImageData(uint32_t canvas, uint16_t width, uint16_t height);

/**
 * @brief 释放图像数据。
 *
 * 调用此函数后，不应再使用OH_Canvas_ImageInfo结构体。
 * @param canvas [in] 画布句柄，其值不能为0。必须与用于获取图像的是同一个画布。
 *               不能使用不同的画布释放该图像。
 * @param image [in] 要释放的图像数据。如果此参数为NULL，函数返回
 *              OH_CANVAS_ERROR_INVALID_PARAM。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_CreateImageData
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_FreeImageData(uint32_t canvas, OH_Canvas_ImageInfo *image);

/**
 * @brief 从画布获取图像数据。
 *
 * 将指定画布区域的像素数据复制到图像数据对象中。
 * 坐标原点位于画布左上角，X 轴向右为正，Y 轴向下为正。
 * @param canvas [in] 画布句柄，不能为0。
 * @param srcRect [in] 源矩形，指定要读取的画布区域。如果区域超出
 *                画布边界，会被裁剪到实际画布尺寸。
 * @return 成功时返回包含图像数据的OH_Canvas_ImageInfo * 结构体；
 *         失败时返回NULL。图像尺寸受srcRect限制。
 * @release OH_Canvas_FreeImageData  {return}
 * @see OH_Canvas_PutImageData
 * @since 26.1.0
 */
OH_Canvas_ImageInfo *OH_Canvas_GetImageData(uint32_t canvas, OH_Canvas_Rect srcRect);

/**
 * @brief 将图像数据放置到指定的画布坐标并渲染画布。
 *
 * 坐标原点位于画布左上角，X 轴向右为正，Y 轴向下为正。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param image [in] 要绘制的图像数据。图像必须有效且已成功加载。如果此参数
 *              为NULL，函数返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @param dx [in] 目标X坐标，相对于画布左上角。
 * @param dy [in] 目标Y坐标，相对于画布左上角。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_GetImageData
 * @see OH_Canvas_PutImageData_Area
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_PutImageData(uint32_t canvas, const OH_Canvas_ImageInfo *image, int16_t dx, int16_t dy);

/**
 * @brief 将图像指定区域的数据放置到指定的画布坐标并渲染画布。
 *
 * 坐标原点位于画布左上角，X 轴向右为正，Y 轴向下为正。
 * @param canvas [in] 画布句柄，不能为0。
 * @param image [in] 要绘制的图像数据。必须有效且已成功加载。如果此参数为NULL，
 *              函数返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @param dx [in] 目标X坐标，相对于画布左上角。
 * @param dy [in] 目标Y坐标，相对于画布左上角。
 * @param srcRect [in] 源矩形，指定要绘制的图像区域。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_PutImageData
 * @see OH_Canvas_GetImageData
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_PutImageData_Area(uint32_t canvas, const OH_Canvas_ImageInfo *image, int16_t dx,
                                                int16_t dy, OH_Canvas_Rect srcRect);

/**
 * @brief 裁剪画布的矩形区域。
 *
 * 将裁剪区域设置为指定的矩形。
 * 只有裁剪区域内的像素会受到后续绘制操作的影响。
 * 如果裁剪区域已存在，则直接替换为新区域。
 * 如果区域超出画布边界，会被裁剪到实际画布尺寸。
 * 坐标原点位于画布左上角，X 轴向右为正，Y 轴向下为正。
 * @param canvas [in] 画布句柄，不能为0。
 * @param rect [in] 包含裁剪区域坐标和尺寸的矩形结构体。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_Save
 * @see OH_Canvas_Restore
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_ClipRect(uint32_t canvas, OH_Canvas_Rect rect);

/**
 * @brief 设置全局透明度。
 *
 * 此函数为所有后续绘制操作设置全局透明度。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param alpha [in] 透明度值，范围0（完全透明）到255（完全不透明）。
 *              默认值为255。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetGlobalAlpha(uint32_t canvas, uint8_t alpha);

/**
 * @brief 设置全局合成操作。
 *
 * 配置在画布上合成图像的混合模式。
 * 混合模式决定新绘制的图像（源）如何与已有图像（目标）组合。
 *
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param operation [in] 合成操作枚举值。
 *                  默认值为OH_CANVAS_BLEND_TYPE_SRC_OVER。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_BlendType
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetGlobalCompositeOperation(uint32_t canvas, OH_Canvas_BlendType operation);

/**
 * @brief 设置画布宽度。
 *
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param width [in] 画布宽度，以像素为单位。推荐范围为1到600。
 *              超出此范围的值不会被校验。它们可能导致内存
 *              分配失败或导致后续绘制出现未定义行为。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 *         如果width超出推荐范围，行为未定义。
 * @see OH_Canvas_GetWidth
 * @see OH_Canvas_SetHeight
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetWidth(uint32_t canvas, uint32_t width);

/**
 * @brief 获取画布宽度。
 *
 * 返回画布渲染表面的当前宽度。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @return 画布宽度，以像素为单位。值0是有效宽度。
 *         调用者必须确保canvas有效。如果canvas为0或
 *         无效，行为未定义，返回值不得使用。
 * @see OH_Canvas_SetWidth
 * @since 26.1.0
 */
uint32_t OH_Canvas_GetWidth(uint32_t canvas);

/**
 * @brief 设置画布高度。
 *
 * @param canvas [in] 画布句柄，其值不能为0。
 * @param height [in] 画布高度，以像素为单位。推荐范围为1到600。
 *               超出此范围的值不会被校验。它们可能导致内存
 *               分配失败或导致后续绘制出现未定义行为。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 *         如果height超出推荐范围，行为未定义。
 * @see OH_Canvas_GetHeight
 * @see OH_Canvas_SetWidth
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetHeight(uint32_t canvas, uint32_t height);

/**
 * @brief 获取画布高度。
 *
 * 返回画布渲染表面的当前高度。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @return 画布高度，以像素为单位。值0是有效高度。
 *         调用者必须确保canvas有效。如果canvas为0或
 *         无效，行为未定义，返回值不得使用。
 * @see OH_Canvas_SetHeight
 * @since 26.1.0
 */
uint32_t OH_Canvas_GetHeight(uint32_t canvas);

/**
 * @brief 保存当前画布状态。
 *
 * 状态包括变换矩阵、裁剪区域和样式设置。
 * 使用OH_Canvas_Restore恢复保存的状态。每个OH_Canvas_Save必须与对应的OH_Canvas_Restore配对。
 * 状态栈动态增长，没有固定深度限制；保存次数
 * 仅受可用内存限制。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_Restore
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Save(uint32_t canvas);

/**
 * @brief 恢复之前保存的画布状态。
 *
 * 恢复由最近一次未配对的OH_Canvas_Save调用保存的画布状态。每个OH_Canvas_Save必须与对应的OH_Canvas_Restore配对。
 * 在没有匹配的OH_Canvas_Save的情况下调用OH_Canvas_Restore不会产生任何效果。
 * 恢复的状态包括变换矩阵、裁剪区域和样式设置。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @see OH_Canvas_Save
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Restore(uint32_t canvas);

/**
 * @brief 清除画布内容。
 *
 * 将整个画布重置为画布背景色。
 * 所有绘图内容将被移除。
 * 此操作不会清除已保存的画布状态（如变换矩阵、裁剪区域
 * 和样式设置）。
 * @param canvas [in] 画布句柄，其值不能为0。
 * @return 返回结果代码：
 *         当操作成功时，返回OH_CANVAS_SUCCESS；
 *         当参数无效时，返回OH_CANVAS_ERROR_INVALID_PARAM。
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Clear(uint32_t canvas);

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* SLIM_CANVAS_API_H */
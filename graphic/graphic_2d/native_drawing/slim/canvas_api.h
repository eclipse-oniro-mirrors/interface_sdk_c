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
 * @brief Provides canvas 2D graphics rendering capabilities.
 *
 * @since 26.1.0
 */

/**
 * @file canvas_api.h
 *
 * @brief Declares 2D graphics rendering APIs for a canvas.
 *
 * Defines canvas rendering APIs for 2D graphics operations.
 * Provides functions such as canvas creation and destruction, path drawing, shape filling,
 * text rendering, and image processing.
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
 * @brief Enumerates the error codes returned by canvas APIs.
 * @since 26.1.0
 */
typedef enum OH_Canvas_ErrorCode {
    /**
     * @brief The operation is successful.
     * - Used only as a status return value.
     * @since 26.1.0
     */
    OH_CANVAS_SUCCESS = 0,
    /**
     * @brief The canvas parameter is invalid.
     * @since 26.1.0
     */
    OH_CANVAS_ERROR_INVALID_PARAM = 401
} OH_Canvas_ErrorCode;

/**
 * @brief Enumerates touch event types.
 *
 * Defines the types of touch events that can be detected on the canvas.
 * It is used to process user touch interactions, such as pressing, moving, and releasing.
 * @since 26.1.0
 */
typedef enum OH_Canvas_TouchType {
    /**
     * @brief Touch down event, indicating that a finger has touched the screen.
     * @since 26.1.0
     */
    OH_CANVAS_TOUCH_PRESS = 0,

    /**
     * @brief Touch and hold event, indicating that a finger has been pressing on the screen for a period of time.
     * @since 26.1.0
     */
    OH_CANVAS_TOUCH_LONG_PRESS = 1,

    /**
     * @brief Touch start event, indicating that the touch interaction has started.
     * @since 26.1.0
     */
    OH_CANVAS_TOUCH_START = 2,

    /**
     * @brief Touch move event, indicating that a finger is moving on the screen.
     * @since 26.1.0
     */
    OH_CANVAS_TOUCH_MOVE = 3,

    /**
     * @brief Touch end event, indicating that a finger has left the screen.
     * @since 26.1.0
     */
    OH_CANVAS_TOUCH_END = 4,

    /**
     * @brief Touch release event, indicating that the touch interaction has ended.
     * @since 26.1.0
     */
    OH_CANVAS_TOUCH_RELEASE = 5,

    /**
     * @brief Touch cancel event, indicating that the touch interaction has been canceled.
     * @since 26.1.0
     */
    OH_CANVAS_TOUCH_CANCEL = 6,

    /**
     * @brief Unknown touch event, which is used when the event type cannot be determined.
     * @since 26.1.0
     */
    OH_CANVAS_TOUCH_UNKNOWN = 7
} OH_Canvas_TouchType;

/**
 * @brief Enumerates rotating crown event types.
 *
 * Defines the rotating crown event types of a wearable device.
 * It is used to process the rotating input from the watch crown or rotating bezel.
 * @since 26.1.0
 */
typedef enum OH_Canvas_RotateType {
    /**
     * @brief Rotation start event, indicating that the rotation interaction has started.
     * @since 26.1.0
     */
    OH_CANVAS_ROTATE_START = 0,

    /**
     * @brief Rotation movement event, indicating that a rotation movement has been detected.
     * @since 26.1.0
     */
    OH_CANVAS_ROTATE_MOVE = 1,

    /**
     * @brief Rotation end event, indicating that the rotation interaction has ended.
     * @since 26.1.0
     */
    OH_CANVAS_ROTATE_END = 2,

    /**
     * @brief Unknown rotation event, used when the event type cannot be determined.
     * @since 26.1.0
     */
    OH_CANVAS_ROTATE_UNKNOWN = 3
} OH_Canvas_RotateType;

/**
 * @brief Enumerates line segment endpoint styles.
 *
 * Defines the endpoint style of a line segment drawn on the canvas.
 * Defines the endpoint style of a line segment drawn on the canvas.
 * Defines the endpoint style of a line segment drawn on the canvas.
 * It is used to control the appearance of the endpoints of a line segment.
 * @since 26.1.0
 */
typedef enum OH_Canvas_LineCapType {
    /**
     * @brief Flat line cap, with no additional decoration at the endpoints of the line.
     * @since 26.1.0
     */
    OH_CANVAS_LINE_CAP_BUTT = 0,

    /**
     * @brief Square cap, which extends the endpoints of the line in a square shape.
     * @since 26.1.0
     */
    OH_CANVAS_LINE_CAP_SQUARE = 1,

    /**
     * @brief Round cap, which extends the endpoints of the line in a round shape.
     * @since 26.1.0
     */
    OH_CANVAS_LINE_CAP_ROUND = 2,

    /**
     * @brief Maximum line cap type, used for boundary check.
     * The value is not a valid input parameter.
     * @since 26.1.0
     */
    OH_CANVAS_LINE_CAP_MAX = 3
} OH_Canvas_LineCapType;

/**
 * @brief Enumerates line segment join styles.
 *
 * Defines the style of the joint between two line segments on the canvas.
 * It is used to control the appearance of the corners of a line segment.
 * @since 26.1.0
 */
typedef enum OH_Canvas_LineJoinType {
    /**
     * @brief Miter join, where the corners of a line segment are extended to form a sharp corner.
     * @since 26.1.0
     */
    OH_CANVAS_LINE_JOIN_MITER = 0,

    /**
     * @brief Round join, where the corners of a line segment are filled with arcs.
     * @since 26.1.0
     */
    OH_CANVAS_LINE_JOIN_ROUND = 1,

    /**
     * @brief Bevel join, where the corners of a line segment are filled with flat edges.
     * @since 26.1.0
     */
    OH_CANVAS_LINE_JOIN_BEVEL = 2,

    /**
     * @brief Maximum line join type, used for boundary check.
     * The value is not a valid input parameter.
     * @since 26.1.0
     */
    OH_CANVAS_LINE_JOIN_MAX = 3
} OH_Canvas_LineJoinType;

/**
 * @brief Enumerates the blend modes.
 *
 * Defines the blend mode for image compositing on the canvas.
 * It is used to control how the source color and destination color are combined.
 * @since 26.1.0
 */
typedef enum OH_Canvas_BlendType {
    /**
     * @brief No blend mode. No compositing is applied.
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_NONE = 0,

    /**
     * @brief The source color replaces the destination color, ignoring the alpha of the destination color.
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_SRC = 1,

    /**
     * @brief The source color is composited over the destination color using alpha blending.
     * This is the default blend mode.
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_SRC_OVER = 2,

    /**
     * @brief The destination color overwrites the source color.
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_DST_OVER = 3,

    /**
     * @brief Only the intersection of the source color and the destination color is displayed.
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_SRC_IN = 4,

    /**
     * @brief Only the intersection of the destination color and the source color is displayed.
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_DST_IN = 5,

    /**
     * @brief Only the non-intersection of the source color and the destination color is displayed.
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_SRC_OUT = 6,

    /**
     * @brief Only the non-intersection of the destination color and the source color is displayed.
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_DST_OUT = 7,

    /**
     * @brief Maximum blend type, used for boundary check.
     * The value is not a valid input parameter.
     * @since 26.1.0
     */
    OH_CANVAS_BLEND_TYPE_MAX = 8
} OH_Canvas_BlendType;

/**
 * @brief Enumerates text alignment modes.
 *
 * Defines the alignment mode of the rendered text on the canvas.
 * It is used to control the horizontal and vertical positioning of the text.
 * @since 26.1.0
 */
typedef enum OH_Canvas_TextAlign {
    /**
     * @brief Left alignment. The text is aligned with the left edge.
     * @since 26.1.0
     */
    OH_CANVAS_TEXT_ALIGN_LEFT = 0,

    /**
     * @brief Right alignment. The text is aligned with the right edge.
     * @since 26.1.0
     */
    OH_CANVAS_TEXT_ALIGN_RIGHT = 1,

    /**
     * @brief Center alignment. The text is horizontally centered.
     * @since 26.1.0
     */
    OH_CANVAS_TEXT_ALIGN_CENTER = 2,

    /**
     * @brief Top alignment. The text is aligned with the top edge.
     * @since 26.1.0
     */
    OH_CANVAS_TEXT_ALIGN_TOP = 3,

    /**
     * @brief Bottom alignment. The text is aligned with the bottom edge.
     * @since 26.1.0
     */
    OH_CANVAS_TEXT_ALIGN_BOTTOM = 4,

    /**
     * @brief Maximum text alignment type, used for boundary check.
     * The value is not a valid input parameter.
     * @since 26.1.0
     */
    OH_CANVAS_TEXT_ALIGN_MAX = 5
} OH_Canvas_TextAlign;

/**
 * @brief Defines the text size.
 *
 * Defines the width and height for text rendering.
 * It is used to obtain the size of the text on the canvas.
 * @since 26.1.0
 */
typedef struct OH_Canvas_TextSize {
    /**
     * @brief Indicates the text width, in pixels.
     * @since 26.1.0
     */
    int32_t width;

    /**
     * @brief Indicates the text height, in pixels.
     * @since 26.1.0
     */
    int32_t height;
} OH_Canvas_TextSize;

/**
 * @brief Defines the canvas image information struct.
 *
 * It is used to transfer image data during canvas operations.
 * This struct is opaque. Use **OH_Canvas_LoadImagePath** or **OH_Canvas_CreateImageData**
 * to create an instance and use **OH_Canvas_FreeImageData** to release the instance.
 * @since 26.1.0
 */
typedef struct OH_Canvas_ImageInfo OH_Canvas_ImageInfo;

/**
 * @brief Defines the rectangle struct for canvas drawing operations.
 * It specifies a rectangular area with a position and size.
 * @since 26.1.0
 */
typedef struct OH_Canvas_Rect {
    /**
     * @brief X coordinate of the upper left corner of the rectangle, in pixels, relative to the upper left corner of
     * the canvas.
     * @since 26.1.0
     */
    int16_t x;

    /**
     * @brief Y coordinate of the upper left corner of the rectangle, in pixels, relative to the upper left corner of
     * the canvas.
     * @since 26.1.0
     */
    int16_t y;

    /**
     * @brief Width of the rectangle, in pixels.
     * @since 26.1.0
     */
    uint16_t width;

    /**
     * @brief Height of the rectangle, in pixels.
     * @since 26.1.0
     */
    uint16_t height;
} OH_Canvas_Rect;

/**
 * @brief Enumerates canvas callback types.
 *
 * Defines the callback types that can be triggered by canvas events.
 * It is used to identify different event types and distribute them to the corresponding handler functions.
 * @since 26.1.0
 */
typedef enum OH_Canvas_CallbackType {
    /**
     * @brief Defines the callback for tick events.
     *
     * It is triggered as an interrupt callback every 16.67 milliseconds (about 60 Hz).
     * This callback is triggered when the canvas framework needs to notify the application layer of a common status
     * change, trigger the initialization logic, or perform internal status synchronization.
     * All drawing scheduling should be performed in this callback.
     * @since 26.1.0
     */
    OH_CANVAS_CALLBACK_TICK_EVENT = 0,

    /**
     * @brief Defines the callback for touch events.
     * This callback is triggered when a user performs a touch interaction(such as pressing, moving, releasing, or
     * touching and holding) within the canvas area.
     * @since 26.1.0
     */
    OH_CANVAS_CALLBACK_TOUCH = 1,

    /**
     * @brief Defines the callback for rotation events.
     * This callback is triggered when the watch crown or rotating bezel is rotated.
     * @since 26.1.0
     */
    OH_CANVAS_CALLBACK_ROTATE = 2,

    /**
     * @brief Maximum callback type, used for boundary check.
     * The value is not a valid input parameter.
     * @since 26.1.0
     */
    OH_CANVAS_CALLBACK_MAX = 3
} OH_Canvas_CallbackType;

/**
 * @brief Creates a canvas handle.
 *
 * It allocates and initializes a new canvas rendering context.
 * This function is not thread-safe. Do not use the same canvas handle concurrently in multiple threads.
 * The caller must ensure mutual exclusion when multiple threads access the same canvas handle.
 * @param componentId [in] Unique component identifier.
 *     It identifies the service component or view instance to which the canvas belongs.
 *
 *     - Encoding: The string must be encoded in UTF-8.
 *     - Length limit: The string can contain a maximum of 255 characters (excluding the null terminator '\0').
 *     - Example values: **TextView_01**, **CustomView_Main**, and **Chart_Canvas_1**.
 *     - If **NULL** is passed, the framework returns an invalid handle(0). If the length exceeds 255 characters, the
 *     framework truncates the string.
 *     In both cases, the node may be mounted incorrectly.
 *     > **NOTE**
 *     >
 *     >    The passed string pointer will be copied internally by the framework after this function is called.
 *     >    The caller does not need to manage the lifetime of the string.
 *     >
 * @param invokeCallbackName [in] Name of the canvas event callback function.
 *     - When a canvas event(such as touch or rotation) occurs, the framework uses this function name to call the
 *     user-side callback.
 *     - The specified function must have been registered on the user side.
 *     - Encoding: The string must be encoded in UTF-8.
 *     - Length limit: The string can contain a maximum of
 *     255 characters (excluding the null terminator '\0').
 *     - If **NULL** is passed, the framework will not trigger any event callback.
 *     > **NOTE**
 *     >
 *     >    The lifecycle semantics are the same as those of **componentId** (internal copy).
 *     >
 *     - Name parsing: The function is parsed by name at runtime. It must be exported and visible to the framework.
 *      (For example, it must not be declared as static, stripped, or hidden by the linker.) The function name is
 *      part of the runtime contract and must remain stable across versions. Renaming or deleting
 *      it will break callback delivery. The function signature must match the following:
 *      A signature mismatch will result in undefined behavior.
 *     - Callback function signature:
 *
 *      int32_t HandleCanvasEvent(uint32_t callbackType,
 *                                   uint32_t eventType,
 *                                   uint8_t *buffer,
 *                                   uint32_t bufferLen);
 *     - Callback type parameter (**callbackType**): The value must be **OH_CANVAS_CALLBACK_TICK_EVENT**,
 *        **OH_CANVAS_CALLBACK_TOUCH**, or **OH_CANVAS_CALLBACK_ROTATE**. Other values are undefined.
 *     - Event type parameter (**eventType**):
 *      - **TICK_EVENT**: This parameter is meaningless for periodic events and does not need to be read in the callback
 *      implementation.
 *      - **TOUCH**: This parameter is an enumeration of touch events.
 *      - **ROTATE**: This parameter is an enumeration of rotation events.
 *     - Buffer parameter (**buffer**):
 *      - **TICK_EVENT**: This parameter is meaningless for this event and does not need to be read in the callback
 *      implementation.
 *      - **TOUCH**: Data buffer pointer (uint8_t*). The buffer is 4-byte aligned.
 *        Each point is represented by two IEEE 754 single-precision floating-point numbers {x, y}, using the native
 *        byte order.
 *        - When the touch event is **OH_CANVAS_TOUCH_MOVE**, the buffer parameter contains the positions of two points
 *        before and after the movement: {previous point, current point}.
 *        - For other touch events, the buffer parameter contains only the position of the current point: {current
 *        point}.
 *        - **ROTATE**: Data buffer pointer(uint8_t*). The buffer is 4-byte aligned. The rotation angle value(int16_t)
 *        is stored in the native byte order.
 *      > **NOTE**
 *      >
 *      >    The buffer is managed by the system. No allocation or release is required.
 *      >    However, the data is valid only during the callback. If you need to retain the data,
 *      >    you must immediately copy the data to your own memory.
 *      >
 *     - Buffer length parameter (**bufferLen**):
 *      - **TICK_EVENT**: This parameter is meaningless for this event and does not need to be read in the callback
 *      implementation.
 *      - **TOUCH**: Data buffer length.
 *      - **ROTATE**: This parameter is meaningless for this event and does not need to be read in the callback
 *      implementation.
 *      - Return value of the callback function: Currently, the framework does not read this return value, and the
 *      control flow is not affected.
 *        However, according to the API specifications, the value **0**(indicating normal completion) should be returned
 *        to maintain consistency with other callback signatures of the same type and to be compatible with future error
 *        reporting.
 *      - Canvas instance context: The callback does not receive the user data pointer. To distinguish
 *       multiple canvas instances, use the **invokeCallbackName** passed to this function.
 * @param offScreenRender [in] Whether to use off-screen rendering.
 *     - <b>true</b>: Create an off-screen rendering context(off-screen canvas). The content is not directly displayed
 *     on the screen.
 *     This is usually used for off-screen drawing, image compositing, or screenshot scenarios.
 *     - <b>false</b>: Create a common on-screen rendering context(default behavior). The content is directly rendered
 *     to the display surface.
 * @return If the operation is successful, the canvas handle is returned. If the operation fails, an invalid handle(
 *     0) is returned.
 *     The value **0** here is an invalid handle value, not **OH_Canvas_ErrorCode**.
 *     The possible cause is insufficient memory.
 * @release OH_Canvas_DestroyHandle {return}
 * @since 26.1.0
 */
uint32_t OH_Canvas_CreateHandle(const char *componentId, const char *invokeCallbackName, bool offScreenRender);

/**
 * @brief Destroys a canvas handle.
 *
 * After this function is called, the canvas handle becomes invalid and cannot be used again.
 * Before calling this function, free the image data obtained by calling **OH_Canvas_GetImageData**
 * (through OH_Canvas_FreeImageData). **FreeImageData** only
 * invalidates the **OH_Canvas_ImageInfo** object. It does not affect the canvas.
 * @param canvas [in] Canvas handle to be destroyed.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 *     You are advised to ensure that the canvas is valid before calling this function.
 * @see OH_Canvas_CreateHandle
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_DestroyHandle(uint32_t canvas);

/**
 * @brief Sets the fill style to a solid color (in ARGB format).
 * This configuration takes effect for all subsequent fill operations.
 *
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param color [in] Color in ARGB format, in the format of 0xAARRGGBB. For example, **0xFFFF0000** indicates opaque
 *     red. The default fill color is **0xFF000000** (opaque black).
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 *     When the call is successful, the fill style is updated.
 *     If **canvas** is set to **0** or invalid, the function behavior is undefined or may trigger an assertion
 *     (depending on the underlying implementation constraints).
 *     You are advised to ensure that the input canvas handle is valid.
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_FillStyle_Color(uint32_t canvas, uint32_t color);

/**
 * @brief Sets the stroke style to a solid color (in ARGB format).
 * This configuration takes effect for all subsequent stroke operations.
 *
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param color [in] Color in ARGB format, in the format of 0xAARRGGBB. For example, **0xFFFF0000** indicates opaque
 *     red. The default stroke color is **0xFF000000** (opaque black).
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 *     When the call is successful, the stroke style is updated.
 *     If **canvas** is set to **0** or invalid, the function behavior is undefined or may trigger an assertion
 *     (depending on the underlying implementation constraints).
 *     You are advised to ensure that the input canvas handle is valid.
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_StrokeStyle_Color(uint32_t canvas, uint32_t color);

/**
 * @brief Sets the line width. This configuration takes effect for all subsequent stroke operations.
 *
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param width [in] Line width, in pixels. The default value is **2**. The recommended value range is 1 to 100.
 *     Behavior beyond this range is undefined.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 *     When the call is successful, the stroke width is updated to the specified value.
 *     If **canvas** is set to **0** or invalid, the function behavior is undefined or may trigger an assertion
 *     (depending on the underlying implementation constraints).
 *     You are advised to ensure that the input canvas handle is valid.
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetLineWidth(uint32_t canvas, uint16_t width);

/**
 * @brief Sets the line cap style, which defines the appearance of the endpoints of a line segment in a stroke
 * operation.
 * This configuration takes effect for all subsequent stroke operations.
 *
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param cap [in] Enumerated value of the line cap style. The default value is **OH_CANVAS_LINE_CAP_BUTT**.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 *     When the call is successful, the line cap style is updated.
 *     If **canvas** is set to **0** or invalid, the function behavior is undefined or may trigger an assertion
 *     (depending on the underlying implementation constraints).
 *     You are advised to ensure that the input canvas handle is valid.
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetLineCap(uint32_t canvas, OH_Canvas_LineCapType cap);

/**
 * @brief Sets the line segment join style, which controls the appearance of the corners of a line segment in a stroke
 * operation.
 * This configuration takes effect for all subsequent stroke operations.
 *
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param join [in] Enumerated value of the line segment join style. By default, **OH_CANVAS_LINE_JOIN_ROUND** is used.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 *     When the call is successful, the line join style is updated.
 *     If **canvas** is set to **0** or invalid, the function behavior is undefined or may trigger an assertion
 *     (depending on the underlying implementation constraints).
 *     You are advised to ensure that the input canvas handle is valid.
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetLineJoin(uint32_t canvas, OH_Canvas_LineJoinType join);

/**
 * @brief Sets the miter limit for sharp corner joins. When the angle between line segments
 * exceeds this limit, it will be converted to a bevel corner join.
 * This configuration takes effect for all subsequent stroke operations.
 *
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param limit [in] Miter limit. The recommended value range is 1 to 10. The default value is **10**.
 *     Values beyond this range will not be verified and may cause undefined behavior.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 *     When the call is successful, the miter limit is updated.
 *     If **canvas** is set to **0** or invalid, the function behavior is undefined or may trigger an assertion
 *     (depending on the underlying implementation constraints).
 *     You are advised to ensure that the input canvas handle is valid.
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetMiterLimit(uint32_t canvas, float limit);

/**
 * @brief Builds a rectangle path.
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 * If filling is required, you must also call the **OH_Canvas_Fill** function.
 * If stroking is required, you must call the **OH_Canvas_Stroke** function.
 *
 * @param canvas [in] Canvas handle, the value of which cannot be **0**.
 * @param rect [in] Rectangle structure that contains the coordinates and size of the area to be built.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_BuildRect(uint32_t canvas, OH_Canvas_Rect rect);

/**
 * @brief Draws and fills a specified rectangle using the current fill style.
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 *
 * @param canvas [in] Canvas handle, the value of which cannot be **0**.
 * @param rect [in] Rectangle structure that contains the coordinates and size of the area to be filled.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_FillRect(uint32_t canvas, OH_Canvas_Rect rect);

/**
 * @brief Draws a rectangle outline using the current stroke style.
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 *
 * @param canvas [in] Canvas handle, the value of which cannot be **0**.
 * @param rect [in] Rectangle structure that contains the coordinates and size of the stroke area.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_StrokeRect(uint32_t canvas, OH_Canvas_Rect rect);

/**
 * @brief Clears a rectangular area. The pixels in the rectangle are set to the background color of the canvas.
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 *
 * @param canvas [in] Canvas handle, the value of which cannot be **0**.
 * @param rect [in] Rectangle structure that contains the coordinates and size of the area to be cleared.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_ClearRect(uint32_t canvas, OH_Canvas_Rect rect);

/**
 * @brief Fills the current path.
 *
 * Fills the interior of the current path using the current fill style, including
 * the non-zero and even-odd filling rules.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_BeginPath
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Fill(uint32_t canvas);

/**
 * @brief Strokes the current path.
 *
 * Strokes the outline of the current path using the current stroke style.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_BeginPath
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Stroke(uint32_t canvas);

/**
 * @brief Starts a new path and clears all previously accumulated path data.
 * Before constructing a new shape, use this function to reset the current path.
 *
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_ClosePath
 * @see OH_Canvas_Fill
 * @see OH_Canvas_Stroke
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_BeginPath(uint32_t canvas);

/**
 * @brief Closes the current path.
 * Closes the current subpath by drawing a straight line back to the start point.
 *
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_BeginPath
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_ClosePath(uint32_t canvas);

/**
 * @brief Moves the pen to the specified coordinates without drawing a line.
 * Subsequent drawing operations will start from this point.
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 *
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param x [in] Target X coordinate, relative to the upper left corner of the canvas.
 * @param y [in] Target Y coordinate, relative to the upper left corner of the canvas.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_LineTo
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_MoveTo(uint32_t canvas, float x, float y);

/**
 * @brief Draws a straight line from the current point to the specified coordinates.
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 *
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param x [in] Target X coordinate, relative to the upper left corner of the canvas.
 * @param y [in] Target Y coordinate, relative to the upper left corner of the canvas.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_MoveTo
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_LineTo(uint32_t canvas, float x, float y);

/**
 * @brief Draws a quadratic Bezier curve.
 *
 * Draws a quadratic Bezier curve from the current pen position to the end point.
 * The curve shape is determined by the specified control point.
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param cpx [in] X coordinate of the control point, relative to the upper left corner of the canvas.
 * @param cpy [in] Y coordinate of the control point, relative to the upper left corner of the canvas.
 * @param x [in] X coordinate of the end point, relative to the upper left corner of the canvas.
 * @param y [in] Y coordinate of the end point, relative to the upper left corner of the canvas.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_QuadraticCurveTo(uint32_t canvas, float cpx, float cpy, float x, float y);

/**
 * @brief Draws a cubic Bezier curve.
 *
 * This function draws a curve from the current pen position to the end point. The curve shape is determined by
 * two specified control points.
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param cp1x [in] X coordinate of the first control point, relative to the upper left corner of the canvas.
 * @param cp1y [in] Y coordinate of the first control point, relative to the upper left corner of the canvas.
 * @param cp2x [in] X coordinate of the second control point, relative to the upper left corner of the canvas.
 * @param cp2y [in] Y coordinate of the second control point, relative to the upper left corner of the canvas.
 * @param x [in] X coordinate of the end point, relative to the upper left corner of the canvas.
 * @param y [in] Y coordinate of the end point, relative to the upper left corner of the canvas.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_BezierCurveTo(uint32_t canvas, float cp1x, float cp1y, float cp2x, float cp2y, float x,
                                            float y);

/**
 * @brief Draws an arc tangent to the line connecting the current point to two specified points.
 *
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param x1 [in] X coordinate of the first point, relative to the upper left corner of the canvas.
 * @param y1 [in] Y coordinate of the first point, relative to the upper left corner of the canvas.
 * @param x2 [in] X coordinate of the second point, relative to the upper left corner of the canvas.
 * @param y2 [in] Y coordinate of the second point, relative to the upper left corner of the canvas.
 * @param radius [in] Arc radius, in pixels. The value must be greater than **0** and cannot exceed
 *     the canvas height. Otherwise, the function returns **OH_CANVAS_ERROR_INVALID_PARAM**.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_ArcTo(uint32_t canvas, float x1, float y1, float x2, float y2, float radius);

/**
 * @brief Draws an arc with the specified center, radius, and angle range.
 *
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param x [in] X coordinate of the center, relative to the upper left corner of the canvas.
 * @param y [in] Y coordinate of the center, relative to the upper left corner of the canvas.
 * @param r [in] Arc radius, in pixels. The value must be greater than **0** and cannot exceed
 *     the canvas height. Otherwise, the function returns **OH_CANVAS_ERROR_INVALID_PARAM**.
 * @param start [in] Start angle (in radians), measured from the positive direction of the X axis.
 * @param end [in] End angle (in radians), measured from the positive direction of the X axis.
 * @param anticlockwise [in] Whether to draw the arc counterclockwise.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Arc(uint32_t canvas, float x, float y, float r, float start, float end,
                                  bool anticlockwise);

/**
 * @brief Scales the canvas coordinate system.
 * This function affects only subsequent drawing operations and does not change the drawn content.
 * The default scaling center is the origin (0, 0). To change the center, call **OH_Canvas_Translate** first.
 *
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param scaleX [in] Scaling factor for the X axis. The value **1.0** indicates no scaling, a value less than **1.0**
 *     indicates scaling down, and a value greater than **1.0** indicates scaling up.
 * @param scaleY [in] Scaling factor for the Y axis. The value **1.0** indicates no scaling, a value less than **1.0**
 *     indicates scaling down, and a value greater than **1.0** indicates scaling up.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_Rotate
 * @see OH_Canvas_Translate
 * @see OH_Canvas_Transform
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Scale(uint32_t canvas, float scaleX, float scaleY);

/**
 * @brief Rotates a canvas.
 *
 * Rotates the canvas clockwise by a specified angle. The default rotation center is the canvas origin (0, 0).
 * To change the center, call **OH_Canvas_Translate** first.
 * All subsequent drawing operations are based on this rotated coordinate system.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param angle [in] Rotation angle (in radians), measured clockwise.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_Scale
 * @see OH_Canvas_Translate
 * @see OH_Canvas_Transform
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Rotate(uint32_t canvas, float angle);

/**
 * @brief Translates a canvas.
 *
 * Applies translation transformation to a canvas. In practice, this function is typically used to change the center
 * point of the transformation method.
 * All subsequent drawing operations are based on this translated coordinate system.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param x [in] Translation distance on the X axis, in pixels. A positive value indicates a rightward movement,
 *     while a negative value indicates a leftward movement.
 * @param y [in] Translation distance on the Y axis, in pixels. A positive value indicates a downward movement,
 *     while a negative value indicates an upward movement.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_Scale
 * @see OH_Canvas_Rotate
 * @see OH_Canvas_Transform
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Translate(uint32_t canvas, float x, float y);

/**
 * @brief Applies a 2D affine transformation matrix to a canvas.
 *
 * The transformation follows the column vector convention, p' = M * p (matrix left-multiplying the point vector).
 * This function updates the current transformation matrix M_old to M = M_old * M_new(right-multiplication
 * accumulation).
 * Since matrix multiplication acts on points from right to left, M_new is applied first, followed by M_old.
 * When this function is called N times consecutively (with M1, M2, ..., MN passed in sequence), the final matrix is
 * M1 * M2 * ... * MN, with MN applied first and M1 last.
 *
 * Transformation matrix format (row-major order, with parameters filled in the following positions):
 * | scaleX  shearX  translateX |
 * | shearY  scaleY  translateY |
 * | 0       0       1          |
 *
 * Example 1 (scaling + translation): The existing translation is x+10, and the new scaling is 2.
 * Therefore, the point where x=0 is finally located at 10 (scaling 0*2=0, then +10).
 *
 * Example 2 (including shear): The existing translation is x+10, and the new shear is shearX=1.
 * Therefore, the point where x=0 and y=1 is first sheared to (1,1) and then translated to (11,1).
 * Shearing and scaling belong to the linear part of M_new and are applied at once within the same matrix.
 * There is no sequence of "scaling before shearing."
 *
 * @param canvas [in] Canvas handle, the value of which cannot be **0**.
 * @param scaleX [in] Horizontal scaling factor.
 * @param shearX [in] Horizontal shearing factor.
 * @param shearY [in] Vertical shearing factor.
 * @param scaleY [in] Vertical scaling factor.
 * @param translateX [in] Horizontal translation distance.
 * @param translateY [in] Vertical translation distance.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_SetTransform
 * @see OH_Canvas_Save
 * @see OH_Canvas_Restore
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Transform(uint32_t canvas, float scaleX, float shearX, float shearY, float scaleY,
                                        float translateX, float translateY);

/**
 * @brief Resets the transformation matrix of a canvas.
 *
 * Unlike **OH_Canvas_Transform**, this function completely resets the existing transformation,
 * whereas **OH_Canvas_Transform** accumulates transformations.
 *
 * Transformation matrix format (row-major order):
 * | scaleX  shearX  translateX |
 * | shearY  scaleY  translateY |
 * | 0       0       1          |
 *
 * @param canvas [in] Canvas handle, the value of which cannot be **0**.
 * @param scaleX [in] Horizontal scaling factor.
 * @param shearX [in] Horizontal shearing factor.
 * @param shearY [in] Vertical shearing factor.
 * @param scaleY [in] Vertical scaling factor.
 * @param translateX [in] Horizontal translation distance.
 * @param translateY [in] Vertical translation distance.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_Transform
 * @see OH_Canvas_Save
 * @see OH_Canvas_Restore
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetTransform(uint32_t canvas, float scaleX, float shearX, float shearY, float scaleY,
                                           float translateX, float translateY);

/**
 * @brief Sets the font style for a canvas.
 *
 * This function is used to configure the font for subsequent text rendering operations.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param fontName [in] Font name. The font can be a system font or a custom font registered in the system. If this
 *     parameter is **NULL** or an empty string, the function returns **OH_CANVAS_ERROR_INVALID_PARAM**.
 *     The following system font names and corresponding languages are supported:
 *     - Simplified Chinese and traditional Chinese: HarmonyOSHans-Medium.ttf
 *     - English: HarmonyOSCondensed-Regular.ttf
 *     - Encoding: The string must be encoded in UTF-8.
 * @param fontSize [in] Font size, in pixels. The value ranges from 0 to 255.
 *     A value greater than 255 will be truncated to 255.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_FillText
 * @see OH_Canvas_StrokeText
 * @see OH_Canvas_MeasureText
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetFont(uint32_t canvas, const char *fontName, uint32_t fontSize);

/**
 * @brief Sets the text alignment mode.
 *
 * Sets the horizontal and vertical alignment modes for text rendering.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param horizontalAlign [in] Horizontal alignment mode. The value must be
 *     {@link OH_CANVAS_TEXT_ALIGN_LEFT}, {@link OH_CANVAS_TEXT_ALIGN_CENTER},
 *     or {@link OH_CANVAS_TEXT_ALIGN_RIGHT}. If other enumerated values are passed, the function returns
 *     **OH_CANVAS_ERROR_INVALID_PARAM**.
 *     The default mode is left alignment.
 * @param verticalAlign [in] Vertical alignment mode. The value must be
 *     {@link OH_CANVAS_TEXT_ALIGN_TOP}, {@link OH_CANVAS_TEXT_ALIGN_CENTER},
 *     or {@link OH_CANVAS_TEXT_ALIGN_BOTTOM}. If other enumerated values are passed, the function returns
 *     **OH_CANVAS_ERROR_INVALID_PARAM**.
 *     The default mode is top alignment.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetTextAlign(uint32_t canvas, OH_Canvas_TextAlign horizontalAlign,
                                           OH_Canvas_TextAlign verticalAlign);

/**
 * @brief Renders the filled text at the specified canvas coordinates using the current font and fill style.
 *
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param text [in] Text content to be filled, which cannot be **NULL** or empty.
 *     - Length limit: The text string cannot exceed 4,096 bytes. Longer text will be truncated to 4,096 bytes.
 *     - Encoding: The string must be encoded in UTF-8.
 * @param x [in] X coordinate of the upper left corner of the text, relative to the upper left corner of the canvas.
 * @param y [in] Y coordinate of the upper left corner of the text, relative to the upper left corner of the canvas.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_SetFont
 * @see OH_Canvas_StrokeText
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_FillText(uint32_t canvas, const char *text, int16_t x, int16_t y);

/**
 * @brief Renders the stroked text at the specified canvas coordinates using the current font and stroke style.
 *
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param text [in] Text content to be stroked, which cannot be **NULL** or empty.
 *     - Length limit: The text string cannot exceed 4,096 bytes. Longer text will be truncated to 4,096 bytes.
 *     - Encoding: The string must be encoded in UTF-8.
 * @param x [in] X coordinate of the upper left corner of the text, relative to the upper left corner of the canvas.
 * @param y [in] Y coordinate of the upper left corner of the text, relative to the upper left corner of the canvas.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_SetFont
 * @see OH_Canvas_FillText
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_StrokeText(uint32_t canvas, const char *text, int16_t x, int16_t y);

/**
 * @brief Measures the text width and height.
 *
 * Calculates the size of the specified text using the current font.
 *
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param text [in] Text content to be measured, which cannot be **NULL** or empty.
 *     - Length limit: The length cannot exceed 4,096 bytes. Longer text will be truncated to 4,096 bytes.
 *     - Encoding: The string must be encoded in UTF-8.
 * @return Measured text size, in pixels.
 *     If the parameters are invalid(for example, **canvas** is set to **0**, or **text** is set to **NULL** or is
 *     empty),
 *     the returned width/height is not specified, it must not be used.
 * @see OH_Canvas_TextSize
 * @since 26.1.0
 */
OH_Canvas_TextSize OH_Canvas_MeasureText(uint32_t canvas, const char *text);

/**
 * @brief Loads image data from a specified file path and automatically allocates the required memory space.
 *
 * Read an image file and return an **OH_Canvas_ImageInfo** object.
 * **OH_Canvas_ImageInfo** is an opaque type, and its internal layout is not exposed.
 * Use the corresponding accessor APIs to obtain the image header information and pixel data.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param imagePath [in] Image file path. The path can be an absolute path. The value cannot be **NULL**.
 *     - Length limit: A path longer than 4,096 characters will be truncated to 4,096 characters before being loaded.
 *     - Encoding: The string must be encoded in UTF-8.
 * @return If the operation is successful, the **OH_Canvas_ImageInfo** struct containing image data is returned.
 *     If the operation fails, **NULL** is returned. The returned struct belongs to the caller and must be
 *     released by calling **OH_Canvas_FreeImageData** with the same canvas.
 * @release OH_Canvas_FreeImageData  {return}
 * @since 26.1.0
 */
OH_Canvas_ImageInfo *OH_Canvas_LoadImagePath(uint32_t canvas, const char *imagePath);

/**
 * @brief Draws an image. Renders an image at the specified canvas coordinates using the original image size.
 *
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param image [in] Image to be drawn. The image must be valid and successfully loaded. It can be drawn only on the
 *     canvas where it is created,
 *     and cannot be shared across canvases. If this parameter is set to **NULL**, the function returns
 *     **OH_CANVAS_ERROR_INVALID_PARAM**.
 * @param dx [in] Target X coordinate, relative to the upper left corner of the canvas.
 * @param dy [in] Target Y coordinate, relative to the upper left corner of the canvas.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_DrawImage_Size
 * @see OH_Canvas_DrawImage_Area
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_DrawImage_Position(uint32_t canvas, const OH_Canvas_ImageInfo *image, int16_t dx,
                                                 int16_t dy);

/**
 * @brief Renders an image at the specified canvas coordinates and scales the image to fit the target size.
 *
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 * @param canvas [in] Canvas handle, the value of which cannot be **0**.
 * @param image [in] Image to be drawn. The image must be valid and successfully loaded. It can be drawn only on the
 *     canvas where it is created,
 *     and cannot be shared across canvases. If this parameter is set to **NULL**, the function returns
 *     **OH_CANVAS_ERROR_INVALID_PARAM**.
 * @param dstRect [in] Destination rectangle, which specifies the position and size. If the area exceeds
 *     the canvas boundary, the area will be cropped to the actual canvas size.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_DrawImage_Position
 * @see OH_Canvas_DrawImage_Area
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_DrawImage_Size(uint32_t canvas, const OH_Canvas_ImageInfo *image, OH_Canvas_Rect dstRect);

/**
 * @brief Renders a specified rectangular area of an image in the specified canvas rendering area.
 * The image area is scaled to fit the target size.
 *
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 * @param canvas [in] Canvas handle, the value of which cannot be **0**.
 * @param image [in] Image to be drawn. The image must be valid and successfully loaded. It can be drawn only on the
 *     canvas where it is created,
 *     and cannot be shared across canvases. If this parameter is set to **NULL**, the function returns
 *     **OH_CANVAS_ERROR_INVALID_PARAM**.
 * @param srcRect [in] Source rectangle, which specifies the image area to be drawn. If the area exceeds
 *     the image boundary, the area will be cropped to the actual image size.
 * @param dstRect [in] Destination rectangle, which specifies the position and size of the canvas. If the area exceeds
 *     the canvas boundary, the area will be cropped to the actual canvas size.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_DrawImage_Position
 * @see OH_Canvas_DrawImage_Size
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_DrawImage_Area(uint32_t canvas, const OH_Canvas_ImageInfo *image, OH_Canvas_Rect srcRect,
                                             OH_Canvas_Rect dstRect);

/**
 * @brief Creates image data.
 *
 * Allocates a new image data buffer with the specified size.
 * The image data is initialized to transparent black.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param width [in] Image width, in pixels. The recommended value range is 1 to 600.
 *     Values outside this range may cause memory allocation failures.
 * @param height [in] Image height, in pixels. The recommended value range is 1 to 600.
 *     Values outside this range may cause memory allocation failures.
 * @return If the operation is successful, the **OH_Canvas_ImageInfo** struct containing image data is returned.
 *     If the operation fails, **NULL** is returned, for example, when the memory is insufficient or the canvas is
 *     invalid.
 * @release OH_Canvas_FreeImageData  {return}
 * @since 26.1.0
 */
OH_Canvas_ImageInfo *OH_Canvas_CreateImageData(uint32_t canvas, uint16_t width, uint16_t height);

/**
 * @brief Releases image data.
 *
 * After this function is called, the **OH_Canvas_ImageInfo** struct should no longer be used.
 * @param canvas [in] Canvas handle. The value cannot be **0**. It must be the same canvas used to obtain the image.
 *     Do not use a different canvas to release the image.
 * @param image [in] Image data to be released. If this parameter is set to **NULL**, the function returns
 *     **OH_CANVAS_ERROR_INVALID_PARAM**.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_CreateImageData
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_FreeImageData(uint32_t canvas, OH_Canvas_ImageInfo *image);

/**
 * @brief Obtains image data from a canvas.
 *
 * Copy the pixel data of a specified canvas area to an image data object.
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 * @param canvas [in] Canvas handle, the value of which cannot be **0**.
 * @param srcRect [in] Source rectangle, which specifies the canvas area to be read. If the area exceeds
 *     the canvas boundary, the area will be cropped to the actual canvas size.
 * @return If the operation is successful, the **OH_Canvas_ImageInfo** struct containing the image data is returned.
 *     If the operation fails, **NULL** is returned. The image size is limited by **srcRect**.
 * @release OH_Canvas_FreeImageData  {return}
 * @see OH_Canvas_PutImageData
 * @since 26.1.0
 */
OH_Canvas_ImageInfo *OH_Canvas_GetImageData(uint32_t canvas, OH_Canvas_Rect srcRect);

/**
 * @brief Places the image data at the specified canvas coordinates and renders the canvas.
 *
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param image [in] Data of the image to be drawn. The image must be valid and successfully loaded. If this parameter
 *     is set to **NULL**, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @param dx [in] Target X coordinate, relative to the upper left corner of the canvas.
 * @param dy [in] Target Y coordinate, relative to the upper left corner of the canvas.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_GetImageData
 * @see OH_Canvas_PutImageData_Area
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_PutImageData(uint32_t canvas, const OH_Canvas_ImageInfo *image, int16_t dx, int16_t dy);

/**
 * @brief Places the data of a specified area in the image at the specified canvas coordinates and renders the canvas.
 *
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 * @param canvas [in] Canvas handle, the value of which cannot be **0**.
 * @param image [in] Data of the image to be drawn. The image must be valid and successfully loaded. If this
 *     parameter is set to **NULL**,
 *     the function returns **OH_CANVAS_ERROR_INVALID_PARAM**.
 * @param dx [in] Target X coordinate, relative to the upper left corner of the canvas.
 * @param dy [in] Target Y coordinate, relative to the upper left corner of the canvas.
 * @param srcRect [in] Source rectangle, which specifies the image area to be drawn.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_PutImageData
 * @see OH_Canvas_GetImageData
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_PutImageData_Area(uint32_t canvas, const OH_Canvas_ImageInfo *image, int16_t dx,
                                                int16_t dy, OH_Canvas_Rect srcRect);

/**
 * @brief Crops a rectangular area on the canvas.
 *
 * Set the cropping area to a specified rectangle.
 * Only the pixels within the cropping area are affected by subsequent drawing operations.
 * If a cropping area already exists, it will be replaced with the new area.
 * If the area exceeds the canvas boundary, it will be cropped to the actual canvas size.
 * The coordinate origin is located at the upper left corner of the canvas, the positive X axis points rightward, and
 * the positive Y axis points downward.
 * @param canvas [in] Canvas handle, the value of which cannot be **0**.
 * @param rect [in] Rectangle struct that contains the coordinates and size of the cropping area.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_Save
 * @see OH_Canvas_Restore
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_ClipRect(uint32_t canvas, OH_Canvas_Rect rect);

/**
 * @brief Sets the global opacity.
 *
 * This function sets the global opacity for all subsequent drawing operations.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param alpha [in] Opacity value, ranging from 0 (completely transparent) to 255 (completely opaque).
 *     The default value is **255**.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetGlobalAlpha(uint32_t canvas, uint8_t alpha);

/**
 * @brief Sets the global blending operation.
 *
 * Sets the blend mode for image compositing on the canvas.
 * The blend mode determines how the newly drawn image (source) is combined with the existing image (destination).
 *
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param operation [in] Enumerated value of the blending operation.
 *     The default value is **OH_CANVAS_BLEND_TYPE_SRC_OVER**.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_BlendType
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetGlobalCompositeOperation(uint32_t canvas, OH_Canvas_BlendType operation);

/**
 * @brief Sets the canvas width.
 *
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param width [in] Canvas width, in pixels. The recommended value range is 1 to 600.
 *     Values beyond this range will not be verified. They may cause memory
 *     allocation failure or undefined behavior in subsequent drawing operations.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 *     If the value of **width** is beyond the recommended range, the behavior is undefined.
 * @see OH_Canvas_GetWidth
 * @see OH_Canvas_SetHeight
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetWidth(uint32_t canvas, uint32_t width);

/**
 * @brief Obtains the canvas width.
 *
 * Returns the current width of the canvas rendering surface.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @return Canvas width, in pixels. The value **0** is a valid width.
 *     The caller must ensure that the value of **canvas** is valid. If **canvas** is set to **0** or
 *     is invalid, the behavior is undefined, and the return value must not be used.
 * @see OH_Canvas_SetWidth
 * @since 26.1.0
 */
uint32_t OH_Canvas_GetWidth(uint32_t canvas);

/**
 * @brief Sets the canvas height.
 *
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @param height [in] Canvas height, in pixels. The recommended value range is 1 to 600.
 *     Values beyond this range will not be verified. They may cause memory
 *     allocation failure or undefined behavior in subsequent drawing operations.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 *     If the value of **height** is beyond the recommended range, the behavior is undefined.
 * @see OH_Canvas_GetHeight
 * @see OH_Canvas_SetWidth
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_SetHeight(uint32_t canvas, uint32_t height);

/**
 * @brief Obtains the canvas height.
 *
 * Returns the current height of the canvas rendering surface.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @return Canvas height, in pixels. The value **0** is a valid height.
 *     The caller must ensure that the value of **canvas** is valid. If **canvas** is set to **0** or
 *     is invalid, the behavior is undefined, and the return value must not be used.
 * @see OH_Canvas_SetHeight
 * @since 26.1.0
 */
uint32_t OH_Canvas_GetHeight(uint32_t canvas);

/**
 * @brief Saves the current canvas state.
 *
 * The state includes the transformation matrix, cropping region, and style settings.
 * Use **OH_Canvas_Restore** to restore the saved state. Each **OH_Canvas_Save** must be paired with the corresponding
 * **OH_Canvas_Restore**.
 * The state stack dynamically increases and has no fixed depth limit. Number of save times
 * is limited only by the available memory.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_Restore
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Save(uint32_t canvas);

/**
 * @brief Restores the previously saved canvas state.
 *
 * Restores the canvas state saved by the latest unmatched call to **OH_Canvas_Save**. Each **OH_Canvas_Save** must be
 * paired with the corresponding **OH_Canvas_Restore**.
 * Calling **OH_Canvas_Restore** without a matching **OH_Canvas_Save** will have no effect.
 * The restored state includes the transformation matrix, cropping region, and style settings.
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @see OH_Canvas_Save
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Restore(uint32_t canvas);

/**
 * @brief Clears the canvas content.
 *
 * Resets the entire canvas to the background color.
 * All drawing content will be removed.
 * This operation does not clear the saved canvas state (such as the transformation matrix, cropping region,
 * and style settings).
 * @param canvas [in] Canvas handle. The value cannot be **0**.
 * @return Result code.
 *     When the operation is successful, **OH_CANVAS_SUCCESS** is returned.
 *     When the parameter is invalid, **OH_CANVAS_ERROR_INVALID_PARAM** is returned.
 * @since 26.1.0
 */
OH_Canvas_ErrorCode OH_Canvas_Clear(uint32_t canvas);

#ifdef __cplusplus
}
#endif

/** @} */

#endif /* SLIM_CANVAS_API_H */

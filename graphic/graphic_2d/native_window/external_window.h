/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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
 * @addtogroup NativeWindow
 * @{
 *
 * @brief Defines functions for obtaining and using NativeWindow.
 *
 * @since 8
 */

/**
 * @file external_window.h 
 *
 * @brief Defines functions for obtaining and using NativeWindow. Based on the producer-consumer model, NativeWindow
 * manages the application, writing, and consumption of graphics buffers through buffer queues. Developers apply for
 * OHNativeWindowBuffer through OHNativeWindow, write content to the buffer, and send the content to the buffer queue
 * for consumers to use. For details, see Native Window Development Guide(C/C++)](
 * docroot://graphics/native-window-guidelines.md).
 * @kit ArkGraphics2D
 * @library libnative_window.so
 * @syscap SystemCapability.Graphic.Graphic2D.NativeWindow
 * @since 8
 */

#ifndef NDK_INCLUDE_EXTERNAL_NATIVE_WINDOW_H_
#define NDK_INCLUDE_EXTERNAL_NATIVE_WINDOW_H_

#include <stdint.h>
#include "buffer_handle.h"
#include "../native_buffer/buffer_common.h"
#include "IPCKit/ipc_cparcel.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Indicates the rectangular area(dirty area) where the contents of the local window OHNativeWindow need to be
 * updated.
 * @since 8
 */
typedef struct Region {
    /** @brief If rects is a null pointer nullptr, the default buffer size is dirty.*/
    struct {
        int32_t x;
        int32_t y;
        uint32_t w;
        uint32_t h;
    } Rect *rects;
    /** @brief If rectNumber is 0, the default buffer size is dirty.*/
    int32_t rectNumber;
}Region;

/**
 * @brief Rectangular area in the screen coordinate system, which is described by the coordinate of the upper left
 * corner and the width and height. The unit is pixel(px).
 *
 * @since 26.1.0
 */
typedef struct OH_NativeWindow_ScreenInfoRect {
    /**
     * @brief X-axis coordinate of a matrix object. The coordinate origin is the upper left corner of the screen, and
     * the X-axis right is positive.
     * @since 26.1.0
     */
    int32_t x;
    /**
     * @brief Indicates the Y-axis coordinate of a matrix object. The coordinate origin is the upper left corner of the
     * screen, and the Y-axis downward is positive.
     * @since 26.1.0
     */
    int32_t y;
    /**
     * @brief The width of the rectangular object.
     * @since 26.1.0
     */
    int32_t w;
    /**
     * @brief The height of the rectangular object.
     * @since 26.1.0
     */
    int32_t h;
} OH_NativeWindow_ScreenInfoRect;

/**
 * @brief 
The opcode in the OH_NativeWindow_NativeWindowHandleOpt() function.
 * @since 8
 */
typedef enum NativeWindowOperation {
    /**
     * @brief Sets the geometry of the local window buffer. The variable parameter in the function is
     * [in] int32_t width, [out] int32_t height.
     * Note: The sequence of the width and height is different from that of the obtained width and height.
     */
    SET_BUFFER_GEOMETRY,
    /**
     * @brief Obtains the geometry of the local window buffer. The variable parameter in the function is
     * [in] int32_t *height, [out] int32_t *width.
     * Note: The obtained width and height sequence is different from the configured width and height sequence.
     */
    GET_BUFFER_GEOMETRY,
    /**
     * @brief Obtains the local window buffer format. The variable parameter in the function is [out] int32_t *format.
     * For details about the value, see {@link OH_NativeBuffer_Format} enumerated value.
     */
    GET_FORMAT,
    /**
     * @brief Sets the local window buffer format. The variable parameter in the function is [in] int32_t format. For
     * details about the value, see {@link OH_NativeBuffer_Format} enumerated value.
     */
    SET_FORMAT,
    /**
     * @brief Obtains the read/write mode of the local window. The variable parameter in the function is [out] uint64_t
     * *usage. For details about the value, see {@link OH_NativeBuffer_Usage} enumerated value.
     */
    GET_USAGE,
    /**
     * @brief 
Sets the read/write mode of the local window buffer. The variable parameter in the function is [in] uint64_t
     * usage. For details about the value, see {@link OH_NativeBuffer_Usage} enumerated value.
     */
    SET_USAGE,
    /**
     * @brief 
Sets the stride of the local window buffer. The variable parameter in the function is [out] int32_t stride.
     * @deprecated since 16
     */
    SET_STRIDE,
    /**
     * get native window buffer stride,
     * variable parameter in function is
     * [out] int32_t *stride.
     * @deprecated since 16
     * @useinstead Use {@link OH_NativeWindow_GetBufferHandleFromNative} to get a {@link BufferHandleand} from a buffer
     * and then retrieve the stride from the {@link BufferHandle}.
     */
    GET_STRIDE,
    /**
     * @brief 
Sets the buffer exchange interval of the local window. The variable parameter in the function is [in] int32_t interval.
     */
    SET_SWAP_INTERVAL,
    /**
     * @brief Obtains the local window buffer exchange interval. The variable parameter in the function is [out] int32_t
     * *interval.
     */
    GET_SWAP_INTERVAL,
    /**
     * @brief Sets the timeout duration of the local window request buffer. The default value is 3000 ms. The variable
     * parameter in the function is [in] int32_t timeout, in milliseconds.
     */
    SET_TIMEOUT,
    /**
     * @brief Timeout interval for obtaining the local window request buffer. The default value is 3000 ms. The variable
     * parameter in the function is [out] int32_t *timeout, in milliseconds.
     */
    GET_TIMEOUT,
    /**
     * @brief Sets the color space of the local window buffer. The variable parameter in the function is [in] int32_t
     * colorGamut. For details about the value, see {@link OH_NativeBuffer_ColorGamut} enumerated value.
     */
    SET_COLOR_GAMUT,
    /**
     * @brief Obtains the color space of the local window buffer. The variable parameter in the function is [out]
     * int32_t *colorGamut. For details about the value, see {@link OH_NativeBuffer_ColorGamut} enumerated value.
     */
    GET_COLOR_GAMUT,
    /**
     * @brief 
Sets the local window buffer transformation. The variable parameter in the function is [in] int32_t transform.
     * For details about the value, see {@link OH_NativeBuffer_TransformType} enumerated value.
     */
    SET_TRANSFORM,
    /**
     * @brief Obtains the local window buffer transformation. The variable parameter in the function is [out] int32_t
     * *transform. For details about the value, see {@link OH_NativeBuffer_TransformType} enumerated value.
     */
    GET_TRANSFORM,
    /**
     * @brief Sets the UI timestamp of the local window buffer. The variable parameter in the function is [in] uint64_t
     * uiTimestamp.
     */
    SET_UI_TIMESTAMP,
    /**
     * @brief 
Obtains the buffer queue size. The variable parameter in the function is [out] int32_t *size.
     * @since 12
     */
    GET_BUFFERQUEUE_SIZE,
    /**
     * @brief Sets the local window content source. The variable parameter in the function is [in] int32_t sourceType.
     * For details about the value, see {@link OHSurfaceSource} enumerated value.
     * @since 12
     */
    SET_SOURCE_TYPE,
    /**
     * @brief Obtains the source of the local window content. The variable parameter in the function is [out] int32_t
     * *sourceType. For details about the value, see {@link OHSurfaceSource} enumerated value.
     * @since 12
     */
    GET_SOURCE_TYPE,
    /**
     * @brief Specifies the name of the local window application framework. The variable parameter in the function is
     * [in] char* frameworkType, which supports a maximum of 64 bytes.
     * @since 12
     */
    SET_APP_FRAMEWORK_TYPE,
    /**
     * @brief Obtains the name of the local window application framework. The variable parameter in the function is
     * [out] char** frameworkType.
     * @since 12
     */
    GET_APP_FRAMEWORK_TYPE,
    /**
     * @brief Sets the HDR white point luminance. The variable parameter in the function is [in] float brightness. The
     * value range is [0.0f, 1.0f].
     * @since 12
     */
    SET_HDR_WHITE_POINT_BRIGHTNESS,
    /**
     * @brief Sets the brightness of the SDR white point. The variable parameter in the function is [in] float
     * brightness. The value range is [0.0f, 1.0f].
     * @since 12
     */
    SET_SDR_WHITE_POINT_BRIGHTNESS,
    /**
     * @brief 
Sets the timestamp of the expected display time in the local window buffer. The timestamp takes effect only when
     * RenderService is the consumer of the local window. After this operation is performed, the timestamp takes effect
     * only after <b>OH_NativeWindow_NativeWindowFlushBuffer()</b> is invoked. The producer saves the buffer to the
     * queue next time. The buffer is consumed by the RenderService and displayed on the screen only after the expected
     * display time reaches the specified value. If multiple producers put buffers in the buffer queue,
     * desiredPresentTimestamp is set for all buffers and the expected display time reaches, the buffers that enter the
     * queue earlier will be discarded by the consumer. If the expected display time is more than 1 second greater than
     * the consumer-provided time, the expected display timestamp is ignored. The variable parameter in the function is
     * [in] int64_t desiredPresentTimestamp. The value range is greater than 0. The value is generated by the
     * std::chrono::steady_clock standard library clock and the unit is nanosecond.
     * @since 13
     */
    SET_DESIRED_PRESENT_TIMESTAMP = 24,
    /**
     * @brief Sets the DMA buffer name. After this operation code is used to set a name, the name of the buffer applied
     * for by {@link OH_NativeWindow_NativeWindowRequestBuffer} is used. The name is recorded in the kernel DMA-BUF
     * information to locate the source of the buffer during memory leakage check. The DMA buffer(Direct Memory Access
     * Buffer, direct memory access buffer) is a memory that can be shared by multiple processes and hardware. The
     * graphics buffer corresponding to the OHNativeWindowBuffer is allocated based on the kernel DMA-BUF mechanism. The
     * variable parameter in the function is [in] const char* name, which must start with a letter and contain only
     * letters and digits. The length cannot exceed 64 bytes. The <!--RP1--> development board <!--RP1End--> supports a
     * maximum of 31 bytes.
     * @since 26.0.1
     */
    OH_NATIVEWINDOW_SET_DMABUFFER_NAME = 25,
    /**
     * @brief Sets the screen information of the local window. Use {@link OH_NativeWindow_ScreenInfoRect} to set the offset
     * and size of the valid area of the current frame in the buffer and the offset and size of the valid area of the
     * current frame in the buffer. In addition, you need to set a rotation angle(in degrees). <br/>This operation code must
     * be used together with {@link OH_NativeBuffer_GetScreenInfo} or {@link OH_NativeImage_GetScreenInfo} to obtain the
     * screen information. The variable parameters in the function are [in] const OH_NativeWindow_ScreenInfoRect
     * *currentFrameRect, [in] const OH_NativeWindow_ScreenInfoRect *originalRect, and [in] float angle.
     * @since 26.1.0
     */
    OH_NATIVEWINDOW_SET_SCREEN_INFO = 26,
    /**
     * @brief Obtains the local window screen information set by {@link OH_NATIVEWINDOW_SET_SCREEN_INFO}.
     * The variable parameter in the function is
     * [out] OH_NativeWindow_ScreenInfoRect *currentFrameRect,
     * [out] OH_NativeWindow_ScreenInfoRect *originalRect,
     * [out] float *angle.
     * Note: The variable parameters indicate the current frame offset and size, the original screen offset and size,
     * and the rotation angle(in degrees).
     * @since 26.1.0
     */
    OH_NATIVEWINDOW_GET_SCREEN_INFO = 27
} NativeWindowOperation;

/**
 * @brief 
Zoom mode.
 * @since 9
 * @deprecated since 10
 * @useinstead OHScalingModeV2
 */
typedef enum {
    /**
     * @brief The window contents cannot be updated until a buffer of the window size is received.
     */
    OH_SCALING_MODE_FREEZE = 0,
    /**
     * @brief The buffer is scaled in 2D to match the window size.
     */
    OH_SCALING_MODE_SCALE_TO_WINDOW,
    /**
     * @brief Buffers are uniformly scaled so that the smaller size of the buffer matches the window size.
     */
    OH_SCALING_MODE_SCALE_CROP,
    /**
     * @brief The window is cropped to the size of the buffer crop rectangle, and pixels outside the crop rectangle are
     * treated as completely transparent.
     */
    OH_SCALING_MODE_NO_SCALE_CROP
} OHScalingMode;

/**
 * @brief Enumeration of the rendering scaling mode. The display effect of each enumerated item in the following table
 * is implemented based on the {@link ARKUI_RENDER_FIT_RESIZE_FILL} enumerated value of {@link ArkUI_RenderFit}. If this
 * parameter is set to another enumerated value of ArkUI_RenderFit, the actual display effect of the buffer may be
 * different from that described in the following table.
 * @since 12
 */
typedef enum {
    /**
     * @brief Freezes the window. The window content is not updated until a buffer equal to the window size is received.
     */
    OH_SCALING_MODE_FREEZE_V2 = 0,
    /**
     * @brief The buffer is pulled and scaled to match the window size.
     */
    OH_SCALING_MODE_SCALE_TO_WINDOW_V2,
    /**
     * @brief The buffer is scaled to the original scale so that the smaller side of the buffer matches the window, and
     * the portion of the longer side beyond the window is considered transparent.
     */
    OH_SCALING_MODE_SCALE_CROP_V2,
    /**
     * @brief Crops the buffer by window size, and pixels outside the crop rectangle are considered completely
     * transparent.
     */
    OH_SCALING_MODE_NO_SCALE_CROP_V2,
    /**
     * @brief The buffer is scaled to the original scale. Preferentially display all buffer contents. If the scale is
     * different from the window scale, fills the unfilled area of the window with the background color.
     * <!--RP1-->Development board <!--RP1End--> does not support this mode.
     */
    OH_SCALING_MODE_SCALE_FIT_V2
} OHScalingModeV2;

/**
 * @brief Enumerates HDR metadata keywords.
 * @since 9
 * @deprecated since 10
 */
typedef enum {
    /** @brief X coordinate of the red primary color.*/
    OH_METAKEY_RED_PRIMARY_X = 0,
    /** @brief Y coordinate of the red primary color.*/
    OH_METAKEY_RED_PRIMARY_Y = 1,
    /** @brief 
X coordinate of the green primary color.*/
    OH_METAKEY_GREEN_PRIMARY_X = 2,
    /** @brief Indicates the Y coordinate of the green primary color.*/
    OH_METAKEY_GREEN_PRIMARY_Y = 3,
    /** @brief Indicates the X coordinate of the blue base color.*/
    OH_METAKEY_BLUE_PRIMARY_X = 4,
    /** @brief Indicates the Y coordinate of the blue base color.*/
    OH_METAKEY_BLUE_PRIMARY_Y = 5,
    /** @brief Indicates the X coordinate of the white point.*/
    OH_METAKEY_WHITE_PRIMARY_X = 6,
    /** @brief 
Indicates the Y coordinate of a white point.*/
    OH_METAKEY_WHITE_PRIMARY_Y = 7,
    /** @brief Maximum brightness.*/
    OH_METAKEY_MAX_LUMINANCE = 8,
    /** @brief 
Minimal brightness.*/
    OH_METAKEY_MIN_LUMINANCE = 9,
    /** @brief 
Maximum content brightness level.*/
    OH_METAKEY_MAX_CONTENT_LIGHT_LEVEL = 10,
    /** @brief Maximum frame average luminance level.*/
    OH_METAKEY_MAX_FRAME_AVERAGE_LIGHT_LEVEL = 11,
    /** @brief HDR10 Plus。*/
    OH_METAKEY_HDR10_PLUS = 12,
    /** @brief Vivid。*/
    OH_METAKEY_HDR_VIVID = 13
} OHHDRMetadataKey;

/**
 * @brief Definition of the HDR metadata structure.
 * @since 9
 * @deprecated since 10
 */
typedef struct {
    /** @brief HDR metadata keyword.*/
    OHHDRMetadataKey key;
    /** @brief Value corresponding to the keyword.*/
    float value;
} OHHDRMetaData;

/**
 * @brief Defines the extended data handle structure.
 * @since 9
 * @deprecated since 10
 */
typedef struct OHExtDataHandle {
    /** @brief Handle Fd. - 1 indicates not supported.*/
    int32_t fd;
    /** @brief Number of Reserve arrays.*/
    uint32_t reserveInts;
    /** @brief Reserve array.*/
    int32_t reserve[0];
} OHExtDataHandle;

/**
 * @brief Local window content source type enumeration.
 * @since 12
 */
typedef enum {
    /**
     * @brief Default source of window content.
     */
    OH_SURFACE_SOURCE_DEFAULT = 0,
    /**
     * @brief The window content comes from the UI.
     */
    OH_SURFACE_SOURCE_UI,
    /**
     * @brief The window content comes from the game.
     */
    OH_SURFACE_SOURCE_GAME,
    /**
     * @brief The window content comes from the camera.
     */
    OH_SURFACE_SOURCE_CAMERA,
    /**
     * @brief 
The window content is from the video.
     */
    OH_SURFACE_SOURCE_VIDEO
} OHSurfaceSource;

/**
 * @brief Creates an OHNativeWindow instance. Each call produces a new OHNativeWindow instance.
 * Note: This interface is unavailable and can be created using {@link OH_NativeImage_AcquireNativeWindow} or
 * XComponent.
 *
 *
 * @param pSurface [in] A pointer to ProducerSurface of the sptr<OHOS::Surface> type.
 * @return Returns a pointer to a structure instance of {@link OHNativeWindow}.
 * @since 8
 * @deprecated since 12
 */
OHNativeWindow* OH_NativeWindow_CreateNativeWindow(void* pSurface);

/**
 * @brief The value of reference counting of the OHNativeWindow object is decreased by 1. When the reference count is 0,
 * the OHNativeWindow object is destructed. This interface is a non-thread-safe interface.
 *
 * @param window [in] Pointer to an OHNativeWindow structure instance.
 * @since 8
 */
void OH_NativeWindow_DestroyNativeWindow(OHNativeWindow* window);

/**
 * @brief Creates an OHNativeWindowBuffer instance. Each call will generate a new OHNativeWindowBuffer instance.
 * Note: This interface is unavailable and is replaced by
 * {@link OH_NativeWindow_CreateNativeWindowBufferFromNativeBuffer}.
 *
 *
 * @param pSurfaceBuffer [in] Pointer to the producer buffer. The type is sptr<OHOS::SurfaceBuffer>.
 * @return Returns a pointer to a structure instance of {@link OHNativeWindowBuffer}.
 * @since 8
 * @deprecated since 12
 * @useinstead OH_NativeWindow_CreateNativeWindowBufferFromNativeBuffer
 */
OHNativeWindowBuffer* OH_NativeWindow_CreateNativeWindowBufferFromSurfaceBuffer(void* pSurfaceBuffer);

/**
 * @brief Creates an OHNativeWindowBuffer instance. Each call will generate a new OHNativeWindowBuffer instance. This
 * interface must be used together with the {@link OH_NativeWindow_DestroyNativeWindowBuffer} interface. Otherwise,
 * memory leakage occurs. This interface is a non-thread-safe interface.
 *
 * @param nativeBuffer [in] A pointer to {@link OH_NativeBuffer}.
 * @return Returns a pointer to a structure instance of {@link OHNativeWindowBuffer}.
 * @since 11
 */
OHNativeWindowBuffer* OH_NativeWindow_CreateNativeWindowBufferFromNativeBuffer(OH_NativeBuffer* nativeBuffer);

/**
 * @brief The value of reference counting of the OHNativeWindowBuffer object is decreased by 1. When the reference count
 * is 0, the OHNativeWindowBuffer object is destructed. This interface is a non-thread-safe interface.
 *
 * @param buffer [in] Pointer to an OHNativeWindowBuffer structure instance.
 * @since 8
 */
void OH_NativeWindow_DestroyNativeWindowBuffer(OHNativeWindowBuffer* buffer);

/**
 * @brief Apply for an OHNativeWindowBuffer through the OHNativeWindow object for content production. Before calling
 * this MPI, you need to set the width and height of OHNativeWindow by calling {@link SET_BUFFER_GEOMETRY}. If the width
 * and height are not set, the default width and height set on the consumer end are used. This interface must be used
 * together with the {@link OH_NativeWindow_NativeWindowFlushBuffer} interface. Otherwise, the memory will be used up.
 * When fenceFd is used up, you need to close it. This interface is a non-thread-safe interface.
 *
 * @param window [in] Pointer to an OHNativeWindow structure instance.
 * @param buffer [out] A pointer to the {@link OHNativeWindowBuffer} pointer(secondary pointer). You can obtain the
 *     BufferHandle structure by calling OH_NativeWindow_GetBufferHandleFromNative() to access the buffer memory.
 * @param fenceFd [out] A file descriptor handle used for GPU/CPU synchronization. The values and meanings are as
 *     follows: Return ≥ 0: The buffer is being used by the GPU. Wait until the file descriptor fenceFd is ready. Return
 *     - 1: The buffer can be used directly.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li> When the window, buffer, or fenceFd is a null pointer or the window object is invalid,
 *     {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>When no buffer is available in the buffer queue, {@link NATIVE_ERROR_NO_BUFFER} is returned. </li>
 *     <li>If the consumer does not exist, {@link NATIVE_ERROR_NO_CONSUMER} is returned. </li>
 *     <li>When cross-process communication fails, {@link NATIVE_ERROR_BINDER_ERROR} is returned. </li>
 *     <li>If no listener is registered on the consumer, {@link NATIVE_ERROR_CONSUMER_NO_LISTENER_REGISTERED} is
 *     returned. </li>
 *     <li>If the consumer is connected, {@NATIVE_ERROR_CONSUMER_CONNECTED} is returned. </li>
 *     <li>When the client is disconnected from the consumer, {@NATIVE_ERROR_CONSUMER_DISCONNECTED} is returned. </li>
 *     <li>The surface of the window is a null pointer, or the buffer fails to be requested due to unknown reasons.
 *     Returns {@link NATIVE_ERROR_UNKNOWN}. </li>
 *     </ul>
 * @since 8
 */
int32_t OH_NativeWindow_NativeWindowRequestBuffer(OHNativeWindow *window,
    OHNativeWindowBuffer **buffer, int *fenceFd);

/**
 * @brief Use the OHNativeWindow to place the OHNativeWindowBuffer of the produced content back to the buffer queue for
 * content consumption. The system closes fenceFd. You do not need to close fenceFd. This interface is a non-thread-safe
 * interface.
 *
 * @param window [in] Pointer to an OHNativeWindow structure instance.
 * @param buffer [in] Pointer to an OHNativeWindowBuffer structure instance.
 * @param fenceFd [in] A file descriptor handle for synchronizing the timing. The values and meanings are as
 *     follows: Return - 1: The CPU rendering is complete and the timing synchronization is not required. If the return
 *     value is greater than or equal to 0, the object is synchronized from the GPU(for example,
 *     eglDupNativeFenceFDANDROID of the EGL). The peer end needs to synchronize the timing through this fenceFd.
 * @param region [in] A region structure, indicating a dirty region where content is updated. The maximum number of
 *     Region.rectNumber is 1000. When rectNumber is less than or equal to 0 or greater than 1000, the entire buffer is
 *     used as the dirty area. Region.rect uses the lower left corner of the buffer as the coordinate origin.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window or buffer is a null pointer, the window object is invalid, or the surface of the window is a
 *     null pointer,
 *     Returns {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li> When the buffer status is not REQUESTED or Attached, {@link NATIVE_ERROR_BUFFER_STATE_INVALID} is returned.
 *     </li>
 *     <li>When the buffer is not in the buffer of the queue, {@link NATIVE_ERROR_BUFFER_NOT_IN_CACHE} is returned.
 *     </li>
 *     <li> When the buffer or synchronization fence is invalid, {@link NATIVE_ERROR_INVALID_OPERATION} is returned.
 *     </li>
 *     <li>If no listener is registered on the consumer, {@link NATIVE_ERROR_CONSUMER_NO_LISTENER_REGISTERED} is
 *     returned. </li>
 *     <li>If the consumer does not exist, {@link NATIVE_ERROR_NO_CONSUMER} is returned. </li>
 *     <li>When cross-process communication fails, {@link NATIVE_ERROR_BINDER_ERROR} is returned. </li>
 *     <li>When the device is disconnected from the consumer, {@link NATIVE_ERROR_CONSUMER_DISCONNECTED} is returned.
 *     </li>
 *     <li>When the underlying HDI interface fails to be invoked, {@link NATIVE_ERROR_HDI_ERROR} is returned. </li>
 *     <li>When sending the display buffer fails, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 8
 */
int32_t OH_NativeWindow_NativeWindowFlushBuffer(OHNativeWindow *window, OHNativeWindowBuffer *buffer,
    int fenceFd, Region region);

/**
 * @brief Obtains the OHNativeWindowBuffer that is sent back to the buffer queue last time from the OHNativeWindow.
 *
 * @param window [in] Pointer to an OHNativeWindow structure instance.
 * @param buffer [out] Pointer to the OHNativeWindowBuffer structure.
 * @param fenceFd [out] A pointer to a file descriptor.
 * @param matrix [out] indicates the retrieved 4 * 4 transformation matrix.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li> When the window, buffer, or fenceFd is a null pointer or the window object is invalid,
 *     {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>If there is no buffer for the last display, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>When cross-process communication fails, {@link NATIVE_ERROR_BINDER_ERROR} is returned. </li>
 *     <li>When reading the buffer or transformation matrix fails, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 11
 * @deprecated since 12
 * @useinstead OH_NativeWindow_GetLastFlushedBufferV2
 */
int32_t OH_NativeWindow_GetLastFlushedBuffer(OHNativeWindow *window, OHNativeWindowBuffer **buffer,
    int *fenceFd, float matrix[16]);

/**
 * @brief The OHNativeWindow returns the previously applied OHNativeWindowBuffer to the buffer queue for next
 * application. This interface is a non-thread-safe interface.
 *
 * @param window [in] Pointer to an OHNativeWindow structure instance.
 * @param buffer [in] Pointer to an OHNativeWindowBuffer structure instance.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window or buffer is a null pointer, the window object is invalid, or the surface of the window is a
 *     null pointer,
 *     Returns {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     </ul>
 * @since 8
 */
int32_t OH_NativeWindow_NativeWindowAbortBuffer(OHNativeWindow *window, OHNativeWindowBuffer *buffer);
/**
 * @brief Sets or obtains the attributes of the OHNativeWindow, including the width, height, and content format. This
 * interface is a non-thread-safe interface. <p><strong>API Description</strong> <strong>Performance
 * Description</strong> <p> By default, the window buffer in the current operating system is accessed through the CPU.
 * If the application does not need to use the CPU to access the window buffer data, you can actively disable the CPU
 * access to improve energy efficiency and reduce power consumption. </p><p>For details about how to optimize the power
 * consumption of the read and write operations of the data buffer, see
 * [How to Disable the CPU Access Window Buffer to Reduce Power Consumption](
 * https://developer.huawei.com/consumer/cn/doc/doccenter-dev-faq/faqs-arkgraphics-2d-14). </p> </p>
 *
 * @param window [in] Pointer to an OHNativeWindow structure instance.
 * @param code [in] indicates the operation code. For details, see {@link NativeWindowOperation}. Otherwise,
 *     unexpected behavior may occur.
 * @param... [in] Variable parameter, which must be the same as the data type corresponding to the operation code.
 *     The number of input parameters must be transferred strictly according to the operation code prompt. Otherwise,
 *     undefined behavior may occur.
 * @return <ul>
 *     <li>When the interface is successfully executed or the operation code is not in the enumerated range,
 *     {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window is null, the window object is invalid, or the surface of the window is null,
 *     {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     </ul>
 * @since 8
 */
int32_t OH_NativeWindow_NativeWindowHandleOpt(OHNativeWindow *window, int code, ...);

/**
 * @brief Obtain the BufferHandle pointer of the buffer through OHNativeWindowBuffer. This interface is a
 * non-thread-safe interface.
 *
 * @param buffer [in] Pointer to an OHNativeWindowBuffer structure instance.
 * @return Returns a pointer to a structure instance of {@link BufferHandle}.
 * @since 8
 */
BufferHandle *OH_NativeWindow_GetBufferHandleFromNative(OHNativeWindowBuffer *buffer);

/**
 * @brief Add a NativeObject reference counting. This interface must be used together with the
 * {@link OH_NativeWindow_NativeObjectUnreference} interface. Otherwise, memory leakage occurs. This interface is a
 * non-thread-safe interface.
 *
 * @param obj [in] Pointer to an OHNativeWindow or OHNativeWindowBuffer structure instance.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When obj is a null pointer or is not a valid NativeObject, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is
 *     returned. </li>
 *     </ul>
 * @since 8
 */
int32_t OH_NativeWindow_NativeObjectReference(void *obj);

/**
 * @brief Reduce the reference counting of a native object. When the reference count is reduced to 0, the native object
 * is destructed. This interface is a non-thread-safe interface.
 *
 * @param obj [in] Pointer to an OHNativeWindow or OHNativeWindowBuffer structure instance.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When obj is a null pointer or obj is not a valid NativeObject, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is
 *     returned. </li>
 *     </ul>
 * @since 8
 */
int32_t OH_NativeWindow_NativeObjectUnreference(void *obj);

/**
 * @brief Obtains the MagicId of the NativeObject. This interface is a non-thread-safe interface.
 *
 * @param obj [in] Pointer to an OHNativeWindow or OHNativeWindowBuffer structure instance.
 * @return The return value of MagicId is a magic number, which is unique for each NativeObject.
 * @since 8
 */
int32_t OH_NativeWindow_GetNativeObjectMagic(void *obj);

/**
 * @brief Sets the ScalingMode of the OHNativeWindow.
 *
 * @param window [in] Pointer to an OHNativeWindow structure instance.
 * @param sequence [in] Sequence of the production buffer.
 * @param scalingMode [in] Enumerated value OHScalingMode.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window is null, the window object is invalid, the surface of the window is null, or the scalingMode
 *     exceeds the valid range,
 *     Return {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>When cross-process communication fails, {@link NATIVE_ERROR_BINDER_ERROR} is returned. </li>
 *     <li>When setting the zoom mode fails, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 9
 * @deprecated since 10
 * @useinstead OH_NativeWindow_NativeWindowSetScalingModeV2
 */
int32_t OH_NativeWindow_NativeWindowSetScalingMode(OHNativeWindow *window, uint32_t sequence,
                                                   OHScalingMode scalingMode);

/**
 * @brief Sets the OHNativeWindow metadata.
 *
 * @param window [in] Pointer to an OHNativeWindow structure instance.
 * @param sequence [in] Sequence of the production buffer.
 * @param size [in] Size of the OHHDRMetaData array. The maximum value is 3000. If the value exceeds 3000, the value
 *     NATIVE_ERROR_INVALID_ARGUMENT is returned.
 * @param metaData [in] Pointer to the OHHDRMetaData array.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window is null, the window object is invalid, the surface of the window is null, the size is less
 *     than or equal to 0 or greater than 3000, or the metaData is null,
 *     Return {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>When cross-process communication fails, {@link NATIVE_ERROR_BINDER_ERROR} is returned. </li>
 *     <li>When metadata fails to be set, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 9
 * @deprecated since 10
 * @useinstead OH_NativeBuffer_SetMetadataValue
 */
int32_t OH_NativeWindow_NativeWindowSetMetaData(OHNativeWindow *window, uint32_t sequence, int32_t size,
                                                const OHHDRMetaData *metaData);

/**
 * @brief Sets the metadata set of the OHNativeWindow.
 *
 * @param window [in] Pointer to an OHNativeWindow structure instance.
 * @param sequence [in] Sequence of the production buffer.
 * @param key [in] Enumerated value OHHDRMetadataKey.
 * @param size [in] uint8_t vector size. The maximum value is 3000. If the value exceeds 3000,
 *     NATIVE_ERROR_INVALID_ARGUMENT is returned.
 * @param metaDate [in] Pointer to the uint8_t vector.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>The window pointer is null, the window object is invalid, the surface of the window is null, the key is out
 *     of the valid range, and the size is less than or equal to 0.
 *     or greater than 3000, if metaData is a null pointer, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>When cross-process communication fails, {@link NATIVE_ERROR_BINDER_ERROR} is returned. </li>
 *     <li>When the metadata set fails to be set, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 9
 * @deprecated since 10
 * @useinstead OH_NativeBuffer_SetMetadataValue
 */
int32_t OH_NativeWindow_NativeWindowSetMetaDataSet(OHNativeWindow *window, uint32_t sequence, OHHDRMetadataKey key,
                                                   int32_t size, const uint8_t *metaData);

/**
 * @brief Set TunnelHandle for OHNativeWindow.
 * Note: API version 10 and later versions are discarded and no substitute API is provided.
 *
 *
 * @param window [in] Pointer to an OHNativeWindow structure instance.
 * @param handle [in] Pointer to OHExtDataHandle.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window is null, the window object is invalid, the surface of the window is null, or the handle is
 *     null,
 *     Returns {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>When cross-process communication fails, {@link NATIVE_ERROR_BINDER_ERROR} is returned. </li>
 *     <li>When setting TunnelHandle fails, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 9
 * @deprecated since 10
 */
int32_t OH_NativeWindow_NativeWindowSetTunnelHandle(OHNativeWindow *window, const OHExtDataHandle *handle);

/**
 * @brief Add the OHNativeWindowBuffer to the OHNativeWindow. The number of buffers is limited by the configured buffer
 * queue size. This interface must be used together with the {@link OH_NativeWindow_NativeWindowDetachBuffer} interface.
 * Otherwise, memory management may be disordered. This interface is a non-thread-safe interface.
 *
 * @param window [in] Pointer to an OHNativeWindow structure instance.
 * @param buffer [in] Pointer to an OHNativeWindowBuffer structure instance.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window or buffer is a null pointer, the window object is invalid, or the surface of the window is a
 *     null pointer,
 *     Return {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>When the buffer is already in the buffer, {@link NATIVE_ERROR_BUFFER_IN_CACHE} is returned. </li>
 *     <li>When cross-process communication fails, {@link NATIVE_ERROR_BINDER_ERROR} is returned. </li>
 *     <li>When the buffer fails to be attached, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     <li>When the buffer queue is full, {@link NATIVE_ERROR_BUFFER_QUEUE_FULL} is returned. </li>
 *     <li>When the buffer handle is empty(local path mapping fails), or the buffer handle field transferred across
 *     processes is tampered with,
 *     Returns {@link NATIVE_ERROR_INVALID_OPERATION}. </li>
 *     <li>When the buffer handle is not initialized, {@link NATIVE_ERROR_NOT_INIT} is returned. </li>
 *     <li> When the buffer fails to map the underlying memory, {@link NATIVE_ERROR_HDI_ERROR}. </li>
 *     <li>When the underlying interface fails to be invoked, {@link NATIVE_ERROR_API_FAILED}. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeWindow_NativeWindowAttachBuffer(OHNativeWindow *window, OHNativeWindowBuffer *buffer);

/**
 * @brief Detach the OHNativeWindowBuffer from the OHNativeWindow. This interface is a non-thread-safe interface.
 *
 * @param window [in] Pointer to an OHNativeWindow structure instance.
 * @param buffer [in] Pointer to an OHNativeWindowBuffer structure instance.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window or buffer is a null pointer, the window object is invalid, or the surface of the window is a
 *     null pointer,
 *     Return {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>When the buffer status is abnormal, {@link NATIVE_ERROR_BUFFER_STATE_INVALID} is returned. </li>
 *     <li>When the buffer is not in the buffer, {@link NATIVE_ERROR_BUFFER_NOT_IN_CACHE} is returned. </li>
 *     <li>When cross-process communication fails, {@link NATIVE_ERROR_BINDER_ERROR} is returned. </li>
 *     <li>When the buffer fails to be detached, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     <li>When the buffer handle is not initialized, {@link NATIVE_ERROR_NOT_INIT} is returned. </li>
 *     <li>When the underlying interface fails to be invoked, {@link NATIVE_ERROR_API_FAILED}. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeWindow_NativeWindowDetachBuffer(OHNativeWindow *window, OHNativeWindowBuffer *buffer);

/**
 * @brief Obtain the corresponding surfaceId through OHNativeWindow. This interface is a non-thread-safe interface.
 *
 * @param window [in] Pointer to an OHNativeWindow structure instance.
 * @param surfaceId [out] Pointer to the ID of a surface.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window is null, the window object is invalid, the surface of the window is null, or the surfaceId of
 *     the window is null,
 *     Return {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeWindow_GetSurfaceId(OHNativeWindow *window, uint64_t *surfaceId);

/**
 * @brief Create an OHNativeWindow based on surfaceId. This interface must be used together with the
 * {@link OH_NativeWindow_DestroyNativeWindow} interface. Otherwise, memory leakage occurs. If the OHNativeWindow is
 * released concurrently, you need to use {@link OH_NativeWindow_NativeObjectReference} and
 * OH_NativeWindow_NativeObjectUnreference() to increase and decrease reference counting by 1 for the OHNativeWindow.
 * The surface obtained by using surfaceId must be created in the current process and cannot be obtained across
 * processes. This interface is a non-thread-safe interface.
 *
 * @param surfaceId [in] ID of a surface.
 * @param window [out] Level-2 pointer of an OHNativeWindow structure instance.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window pointer is null or the surface corresponding to surfaceId does not exist,
 *     {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeWindow_CreateNativeWindowFromSurfaceId(uint64_t surfaceId, OHNativeWindow **window);

/**
 * @brief Sets the rendering scaling mode of the OHNativeWindow. This interface is a non-thread-safe interface.
 *
 * @param window [in] Pointer to an OHNativeWindow structure instance.
 * @param scalingMode [in] An enumerated value of the OHScalingModeV2 type.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window is null, the window object is invalid, the surface of the window is null, or the scalingMode
 *     exceeds the valid range,
 *     Returns {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>When cross-process communication fails, {@link NATIVE_ERROR_BINDER_ERROR} is returned. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeWindow_NativeWindowSetScalingModeV2(OHNativeWindow *window, OHScalingModeV2 scalingMode);

/**
 * @brief The single-frame buffer mechanism is enabled. A frame is buffered in advance and the display is delayed to
 * smooth the frame rate fluctuation. After this function is enabled, the system reserves a frame buffer as the buffer.
 * The frame is displayed on the screen after a display period. When extra-long frames or uneven frames occur in
 * subsequent rendering, the buffered frames can be used to fill in blanks to reduce frame freezing. It is recommended
 * that this function be invoked before a rendering peak is expected to occur to establish buffer protection. The cache
 * takes effect only once and automatically expires after being consumed. To continuously protect the cache, you need to
 * invoke this interface again. Applies to scenarios that require high frame rate stability, such as games, animations,
 * and complex UI rendering. However, one-frame display delay is introduced.(For example, when the refresh rate is 60hz,
 * the display is delayed by 16.6ms.). It is not recommended that this function be used in high-interaction real-time
 * scenarios. This interface is a non-thread-safe interface.
 *
 * @param window [in] Pointer to an OHNativeWindow structure instance.
 * @since 12
 */
void OH_NativeWindow_SetBufferHold(OHNativeWindow *window);

/**
 * @brief Writes the window object to the IPC serialized object. This interface is a non-thread-safe interface.
 *
 * @param window [in] A pointer to the {@link OHNativeWindow} structure instance.
 * @param parcel [out] A pointer to the structure instance of {@link OHIPCParcel}.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window is null, the window object is invalid, the parcel is null or invalid, the surface of the
 *     window is null, and the producer is null,
 *     or if writing the serialized object fails, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeWindow_WriteToParcel(OHNativeWindow *window, OHIPCParcel *parcel);

/**
 * @brief Reads the window object from the IPC serialized object. This interface creates an OHNativeWindow. When the
 * window object is used up, developers need to use this interface together with the
 * {@link OH_NativeWindow_DestroyNativeWindow} interface. Otherwise, memory leakage occurs. This interface is a
 * non-thread-safe interface.
 *
 * @param parcel [in] A pointer to the {@link OHIPCParcel} structure instance.
 * @param window [out] A second-level pointer to the structure instance of {@link OHNativeWindow}.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When parcel is null, invalid, or window is null, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>When the remote object fails to be read or the surface fails to be created,
 *     {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeWindow_ReadFromParcel(OHIPCParcel *parcel, OHNativeWindow **window);

/**
 * @brief Obtains the last OHNativeWindow buffer sent back to the buffer queue from the OHNativeWindow. The difference
 * between this interface and OH_NativeWindow_GetLastFlushedBuffer() is that the matrix is different. This interface
 * must be used together with the {@link OH_NativeWindow_NativeObjectUnreference} interface. Otherwise, memory leakage
 * occurs. This interface is a non-thread-safe interface.
 *
 * @param window [in] Pointer to an OHNativeWindow structure instance.
 * @param buffer [out] Pointer to the OHNativeWindowBuffer structure.
 * @param fenceFd [out] A pointer to a file descriptor.
 * @param matrix [out] indicates the retrieved 4 * 4 transformation matrix.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window, buffer, or fenceFd is null or the window object is invalid,
 *     {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>If there is no buffer for the last display, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>When cross-process communication fails, {@link NATIVE_ERROR_BINDER_ERROR} is returned. </li>
 *     <li>When reading the buffer or transformation matrix fails, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     <li>If this interface is invoked again before the buffer obtained by using this interface is flushed,
 *     {@link NATIVE_ERROR_BUFFER_STATE_INVALID} is returned. </li>
 *     <li>When the buffer status sent last time is abnormal, {@link NATIVE_ERROR_UNSUPPORTED} is returned. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeWindow_GetLastFlushedBufferV2(OHNativeWindow *window, OHNativeWindowBuffer **buffer,
    int *fenceFd, float matrix[16]);

/**
 * @brief Sets color space properties for OHNativeWindow. This interface is a non-thread-safe interface.
 *
 * @param window [in] A pointer to the {@link OHNativeWindow} structure instance.
 * @param colorSpace [in] color space set for OHNativeWindow. The value is obtained from
 *     {@link OH_NativeBuffer_ColorSpace}.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window pointer is null, the window object is invalid, or the colorSpace is not supported,
 *     Return {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>When setting the color space fails, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeWindow_SetColorSpace(OHNativeWindow *window, OH_NativeBuffer_ColorSpace colorSpace);

/**
 * @brief Obtains the OHNativeWindow color space attribute. This interface is a non-thread-safe interface.
 *
 * @param window [in] A pointer to the {@link OHNativeWindow} structure instance.
 * @param colorSpace [out] color space set for OHNativeWindow. The value is obtained from
 *     {@link OH_NativeBuffer_ColorSpace}.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window is null, the window object is invalid, or the colorSpace is null,
 *     {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>When the color space is not set or cannot be identified, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeWindow_GetColorSpace(OHNativeWindow *window, OH_NativeBuffer_ColorSpace *colorSpace);

/**
 * @brief Sets the metadata property value for OHNativeWindow. This interface is a non-thread-safe interface.
 *
 * @param window [in] A pointer to the {@link OHNativeWindow} structure instance.
 * @param metadataKey [in] OHNativeWindow metadata type. The value is obtained from {@link OH_NativeBuffer_MetadataKey}.
 * @param size [in] uint8_t vector size. For the value range, see {@link OH_NativeBuffer_MetadataKey}.
 * @param metadata [in] Pointer to the uint8_t vector.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window pointer is null, the window object is invalid, the surface of the window is null, the
 *     metadata is null, or the size is less than or equal to 0 or greater than 3000,
 *     Returns {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>If metadataKey is not supported, {@link NATIVE_ERROR_UNSUPPORTED} is returned. </li>
 *     <li>When metadata fails to be set, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeWindow_SetMetadataValue(OHNativeWindow *window, OH_NativeBuffer_MetadataKey metadataKey,
    int32_t size, uint8_t *metadata);

/**
 * @brief Obtains the value of the OHNativeWindow metadata attribute. This interface is a non-thread-safe interface.
 *
 * @param window [in] A pointer to the {@link OHNativeWindow} structure instance.
 * @param metadataKey [in] Window metadata type. The value is obtained from {@link OH_NativeBuffer_MetadataKey}.
 * @param size [out] size of the uint8_t vector. For the value range, see {@link OH_NativeBuffer_MetadataKey}.
 * @param metadata [out] Level-2 pointer to the uint8_t vector. After the interface is successfully called, the
 *     caller must release the pointer by using delete[].
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window is null, the window object is invalid, the surface of the window is null, or the metadata or
 *     size is null,
 *     Return {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>If metadataKey is not supported, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     <li>If the metadata type is not supported, {@link NATIVE_ERROR_UNSUPPORTED} is returned. </li>
 *     <li>When the metadata is empty or the memory copy fails, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeWindow_GetMetadataValue(OHNativeWindow *window, OH_NativeBuffer_MetadataKey metadataKey,
    int32_t *size, uint8_t **metadata);

/**
 * @brief Clears the OHNativeWindowBuffer cache in the OHNativeWindow. Before using this API to clear the cache, ensure
 * that the OHNativeWindowBuffer has been successfully applied for by calling the
 * {@link OH_NativeWindow_NativeWindowRequestBuffer} API. This interface is a non-thread-safe interface.
 *
 * @param window [in] A pointer to the {@link OHNativeWindow} structure instance.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window is null, the window object is invalid, or the surface of the window is null,
 *     {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>When cross-process communication fails, {@link NATIVE_ERROR_BINDER_ERROR} is returned. </li>
 *     <li>When the consumer is connected, {@link NATIVE_ERROR_CONSUMER_CONNECTED} is returned. </li>
 *     <li>If the consumer does not exist, {@link NATIVE_ERROR_CONSUMER_DISCONNECTED} is returned. </li>
 *     </ul>
 * @since 19
 */
int32_t OH_NativeWindow_CleanCache(OHNativeWindow *window);

/**
 * @brief Apply for multiple OHNativeWindowBuffer blocks in advance through the OHNativeWindow object for content
 * production. Before calling this MPI, you need to set the width and height of OHNativeWindow by calling
 * {@link OH_NativeWindow_NativeWindowHandleOpt}. This interface is a non-thread-safe interface.
 *
 * @param window [in] A pointer to the {@link OHNativeWindow} structure instance.
 * @param allocBufferCnt [in] Number of buffers applied in advance. When the value of allocBufferCnt is greater than
 *     the value of bufferQueueSize, only buffers with the value of bufferQueueSize can be applied for in advance. The
 *     value of bufferQueueSize can be obtained through {@link OH_NativeWindow_NativeWindowHandleOpt}.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window pointer is null, the window object is invalid, the surface of the window is null, or
 *     allocBufferCnt is 0,
 *     Return {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>When cross-process communication fails, {@link NATIVE_ERROR_BINDER_ERROR} is returned. </li>
 *     <li>When the buffer queue is full, {@link NATIVE_ERROR_BUFFER_QUEUE_FULL} is returned. </li>
 *     </ul>
 * @since 22
 */
int32_t OH_NativeWindow_PreAllocBuffers(OHNativeWindow *window, uint32_t allocBufferCnt);

/**
 * @brief Apply for an OHNativeWindowBuffer through the OHNativeWindow object for content production and lock the
 * OHNativeWindowBuffer. This interface must be used together with the {@link OH_NativeWindow_UnlockAndFlushBuffer}
 * interface. After this interface is invoked to lock the OHNativeWindowBuffer, you need to invoke the
 * OH_NativeWindow_UnlockAndFlushBuffer() interface to unlock the OHNativeWindowBuffer. If this API is invoked to lock
 * the OHNativeWindowBuffer repeatedly, an error code indicating that the operation is invalid is returned. This API
 * supports direct rendering of images by reading and writing the memory on the CPU. This interface is a non-thread-safe
 * interface.
 *
 * @param window [in] A pointer to the {@link OHNativeWindow} structure instance.
 * @param region [in] A region structure, indicating a dirty region where content is updated. The maximum number of
 *     Region.rectNumber is 1000. When rectNumber is less than or equal to 0 or greater than 1000, the entire buffer is
 *     used as the dirty area. Region.rect uses the lower left corner of the buffer as the coordinate origin.
 * @param buffer [out] A secondary pointer to {@link OHNativeWindowBuffer}.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window or buffer is a null pointer, or the window object is invalid,
 *     {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>When the surface of the window is null or the buffer fails to be locked, {@link NATIVE_ERROR_UNKNOWN} is
 *     returned. </li>
 *     <li>When no buffer is available in the buffer queue, {@link NATIVE_ERROR_NO_BUFFER} is returned. </li>
 *     <li>If the consumer does not exist, {@link NATIVE_ERROR_NO_CONSUMER} is returned. </li>
 *     <li>When the device is disconnected from the consumer, {@link NATIVE_ERROR_CONSUMER_DISCONNECTED} is returned.
 *     </li>
 *     <li>When the consumer is connected, {@link NATIVE_ERROR_CONSUMER_CONNECTED} is returned. </li>
 *     <li>If no listener is registered on the consumer, {@link NATIVE_ERROR_CONSUMER_NO_LISTENER_REGISTERED} is
 *     returned. </li>
 *     <li>When the buffer handle is abnormal, {@link NATIVE_ERROR_INVALID_OPERATION} is returned. </li>
 *     <li>When cross-process communication fails, {@link NATIVE_ERROR_BINDER_ERROR} is returned. </li>
 *     <li>When the bottom-layer HDI interface fails to be invoked, {@link NATIVE_ERROR_HDI_ERROR} is returned. </li>
 *     </ul>
 * @since 23
 */
int32_t OH_NativeWindow_LockBuffer(OHNativeWindow* window, Region region, OHNativeWindowBuffer** buffer);

/**
 * @brief Use the OHNativeWindow to place the OHNativeWindowBuffer of the generated content back to the buffer queue for
 * content consumption and unlock the OHNativeWindowBuffer. This interface must be used together with the
 * {@link OH_NativeWindow_LockBuffer} interface. If this API is invoked to unlock the OHNativeWindowBuffer repeatedly,
 * an error code indicating that the operation is invalid is returned. This interface is a non-thread-safe interface.
 *
 * @param window [in] A pointer to the {@link OHNativeWindow} structure instance.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window pointer is null or the window object is invalid, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is
 *     returned. </li>
 *     <li>If the consumer does not exist, {@link NATIVE_ERROR_NO_CONSUMER} is returned. </li>
 *     <li>When the buffer status does not allow flushing, {@link NATIVE_ERROR_BUFFER_STATE_INVALID} is returned. </li>
 *     <li>When the buffer is not in the buffer queue buffer, {@link NATIVE_ERROR_BUFFER_NOT_IN_CACHE} is returned.
 *     </li>
 *     <li>If no listener is registered on the consumer, {@link NATIVE_ERROR_CONSUMER_NO_LISTENER_REGISTERED} is
 *     returned. </li>
 *     <li>When cross-process communication fails, {@link NATIVE_ERROR_BINDER_ERROR} is returned. </li>
 *     <li>When the surface of the window is null or fails due to unknown reasons, {@link NATIVE_ERROR_UNKNOWN} is
 *     returned. </li>
 *     <li>When the buffer handle is abnormal, {@link NATIVE_ERROR_INVALID_OPERATION} is returned. </li>
 *     <li>When the consumer is not connected, {@link NATIVE_ERROR_CONSUMER_DISCONNECTED} is returned. </li>
 *     <li>When the bottom-layer HDI interface fails to be invoked, {@link NATIVE_ERROR_HDI_ERROR} is returned. </li>
 *     </ul>
 * @since 23
 */
int32_t OH_NativeWindow_UnlockAndFlushBuffer(OHNativeWindow* window);

/**
 * @brief Sets the 3D metadata attribute value for OHNativeWindow. This interface is a non-thread-safe interface.
 *
 * @param window [in] A pointer to the {@link OHNativeWindow} structure instance.
 * @param metadataKey [in] 3D metadata type of OHNativeWindow.
 * @param size [in] uint8_t vector size.
 * @param metadata [in] Pointer to the uint8_t vector.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window pointer is null, the window object is invalid, the surface of the window is null, the
 *     metadata is null, or the size is less than or equal to 0 or greater than 3000,
 *     Returns {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>When size does not match VideoDimType, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>If metadataKey is not supported, {@link NATIVE_ERROR_UNSUPPORTED} is returned. </li>
 *     <li>When the memory copy fails or the 3D metadata fails to be set, {@link NATIVE_ERROR_UNKNOWN} is returned.
 *     </li>
 *     </ul>
 * @since 26.0.0
 */
int32_t OH_NativeWindow_Set3DMetadataValue(OHNativeWindow *window, OH_NativeBuffer_3D_MetadataKey metadataKey,
    int32_t size, uint8_t *metadata);

/**
 * @brief Obtains the 3D metadata attribute value of OHNativeWindow. This interface is a non-thread-safe interface.
 *
 * @param window [in] A pointer to the {@link OHNativeWindow} structure instance.
 * @param metadataKey [in] 3D metadata type of OHNativeWindow.
 * @param size [out] size of the uint8_t vector.
 * @param metadata [out] Level-2 pointer to the uint8_t vector, which is used as an output parameter. After the
 *     interface is successfully called, the caller must call delete[] to release the pointer.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the window is null, the window object is invalid, the surface of the window is null, or the metadata or
 *     size is null,
 *     Return {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>If metadataKey is not supported, {@link NATIVE_ERROR_UNSUPPORTED} is returned. </li>
 *     <li>When the memory copy fails or the 3D metadata fails to be obtained, {@link NATIVE_ERROR_UNKNOWN} is returned.
 *     </li>
 *     </ul>
 * @since 26.0.0
 */
int32_t OH_NativeWindow_Get3DMetadataValue(OHNativeWindow *window, OH_NativeBuffer_3D_MetadataKey metadataKey,
    int32_t *size, uint8_t **metadata);
#ifdef __cplusplus
}
#endif

/** @} */
#endif
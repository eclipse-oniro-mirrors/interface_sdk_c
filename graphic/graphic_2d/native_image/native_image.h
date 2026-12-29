/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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
 * @addtogroup OH_NativeImage
 * @{
 *
 * @brief Define functions for obtaining and using NativeImage.
 *
 * @since 9
 */

/**
 * @file native_image.h 
 *
 * @brief Define functions for obtaining and using NativeImage. The NativeImage module provides the bridge capability
 * between Surface and OpenGL ES textures and supports the buffer transfer mechanism between the production end and the
 * consumer end. Developers can use OH_NativeImage to bind surface content to OpenGL ES textures for rendering, or
 * obtain buffers as consumers for processing. For details, see NativeImage Development Guide(C/C++)](
 * docroot://graphics/native-image-guidelines.md).
 *
 * @kit ArkGraphics2D
 * @library libnative_image.so
 * @syscap SystemCapability.Graphic.Graphic2D.NativeImage
 * @since 9
 */

#ifndef NDK_INCLUDE_NATIVE_IMAGE_H_
#define NDK_INCLUDE_NATIVE_IMAGE_H_

#include <stdint.h>
#include <stdbool.h>
#include "native_buffer/buffer_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Provides the OH_NativeImage structure declaration.
 * @since 9
 */
struct OH_NativeImage;
typedef struct OH_NativeImage OH_NativeImage;
/**
 * @brief Callback function triggered when a buffer is available.
 *
 * @param context [in] User-defined context information, which is returned to the user when the callback is triggered.
 * @since 11
 */
typedef void (*OH_OnFrameAvailable)(void *context);

/**
 * @brief An OH_NativeImage listener. The listening structure is registered through the
 * {@link OH_NativeImage_SetOnFrameAvailableListener} interface. When a buffer can be obtained, the callback is
 * triggered to the user.
 *
 * @since 11
 */
typedef struct OH_OnFrameAvailableListener {
    /** @brief User-defined context information, which is returned to the user when the callback is triggered.*/
    void *context;
    /** @brief Callback function triggered when a buffer is available.*/
    OH_OnFrameAvailable onFrameAvailable;
} OH_OnFrameAvailableListener;

/**
 * @brief Creates an OH_NativeImage instance associated with the OpenGL ES's texture ID and texture target. This
 * interface must be used together with the {@link OH_NativeImage_Destroy} interface. Otherwise, memory leakage occurs.
 * This interface is a non-thread-safe interface.
 *
 * @param textureId [in] OpenGL ES texture ID, which is associated with the OH_NativeImage instance.
 * @param textureTarget [in] OpenGL ES texture target. The value can be GL_TEXTURE_2D or GL_TEXTURE_EXTERNAL_OES.
 *     For details, see(https://developer.huawei.com/consumer/cn/doc/harmonyos-faqs/faqs-arkgraphics-2d-12).
 * @return If the creation is successful, a pointer to the OH_NativeImage instance is returned. Otherwise, NULL is
 *     returned.
 * @since 9
 */
OH_NativeImage* OH_NativeImage_Create(uint32_t textureId, uint32_t textureTarget);

/**
 * @brief Gets the OHNativeWindow pointer associated with OH_NativeImage. This interface is a non-thread-safe interface.
 * The OHNativeWindow obtained by this interface does not need to be released. Running {@link OH_NativeImage_Destroy}
 * will decrease the value of OHNativeWindow reference counting by 1. When {@link OH_NativeImage_Destroy} is executed,
 * set the OHNativeWindow pointer obtained by calling this API to null to prevent wild pointers from being generated.
 *
 * @param image [in] Pointer to the OH_NativeImage instance.
 * @return A pointer to the OHNativeWindow instance is returned on success, otherwise NULL is returned.
 * @since 9
 */
OHNativeWindow* OH_NativeImage_AcquireNativeWindow(OH_NativeImage* image);

/**
 * @brief The OH_NativeImage instance is attached to the current OpenGL ES context, and the OpenGL ES texture is bound
 * to GL_TEXTURE_EXTERNAL_OES and updated with OH_NativeImage. When you need to switch textures or free resources, call
 * {@link OH_NativeImage_DetachContext} to unbind. This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the OH_NativeImage instance.
 * @param textureId [in] is the id of the OpenGL ES texture to which OH_NativeImage is attached.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is null or the consumer of the image is null, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is
 *     returned. </li>
 *     <li>When the EGL environment is abnormal, {@link NATIVE_ERROR_EGL_STATE_UNKNOWN} is returned. </li>
 *     <li>When the EGL interface fails to be invoked, {@link NATIVE_ERROR_EGL_API_FAILED} is returned. </li>
 *     </ul>
 * @since 9
 */
int32_t OH_NativeImage_AttachContext(OH_NativeImage* image, uint32_t textureId);

/**
 * @brief Detach the OH_NativeImage instance from the current OpenGL ES context. This API is used together with
 * {@link OH_NativeImage_AttachContext}. This API can be called only after {@link OH_NativeImage_AttachContext} is
 * called. This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the OH_NativeImage instance.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is null or the consumer of the image is null, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is
 *     returned. </li>
 *     <li>When the EGL environment is abnormal, {@link NATIVE_ERROR_EGL_STATE_UNKNOWN} is returned. </li>
 *     <li>When the EGL interface fails to be invoked, {@link NATIVE_ERROR_EGL_API_FAILED} is returned. </li>
 *     </ul>
 * @since 9
 */
int32_t OH_NativeImage_DetachContext(OH_NativeImage* image);

/**
 * @brief Obtains the OpenGL ES texture associated with the latest frame update through OH_NativeImage. This API needs
 * to be invoked in the thread of the OpenGL ES environment context. This API is invoked after the
 * {@link OH_OnFrameAvailableListener} callback is received. This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the OH_NativeImage instance.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is null or the consumer of the image is null, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is
 *     returned. </li>
 *     <li>When the EGL environment is abnormal, {@link NATIVE_ERROR_EGL_STATE_UNKNOWN} is returned. </li>
 *     <li>When no buffer is available, {@link NATIVE_ERROR_NO_BUFFER} is returned. </li>
 *     <li>When the buffer fails to be obtained, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     <li>When the EGL interface fails to be invoked, {@link NATIVE_ERROR_EGL_API_FAILED} is returned. </li>
 *     </ul>
 * @since 9
 */
int32_t OH_NativeImage_UpdateSurfaceImage(OH_NativeImage* image);

/**
 * @brief Gets the relevant timestamp of the texture image for which OH_NativeImage_UpdateSurfaceImage() was most
 * recently called. This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the OH_NativeImage instance.
 * @return Returns the associated timestamp of the texture image.
 * @since 9
 */
int64_t OH_NativeImage_GetTimestamp(OH_NativeImage* image);

/**
 * @brief Gets the transformation matrix of the texture image that recently called OH_NativeImage_UpdateSurfaceImage().
 * This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the OH_NativeImage instance.
 * @param matrix [out] is used to store the 4 x 4 change matrix to be obtained.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is null, the consumer of the image is null, or the matrix is null,
 *     {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>When the transformation matrix fails to be copied, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 9
 * @deprecated since 12
 * @useinstead OH_NativeImage_GetTransformMatrixV2
 */
int32_t OH_NativeImage_GetTransformMatrix(OH_NativeImage* image, float matrix[16]);

/**
 * @brief Obtains the surface ID of OH_NativeImage. This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the OH_NativeImage instance.
 * @param surfaceId [out] is the pointer to the surface number.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is null, the consumer of the image is null, or the surfaceId is null,
 *     {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>When a surface fails to be created, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 11
 */
int32_t OH_NativeImage_GetSurfaceId(OH_NativeImage* image, uint64_t* surfaceId);

/**
 * @brief Sets the available callback for frames. Other interfaces of the module cannot be invoked in the callback
 * function. This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the OH_NativeImage instance.
 * @param listener [in] indicates the callback listener.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is null, the consumer of the image is null, or the listener is null,
 *     {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     </ul>
 * @since 11
 */
int32_t OH_NativeImage_SetOnFrameAvailableListener(OH_NativeImage* image, OH_OnFrameAvailableListener listener);

/**
 * @brief Cancels the frame available callback. This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the OH_NativeImage instance.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is null or the consumer of the image is null, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is
 *     returned. </li>
 *     </ul>
 * @since 11
 */
int32_t OH_NativeImage_UnsetOnFrameAvailableListener(OH_NativeImage* image);

/**
 * @brief Destroys the OH_NativeImage instance created by using OH_NativeImage_Create(). After the destruction, the
 * OH_NativeImage pointer is assigned a null value. In addition, the corresponding OHNativeWindow reference counting is
 * decreased by 1. This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the OH_NativeImage instance.
 * @since 9
 */
void OH_NativeImage_Destroy(OH_NativeImage** image);

/**
 * @brief Obtain the transformation matrix of the texture image recently called OH_NativeImage_UpdateSurfaceImage()
 * according to the rotation angle set at the production end. The matrix is updated only after the
 * {@link OH_NativeImage_UpdateSurfaceImage} interface is invoked. This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the OH_NativeImage instance.
 * @param matrix [out] is used to store the 4 x 4 transformation matrix to be obtained.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is null, the consumer of the image is null, or the matrix is null,
 *     {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>When the transformation matrix fails to be copied, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeImage_GetTransformMatrixV2(OH_NativeImage* image, float matrix[16]);

/**
 * @brief Obtains the transform matrix that combines with crop rect.
 *
 * This API returns a transform matrix that combines the crop rect.
 * Note that the matrix will not be updated until <b>OH_NativeImage_UpdateSurfaceImage</b> is called.\n
 * This interface is a non-thread-safe type interface.\n
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeImage
 * @param image Indicates the pointer to a <b>OH_NativeImage</b> instance.
 * @param matrix Indicates the retrieved 4*4 transform matrix .
 * @return {@link NATIVE_ERROR_OK} 0 - Success.
 *     {@link NATIVE_ERROR_INVALID_ARGUMENTS} 40001000 - image is NULL.
 *     {@link NATIVE_ERROR_MEM_OPERATION_ERROR} 30001000 - Memory operation error, failed to get transform matrix.
 * @since 15
 * @version 1.0
 */
int32_t OH_NativeImage_GetBufferMatrix(OH_NativeImage* image, float matrix[16]);

/**
 * @brief Obtain an OHNativeWindowBuffer from OH_NativeImage on the consumer end. This interface cannot be used together
 * with the {@link OH_NativeImage_UpdateSurfaceImage} interface. This API creates an OHNativeWindowBuffer. When the
 * OHNativeWindowBuffer is used, you need to increase the value of reference counting by one through the
 * {@link OH_NativeWindow_NativeObjectReference} interface. When the OHNativeWindowBuffer is used up, you need to
 * decrease its reference count by one by calling the {@link OH_NativeWindow_NativeObjectUnreference} interface. This
 * interface must be used together with the {@link OH_NativeImage_ReleaseNativeWindowBuffer} interface. Otherwise,
 * memory leakage occurs. When fenceFd is used up, you need to close it. This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the OH_NativeImage instance.
 * @param nativeWindowBuffer [out] Pointer to the OHNativeWindowBuffer pointer.
 * @param fenceFd [out] Pointer to the file descriptor handle.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is a null pointer, the image consumer is a null pointer, the nativeWindowBuffer is a null
 *     pointer, or the fenceFd is a null pointer,
 *     Return {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>When no buffer is available, {@link NATIVE_ERROR_NO_BUFFER} is returned. </li>
 *     <li>When the buffer fails to be obtained, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeImage_AcquireNativeWindowBuffer(OH_NativeImage* image,
    OHNativeWindowBuffer** nativeWindowBuffer, int* fenceFd);

/**
 * @brief Return the OHNativeWindowBuffer to the buffer queue through the OH_NativeImage instance. The system closes
 * fenceFd. You do not need to close fenceFd. When the interface returns a failure, you need to run the
 * {@link OH_NativeWindow_NativeObjectUnreference} command to decrease the value of buffer reference counting by one.
 * Otherwise, memory leakage occurs. This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the OH_NativeImage instance.
 * @param nativeWindowBuffer [in] Pointer to the OHNativeWindowBuffer instance.
 * @param fenceFd [in] File descriptor handle, which is used for concurrent synchronization control.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is a null pointer, the image consumer is a null pointer, or the nativeWindowBuffer is a null
 *     pointer,
 *     Returns {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>When the buffer is not in the buffer, {@link NATIVE_ERROR_BUFFER_NOT_IN_CACHE} is returned. </li>
 *     <li>When the buffer status does not meet the expectation, {@link NATIVE_ERROR_BUFFER_STATE_INVALID} is returned.
 *     </li>
 *     <li>When the underlying BufferQueue is empty, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeImage_ReleaseNativeWindowBuffer(OH_NativeImage* image,
    OHNativeWindowBuffer* nativeWindowBuffer, int fenceFd);

/**
 * @brief Create an OH_NativeImage instance as the surface consumer. This API is used only for memory rotation at the
 * surface consumer end. The created OH_NativeImage does not actively perform memory rendering processing. This
 * interface cannot be used together with the {@link OH_NativeImage_UpdateSurfaceImage} interface. This interface works
 * with {@link OH_NativeImage_AcquireNativeWindowBuffer} and {@link OH_NativeImage_ReleaseNativeWindowBuffer}. This
 * interface must be used together with the {@link OH_NativeImage_Destroy} interface. Otherwise, memory leakage occurs.
 * This interface is a non-thread-safe interface.
 *
 * @return A pointer to the OH_NativeImage instance is returned on success, otherwise NULL is returned.
 * @since 12
 */
OH_NativeImage* OH_ConsumerSurface_Create(void);

/**
 * @brief Set the default read/write mode. This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the OH_NativeImage instance.
 * @param usage [in] indicates the read/write mode. For details about the enumerated values, see
 *     {@link OH_NativeBuffer_Usage}.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is null or the consumer of the image is null, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is
 *     returned. </li>
 *     </ul>
 * @since 13
 */
int32_t OH_ConsumerSurface_SetDefaultUsage(OH_NativeImage* image, uint64_t usage);

/**
 * @brief Sets the default dimensions of the geometry. This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the OH_NativeImage instance.
 * @param width [in] indicates the width of the geometric figure. The value range is greater than 0. The unit is pixel.
 * @param height [in] indicates the height of the geometric figure. The value is greater than 0 and the unit is pixel.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is null, the consumer of the image is null, the width is less than or equal to 0, or the
 *     height is less than or equal to 0,
 *     Returns {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     </ul>
 * @since 13
 */
int32_t OH_ConsumerSurface_SetDefaultSize(OH_NativeImage* image, int32_t width, int32_t height);

/**
 * @brief Indicates whether OH_NativeImage is the frame loss mode for rendering. In this mode, most buffers generated at
 * the production end are discarded, and the latest buffers are displayed on the screen in time. This mode cannot meet
 * the requirement of high frame rate. You are advised to invoke this interface immediately after the
 * {@link OH_NativeImage_Create} interface is invoked. This interface takes effect only when it is used together with
 * the {@link OH_NativeImage_UpdateSurfaceImage} interface. This interface is a non-thread-safe interface. The number of
 * listener callbacks set by {@link OH_NativeImage_SetOnFrameAvailableListener} does not decrease because the frame loss
 * mode is set.
 *
 * @param image [in] Pointer to the OH_NativeImage instance.
 * @param isOpen [in] Indicates whether to set frame loss for rendering. The value true indicates that the frame
 *     loss mode is set, and the value false indicates that the frame loss mode is not set.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is null or the consumer of the image is null, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is
 *     returned. </li>
 *     </ul>
 * @since 17
 */
int32_t OH_NativeImage_SetDropBufferMode(OH_NativeImage* image, bool isOpen);

/**
 * @brief Creates an OH_NativeImage instance using the texture ID, which is associated with the texture ID and texture
 * target of OpenGL ES, and selects whether to set single buffer mode. This interface must be used together with the
 * {@link OH_NativeImage_Destroy} interface. Otherwise, memory leakage occurs. In single-buffer mode, the
 * {@link OH_NativeImage_ReleaseTextImage} interface needs to be called to release the texture. Otherwise, the producer
 * cannot apply for a buffer next time. This interface is a non-thread-safe interface.
 *
 * @param textureId [in] OpenGL ES texture ID, which is associated with the OH_NativeImage instance.
 * @param textureTarget [in] OpenGL ES texture target. For details, see Select Texture Type.
 * @param singleBufferMode [in] Whether to set the single-buffer mode. The value true indicates that the
 *     single-buffer mode is used, and the value false indicates that the single-buffer mode is not used.
 * @return If the creation is successful, a pointer to the OH_NativeImage instance is returned. Otherwise, NULL is
 *     returned.
 * @since 22
 */
OH_NativeImage* OH_NativeImage_CreateWithSingleBufferMode(
    uint32_t textureId, uint32_t textureTarget, bool singleBufferMode);

/**
 * @brief Create an {@link OH_NativeImage} instance without using the texture ID as the surface consumer and select
 * whether to set the single-buffer mode. This API is used only for memory rotation at the surface consumer end. The
 * created {@link OH_NativeImage} does not actively perform memory rendering processing. This interface cannot be used
 * together with the {@link OH_NativeImage_UpdateSurfaceImage} interface. This interface must be used together with the
 * {@link OH_NativeImage_Destroy} interface. Otherwise, memory leakage occurs. In single-buffer mode, the
 * {@link OH_NativeImage_ReleaseTextImage} interface needs to be called to release the texture. Otherwise, the producer
 * cannot apply for a buffer next time. This interface is a non-thread-safe interface.
 * @param singleBufferMode [in] Whether to set the single-buffer mode. The value true indicates that the
 *     single-buffer mode is used, and the value false indicates that the single-buffer mode is not used.
 * @return A pointer to the {@link OH_NativeImage} instance is returned on success, otherwise NULL is returned.
 * @since 22
 */
OH_NativeImage* OH_ConsumerSurface_CreateWithSingleBufferMode(bool singleBufferMode);

/**
 * @brief Unbinds the SurfaceBuffer from the texture and restores the texture to the unused state. In single-buffer
 * mode, you need to call this API to release the texture. Otherwise, the producer cannot apply for a buffer next time.
 * This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the {@link OH_NativeImage} instance.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is null or the consumer of the image is null, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is
 *     returned. </li>
 *     <li>When the EGL environment is abnormal, {@link NATIVE_ERROR_EGL_STATE_UNKNOWN} is returned. </li>
 *     <li>When the buffer is not in the buffer, {@link NATIVE_ERROR_BUFFER_NOT_IN_CACHE} is returned. </li>
 *     <li>When the buffer status does not meet the expectation, {@link NATIVE_ERROR_BUFFER_STATE_INVALID} is returned.
 *     </li>
 *     <li>When the underlying BufferQueue is empty, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 22
 */
int32_t OH_NativeImage_ReleaseTextImage(OH_NativeImage* image);

/**
 * @brief Gets the relevant color space of the texture image that recently called
 * {@link OH_NativeImage_UpdateSurfaceImage}. This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the {@link OH_NativeImage} instance.
 * @param colorSpace [out] is the color space set for {@link OH_NativeImage}. The value is obtained from
 *     {@link OH_NativeBuffer_ColorSpace}.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is a null pointer, the image consumer is a null pointer, or the colorSpace is a null pointer,
 *     Return {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     </ul>
 * @since 22
 */
int32_t OH_NativeImage_GetColorSpace(OH_NativeImage* image, OH_NativeBuffer_ColorSpace* colorSpace);

/**
 * @brief Obtain the latest OHNativeWindowBuffer produced by a producer through OH_NativeImage on the consumer end and
 * discard the remaining buffers. The consumer can receive the callback of all available buffers(including discarded
 * buffers) through the callback registered by {@link OH_OnFrameAvailableListener}. This interface cannot be used
 * together with the {@link OH_NativeImage_UpdateSurfaceImage} interface. This API creates an OHNativeWindowBuffer. When
 * the OHNativeWindowBuffer is used, you need to increase the value of reference counting by one by calling
 * {@link OH_NativeWindow_NativeObjectReference}. When the OHNativeWindowBuffer is used up, you need to decrease the
 * reference count by one through the {@link OH_NativeWindow_NativeObjectUnreference} interface. This interface must be
 * used together with the {@link OH_NativeImage_ReleaseNativeWindowBuffer} interface. Otherwise, memory leakage occurs.
 * When fenceFd is used up, you need to close it. This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the OH_NativeImage instance.
 * @param nativeWindowBuffer [out] Level-2 pointer to OHNativeWindowBuffer.
 * @param fenceFd [out] Pointer to the file descriptor handle.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is a null pointer, the image consumer is a null pointer, the nativeWindowBuffer is a null
 *     pointer, or the fenceFd is a null pointer,
 *     Returns {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>When no buffer is available, {@link NATIVE_ERROR_NO_BUFFER} is returned. </li>
 *     <li>When the buffer fails to be obtained, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 22
 */
int32_t OH_NativeImage_AcquireLatestNativeWindowBuffer(OH_NativeImage* image,
    OHNativeWindowBuffer** nativeWindowBuffer, int* fenceFd);

/**
 * @brief Queries whether the texture associated with {@link OH_NativeImage} has been released. This interface is a
 * non-thread-safe interface.
 *
 * @param image [in] Pointer to the {@link OH_NativeImage} instance.
 * @param isReleased [out] Whether the texture has been released. The value true indicates that the texture is
 *     released. The value false indicates that the texture is not released. This parameter is used as an output
 *     parameter.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is a null pointer, the image consumer is a null pointer, or isReleased is a null pointer,
 *     Return {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     </ul>
 * @since 23
 */
int32_t OH_NativeImage_IsReleased(OH_NativeImage* image, bool* isReleased);

/**
 * @brief Clears the OHNativeWindowBuffer cache for all {@link OHNativeWindow} and detaches {@link OH_NativeImage} from
 * the OpenGL ES context. This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the {@link OH_NativeImage} instance.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the image is null, the consumer of the image is null, or the producer of the image is null,
 *     Return {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>When the EGL environment is abnormal, {@link NATIVE_ERROR_EGL_STATE_UNKNOWN} is returned. </li>
 *     <li>When the EGL interface fails to be invoked, {@link NATIVE_ERROR_EGL_API_FAILED} is returned. </li>
 *     </ul>
 * @since 23
 */
int32_t OH_NativeImage_Release(OH_NativeImage* image);

/**
 * @brief This interface is used to obtain the screen information of the latest frame consumed by
 * {@link OH_NativeImage}. This interface is a non-thread-safe interface.
 *
 * @param image [in] Pointer to the {@link OH_NativeImage} instance.
 * @param currentFrameRect [out] Pointer to the {@link OH_NativeBuffer_ScreenInfoRect} structure, which is used to
 *     return the offset and size of the valid region of the current frame in the buffer.
 * @param originalRect [out] Pointer to the {@link OH_NativeBuffer_ScreenInfoRect} structure, which is used to
 *     return the offset and size of the original picture in the buffer in the screen coordinate system.
 * @param angle [out] It is used to return the rotation angle of the current frame relative to the original picture.
 *     The unit is degree(°). The default value is -1.0, indicating that the rotation angle is not set.
 * @return When the screen information is obtained successfully, {@link NATIVE_ERROR_OK} is returned.<br>
 *     When image, currentFrameRect, originalRect, or angle is NULL, <br>
 *     Return {@link NATIVE_ERROR_INVALID_ARGUMENTS}.
 * @since 26.1.0
 */
int32_t OH_NativeImage_GetScreenInfo(OH_NativeImage* image,
    OH_NativeBuffer_ScreenInfoRect *currentFrameRect,
    OH_NativeBuffer_ScreenInfoRect *originalRect,
    float *angle);
#ifdef __cplusplus
}
#endif

/** @} */
#endif
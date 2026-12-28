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
 * @brief 定义获取和使用NativeImage的相关函数。
 *
 * @since 9
 */

/**
 * @file native_image.h
 *
 * @brief 定义获取和使用NativeImage的相关函数。NativeImage模块提供了Surface和OpenGL ES纹理之间的桥接能力，支持生产端-消费端的buffer流转机制。
 * 开发者可以通过OH_NativeImage将Surface的内容绑定到OpenGL ES纹理进行渲染，或作为消费端获取buffer进行处理。
 * 使用方法可参考[NativeImage开发指导 (C/C++)](docroot://graphics/native-image-guidelines.md)。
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
 * @brief 提供OH_NativeImage结构体声明。
 * @since 9
 */
struct OH_NativeImage;
typedef struct OH_NativeImage OH_NativeImage;
/**
 * @brief 有buffer可获取时触发的回调函数。
 *
 * @param context [in] 用户自定义的上下文信息，会在回调触发时返回给用户。
 * @since 11
 */
typedef void (*OH_OnFrameAvailable)(void *context);

/**
 * @brief 一个OH_NativeImage的监听者，通过{@link OH_NativeImage_SetOnFrameAvailableListener}接口注册该监听结构体，
 * 当有buffer可获取时，将触发回调给用户。
 *
 * @since 11
 */
typedef struct OH_OnFrameAvailableListener {
    /** @brief 用户自定义的上下文信息，会在回调触发时返回给用户。*/
    void *context;
    /** @brief 有buffer可获取时触发的回调函数。*/
    OH_OnFrameAvailable onFrameAvailable;
} OH_OnFrameAvailableListener;

/**
 * @brief 创建一个OH_NativeImage实例，该实例与OpenGL ES的纹理ID和纹理目标相关联。
 * 本接口需要与{@link OH_NativeImage_Destroy}接口配合使用，否则会存在内存泄露。
 * 本接口为非线程安全类型接口。
 *
 * @param textureId [in] OpenGL ES的纹理ID，OH_NativeImage实例会与之相关联。
 * @param textureTarget [in] OpenGL ES的纹理目标，取值范围为GL_TEXTURE_2D和GL_TEXTURE_EXTERNAL_OES，具体可见
 *     [选择纹理类型](https://developer.huawei.com/consumer/cn/doc/harmonyos-faqs/faqs-arkgraphics-2d-12)。
 * @return 创建成功则返回一个指向OH_NativeImage实例的指针，否则返回NULL。
 * @since 9
 */
OH_NativeImage* OH_NativeImage_Create(uint32_t textureId, uint32_t textureTarget);

/**
 * @brief 获取与OH_NativeImage相关联的OHNativeWindow指针。
 * 本接口为非线程安全类型接口。
 * 本接口获取到的OHNativeWindow无需额外释放，执行{@link OH_NativeImage_Destroy}会将对应的OHNativeWindow引用计数减一。
 * 当执行{@link OH_NativeImage_Destroy}时，请将本接口获取到的OHNativeWindow指针置空，防止后续产生野指针。
 *
 * @param image [in] 指向OH_NativeImage实例的指针。
 * @return 成功则返回一个指向OHNativeWindow实例的指针，否则返回NULL。
 * @since 9
 */
OHNativeWindow* OH_NativeImage_AcquireNativeWindow(OH_NativeImage* image);

/**
 * @brief 将OH_NativeImage实例附加到当前OpenGL ES上下文，且该OpenGL ES纹理会绑定到GL_TEXTURE_EXTERNAL_OES，
 * 并通过OH_NativeImage进行更新。在需要切换纹理或释放资源时，应调用{@link OH_NativeImage_DetachContext}解除绑定。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向OH_NativeImage实例的指针。
 * @param textureId [in] 是OH_NativeImage要附加到的OpenGL ES纹理的id。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针或image的consumer为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当EGL环境状态异常，返回{@link NATIVE_ERROR_EGL_STATE_UNKNOWN}。</li>
 *         <li>当EGL接口调用失败，返回{@link NATIVE_ERROR_EGL_API_FAILED}。</li>
 *         </ul>
 * @since 9
 */
int32_t OH_NativeImage_AttachContext(OH_NativeImage* image, uint32_t textureId);

/**
 * @brief 将OH_NativeImage实例从当前OpenGL ES上下文分离。
 * 本接口与{@link OH_NativeImage_AttachContext}配合使用，必须在调用{@link OH_NativeImage_AttachContext}之后才能调用本接口。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向OH_NativeImage实例的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针或image的consumer为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当EGL环境状态异常，返回{@link NATIVE_ERROR_EGL_STATE_UNKNOWN}。</li>
 *         <li>当EGL接口调用失败，返回{@link NATIVE_ERROR_EGL_API_FAILED}。</li>
 *         </ul>
 * @since 9
 */
int32_t OH_NativeImage_DetachContext(OH_NativeImage* image);

/**
 * @brief 通过OH_NativeImage获取最新帧更新相关联的OpenGL ES纹理。
 * 本接口需要在OpenGL ES环境上下文的线程中调用。
 * 本接口需要在接收到{@link OH_OnFrameAvailableListener}回调后调用。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向OH_NativeImage实例的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针或image的consumer为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当EGL环境状态异常，返回{@link NATIVE_ERROR_EGL_STATE_UNKNOWN}。</li>
 *         <li>当没有可用的buffer，返回{@link NATIVE_ERROR_NO_BUFFER}。</li>
 *         <li>当获取buffer失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         <li>当EGL接口调用失败，返回{@link NATIVE_ERROR_EGL_API_FAILED}。</li>
 *         </ul>
 * @since 9
 */
int32_t OH_NativeImage_UpdateSurfaceImage(OH_NativeImage* image);

/**
 * @brief 获取最近调用OH_NativeImage_UpdateSurfaceImage()的纹理图像的相关时间戳。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向OH_NativeImage实例的指针。
 * @return 返回纹理图像的相关时间戳。
 * @since 9
 */
int64_t OH_NativeImage_GetTimestamp(OH_NativeImage* image);

/**
 * @brief 获取最近调用OH_NativeImage_UpdateSurfaceImage()的纹理图像的变换矩阵。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向OH_NativeImage实例的指针。
 * @param matrix [out] 用来存储要获取的4*4的变化矩阵。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针、image的consumer为空指针或matrix为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当变换矩阵拷贝失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 9
 * @deprecated since 12
 * @useinstead OH_NativeImage_GetTransformMatrixV2
 */
int32_t OH_NativeImage_GetTransformMatrix(OH_NativeImage* image, float matrix[16]);

/**
 * @brief 获取OH_NativeImage的surface编号。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向OH_NativeImage实例的指针。
 * @param surfaceId [out] 是指向surface编号的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针、image的consumer为空指针或surfaceId为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当创建surface失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 11
 */
int32_t OH_NativeImage_GetSurfaceId(OH_NativeImage* image, uint64_t* surfaceId);

/**
 * @brief 设置帧可用回调。
 * 不允许在回调函数中调用本模块的其他接口。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向OH_NativeImage实例的指针。
 * @param listener [in] 表示回调监听者。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针、image的consumer为空指针或listener为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 11
 */
int32_t OH_NativeImage_SetOnFrameAvailableListener(OH_NativeImage* image, OH_OnFrameAvailableListener listener);

/**
 * @brief 取消设置帧可用回调。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向OH_NativeImage实例的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针或image的consumer为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 11
 */
int32_t OH_NativeImage_UnsetOnFrameAvailableListener(OH_NativeImage* image);

/**
 * @brief 销毁通过OH_NativeImage_Create()创建的OH_NativeImage实例，销毁后该OH_NativeImage指针会被赋值为空。
 * 并将对应OHNativeWindow引用计数减一。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向OH_NativeImage实例指针的指针。
 * @since 9
 */
void OH_NativeImage_Destroy(OH_NativeImage** image);

/**
 * @brief 根据生产端设置的旋转角度，获取最近调用OH_NativeImage_UpdateSurfaceImage()的纹理图像的变换矩阵。
 * matrix在{@link OH_NativeImage_UpdateSurfaceImage}接口调用后，才会更新。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向OH_NativeImage实例的指针。
 * @param matrix [out] 用来存储要获取的4*4的变换矩阵。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针、image的consumer为空指针或matrix为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当变换矩阵拷贝失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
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
 * @brief 通过消费端的OH_NativeImage获取一个OHNativeWindowBuffer。
 * 本接口不能与{@link OH_NativeImage_UpdateSurfaceImage}接口同时使用。
 * 本接口将会创建一个OHNativeWindowBuffer。当使用OHNativeWindowBuffer时，用户需要通过
 * {@link OH_NativeWindow_NativeObjectReference}接口将其引用计数加一。
 * 当OHNativeWindowBuffer使用完，用户需要通过{@link OH_NativeWindow_NativeObjectUnreference}接口将其引用计数减一。
 * 本接口需要和{@link OH_NativeImage_ReleaseNativeWindowBuffer}接口配合使用，否则会存在内存泄露。
 * 当fenceFd使用完，用户需要将其close。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向OH_NativeImage实例的指针。
 * @param nativeWindowBuffer [out] 指向OHNativeWindowBuffer指针的指针。
 * @param fenceFd [out] 指向文件描述符句柄的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针、image的consumer为空指针、nativeWindowBuffer为空指针或fenceFd为空指针，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当没有可用的buffer，返回{@link NATIVE_ERROR_NO_BUFFER}。</li>
 *         <li>当获取buffer失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeImage_AcquireNativeWindowBuffer(OH_NativeImage* image,
    OHNativeWindowBuffer** nativeWindowBuffer, int* fenceFd);

/**
 * @brief 通过OH_NativeImage实例将OHNativeWindowBuffer归还到buffer队列中。
 * 系统会将fenceFd关闭，无需用户close。
 * 当接口返回失败时，需要额外执行一次{@link OH_NativeWindow_NativeObjectUnreference}对buffer引用计数减一，
 * 否则会存在内存泄露。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向OH_NativeImage实例的指针。
 * @param nativeWindowBuffer [in] 指向OHNativeWindowBuffer实例的指针。
 * @param fenceFd [in] 文件描述符句柄，用于并发同步控制。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针、image的consumer为空指针或nativeWindowBuffer为空指针，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当buffer不在缓存中，返回{@link NATIVE_ERROR_BUFFER_NOT_IN_CACHE}。</li>
 *         <li>当buffer状态不符合预期，返回{@link NATIVE_ERROR_BUFFER_STATE_INVALID}。</li>
 *         <li>当底层BufferQueue为空，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeImage_ReleaseNativeWindowBuffer(OH_NativeImage* image,
    OHNativeWindowBuffer* nativeWindowBuffer, int fenceFd);

/**
 * @brief 创建一个OH_NativeImage实例，作为surface的消费端。
 * 本接口仅用于surface消费端的内存轮转，创建的OH_NativeImage内部不会主动进行内存渲染处理。
 * 本接口不能与{@link OH_NativeImage_UpdateSurfaceImage}接口同时使用。
 * 本接口与{@link OH_NativeImage_AcquireNativeWindowBuffer}和{@link OH_NativeImage_ReleaseNativeWindowBuffer}配合使用。
 * 本接口需要和{@link OH_NativeImage_Destroy}接口配合使用，否则会存在内存泄露。
 * 本接口为非线程安全类型接口。
 *
 * @return 成功则返回一个指向OH_NativeImage实例的指针，否则返回NULL。
 * @since 12
 */
OH_NativeImage* OH_ConsumerSurface_Create(void);

/**
 * @brief 设置默认读写方式。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向OH_NativeImage实例的指针。
 * @param usage [in] 表示读写方式。枚举值参考{@link OH_NativeBuffer_Usage}。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针或image的consumer为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 13
 */
int32_t OH_ConsumerSurface_SetDefaultUsage(OH_NativeImage* image, uint64_t usage);

/**
 * @brief 设置几何图形默认尺寸。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向OH_NativeImage实例的指针。
 * @param width [in] 表示几何图形宽度，取值范围大于0，单位为像素。
 * @param height [in] 表示几何图形高度，取值范围大于0，单位为像素。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针、image的consumer为空指针、width小于等于0或height小于等于0，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 13
 */
int32_t OH_ConsumerSurface_SetDefaultSize(OH_NativeImage* image, int32_t width, int32_t height);

/**
 * @brief 设置OH_NativeImage是否为渲染丢帧模式。
 * 处于此模式时，大部分生产端生产的buffer将会被丢弃，最新的buffer会及时上屏渲染。
 * 此模式不能同时保证帧率高的要求。
 * 此接口建议在{@link OH_NativeImage_Create}接口调用后立即调用。
 * 此接口在与{@link OH_NativeImage_UpdateSurfaceImage}接口一起使用的场景下才会生效。
 * 本接口为非线程安全类型接口。
 * 通过{@link OH_NativeImage_SetOnFrameAvailableListener}设置的listener回调不会因为设置了丢帧模式而减少。
 *
 * @param image [in] 指向OH_NativeImage实例的指针。
 * @param isOpen [in] 是否设置渲染丢帧。true表示设置为渲染丢帧模式，false表示不设置。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针或image的consumer为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 17
 */
int32_t OH_NativeImage_SetDropBufferMode(OH_NativeImage* image, bool isOpen);

/**
 * @brief 使用纹理ID创建一个OH_NativeImage实例，该实例与OpenGL ES的纹理ID和纹理目标相关联，并选择是否设置单buffer模式。
 * 本接口需要与{@link OH_NativeImage_Destroy}接口配合使用，否则会存在内存泄露。
 * 单buffer模式下，需要调用{@link OH_NativeImage_ReleaseTextImage}接口释放纹理，否则生产者下次无法申请buffer。
 * 本接口为非线程安全类型接口。
 *
 * @param textureId [in] OpenGL ES的纹理ID，OH_NativeImage实例会与之相关联。
 * @param textureTarget [in] OpenGL ES的纹理目标，具体可见选择纹理类型。
 * @param singleBufferMode [in] 是否设置单buffer模式。true表示设置为单buffer模式，false表示不设置。
 * @return 创建成功则返回一个指向OH_NativeImage实例的指针，否则返回NULL。
 * @since 22
 */
OH_NativeImage* OH_NativeImage_CreateWithSingleBufferMode(
    uint32_t textureId, uint32_t textureTarget, bool singleBufferMode);

/**
 * @brief 不使用纹理ID创建一个{@link OH_NativeImage}实例，作为surface的消费端，并选择是否设置单buffer模式。
 * 本接口仅用于surface消费端的内存轮转，创建的{@link OH_NativeImage}内部不会主动进行内存渲染处理。
 * 本接口不能与{@link OH_NativeImage_UpdateSurfaceImage}接口同时使用。
 * 本接口需要和{@link OH_NativeImage_Destroy}接口配合使用，否则会存在内存泄露。
 * 单buffer模式下，需要调用{@link OH_NativeImage_ReleaseTextImage}接口释放纹理，否则生产者下次无法申请buffer。
 * 本接口为非线程安全类型接口。
 * @param singleBufferMode [in] 是否设置单buffer模式。true表示设置为单buffer模式，false表示不设置。
 * @return 成功则返回一个指向{@link OH_NativeImage}实例的指针，否则返回NULL。
 * @since 22
 */
OH_NativeImage* OH_ConsumerSurface_CreateWithSingleBufferMode(bool singleBufferMode);

/**
 * @brief 解除SurfaceBuffer与纹理的绑定，将纹理恢复到未使用状态。
 * 单buffer模式下，需要调用该接口释放纹理，否则生产者下次无法申请buffer。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向{@link OH_NativeImage}实例的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针或image的consumer为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当EGL环境状态异常，返回{@link NATIVE_ERROR_EGL_STATE_UNKNOWN}。</li>
 *         <li>当buffer不在缓存中，返回{@link NATIVE_ERROR_BUFFER_NOT_IN_CACHE}。</li>
 *         <li>当buffer状态不符合预期，返回{@link NATIVE_ERROR_BUFFER_STATE_INVALID}。</li>
 *         <li>当底层BufferQueue为空，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 22
 */
int32_t OH_NativeImage_ReleaseTextImage(OH_NativeImage* image);

/**
 * @brief 获取最近调用{@link OH_NativeImage_UpdateSurfaceImage}的纹理图像的相关色彩空间。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向{@link OH_NativeImage}实例的指针。
 * @param colorSpace [out] 为{@link OH_NativeImage}设置的颜色空间，其值从{@link OH_NativeBuffer_ColorSpace}获取。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针、image的consumer为空指针或colorSpace为空指针，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 22
 */
int32_t OH_NativeImage_GetColorSpace(OH_NativeImage* image, OH_NativeBuffer_ColorSpace* colorSpace);

/**
 * @brief 通过消费端的OH_NativeImage获取一个生产者最近生产的OHNativeWindowBuffer，并将其余buffer丢弃。
 * 消费端可以通过{@link OH_OnFrameAvailableListener}注册的回调，收到所有可用buffer（包括被丢弃的buffer）的回调。
 * 本接口不能与{@link OH_NativeImage_UpdateSurfaceImage}接口同时使用。
 * 本接口将会创建一个OHNativeWindowBuffer。当使用OHNativeWindowBuffer时，用户需要通过
 * {@link OH_NativeWindow_NativeObjectReference}接口将其引用计数加一。
 * 当OHNativeWindowBuffer使用完，用户需要通过{@link OH_NativeWindow_NativeObjectUnreference}接口将其引用计数减一。
 * 本接口需要和{@link OH_NativeImage_ReleaseNativeWindowBuffer}接口配合使用，否则会存在内存泄露。
 * 当fenceFd使用完，用户需要将其close。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向OH_NativeImage实例的指针。
 * @param nativeWindowBuffer [out] 指向OHNativeWindowBuffer的二级指针。
 * @param fenceFd [out] 指向文件描述符句柄的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针、image的consumer为空指针、nativeWindowBuffer为空指针或fenceFd为空指针，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当没有可用的buffer，返回{@link NATIVE_ERROR_NO_BUFFER}。</li>
 *         <li>当获取buffer失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 22
 */
int32_t OH_NativeImage_AcquireLatestNativeWindowBuffer(OH_NativeImage* image,
    OHNativeWindowBuffer** nativeWindowBuffer, int* fenceFd);

/**
 * @brief 查询与{@link OH_NativeImage}关联的纹理是否已释放。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向{@link OH_NativeImage}实例的指针。
 * @param isReleased [out] 纹理是否已释放。true表示纹理已释放，false表示纹理未释放，作为出参使用。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针、image的consumer为空指针或isReleased为空指针，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 23
 */
int32_t OH_NativeImage_IsReleased(OH_NativeImage* image, bool* isReleased);

/**
 * @brief 清除所有{@link OHNativeWindow}的OHNativeWindowBuffer缓存，并将{@link OH_NativeImage}从OpenGL ES上下文中分离。
 * 本接口为非线程安全类型接口。
 *
 * @param image [in] 指向{@link OH_NativeImage}实例的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当image为空指针、image的consumer为空指针或image的producer为空指针，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当EGL环境状态异常，返回{@link NATIVE_ERROR_EGL_STATE_UNKNOWN}。</li>
 *         <li>当EGL接口调用失败，返回{@link NATIVE_ERROR_EGL_API_FAILED}。</li>
 *         </ul>
 * @since 23
 */
int32_t OH_NativeImage_Release(OH_NativeImage* image);

/**
 * @brief 获取对应的{@link OH_NativeImage}最近消费一帧上的屏幕信息。
 * 该接口为非线程安全类型的接口。
 *
 * @param image [in] 指向{@link OH_NativeImage}实例的指针。
 * @param currentFrameRect [out] 指向{@link OH_NativeBuffer_ScreenInfoRect}结构体的指针，
 *     用于返回当前帧有效区域在缓冲区中的偏移和大小。
 * @param originalRect [out] 指向{@link OH_NativeBuffer_ScreenInfoRect}结构体的指针，
 *     用于返回该缓冲区原始画面在屏幕坐标系中的偏移和大小。
 * @param angle [out] 用于返回当前帧画面相对于原始画面的旋转角度，单位为度（°），默认值为-1.0，表示未进行设置。
 * @return 当获取屏幕信息成功时，返回{@link NATIVE_ERROR_OK}。<br>
 *     当image、currentFrameRect、originalRect或angle为NULL时，<br>
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。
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
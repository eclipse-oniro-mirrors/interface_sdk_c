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
 * @brief 定义获取和使用NativeWindow的相关函数。
 *
 * @since 8
 */

/**
 * @file external_window.h
 *
 * @brief 定义获取和使用NativeWindow的相关函数。NativeWindow基于生产者-消费者模型，通过Buffer队列管理图形缓冲区的申请、写入和消费。
 * 开发者通过OHNativeWindow申请OHNativeWindowBuffer，向缓冲区写入内容后送回Buffer队列供消费者使用，完成内容渲染流程。
 * 使用方法可参考[NativeWindow开发指导（C/C++）](docroot://graphics/native-window-guidelines.md)。
 * 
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
 * @brief 表示本地窗口OHNativeWindow需要更新内容的矩形区域（脏区）。
 * @since 8
 */
typedef struct Region {
    /** @brief 如果rects是空指针nullptr，默认Buffer大小为脏区。*/
    struct Rect {
        int32_t x;
        int32_t y;
        uint32_t w;
        uint32_t h;
    } *rects;
    /** @brief 如果rectNumber为0，默认Buffer大小为脏区。*/
    int32_t rectNumber;
}Region;

/**
 * @brief 屏幕坐标系下的矩形区域，由左上角坐标和宽高描述，单位为像素（px）。
 *
 * @since 26.1.0
 */
typedef struct OH_NativeWindow_ScreenInfoRect {
    /**
     * @brief 矩阵对象的X轴坐标，坐标原点为屏幕左上角，X轴向右为正。
     * @since 26.1.0
     */
    int32_t x;
    /**
     * @brief 矩阵对象的Y轴坐标，坐标原点为屏幕左上角，Y轴向下为正。
     * @since 26.1.0
     */
    int32_t y;
    /**
     * @brief 矩形对象的宽度。
     * @since 26.1.0
     */
    int32_t w;
    /**
     * @brief 矩形对象的高度。
     * @since 26.1.0
     */
    int32_t h;
} OH_NativeWindow_ScreenInfoRect;

/**
 * @brief OH_NativeWindow_NativeWindowHandleOpt()函数中的操作码。
 * @since 8
 */
typedef enum NativeWindowOperation {
    /**
     * @brief 设置本地窗口缓冲区几何图形，函数中的可变参数是
     * [in] int32_t width，[out] int32_t height。
     * 说明：设置与获取的宽高顺序不一致，请使用时注意。
     */
    SET_BUFFER_GEOMETRY,
    /**
     * @brief 获取本地窗口缓冲区几何图形，函数中的可变参数是
     * [in] int32_t *height，[out] int32_t *width。
     * 说明：获取与设置的宽高顺序不一致，请使用时注意。
     */
    GET_BUFFER_GEOMETRY,
    /**
     * @brief 获取本地窗口缓冲区格式，函数中的可变参数是
     * [out] int32_t *format，取值具体可见{@link OH_NativeBuffer_Format}枚举值。
     */
    GET_FORMAT,
    /**
     * @brief 设置本地窗口缓冲区格式，函数中的可变参数是
     * [in] int32_t format，取值具体可见{@link OH_NativeBuffer_Format}枚举值。
     */
    SET_FORMAT,
    /**
     * @brief 获取本地窗口读写方式，函数中的可变参数是
     * [out] uint64_t *usage，取值具体可见{@link OH_NativeBuffer_Usage}枚举值。
     */
    GET_USAGE,
    /**
     * @brief 设置本地窗口缓冲区读写方式，函数中的可变参数是
     * [in] uint64_t usage，取值具体可见{@link OH_NativeBuffer_Usage}枚举值。
     */
    SET_USAGE,
    /**
     * @brief 设置本地窗口缓冲区步幅，函数中的可变参数是
     * [out] int32_t stride。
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
     * @brief 设置本地窗口缓冲区交换间隔，函数中的可变参数是
     * [in] int32_t interval。
     */
    SET_SWAP_INTERVAL,
    /**
     * @brief 获取本地窗口缓冲区交换间隔，函数中的可变参数是
     * [out] int32_t *interval。
     */
    GET_SWAP_INTERVAL,
    /**
     * @brief 设置本地窗口请求缓冲区的超时等待时间，未手动设置时默认值为3000毫秒，
     * 函数中的可变参数是
     * [in] int32_t timeout，单位为毫秒。
     */
    SET_TIMEOUT,
    /**
     * @brief 获取本地窗口请求缓冲区的超时等待时间，未手动设置时默认值为3000毫秒，
     * 函数中的可变参数是
     * [out] int32_t *timeout，单位为毫秒。
     */
    GET_TIMEOUT,
    /**
     * @brief 设置本地窗口缓冲区色彩空间，函数中的可变参数是
     * [in] int32_t colorGamut，取值具体可见{@link OH_NativeBuffer_ColorGamut}枚举值。
     */
    SET_COLOR_GAMUT,
    /**
     * @brief 获取本地窗口缓冲区色彩空间，函数中的可变参数是
     * [out] int32_t *colorGamut，取值具体可见{@link OH_NativeBuffer_ColorGamut}枚举值。
     */
    GET_COLOR_GAMUT,
    /**
     * @brief 设置本地窗口缓冲区变换，函数中的可变参数是
     * [in] int32_t transform，取值具体可见{@link OH_NativeBuffer_TransformType}枚举值。
     */
    SET_TRANSFORM,
    /**
     * @brief 获取本地窗口缓冲区变换，函数中的可变参数是
     * [out] int32_t *transform，取值具体可见{@link OH_NativeBuffer_TransformType}枚举值。
     */
    GET_TRANSFORM,
    /**
     * @brief 设置本地窗口缓冲区UI时间戳，函数中的可变参数是
     * [in] uint64_t uiTimestamp。
     */
    SET_UI_TIMESTAMP,
    /**
     * @brief 获取缓冲区队列大小，函数中的可变参数是
     * [out] int32_t *size。
     * @since 12
     */
    GET_BUFFERQUEUE_SIZE,
    /**
     * @brief 设置本地窗口内容来源，函数中的可变参数是
     * [in] int32_t sourceType，取值具体可见{@link OHSurfaceSource}枚举值。
     * @since 12
     */
    SET_SOURCE_TYPE,
    /**
     * @brief 获取本地窗口内容来源，函数中的可变参数是
     * [out] int32_t *sourceType，取值具体可见{@link OHSurfaceSource}枚举值。
     * @since 12
     */
    GET_SOURCE_TYPE,
    /**
     * @brief 设置本地窗口应用框架名称，函数中的可变参数是
     * [in] char* frameworkType，最大支持64字节。
     * @since 12
     */
    SET_APP_FRAMEWORK_TYPE,
    /**
     * @brief 获取本地窗口应用框架名称，函数中的可变参数是
     * [out] char** frameworkType。
     * @since 12
     */
    GET_APP_FRAMEWORK_TYPE,
    /**
     * @brief 设置HDR白点亮度，函数中的可变参数是
     * [in] float brightness。取值范围为[0.0f, 1.0f]。
     * @since 12
     */
    SET_HDR_WHITE_POINT_BRIGHTNESS,
    /**
     * @brief 设置SDR白点亮度，函数中的可变参数是
     * [in] float brightness。取值范围为[0.0f, 1.0f]。
     * @since 12
     */
    SET_SDR_WHITE_POINT_BRIGHTNESS,
    /**
     * @brief 设置本地窗口缓冲区期望上屏时间的时间戳。
     * 当且仅当RenderService为本地窗口的消费者时，该时间戳生效
     * 本操作执行后需要配合调用<b>OH_NativeWindow_NativeWindowFlushBuffer()</b>生效。
     * 生产者下一次放入队列的buffer，达到该期望上屏时间后，才会被RenderService消费并上屏。
     * 如果buffer队列中存在多个生产者放入的buffer，都设置了desiredPresentTimestamp并已达到期望上屏时间，
     * 则较早入队的buffer将被消费者丢弃回队列。
     * 如果期望上屏时间大于消费者提供的时间 1 秒以上，则该期望上屏时间戳将被忽略。
     * 函数中的可变参数是
     * [in] int64_t desiredPresentTimestamp，取值范围大于0，应由std::chrono::steady_clock标准库时钟生成，且单位为纳秒。
     * @since 13
     */
    SET_DESIRED_PRESENT_TIMESTAMP = 24,
    /**
     * @brief 设置DMA buffer名称。通过该操作码设置名称后，后续通过
     * {@link OH_NativeWindow_NativeWindowRequestBuffer}申请的buffer会使用该名称，
     * 名称会记录在内核DMA-BUF信息中，用于在内存泄漏排查中定位buffer的来源。
     * DMA buffer（Direct Memory Access buffer，直接内存访问缓冲区）是允许多进程、多硬件之间共享访问的内存，
     * OHNativeWindowBuffer对应的图形缓冲区底层基于内核DMA-BUF机制分配。
     * 函数中的可变参数是
     * [in] const char* name，必须以字母开头，仅包含字母与数字，且长度不超过64字节，<!--RP1-->开发板<!--RP1End-->最大支持31字节。
     * @since 26.0.1
     */
    OH_NATIVEWINDOW_SET_DMABUFFER_NAME = 25,
    /**
     * @brief 设置本地窗口的屏幕信息。通过{@link OH_NativeWindow_ScreenInfoRect}设置
     * 当前帧有效区域在缓冲区中的偏移和大小、当前帧有效区域在缓冲区中的偏移和大小，并需要设置一个旋转角度（以度为单位）。<br/>
     * 此操作码需要和{@link OH_NativeBuffer_GetScreenInfo}或{@link OH_NativeImage_GetScreenInfo}配合使用获取设置的屏幕信息。
     * 函数中的可变参数是
     * [in] const OH_NativeWindow_ScreenInfoRect *currentFrameRect，
     * [in] const OH_NativeWindow_ScreenInfoRect *originalRect，
     * [in] float angle
     * @since 26.1.0
     */
    OH_NATIVEWINDOW_SET_SCREEN_INFO = 26,
    /**
     * @brief 获取通过{@link OH_NATIVEWINDOW_SET_SCREEN_INFO}设置的本地窗口屏幕信息。
     * 函数中的可变参数是
     * [out] OH_NativeWindow_ScreenInfoRect *currentFrameRect，
     * [out] OH_NativeWindow_ScreenInfoRect *originalRect，
     * [out] float *angle。
     * 说明：可变参数分别表示当前帧偏移和大小、原始屏幕偏移和大小以及旋转角度（以度为单位）。
     * @since 26.1.0
     */
    OH_NATIVEWINDOW_GET_SCREEN_INFO = 27
} NativeWindowOperation;

/**
 * @brief 缩放模式。
 * @since 9
 * @deprecated since 10
 * @useinstead OHScalingModeV2
 */
typedef enum {
    /**
     * @brief 在接收到窗口大小的缓冲区之前，不可以更新窗口内容。
     */
    OH_SCALING_MODE_FREEZE = 0,
    /**
     * @brief 缓冲区在二维中缩放以匹配窗口大小。
     */
    OH_SCALING_MODE_SCALE_TO_WINDOW,
    /**
     * @brief 缓冲区被统一缩放，使得缓冲区的较小尺寸与窗口大小匹配。
     */
    OH_SCALING_MODE_SCALE_CROP,
    /**
     * @brief 窗口被裁剪为缓冲区裁剪矩形的大小，裁剪矩形之外的像素被视为完全透明。
     */
    OH_SCALING_MODE_NO_SCALE_CROP
} OHScalingMode;

/**
 * @brief 渲染缩放模式枚举。
 * 下表各枚举项的显示效果均基于{@link ArkUI_RenderFit}的{@link ARKUI_RENDER_FIT_RESIZE_FILL}枚举值实现。
 * 若设置为ArkUI_RenderFit的其他枚举值，缓冲区的实际显示效果可能与下表描述存在差异。
 * @since 12
 */
typedef enum {
    /**
     * @brief 冻结窗口，在接收到和窗口大小相等的缓冲区之前，窗口内容不进行更新。
     */
    OH_SCALING_MODE_FREEZE_V2 = 0,
    /**
     * @brief 缓冲区进行拉伸缩放以匹配窗口大小。
     */
    OH_SCALING_MODE_SCALE_TO_WINDOW_V2,
    /**
     * @brief 缓冲区按原比例缩放，使得缓冲区的较小边与窗口匹配，较长边超出窗口部分被视为透明。
     */
    OH_SCALING_MODE_SCALE_CROP_V2,
    /**
     * @brief 按窗口大小将缓冲区裁剪，裁剪矩形之外的像素被视为完全透明。
     */
    OH_SCALING_MODE_NO_SCALE_CROP_V2,
    /**
     * @brief 缓冲区按原比例缩放。优先显示所有缓冲区内容。如果比例与窗口比例不同，用背景颜色填充窗口的未填充区域。
     * <!--RP1-->开发板<!--RP1End-->不支持该模式。
     */
    OH_SCALING_MODE_SCALE_FIT_V2
} OHScalingModeV2;

/**
 * @brief 枚举HDR元数据关键字。
 * @since 9
 * @deprecated since 10
 */
typedef enum {
    /** @brief 红基色X坐标。*/
    OH_METAKEY_RED_PRIMARY_X = 0,
    /** @brief 红基色Y坐标。*/
    OH_METAKEY_RED_PRIMARY_Y = 1,
    /** @brief 绿基色X坐标。*/
    OH_METAKEY_GREEN_PRIMARY_X = 2,
    /** @brief 绿基色Y坐标。*/
    OH_METAKEY_GREEN_PRIMARY_Y = 3,
    /** @brief 蓝基色X坐标。*/
    OH_METAKEY_BLUE_PRIMARY_X = 4,
    /** @brief 蓝基色Y坐标。*/
    OH_METAKEY_BLUE_PRIMARY_Y = 5,
    /** @brief 白点X坐标。*/
    OH_METAKEY_WHITE_PRIMARY_X = 6,
    /** @brief 白点Y坐标。*/
    OH_METAKEY_WHITE_PRIMARY_Y = 7,
    /** @brief 最大的光亮度。*/
    OH_METAKEY_MAX_LUMINANCE = 8,
    /** @brief 最小的光亮度。*/
    OH_METAKEY_MIN_LUMINANCE = 9,
    /** @brief 最大的内容亮度水平。*/
    OH_METAKEY_MAX_CONTENT_LIGHT_LEVEL = 10,
    /** @brief 最大的帧平均亮度水平。*/
    OH_METAKEY_MAX_FRAME_AVERAGE_LIGHT_LEVEL = 11,
    /** @brief HDR10 Plus。*/
    OH_METAKEY_HDR10_PLUS = 12,
    /** @brief Vivid。*/
    OH_METAKEY_HDR_VIVID = 13
} OHHDRMetadataKey;

/**
 * @brief HDR元数据结构体定义。
 * @since 9
 * @deprecated since 10
 */
typedef struct {
    /** @brief HDR元数据关键字。*/
    OHHDRMetadataKey key;
    /** @brief 关键字对应的值。*/
    float value;
} OHHDRMetaData;

/**
 * @brief 扩展数据句柄结构体定义。
 * @since 9
 * @deprecated since 10
 */
typedef struct OHExtDataHandle {
    /** @brief 句柄 Fd，-1代表不支持。*/
    int32_t fd;
    /** @brief Reserve数组的个数。*/
    uint32_t reserveInts;
    /** @brief Reserve数组。*/
    int32_t reserve[0];
} OHExtDataHandle;

/**
 * @brief 本地窗口内容来源类型枚举。
 * @since 12
 */
typedef enum {
    /**
     * @brief 窗口内容默认来源。
     */
    OH_SURFACE_SOURCE_DEFAULT = 0,
    /**
     * @brief 窗口内容来自于UI。
     */
    OH_SURFACE_SOURCE_UI,
    /**
     * @brief 窗口内容来自于游戏。
     */
    OH_SURFACE_SOURCE_GAME,
    /**
     * @brief 窗口内容来自于相机。
     */
    OH_SURFACE_SOURCE_CAMERA,
    /**
     * @brief 窗口内容来自于视频。
     */
    OH_SURFACE_SOURCE_VIDEO
} OHSurfaceSource;

/**
 * @brief 创建OHNativeWindow实例，每次调用都会产生一个新的OHNativeWindow实例。
 * 说明：此接口不可用，可通过{@link OH_NativeImage_AcquireNativeWindow}创建，或通过XComponent创建。
 *
 * @param pSurface [in] 一个指向生产者ProducerSurface的指针，类型为sptr<OHOS::Surface>。
 * @return 返回一个指针，指向{@link OHNativeWindow}的结构体实例。
 * @since 8
 * @deprecated since 12
 */
OHNativeWindow* OH_NativeWindow_CreateNativeWindow(void* pSurface);

/**
 * @brief 将OHNativeWindow对象的引用计数减1，当引用计数为0的时候，该OHNativeWindow对象会被析构掉。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个OHNativeWindow的结构体实例的指针。
 * @since 8
 */
void OH_NativeWindow_DestroyNativeWindow(OHNativeWindow* window);

/**
 * @brief 创建OHNativeWindowBuffer实例，每次调用都会产生一个新的OHNativeWindowBuffer实例。
 * 说明：此接口不可用，使用{@link OH_NativeWindow_CreateNativeWindowBufferFromNativeBuffer}替代。
 *
 * @param pSurfaceBuffer [in] 一个指向生产者buffer的指针，类型为sptr<OHOS::SurfaceBuffer>。
 * @return 返回一个指针，指向{@link OHNativeWindowBuffer}的结构体实例。
 * @since 8
 * @deprecated since 12
 * @useinstead OH_NativeWindow_CreateNativeWindowBufferFromNativeBuffer
 */
OHNativeWindowBuffer* OH_NativeWindow_CreateNativeWindowBufferFromSurfaceBuffer(void* pSurfaceBuffer);

/**
 * @brief 创建OHNativeWindowBuffer实例，每次调用都会产生一个新的OHNativeWindowBuffer实例。
 * 本接口需要与{@link OH_NativeWindow_DestroyNativeWindowBuffer}接口配合使用，否则会存在内存泄漏。
 * 本接口为非线程安全类型接口。
 *
 * @param nativeBuffer [in] 一个指向{@link OH_NativeBuffer}的指针。
 * @return 返回一个指针，指向{@link OHNativeWindowBuffer}的结构体实例。
 * @since 11
 */
OHNativeWindowBuffer* OH_NativeWindow_CreateNativeWindowBufferFromNativeBuffer(OH_NativeBuffer* nativeBuffer);

/**
 * @brief 将OHNativeWindowBuffer对象的引用计数减1，当引用计数为0的时候，该OHNativeWindowBuffer对象会被析构掉。
 * 本接口为非线程安全类型接口。
 *
 * @param buffer [in] 一个OHNativeWindowBuffer的结构体实例的指针。
 * @since 8
 */
void OH_NativeWindow_DestroyNativeWindowBuffer(OHNativeWindowBuffer* buffer);

/**
 * @brief 通过OHNativeWindow对象申请一块OHNativeWindowBuffer，用以内容生产。
 * 在调用本接口前，需要通过{@link SET_BUFFER_GEOMETRY}对OHNativeWindow设置宽高。
 * 未设置宽高将使用消费端设置的默认宽高。
 * 本接口需要与{@link OH_NativeWindow_NativeWindowFlushBuffer}接口配合使用，否则内存会耗尽。
 * 当fenceFd使用完，用户需要将其close。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个OHNativeWindow的结构体实例的指针。
 * @param buffer [out] 一个指向{@link OHNativeWindowBuffer}指针的指针（二级指针）。
 *     通过OH_NativeWindow_GetBufferHandleFromNative()可获取BufferHandle结构体，访问缓冲区内存。
 * @param fenceFd [out] 一个文件描述符句柄，用于GPU/CPU同步：不同取值及含义如下：
 *     返回≥0：缓冲区正被GPU使用，需要等待文件描述符fenceFd就绪。
 *     返回-1：缓冲区可直接使用。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window、buffer或fenceFd为空指针，或window对象无效，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当buffer队列中没有可用的buffer，返回{@link NATIVE_ERROR_NO_BUFFER}。</li>
 *         <li>当消费端不存在，返回{@link NATIVE_ERROR_NO_CONSUMER}。</li>
 *         <li>当跨进程通信失败，返回{@link NATIVE_ERROR_BINDER_ERROR}。</li>
 *         <li>当消费端未注册监听器，返回{@link NATIVE_ERROR_CONSUMER_NO_LISTENER_REGISTERED}。</li>
 *         <li>当消费端已经被连接，返回{@NATIVE_ERROR_CONSUMER_CONNECTED}。</li>
 *         <li>当和消费端断开连接，返回{@NATIVE_ERROR_CONSUMER_DISCONNECTED}。</li>
 *         <li>当window的surface为空指针，或者未知原因请求buffer失败。返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 8
 */
int32_t OH_NativeWindow_NativeWindowRequestBuffer(OHNativeWindow *window,
    OHNativeWindowBuffer **buffer, int *fenceFd);

/**
 * @brief 通过OHNativeWindow将生产好内容的OHNativeWindowBuffer放回到Buffer队列中，用以内容消费。
 * 系统会将fenceFd关闭，无需用户close。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个OHNativeWindow的结构体实例的指针。
 * @param buffer [in] 一个OHNativeWindowBuffer的结构体实例的指针。
 * @param fenceFd [in] 一个文件描述符句柄，用以同步时序。不同取值及含义如下：
 *     返回-1：CPU渲染完成，无需同步时序。
 *     返回≥0：从GPU同步对象转换（如EGL的eglDupNativeFenceFDANDROID），对端需要通过此fenceFd同步时序。
 * @param region [in] 一个Region结构体，表示一块脏区域，该区域有内容更新。
 *     Region.rectNumber限制最大数量为1000，当rectNumber≤0或者rectNumber>1000时，使用整个buffer作为脏区。
 *     Region.rect以buffer左下角为坐标原点。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window或buffer为空指针，window对象无效，或window的surface为空指针，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当buffer状态不是REQUESTED或ATTACHED，返回{@link NATIVE_ERROR_BUFFER_STATE_INVALID}。</li>
 *         <li>当buffer不在该队列的缓存中，返回{@link NATIVE_ERROR_BUFFER_NOT_IN_CACHE}。</li>
 *         <li>当buffer或同步栅栏无效，返回{@link NATIVE_ERROR_INVALID_OPERATION}。</li>
 *         <li>当消费端未注册监听器，返回{@link NATIVE_ERROR_CONSUMER_NO_LISTENER_REGISTERED}。</li>
 *         <li>当消费端不存在，返回{@link NATIVE_ERROR_NO_CONSUMER}。</li>
 *         <li>当跨进程通信失败，返回{@link NATIVE_ERROR_BINDER_ERROR}。</li>
 *         <li>当和消费端断开连接，返回{@link NATIVE_ERROR_CONSUMER_DISCONNECTED}。</li>
 *         <li>当底层HDI接口调用失败，返回{@link NATIVE_ERROR_HDI_ERROR}。</li>
 *         <li>当送显buffer失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 8
 */
int32_t OH_NativeWindow_NativeWindowFlushBuffer(OHNativeWindow *window, OHNativeWindowBuffer *buffer,
    int fenceFd, Region region);

/**
 * @brief 从OHNativeWindow获取上次送回到buffer队列中的OHNativeWindowBuffer。
 *
 * @param window [in] 一个OHNativeWindow的结构体实例的指针。
 * @param buffer [out] 一个OHNativeWindowBuffer结构体指针的指针。
 * @param fenceFd [out] 一个文件描述符的指针。
 * @param matrix [out] 表示检索到的4*4变换矩阵。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window、buffer或fenceFd为空指针，或window对象无效，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当没有上次送显的buffer，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当跨进程通信失败，返回{@link NATIVE_ERROR_BINDER_ERROR}。</li>
 *         <li>当读取buffer或变换矩阵失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 11
 * @deprecated since 12
 * @useinstead OH_NativeWindow_GetLastFlushedBufferV2
 */
int32_t OH_NativeWindow_GetLastFlushedBuffer(OHNativeWindow *window, OHNativeWindowBuffer **buffer,
    int *fenceFd, float matrix[16]);

/**
 * @brief 通过OHNativeWindow将之前申请出来的OHNativeWindowBuffer返还到Buffer队列中，供下次再申请。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个OHNativeWindow的结构体实例的指针。
 * @param buffer [in] 一个OHNativeWindowBuffer的结构体实例的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window或buffer为空指针，window对象无效，或window的surface为空指针，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 8
 */
int32_t OH_NativeWindow_NativeWindowAbortBuffer(OHNativeWindow *window, OHNativeWindowBuffer *buffer);
/**
 * @brief 设置/获取OHNativeWindow的属性，包括设置/获取宽高、内容格式等。
 * 本接口为非线程安全类型接口。
 *
 * <p><strong>API说明</strong>
 *
 * <strong>性能说明</strong>
 * <p>默认情况下，当前操作系统中的窗口缓冲区通过CPU访问。如果应用不需要使用CPU访问窗口缓冲区数据，可以主动关闭CPU访问，
 * 以提升能效并降低功耗。
 * </p>
 * <p>关于如何优化数据缓冲区读写操作的功耗，请参见
 * [如何主动关闭CPU访问窗口缓冲区数据降低功耗](https://developer.huawei.com/consumer/cn/doc/doccenter-dev-faq/faqs-arkgraphics-2d-14)。</p>
 * </p>
 *
 * @param window [in] 一个OHNativeWindow的结构体实例的指针。
 * @param code [in] 表示操作码，详见{@link NativeWindowOperation}，否则会出现非预期的行为。
 * @param... [in] Variable parameter, which must be the same as the data type corresponding to the operation code.
 *     The number of input parameters must be transferred strictly according to the operation code prompt. Otherwise,
 *     undefined behavior may occur.
 * @return <ul>
 *         <li>当接口执行成功或操作码未在枚举范围内，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针、window对象无效或window的surface为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 8
 */
int32_t OH_NativeWindow_NativeWindowHandleOpt(OHNativeWindow *window, int code, ...);

/**
 * @brief 通过OHNativeWindowBuffer获取该buffer的BufferHandle指针。
 * 本接口为非线程安全类型接口。
 *
 * @param buffer [in] 一个OHNativeWindowBuffer的结构体实例的指针。
 * @return 返回一个指针，指向{@link BufferHandle}的结构体实例。
 * @since 8
 */
BufferHandle *OH_NativeWindow_GetBufferHandleFromNative(OHNativeWindowBuffer *buffer);

/**
 * @brief 增加一个NativeObject的引用计数。
 * 本接口需要与{@link OH_NativeWindow_NativeObjectUnreference}接口配合使用，否则会存在内存泄漏。
 * 本接口为非线程安全类型接口。
 *
 * @param obj [in] 一个OHNativeWindow或者OHNativeWindowBuffer的结构体实例的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当obj为空指针或obj不是有效的NativeObject，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 8
 */
int32_t OH_NativeWindow_NativeObjectReference(void *obj);

/**
 * @brief 减少一个NativeObject的引用计数，当引用计数减少为0时，该NativeObject将被析构掉。
 * 本接口为非线程安全类型接口。
 *
 * @param obj [in] 一个OHNativeWindow或者OHNativeWindowBuffer的结构体实例的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当obj为空指针或obj不是有效的NativeObject，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 8
 */
int32_t OH_NativeWindow_NativeObjectUnreference(void *obj);

/**
 * @brief 获取NativeObject的MagicId。
 * 本接口为非线程安全类型接口。
 *
 * @param obj [in] 一个OHNativeWindow或者OHNativeWindowBuffer的结构体实例的指针。
 * @return MagicId 返回值为魔鬼数字，每个NativeObject唯一。
 * @since 8
 */
int32_t OH_NativeWindow_GetNativeObjectMagic(void *obj);

/**
 * @brief 设置OHNativeWindow的ScalingMode。
 *
 * @param window [in] 一个OHNativeWindow的结构体实例的指针。
 * @param sequence [in] 生产缓冲区的序列。
 * @param scalingMode [in] 枚举值OHScalingMode。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针、window对象无效、window的surface为空指针，或scalingMode超出有效范围，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当跨进程通信失败，返回{@link NATIVE_ERROR_BINDER_ERROR}。</li>
 *         <li>当设置缩放模式失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 9
 * @deprecated since 10
 * @useinstead OH_NativeWindow_NativeWindowSetScalingModeV2
 */
int32_t OH_NativeWindow_NativeWindowSetScalingMode(OHNativeWindow *window, uint32_t sequence,
                                                   OHScalingMode scalingMode);

/**
 * @brief 设置OHNativeWindow的元数据。
 *
 * @param window [in] 一个OHNativeWindow的结构体实例的指针。
 * @param sequence [in] 生产缓冲区的序列。
 * @param size [in] OHHDRMetaData数组的大小，最大支持为3000，超出会返回NATIVE_ERROR_INVALID_ARGUMENTS。
 * @param metaData [in] 指向OHHDRMetaData数组的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针、window对象无效、window的surface为空指针、size小于等于0或大于3000、metaData为空指针，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当跨进程通信失败，返回{@link NATIVE_ERROR_BINDER_ERROR}。</li>
 *         <li>当设置元数据失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 9
 * @deprecated since 10
 * @useinstead OH_NativeBuffer_SetMetadataValue
 */
int32_t OH_NativeWindow_NativeWindowSetMetaData(OHNativeWindow *window, uint32_t sequence, int32_t size,
                                                const OHHDRMetaData *metaData);

/**
 * @brief 设置OHNativeWindow的元数据集。
 *
 * @param window [in] 一个OHNativeWindow的结构体实例的指针。
 * @param sequence [in] 生产缓冲区的序列。
 * @param key [in] 枚举值OHHDRMetadataKey。
 * @param size [in] uint8_t向量的大小，最大支持为3000，超出会返回NATIVE_ERROR_INVALID_ARGUMENTS。
 * @param metaDate [in] 指向uint8_t向量的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针、window对象无效、window的surface为空指针、key超出有效范围、size小于等于0
 *     或大于3000、metaData为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当跨进程通信失败，返回{@link NATIVE_ERROR_BINDER_ERROR}。</li>
 *         <li>当设置元数据集失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 9
 * @deprecated since 10
 * @useinstead OH_NativeBuffer_SetMetadataValue
 */
int32_t OH_NativeWindow_NativeWindowSetMetaDataSet(OHNativeWindow *window, uint32_t sequence, OHHDRMetadataKey key,
                                                   int32_t size, const uint8_t *metaData);

/**
 * @brief 设置OHNativeWindow的TunnelHandle。
 * 说明：从API version 10开始废弃，不再提供替代接口。
 *
 * @param window [in] 一个OHNativeWindow的结构体实例的指针。
 * @param handle [in] 指向OHExtDataHandle的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针、window对象无效、window的surface为空指针或handle为空指针，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当跨进程通信失败，返回{@link NATIVE_ERROR_BINDER_ERROR}。</li>
 *         <li>当设置TunnelHandle失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 9
 * @deprecated since 10
 */
int32_t OH_NativeWindow_NativeWindowSetTunnelHandle(OHNativeWindow *window, const OHExtDataHandle *handle);

/**
 * @brief 将OHNativeWindowBuffer添加进OHNativeWindow中，buffer的数量受设置的缓冲区队列大小限制。
 * 本接口需要与{@link OH_NativeWindow_NativeWindowDetachBuffer}接口配合使用，否则会存在内存管理混乱问题。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个OHNativeWindow的结构体实例的指针。
 * @param buffer [in] 一个OHNativeWindowBuffer的结构体实例的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window或buffer为空指针，window对象无效，或window的surface为空指针，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当buffer已在缓存中，返回{@link NATIVE_ERROR_BUFFER_IN_CACHE}。</li>
 *         <li>当跨进程通信失败，返回{@link NATIVE_ERROR_BINDER_ERROR}。</li>
 *         <li>当附加buffer失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         <li>当缓冲区队列已满，返回{@link NATIVE_ERROR_BUFFER_QUEUE_FULL}。</li>
 *         <li>当buffer句柄为空（本地路径映射失败），或跨进程传输的buffer句柄字段被篡改，
 *     返回{@link NATIVE_ERROR_INVALID_OPERATION}。</li>
 *         <li>当buffer句柄未初始化，返回{@link NATIVE_ERROR_NOT_INIT}。</li>
 *         <li>当buffer映射底层内存失败，{@link NATIVE_ERROR_HDI_ERROR}。</li>
 *         <li>当调用底层接口失败，{@link NATIVE_ERROR_API_FAILED}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeWindow_NativeWindowAttachBuffer(OHNativeWindow *window, OHNativeWindowBuffer *buffer);

/**
 * @brief 将OHNativeWindowBuffer从OHNativeWindow中分离。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个OHNativeWindow的结构体实例的指针。
 * @param buffer [in] 一个OHNativeWindowBuffer的结构体实例的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window或buffer为空指针，window对象无效，或window的surface为空指针，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当buffer的状态异常时，返回{@link NATIVE_ERROR_BUFFER_STATE_INVALID}。</li>
 *         <li>当buffer不在缓存中，返回{@link NATIVE_ERROR_BUFFER_NOT_IN_CACHE}。</li>
 *         <li>当跨进程通信失败，返回{@link NATIVE_ERROR_BINDER_ERROR}。</li>
 *         <li>当分离buffer失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         <li>当buffer句柄未初始化，返回{@link NATIVE_ERROR_NOT_INIT}。</li>
 *         <li>当调用底层接口失败，{@link NATIVE_ERROR_API_FAILED}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeWindow_NativeWindowDetachBuffer(OHNativeWindow *window, OHNativeWindowBuffer *buffer);

/**
 * @brief 通过OHNativeWindow获取对应的surfaceId。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个OHNativeWindow的结构体实例的指针。
 * @param surfaceId [out] 一个surface对应ID的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针、window对象无效、window的surface为空指针或surfaceId为空指针，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeWindow_GetSurfaceId(OHNativeWindow *window, uint64_t *surfaceId);

/**
 * @brief 通过surfaceId创建对应的OHNativeWindow。
 * 本接口需要与{@link OH_NativeWindow_DestroyNativeWindow}接口配合使用，否则会存在内存泄漏。
 * 如果存在并发释放OHNativeWindow的情况，需要通过{@link OH_NativeWindow_NativeObjectReference}和
 * OH_NativeWindow_NativeObjectUnreference()对OHNativeWindow进行引用计数加一和减一。
 * 通过surfaceId获取的surface需要是在本进程中创建的，不能跨进程获取surface。
 * 本接口为非线程安全类型接口。
 *
 * @param surfaceId [in] 一个surface对应的ID。
 * @param window [out] 一个OHNativeWindow的结构体实例的二级指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针，或surfaceId对应的surface不存在，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeWindow_CreateNativeWindowFromSurfaceId(uint64_t surfaceId, OHNativeWindow **window);

/**
 * @brief 设置OHNativeWindow的渲染缩放模式。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个OHNativeWindow的结构体实例的指针。
 * @param scalingMode [in] 一个OHScalingModeV2类型的枚举值。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针、window对象无效、window的surface为空指针，或scalingMode超出有效范围，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当跨进程通信失败，返回{@link NATIVE_ERROR_BINDER_ERROR}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeWindow_NativeWindowSetScalingModeV2(OHNativeWindow *window, OHScalingModeV2 scalingMode);

/**
 * @brief 启用单帧缓存机制，通过提前缓存一帧buffer并延迟显示，用于平滑帧率波动。
 * 启用后，系统会预留一帧buffer作为缓冲，该帧会延迟一个显示周期才上屏。
 * 当后续渲染出现超长帧或帧间不均匀时，可使用该缓存帧填补空白，减少画面卡顿。
 * 建议在预知即将出现渲染高峰前提前调用，以建立缓冲保护；缓存仅生效一次，被消费后自动失效，如需持续保护需重新调用本接口。
 * 适用于游戏、动画、复杂UI渲染等对帧率稳定性要求较高的场景，但会引入一帧显示延迟
 * （比如，在60hz的刷新率下，会延迟16.6ms上屏显示），不建议在高交互实时场景中使用。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个OHNativeWindow的结构体实例的指针。
 * @since 12
 */
void OH_NativeWindow_SetBufferHold(OHNativeWindow *window);

/**
 * @brief 将窗口对象写入IPC序列化对象中。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个指向{@link OHNativeWindow}的结构体实例的指针。
 * @param parcel [out] 一个指向{@link OHIPCParcel}的结构体实例的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针、window对象无效、parcel为空指针或parcel无效、window的surface为空指针、producer为空指针，
 *     或写入序列化对象失败，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeWindow_WriteToParcel(OHNativeWindow *window, OHIPCParcel *parcel);

/**
 * @brief 从IPC序列化对象中读取窗口对象。
 * 本接口将会创建一个OHNativeWindow，当窗口对象使用完，开发者需要与{@link OH_NativeWindow_DestroyNativeWindow}接口配合使用，
 * 否则会存在内存泄漏。
 * 本接口为非线程安全类型接口。
 *
 * @param parcel [in] 一个指向{@link OHIPCParcel}的结构体实例的指针。
 * @param window [out] 一个指向{@link OHNativeWindow}的结构体实例的二级指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当parcel为空指针、parcel无效或window为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当读取远程对象失败或创建surface失败，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeWindow_ReadFromParcel(OHIPCParcel *parcel, OHNativeWindow **window);

/**
 * @brief 从OHNativeWindow获取上次送回到buffer队列中的OHNativeWindowBuffer，
 * 与OH_NativeWindow_GetLastFlushedBuffer()的差异在于matrix不同。
 * 本接口需要与{@link OH_NativeWindow_NativeObjectUnreference}接口配合使用，否则会存在内存泄漏。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个OHNativeWindow的结构体实例的指针。
 * @param buffer [out] 一个OHNativeWindowBuffer结构体指针的指针。
 * @param fenceFd [out] 一个文件描述符的指针。
 * @param matrix [out] 表示检索到的4*4变换矩阵。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window、buffer或fenceFd为空指针，或window对象无效，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当没有上次送显的buffer，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当跨进程通信失败，返回{@link NATIVE_ERROR_BINDER_ERROR}。</li>
 *         <li>当读取buffer或变换矩阵失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         <li>当上一次通过该接口获取的buffer还未flush时再次调用该接口，返回{@link NATIVE_ERROR_BUFFER_STATE_INVALID}。</li>
 *         <li>当上次送显的buffer状态异常时，返回{@link NATIVE_ERROR_UNSUPPORTED}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeWindow_GetLastFlushedBufferV2(OHNativeWindow *window, OHNativeWindowBuffer **buffer,
    int *fenceFd, float matrix[16]);

/**
 * @brief 为OHNativeWindow设置颜色空间属性。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个指向{@link OHNativeWindow}的结构体实例的指针。
 * @param colorSpace [in] 为OHNativeWindow设置的颜色空间，其值从{@link OH_NativeBuffer_ColorSpace}获取。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针、window对象无效，或colorSpace不在支持范围内，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当设置颜色空间失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeWindow_SetColorSpace(OHNativeWindow *window, OH_NativeBuffer_ColorSpace colorSpace);

/**
 * @brief 获取OHNativeWindow颜色空间属性。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个指向{@link OHNativeWindow}的结构体实例的指针。
 * @param colorSpace [out] 为OHNativeWindow设置的颜色空间，其值从{@link OH_NativeBuffer_ColorSpace}获取。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针、window对象无效或colorSpace为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当未设置颜色空间或颜色空间无法识别，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeWindow_GetColorSpace(OHNativeWindow *window, OH_NativeBuffer_ColorSpace *colorSpace);

/**
 * @brief 为OHNativeWindow设置元数据属性值。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个指向{@link OHNativeWindow}的结构体实例的指针。
 * @param metadataKey [in] OHNativeWindow的元数据类型，其值从{@link OH_NativeBuffer_MetadataKey}获取。
 * @param size [in] uint8_t向量的大小，其取值范围见{@link OH_NativeBuffer_MetadataKey}。
 * @param metadata [in] 指向uint8_t向量的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针、window对象无效、window的surface为空指针、metadata为空指针、size小于等于0或大于3000，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当metadataKey不支持，返回{@link NATIVE_ERROR_UNSUPPORTED}。</li>
 *         <li>当设置元数据失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeWindow_SetMetadataValue(OHNativeWindow *window, OH_NativeBuffer_MetadataKey metadataKey,
    int32_t size, uint8_t *metadata);

/**
 * @brief 获取OHNativeWindow元数据属性值。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个指向{@link OHNativeWindow}的结构体实例的指针。
 * @param metadataKey [in] Window的元数据类型，其值从{@link OH_NativeBuffer_MetadataKey}获取。
 * @param size [out] uint8_t向量的大小，其取值范围见{@link OH_NativeBuffer_MetadataKey}。
 * @param metadata [out] 指向uint8_t向量的二级指针，当接口调用成功时，调用方使用完毕后必须通过delete[]释放。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针、window对象无效、window的surface为空指针、metadata或size为空指针，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当metadataKey不支持，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         <li>当元数据类型不支持，返回{@link NATIVE_ERROR_UNSUPPORTED}。</li>
 *         <li>当元数据为空或内存拷贝失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeWindow_GetMetadataValue(OHNativeWindow *window, OH_NativeBuffer_MetadataKey metadataKey,
    int32_t *size, uint8_t **metadata);

/**
 * @brief 清理OHNativeWindow中的OHNativeWindowBuffer缓存。
 * 使用该接口清理缓存前，需确保已通过{@link OH_NativeWindow_NativeWindowRequestBuffer}接口成功申请OHNativeWindowBuffer。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个指向{@link OHNativeWindow}的结构体实例的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针、window对象无效或window的surface为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当跨进程通信失败，返回{@link NATIVE_ERROR_BINDER_ERROR}。</li>
 *         <li>当消费端已被连接，返回{@link NATIVE_ERROR_CONSUMER_CONNECTED}。</li>
 *         <li>当消费端不存在，返回{@link NATIVE_ERROR_CONSUMER_DISCONNECTED}。</li>
 *         </ul>
 * @since 19
 */
int32_t OH_NativeWindow_CleanCache(OHNativeWindow *window);

/**
 * @brief 通过OHNativeWindow对象提前申请多块OHNativeWindowBuffer，用以内容生产。
 * 在调用本接口前，需要通过{@link OH_NativeWindow_NativeWindowHandleOpt}对OHNativeWindow设置宽高。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个指向{@link OHNativeWindow}的结构体实例的指针。
 * @param allocBufferCnt [in] 提前申请buffer的数量。当allocBufferCnt大于bufferQueueSize时，
 *     只能提前申请bufferQueueSize数量的buffer。
 *     bufferQueueSize可以通过{@link OH_NativeWindow_NativeWindowHandleOpt}获取。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针、window对象无效、window的surface为空指针或allocBufferCnt为0，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当跨进程通信失败，返回{@link NATIVE_ERROR_BINDER_ERROR}。</li>
 *         <li>当缓冲区队列已满，返回{@link NATIVE_ERROR_BUFFER_QUEUE_FULL}。</li>
 *         </ul>
 * @since 22
 */
int32_t OH_NativeWindow_PreAllocBuffers(OHNativeWindow *window, uint32_t allocBufferCnt);

/**
 * @brief 通过OHNativeWindow对象申请一块OHNativeWindowBuffer，用以内容生产，并对该OHNativeWindowBuffer加锁。
 * 本接口需要和{@link OH_NativeWindow_UnlockAndFlushBuffer}接口配合使用。
 * 本接口对OHNativeWindowBuffer加锁后，需要调OH_NativeWindow_UnlockAndFlushBuffer()接口解锁后才能重新对OHNativeWindowBuffer加锁。
 * 若用本接口重复对OHNativeWindowBuffer加锁，会返回操作非法错误码。
 * 本接口支持通过CPU上的内存读写直接渲染图像。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个指向{@link OHNativeWindow}的结构体实例的指针。
 * @param region [in] 一个Region结构体，表示一块脏区域，该区域有内容更新。
 * Region.rectNumber限制最大数量为1000，当rectNumber≤0或者rectNumber>1000时，使用整个buffer作为脏区。
 * Region.rect以buffer左下角为坐标原点。
 * @param buffer [out] 一个指向{@link OHNativeWindowBuffer}的二级指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window或buffer为空指针，或window对象无效，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当window的surface为空指针或锁定buffer失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         <li>当buffer队列中没有可用的buffer，返回{@link NATIVE_ERROR_NO_BUFFER}。</li>
 *         <li>当消费端不存在，返回{@link NATIVE_ERROR_NO_CONSUMER}。</li>
 *         <li>当和消费端断开连接，返回{@link NATIVE_ERROR_CONSUMER_DISCONNECTED}。</li>
 *         <li>当消费端已被连接，返回{@link NATIVE_ERROR_CONSUMER_CONNECTED}。</li>
 *         <li>当消费端未注册监听器，返回{@link NATIVE_ERROR_CONSUMER_NO_LISTENER_REGISTERED}。</li>
 *         <li>当buffer句柄异常，返回{@link NATIVE_ERROR_INVALID_OPERATION}。</li>
 *         <li>当跨进程通信失败，返回{@link NATIVE_ERROR_BINDER_ERROR}。</li>
 *         <li>当调用底层HDI接口失败，返回{@link NATIVE_ERROR_HDI_ERROR}。</li>
 *         </ul>
 * @since 23
 */
int32_t OH_NativeWindow_LockBuffer(OHNativeWindow* window, Region region, OHNativeWindowBuffer** buffer);

/**
 * @brief 通过OHNativeWindow将生产好内容的OHNativeWindowBuffer放回到Buffer队列中，用以内容消费，并对OHNativeWindowBuffer解锁。
 * 本接口需要和{@link OH_NativeWindow_LockBuffer}接口配合使用。
 * 若用本接口重复对OHNativeWindowBuffer解锁，会返回操作非法错误码。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个指向{@link OHNativeWindow}的结构体实例的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针或window对象无效，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当消费端不存在，返回{@link NATIVE_ERROR_NO_CONSUMER}。</li>
 *         <li>当buffer状态不允许flush，返回{@link NATIVE_ERROR_BUFFER_STATE_INVALID}。</li>
 *         <li>当buffer不在缓冲区队列缓存中，返回{@link NATIVE_ERROR_BUFFER_NOT_IN_CACHE}。</li>
 *         <li>当消费端未注册监听器，返回{@link NATIVE_ERROR_CONSUMER_NO_LISTENER_REGISTERED}。</li>
 *         <li>当跨进程通信失败，返回{@link NATIVE_ERROR_BINDER_ERROR}。</li>
 *         <li>当window的surface为空指针，或者未知原因失败时, 返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         <li>当buffer句柄异常，返回{@link NATIVE_ERROR_INVALID_OPERATION}。</li>
 *         <li>当消费端未连接，返回{@link NATIVE_ERROR_CONSUMER_DISCONNECTED}。</li>
 *         <li>当调用底层HDI接口失败，返回{@link NATIVE_ERROR_HDI_ERROR}。</li>
 *         </ul>
 * @since 23
 */
int32_t OH_NativeWindow_UnlockAndFlushBuffer(OHNativeWindow* window);

/**
 * @brief 为OHNativeWindow设置3D元数据属性值。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个指向{@link OHNativeWindow}的结构体实例的指针。
 * @param metadataKey [in] OHNativeWindow的3D元数据类型。
 * @param size [in] uint8_t向量的大小。
 * @param metadata [in] 指向uint8_t向量的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针、window对象无效、window的surface为空指针、metadata为空指针、size小于等于0或大于3000，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当size与VideoDimType大小不匹配，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当metadataKey不支持，返回{@link NATIVE_ERROR_UNSUPPORTED}。</li>
 *         <li>当内存拷贝失败或设置3D元数据失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_NativeWindow_Set3DMetadataValue(OHNativeWindow *window, OH_NativeBuffer_3D_MetadataKey metadataKey,
    int32_t size, uint8_t *metadata);

/**
 * @brief 获取OHNativeWindow的3D元数据属性值。
 * 本接口为非线程安全类型接口。
 *
 * @param window [in] 一个指向{@link OHNativeWindow}的结构体实例的指针。
 * @param metadataKey [in] OHNativeWindow的3D元数据类型。
 * @param size [out] uint8_t向量的大小。
 * @param metadata [out] 指向uint8_t向量的二级指针，作为出参使用，当接口调用成功时，调用方使用完毕后必须通过delete[]释放。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当window为空指针、window对象无效、window的surface为空指针、metadata或size为空指针，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当metadataKey不支持，返回{@link NATIVE_ERROR_UNSUPPORTED}。</li>
 *         <li>当内存拷贝失败或获取3D元数据失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_NativeWindow_Get3DMetadataValue(OHNativeWindow *window, OH_NativeBuffer_3D_MetadataKey metadataKey,
    int32_t *size, uint8_t **metadata);
#ifdef __cplusplus
}
#endif

/** @} */
#endif
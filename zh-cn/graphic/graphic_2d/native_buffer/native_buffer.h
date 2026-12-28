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
 * @addtogroup OH_NativeBuffer
 * @{
 *
 * @brief 提供NativeBuffer功能，通过提供的接口，可以实现共享内存的申请、使用、属性查询、释放等操作。
 *
 * @since 9
 */

/**
 * @file native_buffer.h
 *
 * @brief 定义获取和使用NativeBuffer的相关函数。提供NativeBuffer的创建分配、引用计数管理、ION内存映射、
 * 属性配置查询、颜色空间与元数据设置及跨进程序列化传输等能力，适用于图形渲染、图像处理和跨进程共享缓冲区等场景，
 * 帮助开发者高效管理图形数据并避免内存泄漏。
 *
 * @kit ArkGraphics2D
 * @library libnative_buffer.so
 * @syscap SystemCapability.Graphic.Graphic2D.NativeBuffer
 * @since 9
 */

#ifndef NDK_INCLUDE_NATIVE_BUFFER_H_
#define NDK_INCLUDE_NATIVE_BUFFER_H_

#include <stdint.h>
#include <stdbool.h>
#include <native_window/external_window.h>
#include <native_buffer/buffer_common.h>
#include "IPCKit/ipc_cparcel.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief OH_NativeBuffer的用途。
 *
 * @since 10
 */
typedef enum OH_NativeBuffer_Usage {
    /** @brief CPU可读。*/
    NATIVEBUFFER_USAGE_CPU_READ = (1ULL << 0),
    /** @brief CPU可写。*/
    NATIVEBUFFER_USAGE_CPU_WRITE = (1ULL << 1),
    /** @brief 直接内存访问缓冲区。*/
    NATIVEBUFFER_USAGE_MEM_DMA = (1ULL << 3),
    /**
     * @brief 媒体内存区域缓存。
     * @since 20
     */
    NATIVEBUFFER_USAGE_MEM_MMZ_CACHE = (1ULL << 5),
    /**
     * @brief GPU可写。
     * @since 12
     */
    NATIVEBUFFER_USAGE_HW_RENDER = (1ULL << 8),
    /**
     * @brief GPU可读。
     * @since 12
     */
    NATIVEBUFFER_USAGE_HW_TEXTURE = (1ULL << 9),
    /**
     * @brief CPU可直接映射。
     * @since 12
     */
    NATIVEBUFFER_USAGE_CPU_READ_OFTEN = (1ULL << 16),
    /**
     * @brief 512字节对齐。
     * @since 12
     */
    NATIVEBUFFER_USAGE_ALIGNMENT_512 = (1ULL << 18)
} OH_NativeBuffer_Usage;

/**
 * @brief OH_NativeBuffer的色域。
 *
 * @since 12
 */
typedef enum OH_NativeBuffer_ColorGamut {
    /** @brief 默认色域格式。*/
    NATIVEBUFFER_COLOR_GAMUT_NATIVE = 0,
    /** @brief Standard BT601色域格式。*/
    NATIVEBUFFER_COLOR_GAMUT_STANDARD_BT601 = 1,
    /** @brief Standard BT709色域格式。*/
    NATIVEBUFFER_COLOR_GAMUT_STANDARD_BT709 = 2,
    /** @brief DCI P3色域格式。*/
    NATIVEBUFFER_COLOR_GAMUT_DCI_P3 = 3,
    /** @brief SRGB色域格式。*/
    NATIVEBUFFER_COLOR_GAMUT_SRGB = 4,
    /** @brief Adobe RGB色域格式。*/
    NATIVEBUFFER_COLOR_GAMUT_ADOBE_RGB = 5,
    /** @brief Display P3色域格式。*/
    NATIVEBUFFER_COLOR_GAMUT_DISPLAY_P3 = 6,
    /** @brief BT2020色域格式。*/
    NATIVEBUFFER_COLOR_GAMUT_BT2020 = 7,
    /** @brief BT2100 PQ色域格式。*/
    NATIVEBUFFER_COLOR_GAMUT_BT2100_PQ = 8,
    /** @brief BT2100 HLG色域格式。*/
    NATIVEBUFFER_COLOR_GAMUT_BT2100_HLG = 9,
    /** @brief Display BT2020色域格式。*/
    NATIVEBUFFER_COLOR_GAMUT_DISPLAY_BT2020 = 10
} OH_NativeBuffer_ColorGamut;

/**
 * @brief OH_NativeBuffer的属性配置，用于申请新的OH_NativeBuffer实例或查询现有实例的相关属性。
 *
 * @since 9
 */
typedef struct {
    /** @brief 宽度（像素）。*/
    int32_t width;
    /** @brief 高度（像素）。*/
    int32_t height;
    /** @brief 像素格式，具体可参见{@link OH_NativeBuffer_Format}枚举。*/
    int32_t format;
    /** @brief buffer的用途说明，具体可参见{@link OH_NativeBuffer_Usage}枚举。*/
    int32_t usage;
    /**
     * @brief 输出参数。本地窗口缓冲区步幅，单位为Byte。
     * @since 10
     */
    int32_t stride;
} OH_NativeBuffer_Config;

/**
 * @brief 单个图像平面格式信息。
 *
 * @since 12
 */
typedef struct {
    /** @brief 图像平面的偏移量，单位为Byte。*/
    uint64_t offset;
    /** @brief 从图像一行的第一个值到下一行的第一个值的距离，单位为Byte。*/
    uint32_t rowStride;
    /** @brief 从图像一列的第一个值到下一列的第一个值的距离，单位为Byte。*/
    uint32_t columnStride;
} OH_NativeBuffer_Plane;

/**
 * @brief OH_NativeBuffer的图像平面格式信息。
 *
 * @since 12
 */
typedef struct {
    /** @brief 不同平面的数量。*/
    uint32_t planeCount;
    /** @brief 图像平面格式信息数组。*/
    OH_NativeBuffer_Plane planes[4];
} OH_NativeBuffer_Planes;

/**
 * @brief 通过OH_NativeBuffer_Config创建OH_NativeBuffer实例，每次调用都会产生一个新的OH_NativeBuffer实例。
 * 本接口需要与{@link OH_NativeBuffer_Unreference}接口配合使用，否则会存在内存泄露。
 * 本接口为非线程安全类型接口。
 *
 * @param config [in] 一个指向{@link OH_NativeBuffer_Config}类型的指针，
 *     用于设置OH_NativeBuffer的属性，包括宽度、高度、格式、用途等配置信息。
 * @return 创建成功则返回一个指向{@link OH_NativeBuffer}结构体实例的指针，否则返回NULL。
 * @since 9
 */
OH_NativeBuffer* OH_NativeBuffer_Alloc(const OH_NativeBuffer_Config* config);

/**
 * @brief 将OH_NativeBuffer对象的引用计数加1。
 * 本接口需要与{@link OH_NativeBuffer_Unreference}接口配合使用，否则会存在内存泄露。
 * 本接口为非线程安全类型接口。
 *
 * @param buffer [in] 一个指向{@link OH_NativeBuffer}实例的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当buffer为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 9
 */
int32_t OH_NativeBuffer_Reference(OH_NativeBuffer *buffer);

/**
 * @brief 将OH_NativeBuffer对象的引用计数减1，当引用计数为0的时候，该NativeBuffer对象会被析构掉。
 * 本接口为非线程安全类型接口。
 *
 * @param buffer [in] 一个指向{@link OH_NativeBuffer}实例的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当buffer为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 9
 */
int32_t OH_NativeBuffer_Unreference(OH_NativeBuffer *buffer);

/**
 * @brief 用于获取OH_NativeBuffer的属性。
 * 本接口为非线程安全类型接口。
 *
 * @param buffer [in] 一个指向{@link OH_NativeBuffer}实例的指针。
 * @param config [out] 一个指向{@link OH_NativeBuffer_Config}的指针，用于接收OH_NativeBuffer的属性。
 * @since 9
 */
void OH_NativeBuffer_GetConfig(OH_NativeBuffer *buffer, OH_NativeBuffer_Config* config);

/**
 * @brief 将OH_NativeBuffer对应的ION内存映射到进程空间。
 * 需注意调用该接口的OH_NativeBuffer的usage必须带有{@link NATIVEBUFFER_USAGE_CPU_READ}属性，否则可能导致稳定性问题。
 * 通过{@link OH_NativeBuffer_Alloc}申请的OH_NativeBuffer，需保证参数config.usage带有NATIVEBUFFER_USAGE_CPU_READ。
 * 通过{@link OH_NativeBuffer_FromNativeWindowBuffer}转换来的OH_NativeBuffer，需保证原OH_NativeWindowBuffer申请前，
 * 通过{@link OH_NativeWindow_NativeWindowHandleOpt}接口设置的USAGE带有NATIVEBUFFER_USAGE_CPU_READ。
 * 本接口需要与{@link OH_NativeBuffer_Unmap}接口配合使用。
 * 本接口为非线程安全类型接口。
 *
 * @param buffer [in] 一个指向{@link OH_NativeBuffer}实例的指针。
 * @param virAddr [out] 一个二级指针，二级指针指向映射到当前进程的虚拟内存的地址。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当buffer或virAddr为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当内存映射失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 9
 */
int32_t OH_NativeBuffer_Map(OH_NativeBuffer *buffer, void **virAddr);

/**
 * @brief 将OH_NativeBuffer对应的ION内存从进程空间移除。
 * 本接口为非线程安全类型接口。
 *
 * @param buffer [in] 一个指向{@link OH_NativeBuffer}实例的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当buffer为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当取消内存映射失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 9
 */
int32_t OH_NativeBuffer_Unmap(OH_NativeBuffer *buffer);

/**
 * @brief 获取OH_NativeBuffer的序列号。
 * 本接口为非线程安全类型接口。
 *
 * @param buffer [in] 一个指向{@link OH_NativeBuffer}实例的指针。
 * @return 返回对应OH_NativeBuffer的唯一序列号。
 * @since 9
 */
uint32_t OH_NativeBuffer_GetSeqNum(OH_NativeBuffer *buffer);

/**
 * @brief 将OH_NativeBuffer对应的多通道ION内存映射到进程空间。需注意调用该接口的OH_NativeBuffer的usage必须
 * 带有{@link NATIVEBUFFER_USAGE_CPU_READ}属性，否则可能导致稳定性问题。
 * 本接口为非线程安全类型接口。
 *
 * @param buffer [in] 一个指向{@link OH_NativeBuffer}实例的指针。
 * @param virAddr [out] 一个二级指针，二级指针指向映射到当前进程的虚拟内存的地址。
 * @param outPlanes [out] 一个指向所有图像平面格式信息的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当buffer、virAddr或outPlanes为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当buffer未初始化，返回{@link NATIVE_ERROR_INVALID_OPERATION}。</li>
 *         <li>当内存映射失败或获取图像平面信息失败，返回{@link NATIVE_ERROR_HDI_ERROR}。</li>
 *         <li>当内部显示缓冲区获取失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeBuffer_MapPlanes(OH_NativeBuffer *buffer, void **virAddr, OH_NativeBuffer_Planes *outPlanes);

/**
 * @brief 将OHNativeWindowBuffer实例转换为OH_NativeBuffer实例。
 * 本接口为非线程安全类型接口。
 *
 * @param nativeWindowBuffer [in] 一个指向{@link OHNativeWindowBuffer}实例的指针。
 * @param buffer [out] 一个指向{@link OH_NativeBuffer}实例的二级指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当nativeWindowBuffer或buffer为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当转换失败（*buffer为空指针），返回{@link NATIVE_ERROR_INVALID_OPERATION}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeBuffer_FromNativeWindowBuffer(OHNativeWindowBuffer *nativeWindowBuffer, OH_NativeBuffer **buffer);

/**
 * @brief 为OH_NativeBuffer设置颜色空间属性。
 * 本接口为非线程安全类型接口。
 *
 * @param buffer [in] 一个指向{@link OH_NativeBuffer}实例的指针。
 * @param colorSpace [in] 为OH_NativeBuffer设置的颜色空间，其值从{@link OH_NativeBuffer_ColorSpace}获取。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当buffer为空指针或colorSpace不在支持范围内，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当HDI接口不支持该颜色空间，返回{@link NATIVE_ERROR_UNSUPPORTED}。</li>
 *         <li>当设置颜色空间失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 11
 */
int32_t OH_NativeBuffer_SetColorSpace(OH_NativeBuffer *buffer, OH_NativeBuffer_ColorSpace colorSpace);

/**
 * @brief 获取OH_NativeBuffer颜色空间属性。
 * 本接口为非线程安全类型接口。
 *
 * @param buffer [in] 一个指向{@link OH_NativeBuffer}实例的指针。
 * @param colorSpace [out] 为OH_NativeBuffer设置的颜色空间，其值从{@link OH_NativeBuffer_ColorSpace}获取。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当buffer或colorSpace为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当HDI接口调用失败，返回{@link NATIVE_ERROR_UNSUPPORTED}。</li>
 *         <li>当获取颜色空间失败或颜色空间无法识别，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeBuffer_GetColorSpace(OH_NativeBuffer *buffer, OH_NativeBuffer_ColorSpace *colorSpace);

/**
 * @brief 为OH_NativeBuffer设置元数据属性值。
 * 本接口为非线程安全类型接口。
 *
 * @param buffer [in] 一个指向{@link OH_NativeBuffer}实例的指针。
 * @param metadataKey [in] OH_NativeBuffer的元数据类型，其值从{@link OH_NativeBuffer_MetadataKey}获取。
 * @param size [in] uint8_t向量的大小，其取值范围参考{@link OH_NativeBuffer_MetadataKey}。
 * @param metadata [in] 指向uint8_t向量的指针。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当buffer或metadata为空指针、size小于等于0或大于3000、metadataKey为OH_HDR_METADATA_TYPE且类型不支持，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当metadataKey不支持或者设置元数据失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         <li>当HDI接口不支持该元数据，返回{@link NATIVE_ERROR_UNSUPPORTED}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeBuffer_SetMetadataValue(OH_NativeBuffer *buffer, OH_NativeBuffer_MetadataKey metadataKey,
    int32_t size, uint8_t *metadata);

/**
 * @brief 获取OH_NativeBuffer元数据属性值。
 * 本接口为非线程安全类型接口。
 *
 * @param buffer [in] 一个指向{@link OH_NativeBuffer}实例的指针。
 * @param metadataKey [in] OH_NativeBuffer的元数据类型，其值从{@link OH_NativeBuffer_MetadataKey}获取。
 * @param size [out] uint8_t向量的大小，其取值范围参考{@link OH_NativeBuffer_MetadataKey}。
 * @param metadata [out] 指向uint8_t向量的二级指针，当接口调用成功时，调用方使用完毕后必须通过delete[]释放。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当buffer、metadata或size为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当metadataKey不支持或元数据为空、元数据类型无法识别或内存拷贝失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         <li>当HDI接口不支持该元数据，返回{@link NATIVE_ERROR_UNSUPPORTED}。</li>
 *         </ul>
 * @since 12
 */
int32_t OH_NativeBuffer_GetMetadataValue(OH_NativeBuffer *buffer, OH_NativeBuffer_MetadataKey metadataKey,
    int32_t *size, uint8_t **metadata);

/**
 * @brief 将{@link OH_NativeBuffer}对应的ION内存映射到进程空间，永久阻塞传入的fenceFd。
 * 接口调用成功并不等于阻塞成功，传入的fenceFd出现异常将不会阻塞。
 * 如果接口返回OK，系统会将fenceFd关闭，无需用户close，否则，用户需要自行关闭fenceFd。
 * 本接口需要与{@link OH_NativeBuffer_Unmap}接口配合使用。
 * 需注意调用该接口的{@link OH_NativeBuffer}的usage必须带有{@link NATIVEBUFFER_USAGE_CPU_READ}属性，否则可能导致稳定性问题。
 * 本接口为非线程安全类型接口。
 *
 * @param buffer [in] 一个指向{@link OH_NativeBuffer}实例的指针。
 * @param fenceFd [in] 文件描述符句柄，用于并发同步控制。
 * @param virAddr [out] 一个二级指针，二级指针指向映射到当前进程的虚拟内存的地址。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当buffer或virAddr为空指针，或fenceFd小于0，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当内存映射失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 23
 */
int32_t OH_NativeBuffer_MapWaitFence(OH_NativeBuffer *buffer, int32_t fenceFd, void **virAddr);

/**
 * @brief 将OH_NativeBuffer对象写入IPC序列化对象中。
 * 本接口为非线程安全类型接口。
 *
 * @param buffer [in] 一个指向{@link OH_NativeBuffer}实例的指针。
 * @param parcel [out] 一个指向{@link OHIPCParcel}结构体实例的指针，作为出参使用。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当buffer为空指针、parcel为空指针或parcel无效，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当IPC发送失败，返回{@link NATIVE_ERROR_BINDER_ERROR}。</li>
 *         <li>当底层接口调用失败，返回{@link NATIVE_ERROR_API_FAILED}。</li>
 *         </ul>
 * @since 23
 */
int32_t OH_NativeBuffer_WriteToParcel(OH_NativeBuffer* buffer, OHIPCParcel* parcel);

/**
 * @brief 从IPC序列化对象中读取OH_NativeBuffer对象。
 * 本接口将会创建一个OH_NativeBuffer，当OH_NativeBuffer对象使用完，
 * 开发者需要与{@link OH_NativeBuffer_Unreference}接口配合使用，否则会存在内存泄漏。
 * 本接口为非线程安全类型接口。
 *
 * @param parcel [in] 一个指向{@link OHIPCParcel}结构体实例的指针。
 * @param buffer [out] 一个指向{@link OH_NativeBuffer}结构体实例的二级指针，作为出参使用。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当parcel为空指针、parcel无效或buffer为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当反序列化失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 23
 */
int32_t OH_NativeBuffer_ReadFromParcel(OHIPCParcel* parcel, OH_NativeBuffer** buffer);

/**
 * @brief 检查系统是否支持传入的{@link OH_NativeBuffer_Config}配置信息，包括宽度、高度、格式、用途等配置信息。
 * 本接口为非线程安全类型接口。
 *
 * @param config [in] OH_NativeBuffer_Config结构体实例。
 * @param isSupported [out] 为true代表系统支持传入的OH_NativeBuffer_Config配置信息，
 *     为false表示系统不支持传入的OH_NativeBuffer_Config配置信息，作为出参使用。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当isSupported为空指针，返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         </ul>
 * @since 23
 */
int32_t OH_NativeBuffer_IsSupported(OH_NativeBuffer_Config config, bool* isSupported);

/**
 * @brief 将OH_NativeBuffer对应的多通道ION内存映射到进程空间，并获取OH_NativeBuffer对应的OH_NativeBuffer_Config。
 * 本接口为非线程安全类型接口。
 *
 * @param buffer [in] 一个指向{@link OH_NativeBuffer}的结构体实例的指针。
 * @param virAddr [out] 一个指向映射到当前进程的虚拟内存的地址的二级指针，作为出参使用。
 * @param config [out] 一个指向{@link OH_NativeBuffer_Config}的结构体实例的指针，作为出参使用。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当buffer、virAddr或config为空指针，或转换为SurfaceBuffer失败，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当内存映射失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 23
 */
int32_t OH_NativeBuffer_MapAndGetConfig(OH_NativeBuffer* buffer, void** virAddr, OH_NativeBuffer_Config* config);

/**
 * @brief 设置OH_NativeBuffer对应的DMA buffer名称，用于在内存泄漏排查中定位buffer的来源。
 * DMA buffer（Direct Memory Access buffer，直接内存访问缓冲区）是允许多进程、多硬件之间共享访问的内存；
 * OH_NativeBuffer对应的图形缓冲区底层基于内核DMA-BUF机制分配。
 * 本接口为非线程安全类型接口。
 *
 * @param buffer [in] 一个指向{@link OH_NativeBuffer}的结构体实例的指针。
 * @param name [in] 传入的DMA buffer的名称字符串，必须以字母开头，仅包含字母与数字，
 *     且长度不超过64字节，<!--RP1-->开发板<!--RP1End-->最大支持31字节。
 * @return <ul>
 *         <li>当接口执行成功，返回{@link NATIVE_ERROR_OK}。</li>
 *         <li>当buffer或name为空指针、name为空或超过长度限制、name包含非法字符、buffer句柄无效或文件描述符无效，
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。</li>
 *         <li>当设置DMA buffer名称失败，返回{@link NATIVE_ERROR_UNKNOWN}。</li>
 *         </ul>
 * @since 26.0.1
 */
int32_t OH_NativeBuffer_SetDmaBufferName(OH_NativeBuffer *buffer, const char *name);

/**
 * @brief 获取{@link OH_NativeBuffer}上记录的逐帧屏幕信息。
 *
 * 屏幕信息由生产端在生成该缓冲区的窗口上设置：通过
 * {@link OH_NativeWindow_NativeWindowHandleOpt}接口的
 * {@link OH_NATIVEWINDOW_SET_SCREEN_INFO}操作码写入，并在调用
 * {@link OH_NativeWindow_NativeWindowFlushBuffer}时随该帧写入对应的缓冲区。
 *
 * @param buffer [in] 指向{@link OH_NativeBuffer}结构体的指针。
 * @param currentFrameRect [out] 指向{@link OH_NativeBuffer_ScreenInfoRect}结构体的指针，
 *     用于返回当前帧有效区域在缓冲区中的偏移和大小。
 * @param originalRect [out] 向{@link OH_NativeBuffer_ScreenInfoRect}结构体的指针，
 *     用于返回该缓冲区原始画面在屏幕坐标系中的偏移和大小。
 * @param angle [out] 用于返回当前帧画面相对于原始画面的旋转角度，单位为度（°），默认值为-1.0，表示未进行设置。
 * @return 当获取屏幕信息成功时，返回{@link NATIVE_ERROR_OK}。<br>
 *     当buffer、currentFrameRect、originalRect或angle为NULL时，<br>
 *     返回{@link NATIVE_ERROR_INVALID_ARGUMENTS}。
 * @since 26.1.0
 */
int32_t OH_NativeBuffer_GetScreenInfo(OH_NativeBuffer *buffer,
    OH_NativeBuffer_ScreenInfoRect *currentFrameRect,
    OH_NativeBuffer_ScreenInfoRect *originalRect,
    float *angle);

#ifdef __cplusplus
}
#endif

/** @} */
#endif
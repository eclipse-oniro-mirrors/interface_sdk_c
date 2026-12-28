/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
 * @since 12
 */

/**
 * @file buffer_common.h
 *
 * @brief 提供NativeBuffer模块的公共类型定义，包括颜色空间、元数据类型、像素格式、转换类型等枚举定义，用于图形处理中的缓冲区配置和管理。支持多种颜色空间标准（如BT601、BT709、BT2020、P3等）和像素格式（如RGB、YUV、RGBA等），适用于视频编解码、图像处理、相机预览等需要灵活配置缓冲区属性的图形场景，帮助开发者实现不同格式间的兼容转换和高效处理。
 *
 * @kit ArkGraphics2D
 * @library libnative_buffer.so
 * @syscap SystemCapability.Graphic.Graphic2D.NativeBuffer
 * @since 12
 */

#ifndef NDK_INCLUDE_BUFFER_COMMON_H_
#define NDK_INCLUDE_BUFFER_COMMON_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 提供OH_NativeBuffer结构体声明。
 *
 * 从API版本26.1.0开始，此结构体由native_buffer.h移至此头文件。
 * API版本26.1.0之前，使用该结构体请引用native_buffer.h头文件；
 * 从API版本26.1.0开始，引用native_buffer.h或buffer_common.h均可正常使用该结构体。
 *
 * @since 9
 */
struct OH_NativeBuffer;

/**
 * @brief 提供OH_NativeBuffer结构体声明。
 *
 * 从API版本26.1.0开始，此结构体由native_buffer.h移至此头文件。
 * API版本26.1.0之前，使用该结构体请引用native_buffer.h头文件；
 * 从API版本26.1.0开始，引用native_buffer.h或buffer_common.h均可正常使用该结构体。
 *
 * @since 9
 */
typedef struct OH_NativeBuffer OH_NativeBuffer;

/**
 * @brief 提供对NativeWindow的访问功能。
 *
 * 从API版本26.1.0开始，此结构体由external_window.h移至此头文件。
 * API版本26.1.0之前，使用该结构体请引用external_window.h头文件；
 * 从API版本26.1.0开始，引用external_window.h或buffer_common.h均可正常使用该结构体。
 *
 * @since 8
 */
struct NativeWindow;

/**
 * @brief 提供对OHNativeWindow的访问功能。
 *
 * 从API版本26.1.0开始，此结构体由external_window.h移至此头文件。
 * API版本26.1.0之前，使用该结构体请引用external_window.h头文件；
 * 从API版本26.1.0开始，引用external_window.h或buffer_common.h均可正常使用该结构体。
 *
 * @since 8
 */
typedef struct NativeWindow OHNativeWindow;

/**
 * @brief 提供对NativeWindowBuffer的访问功能。
 *
 * 从API版本26.1.0开始，此结构体由external_window.h移至此头文件。
 * API版本26.1.0之前，使用该结构体请引用external_window.h头文件；
 * 从API版本26.1.0开始，引用external_window.h或buffer_common.h均可正常使用该结构体。
 *
 * @since 8
 */
struct NativeWindowBuffer;

/**
 * @brief 提供对OHNativeWindowBuffer的访问功能。
 *
 * 从API版本26.1.0开始，此结构体由external_window.h移至此头文件。
 * API版本26.1.0之前，使用该结构体请引用external_window.h头文件；
 * 从API版本26.1.0开始，引用external_window.h或buffer_common.h均可正常使用该结构体。
 *
 * @since 8
 */
typedef struct NativeWindowBuffer OHNativeWindowBuffer;

/**
 * @brief OH_NativeBuffer的颜色空间。
 *
 * 从API版本12开始，此枚举由native_buffer.h移动至此头文件。
 * API版本12之前，使用该枚举请引用native_buffer.h头文件；从API版本12开始，引用native_buffer.h或buffer_common.h均可正常使用该枚举。
 * @since 11
 */
typedef enum OH_NativeBuffer_ColorSpace {
    /**
     * @brief 无颜色空间。
     */
    OH_COLORSPACE_NONE,
    /**
     * @brief 色域范围为BT601_P，传递函数为BT709，转换矩阵为BT601_P，数据范围为RANGE_FULL。
     */
    OH_COLORSPACE_BT601_EBU_FULL,
    /**
     * @brief 色域范围为BT601_N，传递函数为BT709，转换矩阵为BT601_N，数据范围为RANGE_FULL。
     */
    OH_COLORSPACE_BT601_SMPTE_C_FULL,
    /**
     * @brief 色域范围为BT709，传递函数为BT709，转换矩阵为BT709，数据范围为RANGE_FULL。
     */
    OH_COLORSPACE_BT709_FULL,
    /**
     * @brief 色域范围为BT2020，传递函数为HLG，转换矩阵为BT2020，数据范围为RANGE_FULL。
     */
    OH_COLORSPACE_BT2020_HLG_FULL,
    /**
     * @brief 色域范围为BT2020，传递函数为PQ，转换矩阵为BT2020，数据范围为RANGE_FULL。
     */
    OH_COLORSPACE_BT2020_PQ_FULL,
    /**
     * @brief 色域范围为BT601_P，传递函数为BT709，转换矩阵为BT601_P，数据范围为RANGE_LIMITED。
     */
    OH_COLORSPACE_BT601_EBU_LIMIT,
    /**
     * @brief 色域范围为BT601_N，传递函数为BT709，转换矩阵为BT601_N，数据范围为RANGE_LIMITED。
     */
    OH_COLORSPACE_BT601_SMPTE_C_LIMIT,
    /**
     * @brief 色域范围为BT709，传递函数为BT709，转换矩阵为BT709，数据范围为RANGE_LIMITED。
     */
    OH_COLORSPACE_BT709_LIMIT,
    /**
     * @brief 色域范围为BT2020，传递函数为HLG，转换矩阵为BT2020，数据范围为RANGE_LIMITED。
     */
    OH_COLORSPACE_BT2020_HLG_LIMIT,
    /**
     * @brief 色域范围为BT2020，传递函数为PQ，转换矩阵为BT2020，数据范围为RANGE_LIMITED。
     */
    OH_COLORSPACE_BT2020_PQ_LIMIT,
    /**
     * @brief 色域范围为SRGB，传递函数为SRGB，转换矩阵为BT601_N，数据范围为RANGE_FULL。
     */
    OH_COLORSPACE_SRGB_FULL,
    /**
     * @brief 色域范围为P3_D65，传递函数为SRGB，转换矩阵为P3，数据范围为RANGE_FULL。
     */
    OH_COLORSPACE_P3_FULL,
    /**
     * @brief 色域范围为P3_D65，传递函数为HLG，转换矩阵为P3，数据范围为RANGE_FULL。
     */
    OH_COLORSPACE_P3_HLG_FULL,
    /**
     * @brief 色域范围为P3_D65，传递函数为PQ，转换矩阵为P3，数据范围为RANGE_FULL。
     */
    OH_COLORSPACE_P3_PQ_FULL,
    /**
     * @brief 色域范围为ADOBERGB，传递函数为ADOBERGB，转换矩阵为ADOBERGB，数据范围为RANGE_FULL。
     */
    OH_COLORSPACE_ADOBERGB_FULL,
    /**
     * @brief 色域范围为SRGB，传递函数为SRGB，转换矩阵为BT601_N，数据范围为RANGE_LIMITED。
     */
    OH_COLORSPACE_SRGB_LIMIT,
    /**
     * @brief 色域范围为P3_D65，传递函数为SRGB，转换矩阵为P3，数据范围为RANGE_LIMITED。
     */
    OH_COLORSPACE_P3_LIMIT,
    /**
     * @brief 色域范围为P3_D65，传递函数为HLG，转换矩阵为P3，数据范围为RANGE_LIMITED。
     */
    OH_COLORSPACE_P3_HLG_LIMIT,
    /**
     * @brief 色域范围为P3_D65，传递函数为PQ，转换矩阵为P3，数据范围为RANGE_LIMITED。
     */
    OH_COLORSPACE_P3_PQ_LIMIT,
    /**
     * @brief 色域范围为ADOBERGB，传递函数为ADOBERGB，转换矩阵为ADOBERGB，数据范围为RANGE_LIMITED。
     */
    OH_COLORSPACE_ADOBERGB_LIMIT,
    /**
     * @brief 色域范围为SRGB，传递函数为LINEAR。
     */
    OH_COLORSPACE_LINEAR_SRGB,
    /**
     * @brief 等同于OH_COLORSPACE_LINEAR_SRGB。
     */
    OH_COLORSPACE_LINEAR_BT709,
    /**
     * @brief 色域范围为P3_D65，传递函数为LINEAR。
     */
    OH_COLORSPACE_LINEAR_P3,
    /**
     * @brief 色域范围为BT2020，传递函数为LINEAR。
     */
    OH_COLORSPACE_LINEAR_BT2020,
    /**
     * @brief 等同于OH_COLORSPACE_SRGB_FULL。
     */
    OH_COLORSPACE_DISPLAY_SRGB,
    /**
     * @brief 等同于OH_COLORSPACE_P3_FULL。
     */
    OH_COLORSPACE_DISPLAY_P3_SRGB,
    /**
     * @brief 等同于OH_COLORSPACE_P3_HLG_FULL。
     */
    OH_COLORSPACE_DISPLAY_P3_HLG,
    /**
     * @brief 等同于OH_COLORSPACE_P3_PQ_FULL。
     */
    OH_COLORSPACE_DISPLAY_P3_PQ,
    /**
     * @brief 色域范围为BT2020，传递函数为SRGB，转换矩阵为BT2020，数据范围为RANGE_FULL。
     */
    OH_COLORSPACE_DISPLAY_BT2020_SRGB,
    /**
     * @brief 等同于OH_COLORSPACE_BT2020_HLG_FULL。
     */
    OH_COLORSPACE_DISPLAY_BT2020_HLG,
    /**
     * @brief 等同于OH_COLORSPACE_BT2020_PQ_FULL。
     */
    OH_COLORSPACE_DISPLAY_BT2020_PQ,
    /**
     * @brief 色域范围为BT2020，传递函数为PRIV_LOG，转换矩阵为BT2020，数据范围为RANGE_FULL。
     * @since 26.0.0
     */
    OH_COLORSPACE_BT2020_LOG_FULL,
    /**
     * @brief 色域范围为BT2020，传递函数为PRIV_LOG，转换矩阵为BT2020，数据范围为RANGE_LIMITED。
     * @since 26.0.0
     */
    OH_COLORSPACE_BT2020_LOG_LIMIT
} OH_NativeBuffer_ColorSpace;

/**
 * @brief OH_NativeBuffer的图像标准。
 *
 * @since 12
 */
typedef enum OH_NativeBuffer_MetadataType {
    /**
     * @brief 视频HLG。
     */
    OH_VIDEO_HDR_HLG,
    /**
     * @brief 视频HDR10。
     */
    OH_VIDEO_HDR_HDR10,
    /**
     * @brief 视频HDR VIVID。
     */
    OH_VIDEO_HDR_VIVID,
    /**
     * @brief 图片HDR VIVID DUAL。
     * @since 22
     */
    OH_IMAGE_HDR_VIVID_DUAL,
    /**
     * @brief 图片HDR VIVID SINGLE。
     * @since 22
     */
    OH_IMAGE_HDR_VIVID_SINGLE,
    /**
     * @brief 图片HDR ISO DUAL。
     * @since 23
     */
    OH_IMAGE_HDR_ISO_DUAL,
    /**
     * @brief 图片HDR ISO SINGLE。
     * @since 23
     */
    OH_IMAGE_HDR_ISO_SINGLE,
    /**
     * @brief 无元数据。
     * @since 13
     */
    OH_VIDEO_NONE = -1
} OH_NativeBuffer_MetadataType;

/**
 * @brief 表示基色的X和Y坐标。
 *
 * @since 12
 */
typedef struct OH_NativeBuffer_ColorXY {
    /**
     * @brief 基色X坐标。
     * @since 12
     */
    float x;
    /**
     * @brief 基色Y坐标。
     * @since 12
     */
    float y;
} OH_NativeBuffer_ColorXY;

/**
 * @brief 表示SMPTE 2086静态元数据。
 *
 * @since 12
 */
typedef struct OH_NativeBuffer_Smpte2086 {
    /**
     * @brief 红基色。
     * @since 12
     */
    OH_NativeBuffer_ColorXY displayPrimaryRed;
    /**
     * @brief 绿基色。
     * @since 12
     */
    OH_NativeBuffer_ColorXY displayPrimaryGreen;
    /**
     * @brief 蓝基色。
     * @since 12
     */
    OH_NativeBuffer_ColorXY displayPrimaryBlue;
    /**
     * @brief 白点。
     * @since 12
     */
    OH_NativeBuffer_ColorXY whitePoint;
    /**
     * @brief 最大的光亮度。
     * @since 12
     */
    float maxLuminance;
    /**
     * @brief 最小的光亮度。
     * @since 12
     */
    float minLuminance;
} OH_NativeBuffer_Smpte2086;

/**
 * @brief 表示CTA-861.3静态元数据。
 *
 * @since 12
 */
typedef struct OH_NativeBuffer_Cta861 {
    /** @brief 最大内容亮度水平。*/
    float maxContentLightLevel;
    /** @brief 最大的帧平均亮度水平。*/
    float maxFrameAverageLightLevel;
} OH_NativeBuffer_Cta861;

/**
 * @brief 表示HDR静态元数据。
 *
 * @since 12
 */
typedef struct OH_NativeBuffer_StaticMetadata {
    /** @brief smpte2086静态元数据。*/
    OH_NativeBuffer_Smpte2086 smpte2086;
    /** @brief CTA-861.3静态元数据。*/
    OH_NativeBuffer_Cta861 cta861;
} OH_NativeBuffer_StaticMetadata;

/**
 * @brief 屏幕坐标系下的矩形区域，由左上角坐标和宽高描述，单位为像素（px）。
 *
 * @since 26.1.0
 */
typedef struct OH_NativeBuffer_ScreenInfoRect {
    /**
     * @brief 矩形对象的X轴坐标，坐标原点为屏幕左上角，X轴向右为正。
     * @since 26.1.0
     */
    int32_t x;
    /**
     * @brief 矩形对象的Y轴坐标，坐标原点为屏幕左上角，Y轴向下为正。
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
} OH_NativeBuffer_ScreenInfoRect;

/**
 * @brief 表示OH_NativeBuffer的描述信息的键值，如HDR元数据，ROI元数据等。
 *
 * @since 12
 */
typedef enum OH_NativeBuffer_MetadataKey {
    /** @brief 元数据类型，其值见{@link OH_NativeBuffer_MetadataType}，size为OH_NativeBuffer_MetadataType大小。*/
    OH_HDR_METADATA_TYPE,
    /** @brief 静态元数据，其值见{@link OH_NativeBuffer_StaticMetadata}，size为OH_NativeBuffer_StaticMetadata大小。*/
    OH_HDR_STATIC_METADATA,
    /** @brief 动态元数据，其值见视频流中SEI的字节流，size的取值范围为1-3000。*/
    OH_HDR_DYNAMIC_METADATA,
    /**
     * @brief 感兴趣区域（ROI）元数据，用于配置视频编码的ROI特性，也包含从相机预览中获取相机系统识别的ROI信息。
     * 值类型为字符串，格式为"Top1,Left1-Bottom1,Right1[=Params1];Top2,Left2-Bottom2,Right2[=Params2];"。
     * 每个"Top,Left-Bottom,Right"代表一个ROI的坐标信息。
     * "[=Params]"是可选的。"[=Params]"的格式随版本变化：
     * - 在API版本26.0.0之前：仅支持单个代表量化参数偏移量的int32_t值（例如"=QpOffset"）。
     * - 从API版本26.0.0开始：额外支持并推荐使用键值对（Key-Value）格式。
     * 参数使用逗号分隔键值对（例如，"=dqp:-6,slb:1"）。支持的键包括：
     * - "dqp"：量化参数偏移量。
     * - "slb"：语义标签。该值必须与{@link OH_VideoMetadataRoiSemanticLabel}对应。
     *
     * 如果完全省略"=Params"，例如"Top1,Left1-Bottom1,Right1;Top2,Left2-Bottom2,Right2=dqp:-6;"，
     * 编码器对第一个ROI使用默认参数进行编码，对第二个ROI使用指定参数进行编码。
     * 请注意，可同时应用的ROI数量不得超过6个，且总面积不得超过图像面积的1/5，详情请参考ROI视频编码的
     * [参数要求说明](docroot://media/avcodec/video-encoding-ROI.md)。
     *
     * @note Starting with API version 26.0.0, it is recommended to use {@link OH_VideoMetadata_AppendRoiString} to
     * securely convert and append ROI configurations instead of manually concatenating strings.
     *
     * @since 22
     */
    OH_REGION_OF_INTEREST_METADATA
} OH_NativeBuffer_MetadataKey;

/**
 * @brief OH_NativeBuffer格式的枚举。
 *
 * 从API version 22开始，此枚举由native_buffer.h移动至此头文件。
 * API version 22之前，使用该枚举请引用native_buffer.h头文件；从API version 22开始，引用native_buffer.h或buffer_common.h均可正常使用该枚举。
 *
 * @since 10
 */
typedef enum OH_NativeBuffer_Format {
    /**
     * @brief CLUT8格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_CLUT8 = 0,
    /**
     * @brief CLUT1格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_CLUT1,
    /**
     * @brief CLUT4格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_CLUT4,
    /** @brief RGB565格式。*/
    NATIVEBUFFER_PIXEL_FMT_RGB_565 = 3,
    /** @brief RGBA5658格式。*/
    NATIVEBUFFER_PIXEL_FMT_RGBA_5658,
    /** @brief RGBX4444格式。*/
    NATIVEBUFFER_PIXEL_FMT_RGBX_4444,
    /** @brief RGBA4444格式。*/
    NATIVEBUFFER_PIXEL_FMT_RGBA_4444,
    /** @brief RGB444格式。*/
    NATIVEBUFFER_PIXEL_FMT_RGB_444,
    /** @brief RGBX5551格式。*/
    NATIVEBUFFER_PIXEL_FMT_RGBX_5551,
    /** @brief RGBA5551格式。*/
    NATIVEBUFFER_PIXEL_FMT_RGBA_5551,
    /** @brief RGB555格式。*/
    NATIVEBUFFER_PIXEL_FMT_RGB_555,
    /** @brief RGBX8888格式。*/
    NATIVEBUFFER_PIXEL_FMT_RGBX_8888,
    /** @brief RGBA8888格式。*/
    NATIVEBUFFER_PIXEL_FMT_RGBA_8888,
    /** @brief RGB888格式。*/
    NATIVEBUFFER_PIXEL_FMT_RGB_888,
    /** @brief BGR565格式。*/
    NATIVEBUFFER_PIXEL_FMT_BGR_565,
    /** @brief BGRX4444格式。*/
    NATIVEBUFFER_PIXEL_FMT_BGRX_4444,
    /** @brief BGRA4444格式。*/
    NATIVEBUFFER_PIXEL_FMT_BGRA_4444,
    /** @brief BGRX5551格式。*/
    NATIVEBUFFER_PIXEL_FMT_BGRX_5551,
    /** @brief BGRA5551格式。*/
    NATIVEBUFFER_PIXEL_FMT_BGRA_5551,
    /** @brief BGRX8888格式。*/
    NATIVEBUFFER_PIXEL_FMT_BGRX_8888,
    /** @brief BGRA8888格式。*/
    NATIVEBUFFER_PIXEL_FMT_BGRA_8888,
    /**
     * @brief YUV422 interleaved 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YUV_422_I,
    /**
     * @brief YCBCR422 semi-planar 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCBCR_422_SP,
    /**
     * @brief YCRCB422 semi-planar 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCRCB_422_SP,
    /**
     * @brief YCBCR420 semi-planar 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCBCR_420_SP,
    /**
     * @brief YCRCB420 semi-planar 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCRCB_420_SP,
    /**
     * @brief YCBCR422 planar 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCBCR_422_P,
    /**
     * @brief YCRCB422 planar 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCRCB_422_P,
    /**
     * @brief YCBCR420 planar 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCBCR_420_P,
    /**
     * @brief YCRCB420 planar 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCRCB_420_P,
    /**
     * @brief YUYV422 packed 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YUYV_422_PKG,
    /**
     * @brief UYVY422 packed 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_UYVY_422_PKG,
    /**
     * @brief YVYU422 packed 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YVYU_422_PKG,
    /**
     * @brief VYUY422 packed 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_VYUY_422_PKG,
    /**
     * @brief RGBA_1010102 packed 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_RGBA_1010102,
    /**
     * @brief YCBCR420 semi-planar 10bit packed 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCBCR_P010,
    /**
     * @brief YCRCB420 semi-planar 10bit packed 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCRCB_P010,
    /**
     * @brief Raw 10bit packed 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_RAW10,
    /**
     * @brief BLOB格式。
     * @since 15
     */
    NATIVEBUFFER_PIXEL_FMT_BLOB,
    /**
     * @brief RGBA16 float格式。
     * @since 15
     */
    NATIVEBUFFER_PIXEL_FMT_RGBA16_FLOAT,
    /**
     * @brief Y8格式。
     * @since 20
     */
    NATIVEBUFFER_PIXEL_FMT_Y8 = 40,
    /**
     * @brief Y16格式。
     * @since 20
     */
    NATIVEBUFFER_PIXEL_FMT_Y16 = 41,
    /**
     * @brief vender mask 格式。
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_VENDER_MASK = 0X7FFF0000,
    /** @brief 无效格式。*/
    NATIVEBUFFER_PIXEL_FMT_BUTT = 0X7FFFFFFF
} OH_NativeBuffer_Format;

/**
 * @brief OH_NativeBuffer转换类型的枚举。
 *
 * 从API version 22开始，此枚举由native_buffer.h移动至此头文件。
 * API version 22之前，使用该枚举请引用native_buffer.h头文件；从API version 22开始，引用native_buffer.h或buffer_common.h均可正常使用该枚举。
 *
 * @since 12
 */
typedef enum OH_NativeBuffer_TransformType {
    /** @brief 不旋转。*/
    NATIVEBUFFER_ROTATE_NONE = 0,
    /** @brief 旋转90度。*/
    NATIVEBUFFER_ROTATE_90,
    /** @brief 旋转180度。*/
    NATIVEBUFFER_ROTATE_180,
    /** @brief 旋转270度。*/
    NATIVEBUFFER_ROTATE_270,
    /** @brief 水平翻转。*/
    NATIVEBUFFER_FLIP_H,
    /** @brief 垂直翻转。*/
    NATIVEBUFFER_FLIP_V,
    /** @brief 水平翻转并旋转90度。*/
    NATIVEBUFFER_FLIP_H_ROT90,
    /** @brief 垂直翻转并旋转90度。*/
    NATIVEBUFFER_FLIP_V_ROT90,
    /** @brief 水平翻转并旋转180度。*/
    NATIVEBUFFER_FLIP_H_ROT180,
    /** @brief 垂直翻转并旋转180度。*/
    NATIVEBUFFER_FLIP_V_ROT180,
    /** @brief 水平翻转并旋转270度。*/
    NATIVEBUFFER_FLIP_H_ROT270,
    /** @brief 垂直翻转并旋转270度。*/
    NATIVEBUFFER_FLIP_V_ROT270
} OH_NativeBuffer_TransformType;

/**
 * @brief 视频维度类型枚举。
 *
 * @since 26.0.0
 */
typedef enum OH_NativeBuffer_VideoDimensionType {
    /** @brief 二维视频。*/
    OH_VIDEO_DIM_TYPE_2D = 0,
    /** @brief 三维视频，格式：左右排列。*/
    OH_VIDEO_DIM_TYPE_3D_SBS,
    /** @brief 三维视频，格式：上下排列。*/
    OH_VIDEO_DIM_TYPE_3D_TAB,
    /** @brief 无效视频维度类型。*/
    OH_VIDEO_DIM_TYPE_BUTT
} OH_NativeBuffer_VideoDimensionType;

/**
 * @brief NativeBuffer的3D元数据属性枚举。
 *
 * @since 26.0.0
 */
typedef enum OH_NativeBuffer_3D_MetadataKey {
    /** @brief NativeBuffer视频维度类型，具体取值范围可见OH_NativeBuffer_VideoDimensionType。*/
    OH_VIDEO_DIM_TYPE
} OH_NativeBuffer_3D_MetadataKey;
#ifdef __cplusplus
}
#endif

/** @} */
#endif
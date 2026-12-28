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
 * @brief Provides the NativeBuffer function. Through the interfaces provided by the, you can apply for, use, query
 * attributes, and release shared memory.
 *
 * @since 12
 */

/**
 * @file buffer_common.h 
 *
 * @brief Provides common type definitions for the NativeBuffer module, including enumeration definitions such as color
 * space, metadata type, pixel format, and conversion type. The definitions are used for buffer configuration and
 * management in graphics processing. Support for multiple color space standards(such as BT601, BT709, BT2020, and P3)
 * and pixel formats(such as RGB, YUV, and RGBA) are applicable to graphics scenarios that require flexible
 * configuration of buffer attributes, such as video encoding and decoding, image processing, and camera preview,
 * helping developers implement compatible conversion and efficient processing between different formats.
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
 * @brief Provides the OH_NativeBuffer structure declaration. In API version 26.1.0 and later versions, this structure
 * is moved from native_buffer.h to this header file. If the API version is earlier than 26.1.0, reference the
 * native_buffer.h header file when using this structure. In API version 26.1.0 and later versions, this structure can
 * be used when native_buffer.h or buffer_common.h is referenced.
 *
 * @since 9
 */
struct OH_NativeBuffer;

/**
 * @brief Provides the OH_NativeBuffer structure declaration. In API version 26.1.0 and later versions, this structure
 * is moved from native_buffer.h to this header file. If the API version is earlier than 26.1.0, reference the
 * native_buffer.h header file when using this structure. In API version 26.1.0 and later versions, this structure can
 * be used when native_buffer.h or buffer_common.h is referenced.
 *
 * @since 9
 */
typedef struct OH_NativeBuffer OH_NativeBuffer;

/**
 * @brief Provides access to NativeWindow. In API version 26.1.0 and later versions, this structure is moved from
 * external_window.h to this header file. If the API version is earlier than 26.1.0, reference the external_window.h
 * header file when using this structure. In API 26.1.0 and later versions, this structure can be used when
 * external_window.h or buffer_common.h is referenced.
 *
 * @since 8
 */
struct NativeWindow;

/**
 * @brief Provides access to OHNativeWindow. In API version 26.1.0 and later versions, this structure is moved from
 * external_window.h to this header file. If the API version is earlier than 26.1.0, reference the external_window.h
 * header file when using this structure. In API 26.1.0 and later versions, external_window.h or buffer_common.h can be
 * used.
 *
 * @since 8
 */
typedef struct NativeWindow OHNativeWindow;

/**
 * @brief Provides access to the NativeWindowBuffer. In API version 26.1.0 and later versions, this structure is moved
 * from external_window.h to this header file. If the API version is earlier than 26.1.0, reference the
 * external_window.h header file when using this structure. In API 26.1.0 and later versions, this structure can be used
 * when external_window.h or buffer_common.h is referenced.
 *
 * @since 8
 */
struct NativeWindowBuffer;

/**
 * @brief Provides access to the OHNativeWindowBuffer. In API version 26.1.0 and later versions, this structure is moved
 * from external_window.h to this header file. If the API version is earlier than 26.1.0, reference the
 * external_window.h header file when using this structure. In API 26.1.0 and later versions, external_window.h or
 * buffer_common.h can be used.
 *
 * @since 8
 */
typedef struct NativeWindowBuffer OHNativeWindowBuffer;

/**
 * @brief Color space of OH_NativeBuffer. Starting with API version 12, this enumeration was moved from native_buffer.h
 * to this header file. Before API version 12, reference the native_buffer.h header file to use this enumeration.
 * Starting with API version 12, reference to native_buffer.h or buffer_common.h can use this enumeration normally.
 * @since 11
 */
typedef enum OH_NativeBuffer_ColorSpace {
    /**
     * @brief 
No color space.
     */
    OH_COLORSPACE_NONE,
    /**
     * @brief 
The color gamut range is BT601_P, the transfer function is BT709, the conversion matrix is BT601_P, and the data
     * range is Range_FULL.
     */
    OH_COLORSPACE_BT601_EBU_FULL,
    /**
     * @brief The color gamut range is BT601_N, the transfer function is BT709, the conversion matrix is BT601_N, and the
     * data range is Range_FULL.
     */
    OH_COLORSPACE_BT601_SMPTE_C_FULL,
    /**
     * @brief 
The color gamut range is BT709, the transfer function is BT709, the conversion matrix is BT709, and the data range is
     * Range_FULL.
     */
    OH_COLORSPACE_BT709_FULL,
    /**
     * @brief 
The color gamut range is BT2020, the transfer function is HLG, the conversion matrix is BT2020, and the data range is
     * Range_FULL.
     */
    OH_COLORSPACE_BT2020_HLG_FULL,
    /**
     * @brief The color gamut range is BT2020, the transfer function is PQ, the conversion matrix is BT2020, and the data
     * range is Range_FULL.
     */
    OH_COLORSPACE_BT2020_PQ_FULL,
    /**
     * @brief The color gamut range is BT601_P, the transfer function is BT709, the conversion matrix is BT601_P, and the
     * data range is Range_LIMITED.
     */
    OH_COLORSPACE_BT601_EBU_LIMIT,
    /**
     * @brief The color gamut range is BT601_N, the transfer function is BT709, the conversion matrix is BT601_N, and the
     * data range is Range_LIMITED.
     */
    OH_COLORSPACE_BT601_SMPTE_C_LIMIT,
    /**
     * @brief The color gamut range is BT709, the transfer function is BT709, the conversion matrix is BT709, and the data
     * range is Range_LIMITED.
     */
    OH_COLORSPACE_BT709_LIMIT,
    /**
     * @brief The color gamut range is BT2020, the transfer function is HLG, the conversion matrix is BT2020, and the data
     * range is Range_LIMITED.
     */
    OH_COLORSPACE_BT2020_HLG_LIMIT,
    /**
     * @brief The color gamut range is BT2020, the transfer function is PQ, the conversion matrix is BT2020, and the data
     * range is Range_LIMITED.
     */
    OH_COLORSPACE_BT2020_PQ_LIMIT,
    /**
     * @brief The color gamut range is SRGB, the transfer function is SRGB, the conversion matrix is BT601_N, and the data
     * range is Range_FULL.
     */
    OH_COLORSPACE_SRGB_FULL,
    /**
     * @brief The color gamut range is P3_D65, the transfer function is SRGB, the conversion matrix is P3, and the data
     * range is Range_FULL.
     */
    OH_COLORSPACE_P3_FULL,
    /**
     * @brief The color gamut range is P3_D65, the transfer function is HLG, the conversion matrix is P3, and the data
     * range is Range_FULL.
     */
    OH_COLORSPACE_P3_HLG_FULL,
    /**
     * @brief The color gamut range is P3_D65, the transfer function is PQ, the conversion matrix is P3, and the data
     * range is Range_FULL.
     */
    OH_COLORSPACE_P3_PQ_FULL,
    /**
     * @brief The color gamut range is ADObergB, the transfer function is ADObergB, the conversion matrix is ADObergB,
     * and the data range is Range_FULL.
     */
    OH_COLORSPACE_ADOBERGB_FULL,
    /**
     * @brief 
The color gamut range is SRGB, the transfer function is SRGB, the conversion matrix is BT601_N, and the data
     * range is Range_LIMITED.
     */
    OH_COLORSPACE_SRGB_LIMIT,
    /**
     * @brief The color gamut range is P3_D65, the transfer function is SRGB, the conversion matrix is P3, and the data
     * range is Range_LIMITED.
     */
    OH_COLORSPACE_P3_LIMIT,
    /**
     * @brief 
The color gamut range is P3_D65, the transfer function is HLG, the conversion matrix is P3, and the data range is
     * Range_LIMITED.
     */
    OH_COLORSPACE_P3_HLG_LIMIT,
    /**
     * @brief The color gamut range is P3_D65, the transfer function is PQ, the conversion matrix is P3, and the data
     * range is Range_LIMITED.
     */
    OH_COLORSPACE_P3_PQ_LIMIT,
    /**
     * @brief 
The color gamut range is ADObergB, the transfer function is ADObergB, the conversion matrix is ADObergB, and the
     * data range is Range_LIMITED.
     */
    OH_COLORSPACE_ADOBERGB_LIMIT,
    /**
     * @brief The color gamut range is SRGB, and the transfer function is LINEAR.
     */
    OH_COLORSPACE_LINEAR_SRGB,
    /**
     * @brief Equivalent to OH_COLORSPACE_LINEAR_SRGB.
     */
    OH_COLORSPACE_LINEAR_BT709,
    /**
     * @brief The color gamut range is P3_D65, and the transfer function is LINEAR.
     */
    OH_COLORSPACE_LINEAR_P3,
    /**
     * @brief 
The color gamut range is BT2020, and the transfer function is LINEAR.
     */
    OH_COLORSPACE_LINEAR_BT2020,
    /**
     * @brief Equivalent to OH_COLORSPACE_SRGB_FULL.
     */
    OH_COLORSPACE_DISPLAY_SRGB,
    /**
     * @brief Equivalent to OH_COLORSPACE_P3_FULL.
     */
    OH_COLORSPACE_DISPLAY_P3_SRGB,
    /**
     * @brief Equivalent to OH_COLORSPACE_P3_HLG_FULL.
     */
    OH_COLORSPACE_DISPLAY_P3_HLG,
    /**
     * @brief 
Equivalent to OH_COLORSPACE_P3_PQ_FULL.
     */
    OH_COLORSPACE_DISPLAY_P3_PQ,
    /**
     * @brief 
The color gamut range is BT2020, the transfer function is SRGB, the conversion matrix is BT2020, and the data
     * range is Range_FULL.
     */
    OH_COLORSPACE_DISPLAY_BT2020_SRGB,
    /**
     * @brief Equivalent to OH_COLORSPACE_BT2020_HLG_FULL.
     */
    OH_COLORSPACE_DISPLAY_BT2020_HLG,
    /**
     * @brief Equivalent to OH_COLORSPACE_BT2020_PQ_FULL.
     */
    OH_COLORSPACE_DISPLAY_BT2020_PQ,
    /**
     * @brief The color gamut range is BT2020, the transfer function is PRIV_LOG, the conversion matrix is BT2020, and
     * the data range is Range_FULL.
     * @since 26.0.0
     */
    OH_COLORSPACE_BT2020_LOG_FULL,
    /**
     * @brief 
The color gamut range is BT2020, the transfer function is PRIV_LOG, the conversion matrix is BT2020, and the data
     * range is Range_LIMITED.
     * @since 26.0.0
     */
    OH_COLORSPACE_BT2020_LOG_LIMIT
} OH_NativeBuffer_ColorSpace;

/**
 * @brief 
Image standard of OH_NativeBuffer.
 *
 * @since 12
 */
typedef enum OH_NativeBuffer_MetadataType {
    /**
     * @brief Video HLG.
     */
    OH_VIDEO_HDR_HLG,
    /**
     * @brief Video HDR10.
     */
    OH_VIDEO_HDR_HDR10,
    /**
     * @brief Video HDR VIVID.
     */
    OH_VIDEO_HDR_VIVID,
    /**
     * @brief 
Picture HDR VIVID DUAL.
     * @since 22
     */
    OH_IMAGE_HDR_VIVID_DUAL,
    /**
     * @brief 
Picture HDR VIVID SINGLE.
     * @since 22
     */
    OH_IMAGE_HDR_VIVID_SINGLE,
    /**
     * @brief 
Picture HDR ISO DUAL.
     * @since 23
     */
    OH_IMAGE_HDR_ISO_DUAL,
    /**
     * @brief 
Image HDR ISO SINGLE.
     * @since 23
     */
    OH_IMAGE_HDR_ISO_SINGLE,
    /**
     * @brief No metadata.
     * @since 13
     */
    OH_VIDEO_NONE = -1
} OH_NativeBuffer_MetadataType;

/**
 * @brief Represents the X and Y coordinates of the primary color.
 *
 * @since 12
 */
typedef struct OH_NativeBuffer_ColorXY {
    /**
     * @brief X coordinate of the primary color.
     * @since 12
     */
    float x;
    /**
     * @brief Y coordinate of the primary color.
     * @since 12
     */
    float y;
} OH_NativeBuffer_ColorXY;

/**
 * @brief 
Indicates SMPTE 2086 static metadata.
 *
 * @since 12
 */
typedef struct OH_NativeBuffer_Smpte2086 {
    /**
     * @brief Red base color.
     * @since 12
     */
    OH_NativeBuffer_ColorXY displayPrimaryRed;
    /**
     * @brief Green base color.
     * @since 12
     */
    OH_NativeBuffer_ColorXY displayPrimaryGreen;
    /**
     * @brief Blue base color.
     * @since 12
     */
    OH_NativeBuffer_ColorXY displayPrimaryBlue;
    /**
     * @brief White dots.
     * @since 12
     */
    OH_NativeBuffer_ColorXY whitePoint;
    /**
     * @brief Maximum brightness.
     * @since 12
     */
    float maxLuminance;
    /**
     * @brief Minimal brightness.
     * @since 12
     */
    float minLuminance;
} OH_NativeBuffer_Smpte2086;

/**
 * @brief Represents CTA-861.3 static metadata.
 *
 * @since 12
 */
typedef struct OH_NativeBuffer_Cta861 {
    /** @brief Maximum content brightness level.*/
    float maxContentLightLevel;
    /** @brief Maximum frame average luminance level.*/
    float maxFrameAverageLightLevel;
} OH_NativeBuffer_Cta861;

/**
 * @brief HDR static metadata.
 *
 * @since 12
 */
typedef struct OH_NativeBuffer_StaticMetadata {
    /** @brief smpte2086 static metadata.*/
    OH_NativeBuffer_Smpte2086 smpte2086;
    /** @brief CTA-861.3 Static Metadata.*/
    OH_NativeBuffer_Cta861 cta861;
} OH_NativeBuffer_StaticMetadata;

/**
 * @brief Rectangular area in the screen coordinate system, which is described by the coordinate of the upper left
 * corner and the width and height. The unit is pixel(px).
 *
 * @since 26.1.0
 */
typedef struct OH_NativeBuffer_ScreenInfoRect {
    /**
     * @brief X-axis coordinate of a rectangular object. The coordinate origin is the upper left corner of the screen,
     * and the X-axis right is positive.
     * @since 26.1.0
     */
    int32_t x;
    /**
     * @brief Y-axis coordinate of a rectangular object. The coordinate origin is the upper left corner of the screen,
     * and the Y-axis downward is positive.
     * @since 26.1.0
     */
    int32_t y;
    /**
     * @brief The width of the rectangular object.
     * @since 26.1.0
     */
    int32_t w;
    /**
     * @brief Height of the rectangular object.
     * @since 26.1.0
     */
    int32_t h;
} OH_NativeBuffer_ScreenInfoRect;

/**
 * @brief Key value of the OH_NativeBuffer description, such as HDR metadata and ROI metadata.
 *
 * @since 12
 */
typedef enum OH_NativeBuffer_MetadataKey {
    /** @brief Metadata type. For details about the value, see {@link OH_NativeBuffer_MetadataType}. The size is the
     * size of OH_NativeBuffer_MetadataType.*/
    OH_HDR_METADATA_TYPE,
    /** @brief Static metadata. For details about the value, see {@link OH_NativeBuffer_StaticMetadata}. The size is
     * the size of OH_NativeBuffer_StaticMetadata.*/
    OH_HDR_STATIC_METADATA,
    /** @brief Dynamic metadata. For details about the value, see the SEI byte stream in the video stream. The value
     * of size ranges from 1 to 3000.*/
    OH_HDR_DYNAMIC_METADATA,
    /**
     * @brief Region of interest(ROI) metadata, which is used to configure the ROI features of video encoding and also
     * includes the ROI information identified by the camera system obtained from the camera preview. The value is a
     * character string in the format of "Top1,Left1-Bottom1,Right1[=Params1];Top2,Left2-Bottom2,Right2[=Params2];".
     * Each "Top,Left-Bottom,Right" represents the coordinate information of an ROI. "[=Params]" is optional. The format
     * of "[=Params]" varies with release: - Prior to API version 26.0.0: Only a single int32_t value representing the
     * offset of the quantization parameter(e.g., "=QpOffset") is supported. - Starting from API version 26.0.0: The
     * key-value format is additionally supported and recommended. Use commas to separate key-value pairs for arguments(
     * for example, "=dqp:-6,slb:1"). Supported keys include: - "dqp": Quantization parameter offset. - "slb": semantic
     * label. The value must correspond to {@link OH_VideoMetadataRoiSemanticLabel}. If "=Params" is omitted completely,
     * for example, "Top1,Left1-Bottom1,Right1;Top2,Left2-Bottom2,Right2=dqp:-6;", the encoder encodes the first ROI
     * using the default parameters and encodes the second ROI using the specified parameters. Note that the number of
     * ROIs that can be applied at the same time cannot exceed six, and the total area cannot exceed one fifth of the
     * image area. For details, see(docroot://media/avcodec/video-encoding-ROI.md).
     *
     * @note Starting with API version 26.0.0, it is recommended to use {@link OH_VideoMetadata_AppendRoiString} to
     * securely convert and append ROI configurations instead of manually concatenating strings.
     *
     * @since 22
     */
    OH_REGION_OF_INTEREST_METADATA
} OH_NativeBuffer_MetadataKey;

/**
 * @brief Enumeration in OH_NativeBuffer format. Starting from API version 22, this enumeration is moved from
 * native_buffer.h to this header file. Before API version 22, reference the native_buffer.h header file to use this
 * enumeration. Since API version 22, this enumeration can be used when native_buffer.h or buffer_common.h is
 * referenced.
 *
 * @since 10
 */
typedef enum OH_NativeBuffer_Format {
    /**
     * @brief CLUT8 format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_CLUT8 = 0,
    /**
     * @brief CLUT1 format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_CLUT1,
    /**
     * @brief CLUT4 format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_CLUT4,
    /** @brief RGB565 format.*/
    NATIVEBUFFER_PIXEL_FMT_RGB_565 = 3,
    /** @brief RGBA5658 format.*/
    NATIVEBUFFER_PIXEL_FMT_RGBA_5658,
    /** @brief RGBX4444 format.*/
    NATIVEBUFFER_PIXEL_FMT_RGBX_4444,
    /** @brief RGBA4444 format.*/
    NATIVEBUFFER_PIXEL_FMT_RGBA_4444,
    /** @brief RGB444 format.*/
    NATIVEBUFFER_PIXEL_FMT_RGB_444,
    /** @brief RGBX5551 format.*/
    NATIVEBUFFER_PIXEL_FMT_RGBX_5551,
    /** @brief RGBA5551 format.*/
    NATIVEBUFFER_PIXEL_FMT_RGBA_5551,
    /** @brief RGB555 format.*/
    NATIVEBUFFER_PIXEL_FMT_RGB_555,
    /** @brief RGBX8888 format.*/
    NATIVEBUFFER_PIXEL_FMT_RGBX_8888,
    /** @brief RGBA8888 format.*/
    NATIVEBUFFER_PIXEL_FMT_RGBA_8888,
    /** @brief RGB888 format.*/
    NATIVEBUFFER_PIXEL_FMT_RGB_888,
    /** @brief BGR565 format.*/
    NATIVEBUFFER_PIXEL_FMT_BGR_565,
    /** @brief BGRX4444 format.*/
    NATIVEBUFFER_PIXEL_FMT_BGRX_4444,
    /** @brief BGRA4444 format.*/
    NATIVEBUFFER_PIXEL_FMT_BGRA_4444,
    /** @brief BGRX5551 format.*/
    NATIVEBUFFER_PIXEL_FMT_BGRX_5551,
    /** @brief BGRA5551 format.*/
    NATIVEBUFFER_PIXEL_FMT_BGRA_5551,
    /** @brief BGRX8888 format.*/
    NATIVEBUFFER_PIXEL_FMT_BGRX_8888,
    /** @brief BGRA8888 format.*/
    NATIVEBUFFER_PIXEL_FMT_BGRA_8888,
    /**
     * @brief YUV422 interleaved format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YUV_422_I,
    /**
     * @brief YCBCR422 semi-planar format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCBCR_422_SP,
    /**
     * @brief 
YCRCB422 semi-planar format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCRCB_422_SP,
    /**
     * @brief 
YCBCR420 semi-planar format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCBCR_420_SP,
    /**
     * @brief YCRCB420 semi-planar format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCRCB_420_SP,
    /**
     * @brief YCBCR422 planar format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCBCR_422_P,
    /**
     * @brief YCRCB422 planar format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCRCB_422_P,
    /**
     * @brief YCBCR420 planar format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCBCR_420_P,
    /**
     * @brief YCRCB420 planar format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCRCB_420_P,
    /**
     * @brief YUYV422 packed format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YUYV_422_PKG,
    /**
     * @brief UYVY422 packed format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_UYVY_422_PKG,
    /**
     * @brief YVYO422 packed format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YVYU_422_PKG,
    /**
     * @brief Indicates the VYOY422 packed format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_VYUY_422_PKG,
    /**
     * @brief RGBA_1010102 packed format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_RGBA_1010102,
    /**
     * @brief YCBCR420 semi-planar 10-bit packed format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCBCR_P010,
    /**
     * @brief YCRCB420 semi-planar 10-bit packed format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_YCRCB_P010,
    /**
     * @brief Raw 10-bit packed format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_RAW10,
    /**
     * @brief RGBA16 float format.
     * @since 15
     */
    NATIVEBUFFER_PIXEL_FMT_RGBA16_FLOAT,
    /**
     * @brief 
BLOB format.
     * @since 15
     */
    NATIVEBUFFER_PIXEL_FMT_BLOB,
    /**
     * @brief Y8 format.
     * @since 20
     */
    NATIVEBUFFER_PIXEL_FMT_Y8 = 40,
    /**
     * @brief Y16 format.
     * @since 20
     */
    NATIVEBUFFER_PIXEL_FMT_Y16 = 41,
    /**
     * @brief vender mask format.
     * @since 12
     */
    NATIVEBUFFER_PIXEL_FMT_VENDER_MASK = 0X7FFF0000,
    /** @brief Invalid format.*/
    NATIVEBUFFER_PIXEL_FMT_BUTT = 0X7FFFFFFF
} OH_NativeBuffer_Format;

/**
 * @brief Enumeration of the OH_NativeBuffer conversion type. Starting from API version 22, this enumeration is moved
 * from native_buffer.h to this header file. Before API version 22, reference the native_buffer.h header file to use
 * this enumeration. Since API version 22, this enumeration can be used when native_buffer.h or buffer_common.h is
 * referenced.
 *
 * @since 12
 */
typedef enum OH_NativeBuffer_TransformType {
    /** @brief Doesn't spin.*/
    NATIVEBUFFER_ROTATE_NONE = 0,
    /** @brief Rotate 90 degrees.*/
    NATIVEBUFFER_ROTATE_90,
    /** @brief Rotate 180 degrees.*/
    NATIVEBUFFER_ROTATE_180,
    /** @brief Rotate 270 degrees.*/
    NATIVEBUFFER_ROTATE_270,
    /** @brief Flip horizontally.*/
    NATIVEBUFFER_FLIP_H,
    /** @brief Flip vertically.*/
    NATIVEBUFFER_FLIP_V,
    /** @brief Flip horizontally and rotate 90 degrees.*/
    NATIVEBUFFER_FLIP_H_ROT90,
    /** @brief Flip vertically and rotate 90 degrees.*/
    NATIVEBUFFER_FLIP_V_ROT90,
    /** @brief Flip horizontally and rotate 180 degrees.*/
    NATIVEBUFFER_FLIP_H_ROT180,
    /** @brief Flip vertically and rotate 180 degrees.*/
    NATIVEBUFFER_FLIP_V_ROT180,
    /** @brief Flip horizontally and rotate 270 degrees.*/
    NATIVEBUFFER_FLIP_H_ROT270,
    /** @brief Flip vertically and rotate 270 degrees.*/
    NATIVEBUFFER_FLIP_V_ROT270
} OH_NativeBuffer_TransformType;

/**
 * @brief Video dimension type enumeration.
 *
 * @since 26.0.0
 */
typedef enum OH_NativeBuffer_VideoDimensionType {
    /** @brief Two-dimensional video.*/
    OH_VIDEO_DIM_TYPE_2D = 0,
    /** @brief Three-dimensional video, format: left and right.*/
    OH_VIDEO_DIM_TYPE_3D_SBS,
    /** @brief Three-dimensional video, format: up and down.*/
    OH_VIDEO_DIM_TYPE_3D_TAB,
    /** @brief Invalid video dimension type.*/
    OH_VIDEO_DIM_TYPE_BUTT
} OH_NativeBuffer_VideoDimensionType;

/**
 * @brief 3D metadata attribute enumeration of the NativeBuffer.
 *
 * @since 26.0.0
 */
typedef enum OH_NativeBuffer_3D_MetadataKey {
    /** @brief NativeBuffer video dimension type. For details about the value range, see
     * OH_NativeBuffer_VideoDimensionType.*/
    OH_VIDEO_DIM_TYPE
} OH_NativeBuffer_3D_MetadataKey;
#ifdef __cplusplus
}
#endif

/** @} */
#endif
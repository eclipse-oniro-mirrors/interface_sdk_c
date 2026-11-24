/*
 * Copyright (C) 2023 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
/**
 * @addtogroup Image_NativeModule
 * @{
 *
 * @brief Provides APIs for access to the image interface.
 *
 * @since 12
 */
/**
 * @file image_source_native.h
 *
 * @brief The file declares the APIs for image decoding.
 *
 * @library libimage_source.so
 * @kit ImageKit
 * @syscap SystemCapability.Multimedia.Image.ImageSource
 * @since 12
 */

#ifndef INTERFACES_KITS_NATIVE_INCLUDE_IMAGE_IMAGE_SOURCE_NATIVE_H_
#define INTERFACES_KITS_NATIVE_INCLUDE_IMAGE_IMAGE_SOURCE_NATIVE_H_
#include <stdbool.h>
#include "image_common.h"

#include "pixelmap_native.h"
#include "picture_native.h"
#include "rawfile/raw_file.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief The struct describes the image source, which is encapsulated at the native layer and is used to create image
 * data. The struct cannot be directly operated. Instead, functions must be called to create and release the struct and
 * operate the fields in the struct.
 * 
 * @since 12
 */
struct OH_ImageSourceNative;
typedef struct OH_ImageSourceNative OH_ImageSourceNative;

/**
 * @brief The OH_ImageSource_Info struct describes the image source information encapsulated at the native layer. The
 * struct cannot be directly operated. Instead, functions must be called to create and release the struct and operate
 * the fields in the struct.
 * 
 * @since 12
 */
struct OH_ImageSource_Info;
typedef struct OH_ImageSource_Info OH_ImageSource_Info;

/**
 * @brief The struct describes the decoding options for pictures. It is obtained by calling
 * {@link OH_DecodingOptionsForPicture_Create}.
 * 
 * @since 13
 */
struct OH_DecodingOptionsForPicture;

/**
 * @brief The struct describes the decoding options for pictures. It is obtained by calling
 * {@link OH_DecodingOptionsForPicture_Create}.
 *
 * @since 13
 */
typedef struct OH_DecodingOptionsForPicture OH_DecodingOptionsForPicture;

/**
 * @brief Enumerates the desired dynamic range for decoding.
 * 
 * @since 12
 */
typedef enum {
    /**
     * Dynamic range depends on the image.
     */
    IMAGE_DYNAMIC_RANGE_AUTO = 0,
    /**
     * Standard dynamic range.
     */
    IMAGE_DYNAMIC_RANGE_SDR = 1,
    /**
     * High dynamic range.
     */
    IMAGE_DYNAMIC_RANGE_HDR = 2,
} IMAGE_DYNAMIC_RANGE;

/**
 * @brief Enumerates purgeable modes used when decoding a PixelMap.
 *
 * @since 26.1.0
 */
typedef enum {
    /**
     * @brief Do not request purgeable memory. When the system debugging parameter
     *     persist.multimedia.image.purgeable.enabled is true, the framework instead attempts REBUILD association
     *     under the same association conditions.
     *
     * @since 26.1.0
     */
    IMAGE_PURGEABLE_MODE_NONE = 0,
    /**
     * @brief Request discard-and-rebuild memory. Association failure returns an ordinary PixelMap without failing
     *     decoding. Successful association supplies one initial pin reference to the caller.
     *     For association conditions and fallback behavior, see {@link OH_DecodingOptions_SetPurgeableMode}.
     *
     * @since 26.1.0
     */
    IMAGE_PURGEABLE_MODE_REBUILD = 1,
    /**
     * @brief Reserved for disk swap-in. Currently returns an ordinary PixelMap.
     * @since 26.1.0
     */
    IMAGE_PURGEABLE_MODE_SWAP = 2,
    /**
     * @brief Reserved for future extension. Currently returns an ordinary PixelMap.
     * @since 26.1.0
     */
    IMAGE_PURGEABLE_MODE_RESERVED = 3,
} IMAGE_PURGEABLE_MODE;

/**
 * @brief Enumerates the types of allocators used to allocate PixelMap memory.
 *
 * @since 15
 */
typedef enum {
    /**
     * The system determines which memory to use to create the PixelMap.
     */
    IMAGE_ALLOCATOR_TYPE_AUTO = 0,
    /**
     * Use DMA buffer to create the PixelMap.
     */
    IMAGE_ALLOCATOR_TYPE_DMA = 1,
    /**
     * Use share memory to create the PixelMap.
     */
    IMAGE_ALLOCATOR_TYPE_SHARE_MEMORY = 2,
} IMAGE_ALLOCATOR_TYPE;

/**
 * @brief Indicates the enumeration of SVG resource restriction levels.
 * Higher levels allow fewer resources to be used when parsing and rendering SVG images.
 * System resource limits are enforced regardless of the level specified.
 *
 * @systemapi
 * @since 26.0.1
 */
typedef enum {
    /**
     * Use the default SVG resource limit. This level does not disable SVG resource protection.
     *
     * @since 26.0.1
     */
    OH_IMAGESOURCE_SVG_RESOURCE_LIMIT_LEVEL_NONE = 0,
    /**
     * Use low-level restrictions to allow more SVG resource budgets to be used for complex SVG images.
     *
     * @since 26.0.1
     */
    OH_IMAGESOURCE_SVG_RESOURCE_LIMIT_LEVEL_LOW = 1,
    /**
     * Allows a moderate SVG resource budget with a medium-level limit,
     * which balances SVG compatibility and resource consumption for most SVG images.
     *
     * @since 26.0.1
     */
    OH_IMAGESOURCE_SVG_RESOURCE_LIMIT_LEVEL_MEDIUM = 2,
    /**
     * Allows a smaller SVG resource budget with a high level limit, which applies to simple SVG images,
     * such as icons and basic UI resources.
     *
     * @since 26.0.1
     */
    OH_IMAGESOURCE_SVG_RESOURCE_LIMIT_LEVEL_HIGH = 3,
} OH_ImageSource_SVGResourceLimitLevel;

/**
 * @brief Enumerates the cropping and scaling strategies when **desiredSize** and **desiredRegion** are both specified.
 *
 * If the **ImageCropAndScaleStrategy** parameter is not specified in {@link OH_DecodingOptions} and both
 * **desiredRegion** and **desiredSize** are set, the final decoding result may vary slightly due to differences in
 * decoding algorithms used for different image formats.
 *
 * For example, if the original image size is 200x200, and you specify **desiredSize:{width: 150, height: 150},
 * desiredRegion:{x: 0, y: 0, width: 100, height: 100}**, the expectation is to decode the top-left 1/4 region of the
 * original image and then scale the pixelMap size to 150x150.
 *
 * For JPEG and WebP images (as well as some DNG images that decode a JPEG preview within the file and therefore are
 * treated as JPEG format), the system first performs downsampling. For instance, it might downsample by 7/8 and then
 * crop the region based on a 175x175 image size. As a result, the final cropped region will be slightly larger than
 * the top-left 1/4 of the original image.
 *
 * For SVG images, which are vector-based and can be scaled without losing clarity, the system scales the image based
 * on the ratio of **desiredSize** to the original image size and then crops the region. This results in a decoded
 * region that may differ from the exact 1/4 region of the original image.
 *
 * To ensure consistent results when both **desiredRegion** and **desiredSize** are set, set the **ImageCropAndScaleStrategy**
 * parameter to **CROP_FIRST**.
 * 
 * @since 18
 */
typedef enum {
    /**
     * Scales and then crops the image.
     *
     * @since 18
     */
    IMAGE_CROP_AND_SCALE_STRATEGY_SCALE_FIRST = 1,

    /**
     * Crops and then scales the image.
     *
     * @since 18
     */
    IMAGE_CROP_AND_SCALE_STRATEGY_CROP_FIRST = 2,
} Image_CropAndScaleStrategy;

/**
 * @brief Creates the pointer to an OH_ImageSource_Info object.
 * 
 * @param info Double pointer to the OH_ImageSource_Info object created.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link IMAGE_BAD_PARAMETER} info is nullptr.</li>
 *         </ul>
 * @release image_source_native/OH_ImageSourceInfo_Release {info}
 * @since 12
 */
Image_ErrorCode OH_ImageSourceInfo_Create(OH_ImageSource_Info **info);

/**
 * @brief Obtains the image width.
 * 
 * @param info Pointer to an OH_ImageSource_Info object.
 * @param width Pointer to the image width, in px.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} info is nullptr, or width is nullptr.
 * @since 12
 */
Image_ErrorCode OH_ImageSourceInfo_GetWidth(OH_ImageSource_Info *info, uint32_t *width);

/**
 * @brief Obtains the image height.
 * 
 * @param info Pointer to an OH_ImageSource_Info object.
 * @param height Pointer to the image height, in px.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} info is nullptr, or height is nullptr.
 * @since 12
 */
Image_ErrorCode OH_ImageSourceInfo_GetHeight(OH_ImageSource_Info *info, uint32_t *height);

/**
 * @brief Obtains the dynamic range of an image.
 * 
 * @param info Pointer to an OH_ImageSource_Info object.
 * @param isHdr Pointer to a Boolean that specifies whether the HDR is used.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} info is nullptr, or isHdr is nullptr.
 * @since 12
 */
Image_ErrorCode OH_ImageSourceInfo_GetDynamicRange(OH_ImageSource_Info *info, bool *isHdr);

/**
 * @brief Obtains the MIME type of an image source.
 *
 * @param info Pointer to the OH_ImageSource_Info struct.
 * @param mimetype Pointer to the MIME type of the image source.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} info is nullptr, or mimeType is nullptr.
 * @since 20
 */
Image_ErrorCode OH_ImageSourceInfo_GetMimeType(OH_ImageSource_Info *info, Image_MimeType *mimetype);

/**
 * @brief Releases the pointer to an OH_ImageSource_Info object.
 * 
 * @param info Pointer to an OH_ImageSource_Info object.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} info is nullptr.
 * @since 12
 */
Image_ErrorCode OH_ImageSourceInfo_Release(OH_ImageSource_Info *info);

/**
 * @brief The OH_DecodingOptions struct describes the decoding options encapsulated at the native layer. The struct is
 * used to set decoding options and is passed in as an input parameter for creating a PixelMap. For details, see 
 * {@link OH_ImageSourceNative_CreatePixelmap}.
 * 
 * @since 12
 */
struct OH_DecodingOptions;
typedef struct OH_DecodingOptions OH_DecodingOptions;

/**
 * @brief Creates the pointer to an OH_DecodingOptions object.
 * 
 * @param  options Double pointer to the OH_DecodingOptions object created.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link IMAGE_BAD_PARAMETER} options is nullptr.</li>
 *         </ul>
 * @release image_source_native/OH_DecodingOptions_Release {options}
 * @since 12
 */
Image_ErrorCode OH_DecodingOptions_Create(OH_DecodingOptions **options);

/**
 * @brief Obtains the pixel format.
 * 
 * @param  options Pointer to an OH_DecodingOptions object.
 * @param pixelFormat Pointer to the pixel format. For details about the available options, see {@link PIXEL_FORMAT}.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr, or pixelFormat is nullptr.
 * @since 12
 */
Image_ErrorCode OH_DecodingOptions_GetPixelFormat(OH_DecodingOptions *options,
    int32_t *pixelFormat);

/**
 * @brief Sets the pixel format.
 * 
 * @param  options Pointer to an OH_DecodingOptions object.
 * @param pixelFormat Pixel format. For details about the available options, see {@link PIXEL_FORMAT}.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr.
 * @since 12
 */
Image_ErrorCode OH_DecodingOptions_SetPixelFormat(OH_DecodingOptions *options,
    int32_t pixelFormat);

/**
 * @brief Obtains the index of an image.
 * 
 * @param  options Pointer to an OH_DecodingOptions object.
 * @param index Pointer to the index of the image.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr, or index is nullptr.
 * @since 12
 */
Image_ErrorCode OH_DecodingOptions_GetIndex(OH_DecodingOptions *options, uint32_t *index);

/**
 * @brief Sets the index for an image.
 * 
 * @param  options Pointer to an OH_DecodingOptions object.
 * @param index Index of the image.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr.
 * @since 12
 */
Image_ErrorCode OH_DecodingOptions_SetIndex(OH_DecodingOptions *options, uint32_t index);

/**
 * @brief Obtains the rotation degree.
 * 
 * @param  options Pointer to an OH_DecodingOptions object.
 * @param rotate Pointer to the angle to rotate, in degrees.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr, or rotate is nullptr.
 * @since 12
 */
Image_ErrorCode OH_DecodingOptions_GetRotate(OH_DecodingOptions *options, float *rotate);

/**
 * @brief Sets the rotation angle.
 * 
 * @param  options Pointer to an OH_DecodingOptions object.
 * @param rotate Angle to rotate, in degrees.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr.
 * @since 12
 */
Image_ErrorCode OH_DecodingOptions_SetRotate(OH_DecodingOptions *options, float rotate);

/**
 * @brief Obtains the desired output size.
 * 
 * @param  options Pointer to an OH_DecodingOptions object.
 * @param desiredSize Pointer to the desired output size.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr, or desiredSize is nullptr.
 * @since 12
 */
Image_ErrorCode OH_DecodingOptions_GetDesiredSize(OH_DecodingOptions *options,
    Image_Size *desiredSize);

/**
 * @brief Sets the desired output size.
 * 
 * @param  options Pointer to an OH_DecodingOptions object.
 * @param desiredSize Pointer to the desired output size.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr, or desiredSize is nullptr.
 * @since 12
 */
Image_ErrorCode OH_DecodingOptions_SetDesiredSize(OH_DecodingOptions *options,
    Image_Size *desiredSize);

/**
 * @brief Obtains the region to decode.
 * Since the corresponding **SetDesiredRegion** function cannot meet the regional decoding requirements, starting from
 * API version 19, you are advised to use {@link OH_DecodingOptions_GetCropRegion} instead.
 * 
 * @param  options Pointer to an OH_DecodingOptions object.
 * @param desiredRegion Pointer to the region to decode.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr, or desiredRegion is nullptr.
 * @since 12
 */
Image_ErrorCode OH_DecodingOptions_GetDesiredRegion(OH_DecodingOptions *options,
    Image_Region *desiredRegion);

/**
 * @brief Sets the region to decode.
 * The actual decoding will process the entire original image, without any regional decoding effect. Starting from API
 * version 19, you are advised to use {@link OH_DecodingOptions_SetCropRegion} instead.
 * 
 * @param  options Pointer to an OH_DecodingOptions object.
 * @param desiredRegion Pointer to the region to decode.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options or desiredRegion is nullptr.
 * @since 12
 */
Image_ErrorCode OH_DecodingOptions_SetDesiredRegion(OH_DecodingOptions *options,
    Image_Region *desiredRegion);

/**
 * @brief Obtains the desired dynamic range configured during decoding.
 * 
 * @param options Pointer to an OH_DecodingOptions object.
 * @param desiredDynamicRange Pointer to the desired dynamic range. For details about the available options, see
 * {@link IMAGE_DYNAMIC_RANGE}.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr, or desiredDynamicRange is nullptr.
 * @since 12
 */
Image_ErrorCode OH_DecodingOptions_GetDesiredDynamicRange(OH_DecodingOptions *options,
    int32_t *desiredDynamicRange);

/**
 * @brief Sets the desired dynamic range during decoding.
 * 
 * @param options Pointer to an OH_DecodingOptions object.
 * @param desiredDynamicRange Desired dynamic range. For details about the available options, see
 * {@link IMAGE_DYNAMIC_RANGE}.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr.
 * @since 12
 */
Image_ErrorCode OH_DecodingOptions_SetDesiredDynamicRange(OH_DecodingOptions *options,
    int32_t desiredDynamicRange);

/**
 * @brief Obtains the cropping and scaling strategy used during decoding.
 * 
 * @param options Pointer to an OH_DecodingOptions object.
 * @param cropAndScaleStrategy Pointer to the cropping and scaling strategy that is executed when **desiredSize** and
 *     **desiredRegion** are both specified.
 * @return {@link IMAGE_SUCCESS}: The execution is successful. 
 *     <br>{@link IMAGE_BAD_PARAMETER}: options or cropAndScaleStrategy is a null pointer.
 * @since 18
 */
Image_ErrorCode OH_DecodingOptions_GetCropAndScaleStrategy(OH_DecodingOptions *options,
    int32_t *cropAndScaleStrategy);

/**
 * @brief Sets the cropping and scaling strategy used during decoding.
 * 
 * @param options Pointer to an OH_DecodingOptions object.
 * @param cropAndScaleStrategy Cropping and scaling strategy that is executed when **desiredSize** and **desiredRegion**
 * are both specified.
 * @return {@link IMAGE_SUCCESS} The execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is a null pointer or cropAndScaleStrategy is not in the range of Image_CropAndScaleStrategy.
 * @since 18
 */
Image_ErrorCode OH_DecodingOptions_SetCropAndScaleStrategy(OH_DecodingOptions *options,
    int32_t cropAndScaleStrategy);

/**
 * @brief Sets the desired color space for the decoding options.
 * 
 * @param options Pointer to the decoding options.
 * @param colorSpace Color space. For details, see {@link ColorSpaceName}.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if options is a null pointer or colorSpace is not supported.
 * @since 20
 */
Image_ErrorCode OH_DecodingOptions_SetDesiredColorSpace(OH_DecodingOptions *options, int32_t colorSpace);

/**
 * @brief Gets the requested purgeable mode stored in the decoding options.
 *
 * The default is {@link IMAGE_PURGEABLE_MODE_NONE}.
 * This value does not report whether a decoded PixelMap was associated.
 * Use {@link OH_PixelmapNative_IsPurgeable} to query the decoded PixelMap.
 *
 * @param options [in] Input pointer to valid, unreleased decoding options. Must not be NULL.
 *     This function does not take ownership of or release the options.
 * @param mode [out] Output pointer to a caller-provided writable IMAGE_PURGEABLE_MODE variable. Must not be NULL.
 *     Use the output only when IMAGE_SUCCESS is returned.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} on success.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} Invalid parameter.</li>
 *         </ul>
 * @since 26.1.0
 */
Image_ErrorCode OH_DecodingOptions_GetPurgeableMode(OH_DecodingOptions *options, IMAGE_PURGEABLE_MODE *mode);

/**
 * @brief Sets the purgeable mode requested for subsequent PixelMap decoding.
 *
 * This function only updates decoding options; it does not associate an existing PixelMap.
 * For {@link IMAGE_PURGEABLE_MODE_REBUILD}, the following association conditions apply.
 *
 * Association is attempted only when decoding creates a new PixelMap without requesting an existing PixelMap
 * as its output. PixelMaps decoded from an ImageSource created for incremental decoding are not associated,
 * even after all input data has been supplied. The decoded pixels must use shared memory or a DMA buffer.
 * This option does not change how the decoder selects the pixel memory type.
 *
 * The framework must be able to copy and retain the complete encoded input, such as the PNG or JPEG data
 * before decoding, in memory for rebuilding. The encoded input size in bytes must not exceed 50% of the pixel
 * buffer's actual allocation size; exactly 50% is allowed. This allocation is the memory allocated for pixels,
 * including alignment padding; it is not the size of the PixelMap object.
 *
 * Setting this option does not guarantee association. If these conditions are not met, purgeable support is
 * disabled, backup creation fails, or memory association fails, a successful decode still returns an ordinary
 * PixelMap. Use {@link OH_PixelmapNative_IsPurgeable} to check the actual result.
 * {@link IMAGE_SUCCESS} from this setter only means that the option was stored.
 * {@link IMAGE_PURGEABLE_MODE_SWAP} and {@link IMAGE_PURGEABLE_MODE_RESERVED} are accepted but return
 * ordinary PixelMaps.
 *
 * Successful association supplies one initial pin reference for the caller's first use; release it with one
 * Unpin call after that use. The built-in rebuilder retains the encoded input and decoding options, not later
 * pixel edits. To preserve later edits, disable purgeable memory before releasing the pin protecting that content.
 *
 * @param options [in] Input pointer to valid, unreleased decoding options. Must not be NULL.
 *     This function does not take ownership of or release the options.
 * @param mode [in] Input mode. Must be a value defined in {@link IMAGE_PURGEABLE_MODE}.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} on success.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} Invalid parameter.</li>
 *         </ul>
 * @since 26.1.0
 */
Image_ErrorCode OH_DecodingOptions_SetPurgeableMode(OH_DecodingOptions *options, IMAGE_PURGEABLE_MODE mode);

/**
 * @brief Obtains the color space set in the decoding options.
 * 
 * @param options Pointer to the decoding options.
 * @param colorSpace Pointer to the color space. For details, see {@link ColorSpaceName}.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if options or colorSpace is null pointer.
 * @since 20
 */
Image_ErrorCode OH_DecodingOptions_GetDesiredColorSpace(OH_DecodingOptions *options, int32_t *colorSpace);

/**
 * @brief Sets the cropping region in the decoding options.
 * 
 * @param options Pointer to the decoding options.
 * @param cropRegion Pointer to the cropping region.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if options or cropRegion is null pointer.
 * @since 19
 */
Image_ErrorCode OH_DecodingOptions_SetCropRegion(OH_DecodingOptions *options, Image_Region *cropRegion);

/**
 * @brief Obtains the cropping region in the decoding options.
 * 
 * @param options Pointer to the decoding options.
 * @param cropRegion Pointer to the cropping region.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if options or cropRegion is null pointer.
 * @since 19
 */
Image_ErrorCode OH_DecodingOptions_GetCropRegion(OH_DecodingOptions *options, Image_Region *cropRegion);

/**
 * @brief Releases the pointer to an OH_DecodingOptions object.
 * 
 * @param  options Pointer to an OH_DecodingOptions object.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} if options is a null pointer.
 * @since 12
 */
Image_ErrorCode OH_DecodingOptions_Release(OH_DecodingOptions *options);

/**
 * @brief Creates the pointer to an OH_ImageSourceNative object based on a URI.
 * 
 * @param uri Pointer to the URI of the image source. Only file URIs or Base64 URIs are accepted. Currently, only
 *     absolute paths are supported.
 * @param uriSize URI length.
 * @param res Double pointer to the OH_ImageSourceNative object created at the C++ local layer.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} if uri is a null pointer.
 * @since 12
 */
Image_ErrorCode OH_ImageSourceNative_CreateFromUri(char *uri, size_t uriSize, OH_ImageSourceNative **res);

/**
 * @brief Creates the pointer to an OH_ImageSourceNative object based on a file descriptor.
 * 
 * @param fd File descriptor.
 * @param res Double pointer to the OH_ImageSourceNative object created at the C++ local layer.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} if fd is invalid.
 * @since 12
 */
Image_ErrorCode OH_ImageSourceNative_CreateFromFd(int32_t fd, OH_ImageSourceNative **res);

/**
 * @brief Creates the pointer to an OH_ImageSourceNative object based on buffer data.
 * The buffer data must be undecoded. Do not pass the pixel buffer data such as RBGA and YUV. If you want to create a
 * PixelMap based on the pixel buffer data, call {@link OH_PixelmapNative_CreatePixelmap}.
 * 
 * @param data Pointer to the buffer data.
 * @param dataSize Size of the buffer.
 * @param res Double pointer to the OH_ImageSourceNative object created at the C++ local layer.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} if data is a null pointer or if dataSize is 0.
 * @since 12
 */
Image_ErrorCode OH_ImageSourceNative_CreateFromData(uint8_t *data, size_t dataSize, OH_ImageSourceNative **res);

/**
 * @brief Creates an image source from data buffer. The data buffer is directly accessed by the image source object,
 * and therefore the data buffer must remain accessible within the lifecycle of the image source object.
 * 
 * @param data Pointer to the data buffer.
 * @param datalength Size of the data buffer.
 * @param imageSource Double pointer to the image source.
 * @return {@link IMAGE_SUCCESS} if the execution is successful. 
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if data or imageSource is a null pointer or if datalength is 0.
 * @since 20
 */

Image_ErrorCode OH_ImageSourceNative_CreateFromDataWithUserBuffer(uint8_t *data, size_t datalength, OH_ImageSourceNative **imageSource);

/**
 * @brief Creates the pointer to an OH_ImageSourceNative object by using the raw file descriptor of an image resource
 * file.
 * 
 * @param rawFile Pointer to the file descriptor of the raw file.
 * @param res Double pointer to the OH_ImageSourceNative object created at the C++ local layer.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} if rawFile is a null pointer.
 * @since 12
 */
Image_ErrorCode OH_ImageSourceNative_CreateFromRawFile(RawFileDescriptor *rawFile, OH_ImageSourceNative **res);

/**
 * @brief Sets the SVG resource limit level for the image source.
 * This only takes effect for SVG format images. For non-SVG images, this function has no effect.
 * Must be called before {@link OH_ImageSourceNative_CreatePixelmap} to ensure the limit
 * takes effect on both DOM parsing and rendering stages.
 * @systemapi
 * @param source Indicates a pointer to the image source.
 * @param level Indicates the SVG resource limit level. For details, see {@link OH_ImageSource_SVGResourceLimitLevel}.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link OH_IMAGE_ERROR_NOT_SYSTEM_APPLICATION} if a non-system application calls this system API.</li>
 *         <li>{@link IMAGE_SOURCE_INVALID_PARAMETER} source is nullptr.</li>
 *         </ul>
 * @since 26.0.1
 */
Image_ErrorCode OH_ImageSourceNative_SetSvgResourceLimitLevel(OH_ImageSourceNative *source,
    OH_ImageSource_SVGResourceLimitLevel level);

/**
 * @brief Gets the SVG resource limit level of the image source.
 * @systemapi
 * @param source Indicates a pointer to the image source.
 * @param level Indicates the pointer to receive the SVG resource limit level.
 *     For details, see {@link OH_ImageSource_SVGResourceLimitLevel}.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link OH_IMAGE_ERROR_NOT_SYSTEM_APPLICATION} if a non-system application calls this system API.</li>
 *         <li>{@link IMAGE_SOURCE_INVALID_PARAMETER} source or level is nullptr.</li>
 *         </ul>
 * @since 26.0.1
 */
Image_ErrorCode OH_ImageSourceNative_GetSvgResourceLimitLevel(OH_ImageSourceNative *source,
    OH_ImageSource_SVGResourceLimitLevel *level);

/**
 * @brief Creates the pointer to an OH_PixelmapNative object based on decoding options.
 * 
 * @param source Pointer to an OH_ImageSourceNative object.
 * @param  options Pointer to the decoding options.
 * @param pixelmap Double pointer to the OH_PixelmapNative object created at the C++ local layer.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} source is nullptr.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_OPTIONS} unsupported options,
 *         e.g, cannot convert image into desired pixel format.
 * @since 12
 */
Image_ErrorCode OH_ImageSourceNative_CreatePixelmap(OH_ImageSourceNative *source, OH_DecodingOptions *options,
    OH_PixelmapNative **pixelmap);

/**
 * @brief Creates an OH_PixelmapNative object based on decoding options and memory type, where **allocatorType**
 * specifies the memory type of the PixelMap.
 * By default, the system selects an appropriate memory type based on the image type, image size, and platform
 * capability. When processing the returned PixelMap object, consider the impact of stride.
 * 
 * @param source Pointer to an OH_ImageSourceNative object.
 * @param options Pointer to the decoding options.
 * @param allocator Memory type used by the returned PixelMap.
 * @param pixelmap Double pointer to the OH_PixelmapNative object created at the C++ local layer.
 * @return Result code.
 * @since 15
 */
Image_ErrorCode OH_ImageSourceNative_CreatePixelmapUsingAllocator(OH_ImageSourceNative *source,
    OH_DecodingOptions *options, IMAGE_ALLOCATOR_TYPE allocator, OH_PixelmapNative **pixelmap);

/**
 * @brief Creates an array of OH_PixelmapNative objects based on decoding options.
 * This function decodes all frames at once. If the number of frames is high or the size of individual frames is large,
 * it can lead to significant memory usage. In these cases, you are advised to use the **Image** component for
 * displaying animations. The **Image** component decodes frames one by one, which uses less memory than this function.
 * 
 * @param source Pointer to an OH_ImageSourceNative object.
 * @param  options Pointer to the decoding options.
 * @param resVecPixMap Indicates a pointer array to the <b>Pixelmap</b> objects obtained at the C++ native layer.
 * It cannot be a null pointer.
 * @param size Size of the array. You can use {@link OH_ImageSourceNative_GetFrameCount} to obtain the size.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} source is nullptr, or options is nullptr, or resVecPixMap is nullptr.
 * @since 12
 */
Image_ErrorCode OH_ImageSourceNative_CreatePixelmapList(OH_ImageSourceNative *source, OH_DecodingOptions *options,
    OH_PixelmapNative *resVecPixMap[], size_t size);

/**
 * @brief Creates the pointer to an OH_PictureNative object based on decoding options.
 * 
 * @param source Pointer to an OH_ImageSourceNative object.
 * @param options Pointer to the decoding options.
 * @param picture Double pointer to the OH_PictureNative object created at the C++ local layer.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} source is nullptr, or picture is nullptr.
 *     <br>{@link IMAGE_DECODE_FAILED} decode failed.
 * @since 13
 */
Image_ErrorCode OH_ImageSourceNative_CreatePicture(OH_ImageSourceNative *source, OH_DecodingOptionsForPicture *options,
    OH_PictureNative **picture);

/**
 * @brief Creates the pointer to an OH_PictureNative object at the specified index.
 * 
 * @param source Pointer to an OH_ImageSourceNative object.
 * @param index Index of the image.
 * @param picture Double pointer to the OH_PictureNative object created at the C++ local layer.
 * @return {@link IMAGE_SUCCESS}: The execution is successful.
 *     <br>{@link IMAGE_BAD_SOURCE}: The data source is abnormal.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_MIMETYPE}: The image format is unsupported.
 *     <br>{@link IMAGE_SOURCE_TOO_LARGE}: The image is too large.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_OPTIONS}: The operation is not supported, for example, invalid index.
 *     <br>{@link IMAGE_DECODE_FAILED}: Decoding fails.
 * @since 20
 */
Image_ErrorCode OH_ImageSourceNative_CreatePictureAtIndex(OH_ImageSourceNative *source, uint32_t index,
    OH_PictureNative **picture);

/**
 * @brief Obtains the image delay time list.
 * 
 * @param source Pointer to an OH_ImageSourceNative object.
 * @param delayTimeList Pointer to the delay time list obtained. It cannot be a null pointer.
 * @param size Size of the delay time list. You can use {@link OH_ImageSourceNative_GetFrameCount} to obtain the size.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} source is nullptr, or delayTimeList is nullptr.
 * @since 12
 */
Image_ErrorCode OH_ImageSourceNative_GetDelayTimeList(OH_ImageSourceNative *source, int32_t *delayTimeList, size_t size);

/**
 * @brief Obtains the information about an image with a given index.
 * 
 * @param source Pointer to an OH_ImageSourceNative object.
 * @param index Index of an image. For a GIF image, the value range is [0, N-1], where N indicates the number of GIF
 *     frames. For an image with only one frame, you can pass in **0**.
 * @param info Pointer to the image information obtained, which is an OH_ImageSource_Info struct.
 * For details, see {@link OH_ImageSource_Info}.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} source is nullptr, or info is nullptr, or failed to get image info.
 * @since 12
 */
Image_ErrorCode OH_ImageSourceNative_GetImageInfo(OH_ImageSourceNative *source, int32_t index,
    OH_ImageSource_Info *info);

/**
 * @brief Obtains the value of an image property.
 * 
 * @param source Pointer to an OH_ImageSourceNative object.
 * @param key Pointer to the property key. For details, see {@link Image_String}. For details about the value range of **key**, see the definition of {@link OHOS_IMAGE_PROPERTY_XXX}
 *     . The memory must be released after the image source is used. For details, see {@link OH_ImageSourceNative_Release}.
 * @param value Pointer to the value obtained. You can pass in a null pointer with the size set to zero. In this case,
 *     the system will allocate memory, but you must release the memory after use.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} source is nullptr, or key is nullptr, or value is nullptr.
 *     <br>{@link IMAGE_ALLOC_FAILED} allocate memory failed.
 *     <br>{@link IMAGE_COPY_FAILED} copy memory failed.
 * @since 12
 */
Image_ErrorCode OH_ImageSourceNative_GetImageProperty(OH_ImageSourceNative *source, Image_String *key,
    Image_String *value);

/**
 * @brief Obtains the value of an image property from an <b>ImageSource</b> object. The output value.data is null-terminated. 
 *
 * @param source Pointer to ImageSource.
 * @param key Pointer to the property key.
 * @param value Pointer to the property value. Output Parameter.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if source, key or value is nullptr.
 * @since 19
 */
Image_ErrorCode OH_ImageSourceNative_GetImagePropertyWithNull(OH_ImageSourceNative *source, Image_String *key,
    Image_String *value);

/**
 * @brief Obtains the value of an image property. The output **value.data** is terminated with a string terminator.
 * 
 * @param source Pointer to an OH_ImageSourceNative object.
 * @param key Pointer to the property key.
 * @param value Pointer to the value obtained.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} source is nullptr, or key is nullptr, or value is nullptr,
 *         or failed to modify image property because of invalid parameters.
 * @since 12
 */
Image_ErrorCode OH_ImageSourceNative_ModifyImageProperty(OH_ImageSourceNative *source, Image_String *key,
    Image_String *value);

/**
 * @brief Obtains the number of image frames.
 * 
 * @param source Pointer to an OH_ImageSourceNative object.
 * @param frameCount Indicates a pointer to the number of frames obtained.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} source is nullptr, or frameCount is nullptr.
 * @since 12
 */
Image_ErrorCode OH_ImageSourceNative_GetFrameCount(OH_ImageSourceNative *source, uint32_t *frameCount);

/**
 * @brief Releases the pointer to an OH_ImageSourceNative object.
 * 
 * @param source Pointer to an OH_ImageSourceNative object.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} source is nullptr.
 * @since 12
 */
Image_ErrorCode OH_ImageSourceNative_Release(OH_ImageSourceNative *source);

/**
 * @brief Creates the pointer to an OH_DecodingOptionsForPicture object.
 * 
 * @param options Double pointer to the OH_DecodingOptionsForPicture object created.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr.
 * @since 13
 */
Image_ErrorCode OH_DecodingOptionsForPicture_Create(OH_DecodingOptionsForPicture **options);

/**
 * @brief Obtains desired auxiliary pictures in the decoding options (auxiliary pictures contained in **picture**
 * expected to be decoded.)
 * 
 * @param options Pointer to an OH_DecodingOptionsForPicture object.
 * @param desiredAuxiliaryPictures Double pointer to the desired auxiliary pictures.
 * @param length Length of the desired auxiliary pictures.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr, desiredAuxiliaryPictures is nullptr,
 *         or length is invalid.
 * @since 13
 */
Image_ErrorCode OH_DecodingOptionsForPicture_GetDesiredAuxiliaryPictures(OH_DecodingOptionsForPicture *options,
    Image_AuxiliaryPictureType **desiredAuxiliaryPictures, size_t *length);

/**
 * @brief Sets desired auxiliary pictures in the decoding options.
 * 
 * @param options Pointer to an OH_DecodingOptionsForPicture object.
 * @param desiredAuxiliaryPictures Pointer to the desired auxiliary pictures.
 * @param length Length of the desired auxiliary pictures.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr, desiredAuxiliaryPictures is nullptr,
 *         or length is invalid.
 * @since 13
 */
Image_ErrorCode OH_DecodingOptionsForPicture_SetDesiredAuxiliaryPictures(OH_DecodingOptionsForPicture *options,
    Image_AuxiliaryPictureType *desiredAuxiliaryPictures, size_t length);

/**
 * @brief Obtains the **needsDecodeDfxData** parameter in the decoding options.
 * @systemapi
 * @param options Pointer to an OH_DecodingOptionsForPicture object.
 * @param needsDecodeDfxData Whether to decode image DFX data. The values include **true** (yes) and **false** (no).
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link IMAGE_SOURCE_INVALID_PARAMETER} options or needsDecodeDfxData is nullptr.</li>
 *         </ul>
 * @since 26.0.0
 */
Image_ErrorCode OH_DecodingOptionsForPicture_GetNeedsDecodeDfxData(OH_DecodingOptionsForPicture *options,
    bool *needsDecodeDfxData);

/**
 * @brief Sets the **needsDecodeDfxData** parameter in the decoding options.
 * @systemapi
 * @param options Pointer to an OH_DecodingOptionsForPicture object.
 * @param needsDecodeDfxData Whether to decode image DFX data. The values include **true** (yes) and **false** (no).
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link IMAGE_SOURCE_INVALID_PARAMETER} options is nullptr.</li>
 *         </ul>
 * @since 26.0.0
 */
Image_ErrorCode OH_DecodingOptionsForPicture_SetNeedsDecodeDfxData(OH_DecodingOptionsForPicture *options,
    bool needsDecodeDfxData);

/**
 * @brief Gets the desiredSizeForMainPixelMap number for DecodingOptionsForPicture struct.
 * @systemapi
 * @param options The OH_DecodingOptionsForPicture pointer will be operated.
 * @param desiredSizeForMainPixelmap On output, the number of main pixelMap desiredSize.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link IMAGE_SOURCE_INVALID_PARAMETER} options is nullptr.</li>
 *         </ul>
 * @since 26.0.0
 */
Image_ErrorCode OH_DecodingOptionsForPicture_GetDesiredSizeForMainPixelmap(OH_DecodingOptionsForPicture *options,
    Image_Size *desiredSizeForMainPixelmap);

/**
 * @brief Sets the desiredSizeForMainPixelMap number for DecodingOptionsForPicture struct.
 * @systemapi
 * @param options The OH_DecodingOptionsForPicture pointer will be operated.
 * @param desiredSizeForMainPixelmap the number of main pixelMap desiredSize.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link IMAGE_SOURCE_INVALID_PARAMETER} options is nullptr.</li>
 *         </ul>
 * @since 26.0.0
 */
Image_ErrorCode OH_DecodingOptionsForPicture_SetDesiredSizeForMainPixelmap(OH_DecodingOptionsForPicture *options,
    Image_Size desiredSizeForMainPixelmap);

/**
 * @brief Get pixelFormat number for DecodingOptionsForPicture struct.
 * @systemapi
 * @param options The OH_DecodingOptionsForPicture pointer will be operated.
 * @param desiredPixelFormat the number of image pixelFormat.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link IMAGE_SOURCE_INVALID_PARAMETER} options is nullptr.</li>
 *         </ul>
 * @since 26.0.0
 */
Image_ErrorCode OH_DecodingOptionsForPicture_GetDesiredPixelFormat(OH_DecodingOptionsForPicture *options,
    PIXEL_FORMAT *desiredPixelFormat);

/**
 * @brief Set pixelFormat number for DecodingOptionsForPicture struct.
 * @systemapi
 * @param options The OH_DecodingOptionsForPicture pointer will be operated.
 * @param desiredPixelFormat Image pixel format.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link IMAGE_SOURCE_INVALID_PARAMETER} options is nullptr.</li>
 *         </ul>
 * @since 26.0.0
 */
Image_ErrorCode OH_DecodingOptionsForPicture_SetDesiredPixelFormat(OH_DecodingOptionsForPicture *options,
    PIXEL_FORMAT desiredPixelFormat);

/**
 * @brief Releases the pointer to an OH_DecodingOptionsForPicture object.
 * 
 * @param options Pointer to an OH_DecodingOptionsForPicture object.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr.
 * @since 13
 */
Image_ErrorCode OH_DecodingOptionsForPicture_Release(OH_DecodingOptionsForPicture *options);

/**
  * @brief Obtains the supported image formats that can be decoded.
  * 
  * @param supportedFormats Double pointer to the supported image formats.
  * @param length Pointer to the size of the array.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if <b>supportedFormats</b> or <b>length</b> is empty.
 * @since 20
 */
Image_ErrorCode OH_ImageSourceNative_GetSupportedFormats(Image_MimeType** supportedFormats, size_t* length);

/**
 * @brief Obtains the value of an image property as short int type.
 *
 * @param source ImageSource from which the property is queried.
 * @param key The property to be queried.
 * @param value Query result. Output Parameter.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if source, key or value is nullptr.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_MIME_TYPE} if query image property of current mimetype is not supported.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_METADATA} if indicated metadata doesn't exist, or is not a short int value.
 * @since 23
 */
Image_ErrorCode OH_ImageSourceNative_GetImagePropertyShort(OH_ImageSourceNative *source,
    Image_String *key, uint16_t *value);

/**
 * @brief Obtains the value of an image property as long int type.
 *
 * @param source ImageSource from which the property is queried.
 * @param key The property to be queried.
 * @param value Query result. Output Parameter.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if source, key or value is nullptr.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_MIME_TYPE} if query image property of current mimetype is not supported.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_METADATA} if indicated metadata doesn't exist, or is not a long int value.
 * @since 23
 */
Image_ErrorCode OH_ImageSourceNative_GetImagePropertyLong(OH_ImageSourceNative *source,
    Image_String *key, uint32_t *value);

/**
 * @brief Obtains the value of an image property as double type.
 *
 * @param source ImageSource from which the property is queried.
 * @param key The property to be queried.
 * @param value Query result. Output Parameter.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if source, key or value is nullptr.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_MIME_TYPE} if query image property of current mimetype is not supported.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_METADATA} if indicated metadata doesn't exist, or is not a double value.
 * @since 23
 */
Image_ErrorCode OH_ImageSourceNative_GetImagePropertyDouble(OH_ImageSourceNative *source,
    Image_String *key, double *value);

/**
 * @brief Gets the array length of an array type property or the string length of a string type property.
 *
 * @param source ImageSource from which the property is queried.
 * @param key The property to be queried.
 * @param size Array length for an array type property, string length for a string type property. Output Parameter.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if source, key or size is nullptr.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_MIME_TYPE} if query image property of current mimetype is not supported.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_METADATA} if indicated metadata doesn't exist, or is not a array\string value.
 * @since 23
 */
Image_ErrorCode OH_ImageSourceNative_GetImagePropertyArraySize(OH_ImageSourceNative *source,
    Image_String *key, size_t *size);

/**
 * @brief Obtains the value of an image property as string type.
 *
 * @param source ImageSource from which the property is queried.
 * @param key The property to be queried.
 * @param value Query result. Output Parameter. The caller needs to manage memory application and release.
 * @param size String length.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if source, key, value or size is nullptr.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_MIME_TYPE} if query image property of current mimetype is not supported.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_METADATA} if indicated metadata doesn't exist, or is not a string value.
 * @since 23
 */
Image_ErrorCode OH_ImageSourceNative_GetImagePropertyString(OH_ImageSourceNative *source,
    Image_String *key, char *value, size_t size);

/**
 * @brief Obtains the value of an image property as int array.
 *
 * @param source ImageSource from which the property is queried.
 * @param key The property to be queried.
 * @param value Query result. Output Parameter. The caller needs to manage memory application and release.
 * @param size Array length.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if source, key, value or size is nullptr.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_MIME_TYPE} if query image property of current mimetype is not supported.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_METADATA} if indicated metadata doesn't exist, or is not a int array.
 * @since 23
 */
Image_ErrorCode OH_ImageSourceNative_GetImagePropertyIntArray(OH_ImageSourceNative *source,
    Image_String *key, int32_t *value, size_t size);

/**
 * @brief Obtains the value of an image property as double array.
 *
 * @param source ImageSource from which the property is queried.
 * @param key The property to be queried.
 * @param value Query result. Output Parameter. The caller needs to manage memory application and release.
 * @param size Array length.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if source, key, value or size is nullptr.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_MIME_TYPE} if query image property of current mimetype is not supported.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_METADATA} if indicated metadata doesn't exist, or is not a double array.
 * @since 23
 */
Image_ErrorCode OH_ImageSourceNative_GetImagePropertyDoubleArray(OH_ImageSourceNative *source,
    Image_String *key, double *value, size_t size);

/**
 * @brief Obtains the value of an image property as blob.
 *
 * @param source ImageSource from which the property is queried.
 * @param key The property to be queried.
 * @param value Query result. Output Parameter. The caller needs to manage memory application and release.
 * @param size Array length.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if source, key, value or size is nullptr.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_MIME_TYPE} if query image property of current mimetype is not supported.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_METADATA} if indicated metadata doesn't exist, or is not a blob.
 * @since 23
 */
Image_ErrorCode OH_ImageSourceNative_GetImagePropertyBlob(OH_ImageSourceNative *source, Image_String *key,
    void *value, size_t size);

/**
 * @brief Modify the value of an image property as short int.
 *
 * @param source ImageSource from which the property is modified.
 * @param key The property to be modified.
 * @param value The value set to the property.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if source, key or value is nullptr.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_MIME_TYPE} if query image property of current mimetype is not supported.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_METADATA} if indicated metadata doesn't exist, or is not a short int.
 * @since 23
 */
Image_ErrorCode OH_ImageSourceNative_ModifyImagePropertyShort(OH_ImageSourceNative *source, Image_String *key,
    uint16_t value);

/**
 * @brief Modify the value of an image property as long int.
 *
 * @param source ImageSource from which the property is modified.
 * @param key The property to be modified.
 * @param value The value set to the property.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if source, key or value is nullptr.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_MIME_TYPE} if query image property of current mimetype is not supported.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_METADATA} if indicated metadata doesn't exist, or is not a long int.
 * @since 23
 */
Image_ErrorCode OH_ImageSourceNative_ModifyImagePropertyLong(OH_ImageSourceNative *source, Image_String *key,
    uint32_t value);

/**
 * @brief Modify the value of an image property as double.
 *
 * @param source ImageSource from which the property is modified.
 * @param key The property to be modified.
 * @param value The value set to the property.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if source, key or value is nullptr.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_MIME_TYPE} if query image property of current mimetype is not supported.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_METADATA} if indicated metadata doesn't exist, or is not a double.
 * @since 23
 */
Image_ErrorCode OH_ImageSourceNative_ModifyImagePropertyDouble(OH_ImageSourceNative *source, Image_String *key,
    double value);

/**
 * @brief Modify the value of an image property as int array.
 *
 * @param source ImageSource from which the property is modified.
 * @param key The property to be modified.
 * @param value The value set to the property.
 * @param size Array length.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if source, key or value is nullptr.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_MIME_TYPE} if query image property of current mimetype is not supported.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_METADATA} if indicated metadata doesn't exist, or is not an int array.
 * @since 23
 */
Image_ErrorCode OH_ImageSourceNative_ModifyImagePropertyIntArray(OH_ImageSourceNative *source, Image_String *key,
    int32_t *value, size_t size);

/**
 * @brief Modify the value of an image property as double array.
 *
 * @param source ImageSource from which the property is modified.
 * @param key The property to be modified.
 * @param value The value set to the property.
 * @param size Array length.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if source, key or value is nullptr.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_MIME_TYPE} if query image property of current mimetype is not supported.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_METADATA} if indicated metadata doesn't exist, or is not a double array.
 * @since 23
 */
Image_ErrorCode OH_ImageSourceNative_ModifyImagePropertyDoubleArray(OH_ImageSourceNative *source, Image_String *key,
    double *value, size_t size);

/**
 * @brief Modify the value of an image property as blob.
 *
 * @param source ImageSource from which the property is modified.
 * @param key The property to be modified.
 * @param value The value set to the property.
 * @param size Array length.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if source, key or value is nullptr.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_MIME_TYPE} if query image property of current mimetype is not supported.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_METADATA} if indicated metadata doesn't exist, or is not a blob.
 * @since 23
 */
Image_ErrorCode OH_ImageSourceNative_ModifyImagePropertyBlob(OH_ImageSourceNative *source, Image_String *key,
    void *value, size_t size);

/**
 * @brief Read metadata of the image source, use metadatatype to specify metadata of interest. If metadataType
 * is not specified, all supported metadata will be returned.
 * @systemapi
 * @param source Pointer to the image source.
 * @param index Image index.
 * @param metadataTypes Metadata types of interest.
 * @param typeCount Count of metadataTypes.
 * @param outMetadataArray Output parameter used to receive a metadata array allocated by this function. The caller
 *     is required to release this object.
 * @param metadataCount Number of OH_PictureMetadata elements returned in outMetadataArray.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link IMAGE_SOURCE_INVALID_PARAMETER} if source, outMetadataArray or metadataCount is nullptr.</li>
 *         <li>{@link IMAGE_SOURCE_UNSUPPORTED_METADATA} if metadata doesn't exist, or types are unsupported.</li>
 *         <li>{@link IMAGE_SOURCE_ALLOC_FAILED} memory allocation failed.</li>
 *         </ul>
 * @release image_common/OH_PictureMetadatas_Release {outMetadataArray}
 * @since 26.0.0
 */
Image_ErrorCode OH_ImageSourceNative_ReadImageMetadataByType(OH_ImageSourceNative *source, uint32_t index,
    Image_MetadataType *metadataTypes, size_t typeCount, OH_PictureMetadata **outMetadataArray, size_t *metadataCount);

/**
 * @brief Defines raw data in an image.
 * It is used in {@link OH_ImageSourceNative_CreateImageRawData}.
 *
 * @since 24
 */
struct OH_ImageRawData;

/**
 * @brief Defines raw data in an image.
 * It is used in {@link OH_ImageSourceNative_CreateImageRawData}.
 *
 * @since 24
 */
typedef struct OH_ImageRawData OH_ImageRawData;

/**
 * @brief Obtains rawData object from an image.
 *         The rawData object usually occupies a large amount of memory because it contains
 *         raw data from the camera. When the rawData object and the data it contains are not used, call the
 *         {@link OH_ImageSourceNative_DestroyImageRawData} method to destroy them in a timely manner.
 *
 * @param source Pointer to the image source.
 * @param rawData Double pointer to the rawData object obtained after decoding.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_SOURCE} Bad source.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if the rawData object is invalid.
 *     <br>{@link IMAGE_SOURCE_UNSUPPORTED_MIME_TYPE} Unsupported MIME type.
 * @since 24
 */
Image_ErrorCode OH_ImageSourceNative_CreateImageRawData(const OH_ImageSourceNative *source, OH_ImageRawData **rawData);

/**
 * @brief Gets binary data from the rawData object.
 *
 * @param rawData Pointer to the rawData object.
 * @param data Pointer to the binary buffer data.
 * @param length Pointer to the length of data obtained.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if the rawData object is invalid.
 * @since 24
 */
Image_ErrorCode OH_ImageSourceNative_GetBufferFromRawData(const OH_ImageRawData *rawData,
    uint8_t **data, size_t *length);

/**
 * @brief Gets number of bits that each pixel actually occupies in the buffer data.
 *
 * @param rawData Pointer to the rawData object.
 * @param bitsPerPixel Pointer to the bitsPerPixel obtained.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if the rawData object is invalid.
 * @since 24
 */
Image_ErrorCode OH_ImageSourceNative_GetBitsPerPixelFromRawData(const OH_ImageRawData *rawData, uint8_t *bitsPerPixel);

/**
 * @brief Destroys the rawData object.
 *
 * @param rawData Pointer to the rawData object.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_SOURCE_INVALID_PARAMETER} if the rawData object is invalid.
 * @since 24
 */
Image_ErrorCode OH_ImageSourceNative_DestroyImageRawData(OH_ImageRawData *rawData);

#ifdef __cplusplus
};
#endif
/** @} */
#endif // INTERFACES_KITS_NATIVE_INCLUDE_IMAGE_IMAGE_SOURCE_NATIVE_H_

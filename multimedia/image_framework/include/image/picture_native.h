/*
 * Copyright (C) 2024 Huawei Device Co., Ltd.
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
 * @brief Provides APIs for obtaining picture data and information.
 *
 * @since 13
 */
/**
 * @file picture_native.h
 *
 * @brief The file declares the APIs for obtaining picture data and information.
 * 
 * @library libpicture.so
 * @kit ImageKit
 * @syscap SystemCapability.Multimedia.Image.Core
 * @since 13
 */
#ifndef INTERFACES_KITS_NATIVE_INCLUDE_IMAGE_PICTURE_NATIVE_H_
#define INTERFACES_KITS_NATIVE_INCLUDE_IMAGE_PICTURE_NATIVE_H_
#include <stdbool.h>

#include "image_common.h"
#include "pixelmap_native.h"
 
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief The struct is used to perform operations related to the picture.
 * 
 * @since 13
 */
struct OH_PictureNative;

/**
 * @brief The struct is used to perform operations related to the picture.
 * 
 * @since 13
 */
typedef struct OH_PictureNative OH_PictureNative;

/**
 * @brief The struct describes the auxiliary picture, which is used to perform operations related to the auxiliary
 * picture.
 * 
 * @since 13
 */
struct OH_AuxiliaryPictureNative;

/**
 * @brief The struct describes the auxiliary picture, which is used to perform operations related to the auxiliary
 * picture.
 * 
 * @since 13
 */
typedef struct OH_AuxiliaryPictureNative OH_AuxiliaryPictureNative;

/**
 * @brief The struct describes the auxiliary picture information, which is used to perform operations related to the
 * auxiliary picture information.
 * 
 * @since 13
 */
struct OH_AuxiliaryPictureInfo;

/**
 * @brief The struct describes the auxiliary picture information, which is used to perform operations related to the
 * auxiliary picture information.
 * 
 * @since 13
 */
typedef struct OH_AuxiliaryPictureInfo OH_AuxiliaryPictureInfo;

/**
 * @brief Type of the auxiliary picture.
 *
 * @since 13
 */
typedef enum {
    /**
     * Gainmap
     */
    AUXILIARY_PICTURE_TYPE_GAINMAP = 1,
    /**
     * Depth map
     */
    AUXILIARY_PICTURE_TYPE_DEPTH_MAP = 2,
    /**
     * Unrefocus map
     */
    AUXILIARY_PICTURE_TYPE_UNREFOCUS_MAP = 3,
    /**
     * Linear map
     */
    AUXILIARY_PICTURE_TYPE_LINEAR_MAP = 4,
    /**
     * Fragment map
     */
    AUXILIARY_PICTURE_TYPE_FRAGMENT_MAP = 5,
    /**
     * Oxygen saturation map
     *
     * @since 26.0.1
     */
    OH_IMAGE_NATIVEMODULE_AUXILIARY_PICTURE_TYPE_OXY_MAP = 11,
    /**
     * Melanin concentration map
     *
     * @since 26.0.1
     */
    OH_IMAGE_NATIVEMODULE_AUXILIARY_PICTURE_TYPE_MEL_MAP = 12,
} Image_AuxiliaryPictureType;

/**
 * @brief **OH_ComposeOptions** is the HDR composition option struct encapsulated at the native layer. It is used to
 * specify parameters used for HDR composition, such as the target pixel format.
 * 
 * @since 23
 */
typedef struct OH_ComposeOptions OH_ComposeOptions;

/**
 * @brief Creates an **OH_ComposeOptions** instance.
 * 
 * @param options Pointer to **OH_ComposeOptions**.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr.
 * @since 23
 */
Image_ErrorCode OH_ComposeOptions_Create(OH_ComposeOptions **options);

/**
 * @brief Sets the pixel format in **OH_ComposeOptions**.
 * 
 * @param options Pointer to **OH_ComposeOptions**.
 * @param desiredPixelFormat Pixel format. The RGBA_1010102, YCBCR_P010, and YCRCB_P010 formats are supported.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr, or desiredPixelFormat is not supported.
 * @since 23
 */
Image_ErrorCode OH_ComposeOptions_SetDesiredPixelFormat(OH_ComposeOptions *options, PIXEL_FORMAT desiredPixelFormat);

/**
 * @brief Obtains the pixel format in **OH_ComposeOptions**.
 * 
 * @param options Pointer to **OH_ComposeOptions**.
 * @param desiredPixelFormat Pixel format in the composition options.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr,or desiredPixelFormat is nullptr.
 * @since 23
 */
Image_ErrorCode OH_ComposeOptions_GetDesiredPixelFormat(OH_ComposeOptions *options, PIXEL_FORMAT *desiredPixelFormat);

/**
 * @brief Releases the pointer to **OH_ComposeOptions**.
 * 
 * @param options Pointer to **OH_ComposeOptions**.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr.
 * @since 23
 */
Image_ErrorCode OH_ComposeOptions_Release(OH_ComposeOptions *options);

/**
 * @brief Creates the pointer to an OH_PictureNative object.
 * 
 * @param mainPixelmap Pointer to the OH_PixelmapNative object of the main picture.
 * @param picture Double pointer to the OH_PictureNative object created.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} mainPixelmap is nullptr, or picture is nullptr.
 * @since 13
 */
Image_ErrorCode OH_PictureNative_CreatePicture(OH_PixelmapNative *mainPixelmap, OH_PictureNative **picture);

/**
 * @brief Obtains the pointer to the OH_PixelmapNative object of a main picture.
 * 
 * @param picture Pointer to an OH_PictureNative object.
 * @param mainPixelmap Double pointer to the OH_PixelmapNative object obtained.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} picture is nullptr, or mainPixelmap is nullptr.
 * @since 13
 */
Image_ErrorCode OH_PictureNative_GetMainPixelmap(OH_PictureNative *picture, OH_PixelmapNative **mainPixelmap);

/**
 * @brief Obtains the pointer to the OH_PixelmapNative object of an HDR picture.
 * 
 * @param picture Pointer to an OH_PictureNative object.
 * @param hdrPixelmap Double pointer to the OH_PixelmapNative object of the HDR picture.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} picture is nullptr, or hdrPixelmap is nullptr.
 *     <br>{@link IMAGE_UNSUPPORTED_OPERATION} Unsupported operation, e.g. the picture does not has a gainmap.
 * @since 13
 */
Image_ErrorCode OH_PictureNative_GetHdrComposedPixelmap(OH_PictureNative *picture, OH_PixelmapNative **hdrPixelmap);

/**
 * @brief Obtains the pointer to **OH_PixelmapNative** of an HDR picture based on **OH_ComposeOptions**.
 * 
 * @param picture Pointer to an OH_PictureNative object.
 * @param options Pointer to **OH_ComposeOptions**.
 * @param hdrPixelmap Pointer to **OH_PixelmapNative** of the obtained HDR picture.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} picture is nullptr, or hdrPixelmap is nullptr.
 *     <br>{@link IMAGE_UNSUPPORTED_OPERATION} Unsupported operation, e.g. the picture does not has a gainmap.
 * @since 23
 */
Image_ErrorCode OH_PictureNative_GetHdrComposedPixelmapWithOptions(OH_PictureNative *picture, OH_ComposeOptions *options, OH_PixelmapNative **hdrPixelmap);

/**
 * @brief Obtains the pointer to the OH_PixelmapNative object of a gain map.
 * 
 * @param picture Pointer to an OH_PictureNative object.
 * @param gainmapPixelmap Double pointer to the OH_PixelmapNative object of the gain map.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} picture is nullptr, or gainmapPixelmap is nullptr.
 *     <br>{@link IMAGE_ALLOC_FAILED} Memory allocation failed.
 * @since 13
 */
Image_ErrorCode OH_PictureNative_GetGainmapPixelmap(OH_PictureNative *picture, OH_PixelmapNative **gainmapPixelmap);

/**
 * @brief Sets an auxiliary picture.
 * 
 * @param picture Pointer to an OH_PictureNative object.
 * @param type Type of the auxiliary picture.
 * @param auxiliaryPicture Pointer to an OH_AuxiliaryPictureNative object.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} picture is nullptr, or auxiliaryPicture is nullptr, or the type is invalid.
 * @since 13
 */
Image_ErrorCode OH_PictureNative_SetAuxiliaryPicture(OH_PictureNative *picture, Image_AuxiliaryPictureType type,
    OH_AuxiliaryPictureNative *auxiliaryPicture);

/**
 * @brief Obtains an auxiliary picture by type.
 * 
 * @param picture Pointer to an OH_PictureNative object.
 * @param type Type of the auxiliary picture.
 * @param auxiliaryPicture Double pointer to the OH_AuxiliaryPictureNative object obtained.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} picture is nullptr, or auxiliaryPicture is nullptr, or the type is invalid.
 * @since 13
 */
Image_ErrorCode OH_PictureNative_GetAuxiliaryPicture(OH_PictureNative *picture, Image_AuxiliaryPictureType type,
    OH_AuxiliaryPictureNative **auxiliaryPicture);

/**
 * @brief Obtains the metadata of a main picture.
 * 
 * @param picture Pointer to an OH_PictureNative object.
 * @param metadataType Metadata type.
 * @param metadata Double pointer to the metadata.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} picture is nullptr, or metadata is nullptr.
 *     <br>{@link IMAGE_UNSUPPORTED_METADATA} unsupported metadata type.
 * @since 13
 */
Image_ErrorCode OH_PictureNative_GetMetadata(OH_PictureNative *picture, Image_MetadataType metadataType,
    OH_PictureMetadata **metadata);

/**
 * @brief Sets the metadata for a main picture.
 * 
 * @param picture Pointer to an OH_PictureNative object.
 * @param metadataType Metadata type.
 * @param metadata Pointer to the metadata.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} picture is nullptr, or metadata is nullptr.
 *     <br>{@link IMAGE_UNSUPPORTED_METADATA} unsupported metadata type.
 * @since 13
 */
Image_ErrorCode OH_PictureNative_SetMetadata(OH_PictureNative *picture, Image_MetadataType metadataType,
    OH_PictureMetadata *metadata);

/**
 * @brief Obtains the number of auxiliary pictures in a Picture object.
 *
 * @param picture Pointer to an OH_PictureNative object.
 * @param count Pointer to the number of auxiliary pictures.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} picture or count is nullptr, or fail to get the picture.</li>
 *         </ul>
 * @since 26.0.0
 */
Image_ErrorCode OH_PictureNative_GetAuxiliaryPictureCount(OH_PictureNative *picture, uint32_t *count);

/**
 * @brief Obtains the types of auxiliary pictures in a Picture object.
 *
 * @param picture Pointer to an OH_PictureNative object.
 * @param auxiliaryPictureTypes Pointer to the array that receives the auxiliary picture types.
 * @param count On input, the size of auxiliaryPictureTypes array.
 *              On output, the actual number of auxiliary pictures.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} picture, auxiliaryPictureTypes, or count is nullptr,
 *         or fail to get the picture, or count is smaller than required.</li>
 *         </ul>
 * @since 26.0.0
 */
Image_ErrorCode OH_PictureNative_GetAuxiliaryPictureTypes(OH_PictureNative *picture,
    Image_AuxiliaryPictureType *auxiliaryPictureTypes, uint32_t *count);

/**
 * @brief Obtains the number of metadata entries in a Picture object.
 *
 * @param picture Pointer to an OH_PictureNative object.
 * @param count Pointer to the number of metadata entries.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} picture or count is nullptr, or fail to get the picture.</li>
 *         </ul>
 * @since 26.0.0
 */
Image_ErrorCode OH_PictureNative_GetMetadataCount(OH_PictureNative *picture, uint32_t *count);

/**
 * @brief Obtains the types of metadata in a Picture object.
 *
 * @param picture Pointer to an OH_PictureNative object.
 * @param metadataTypes Pointer to the array that receives the metadata types.
 * @param count On input, the size of metadataTypes array.
 *              On output, the actual number of metadata entries.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} picture, metadataTypes, or count is nullptr,
 *         or fail to get the picture, or count is smaller than required.</li>
 *         </ul>
 * @since 26.0.0
 */
Image_ErrorCode OH_PictureNative_GetMetadataTypes(OH_PictureNative *picture,
    Image_MetadataType *metadataTypes, uint32_t *count);

/**
 * @brief Removes an auxiliary picture from a Picture object.
 *
 * @param picture Pointer to an OH_PictureNative object.
 * @param type Type of the auxiliary picture to remove.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the auxiliary picture was successfully removed or did not exist.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} picture is nullptr, or fail to get the picture,
 *         or the type is invalid.</li>
 *         </ul>
 * @since 26.0.0
 */
Image_ErrorCode OH_PictureNative_RemoveAuxiliaryPicture(OH_PictureNative *picture, Image_AuxiliaryPictureType type);

/**
 * @brief Removes metadata from a Picture object.
 *
 * @param picture Pointer to an OH_PictureNative object.
 * @param type Type of the metadata to remove.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the metadata was successfully removed or did not exist.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} picture is nullptr, or fail to get the picture.</li>
 *         <li>{@link IMAGE_UNSUPPORTED_METADATA} unsupported metadata type.</li>
 *         </ul>
 * @since 26.0.0
 */
Image_ErrorCode OH_PictureNative_RemoveMetadata(OH_PictureNative *picture, Image_MetadataType type);

/**
 * @brief This structure is used to specify an auxiliary picture copy rule when creating a deep copy of a
 * PictureNative object. It describes how to copy an auxiliary picture from one type to another.
 *
 * @since 26.0.0
 */
typedef struct OH_PictureNative_AuxiliaryPictureCopyItem {
    /**
     * @brief Source auxiliary picture type. It specifies the type of auxiliary picture to be copied from the
     * source picture.
     *
     * @since 26.0.0
     */
    Image_AuxiliaryPictureType srcType;

    /**
     * @brief Destination auxiliary picture type. It specifies the type under which the copied auxiliary picture
     * will be stored in the destination picture.
     *
     * @since 26.0.0
     */
    Image_AuxiliaryPictureType dstType;
} OH_PictureNative_AuxiliaryPictureCopyItem;

/**
 * @brief This structure is used to specify a metadata copy rule when creating a deep copy of a PictureNative object.
 * It describes how to copy metadata from one type to another.
 *
 * @since 26.0.0
 */
typedef struct OH_PictureNative_MetadataCopyItem {
    /**
     * @brief Source metadata type. It specifies the type of metadata to be copied from the source picture.
     *
     * @since 26.0.0
     */
    Image_MetadataType srcType;

    /**
     * @brief Destination metadata type. It specifies the type under which the copied metadata will be stored in the
     * destination picture.
     *
     * @since 26.0.0
     */
    Image_MetadataType dstType;
} OH_PictureNative_MetadataCopyItem;

/**
 * @brief Creates a deep copy of a PictureNative object with specified auxiliary pictures and metadata copied to
 * specified destination types.
 *
 * @param source The source PictureNative object to be copied. Must not be NULL.
 * @param auxiliaryPictureCopyItems An array describing the auxiliary pictures to copy,
 *        including source and destination auxiliary picture types. Can be NULL if
 *        auxiliaryPictureCopyCount is 0.
 * @param auxiliaryPictureCopyCount The number of items in auxiliaryPictureCopyItems.
 * @param metadataCopyItems An array describing the metadata entries to copy,
 *        including source and destination metadata types. Can be NULL if
 *        metadataCopyCount is 0.
 * @param metadataCopyCount The number of items in metadataCopyItems.
 * @param sourceAuxPictureAsMainPixelMap Specifies an auxiliary picture type in the source
 *        picture to be used as the main pixel map in the copied picture. Can be NULL if
 *        the original main pixel map should be used.
 * @param picture Output parameter used to receive the newly created PictureNative object.
 *        The caller is responsible for releasing it when it is no longer needed.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} if source or picture is nullptr, or counts mismatch,
 *         or fail to get the source picture, or Count is not zero but corresponding array is nullptr.</li>
 *         <li>{@link IMAGE_ALLOC_FAILED} memory allocation failed.</li>
 *         </ul>
 * @release picture_native/OH_PictureNative_Release {picture}
 * @since 26.0.0
 */
Image_ErrorCode OH_PictureNative_DeepCopyWithItems(
    OH_PictureNative *source,
    const OH_PictureNative_AuxiliaryPictureCopyItem *auxiliaryPictureCopyItems, uint32_t auxiliaryPictureCopyCount,
    const OH_PictureNative_MetadataCopyItem *metadataCopyItems, uint32_t metadataCopyCount,
    Image_AuxiliaryPictureType *sourceAuxPictureAsMainPixelMap,
    OH_PictureNative **picture);

/**
 * @brief Releases the pointer to an OH_PictureNative object.
 * 
 * @param picture Pointer to an OH_PictureNative object.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} picture is nullptr.
 * @since 13
 */
Image_ErrorCode OH_PictureNative_Release(OH_PictureNative *picture);

/**
 * @brief Creates the pointer to an OH_AuxiliaryPictureNative object. This API supports only continuous pixel data
 * whose {@link pixel format} is BGRA_8888 and creates an auxiliary picture in RGBA_8888 format.
 * 
 * @param data Pointer to the image data.
 * @param dataLength Length of the image data.
 * @param size Pointer to the size of the auxiliary picture.
 * @param type Type of the auxiliary picture.
 * @param auxiliaryPicture Double pointer to the OH_AuxiliaryPictureNative object created.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} data is nullptr, or dataLength is invalid, or size is nullptr, or the type
 *         is invalid, or auxiliaryPicture is nullptr.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureNative_Create(uint8_t *data, size_t dataLength, Image_Size *size,
    Image_AuxiliaryPictureType type, OH_AuxiliaryPictureNative **auxiliaryPicture);

/**
 * @brief Creates an OH_AuxiliaryPictureNative object with a specified memory type. By default, the system selects
 * the memory type based on the image type, image size, platform capability, and other factors. When processing the
 * auxiliary picture returned by this API, always consider the impact of stride. If **data** is null or **dataLength**
 * is less than or equal to 0, the auxiliary picture will not be initialized.
 * @systemapi
 * @param data Pointer to the image data.
 * @param dataLength Length of the image data.
 * @param info Pointer to the basic information of the auxiliary picture.
 * @param allocator Memory type used by the auxiliary picture. For details about the available options, see
 *     {@link IMAGE_ALLOCATOR_MODE}.
 * @param auxiliaryPicture Double pointer to the OH_AuxiliaryPictureNative object created.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} info or auxiliaryPicture is nullptr, or allocator is invalid,
 *         or the size is invalid, or the type is unsupported, or dataLength is smaller than required.</li>
 *         <li>{@link IMAGE_SOURCE_UNSUPPORTED_ALLOCATOR_TYPE} unsupported allocator type,
 *         e.g., use share memory create a gainmap as only DMA supported hdr metadata.</li>
 *         <li>{@link IMAGE_ALLOC_FAILED} memory allocation failed.</li>
 *         </ul>
 * @release picture_native/OH_AuxiliaryPictureNative_Release {auxiliaryPicture}
 * @since 26.0.0
 */
Image_ErrorCode OH_AuxiliaryPictureNative_CreateUsingAllocator(uint8_t *data, uint32_t dataLength,
    OH_AuxiliaryPictureInfo *info, IMAGE_ALLOCATOR_MODE allocator, OH_AuxiliaryPictureNative **auxiliaryPicture);

/**
 * @brief Reads pixels in the buffer and writes the result to an auxiliary picture.
 * 
 * @param auxiliaryPicture Pointer to an OH_AuxiliaryPictureNative object.
 * @param source Pixels to be written.
 * @param bufferSize Buffer size.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} auxiliaryPicture is nullptr, or source is nullptr, or the bufferSize is invalid.
 *     <br>{@link IMAGE_ALLOC_FAILED} memory alloc failed.
 *     <br>{@link IMAGE_COPY_FAILED} memory copy failed.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureNative_WritePixels(OH_AuxiliaryPictureNative *auxiliaryPicture, uint8_t *source,
    size_t bufferSize);

/**
 * @brief Reads pixels of an auxiliary picture and writes the result to the buffer.
 * 
 * @param auxiliaryPicture Pointer to an OH_AuxiliaryPictureNative object.
 * @param destination Pointer to the buffer to which the pixels of the auxiliary data will be written.
 * @param bufferSize Pointer to the buffer size.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} auxiliaryPicture is nullptr, or destination is nullptr,
 *         or the bufferSize is invalid.
 *     <br>{@link IMAGE_ALLOC_FAILED} memory alloc failed.
 *     <br>{@link IMAGE_COPY_FAILED} memory copy failed.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureNative_ReadPixels(OH_AuxiliaryPictureNative *auxiliaryPicture, uint8_t *destination,
    size_t *bufferSize);

/**
 * @brief Obtains the type of an auxiliary picture.
 * 
 * @param auxiliaryPicture Pointer to an OH_AuxiliaryPictureNative object.
 * @param type Pointer to the auxiliary picture type.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} auxiliaryPicture is nullptr, or type is nullptr.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureNative_GetType(OH_AuxiliaryPictureNative *auxiliaryPicture,
    Image_AuxiliaryPictureType *type);

/**
 * @brief Obtains the information of an auxiliary picture.
 * 
 * @param auxiliaryPicture Pointer to an OH_AuxiliaryPictureNative object.
 * @param info Double pointer to the auxiliary picture information.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} auxiliaryPicture is nullptr, or info is nullptr.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureNative_GetInfo(OH_AuxiliaryPictureNative *auxiliaryPicture,
    OH_AuxiliaryPictureInfo **info);

/**
 * @brief Sets the information for an auxiliary picture.
 * 
 * @param auxiliaryPicture Pointer to an OH_AuxiliaryPictureNative object.
 * @param info Pointer to the auxiliary picture information.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} auxiliaryPicture is nullptr, or info is nullptr.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureNative_SetInfo(OH_AuxiliaryPictureNative *auxiliaryPicture,
    OH_AuxiliaryPictureInfo *info);

/**
 * @brief Obtains the metadata of an auxiliary picture.
 * 
 * @param auxiliaryPicture Pointer to an OH_AuxiliaryPictureNative object.
 * @param metadataType Metadata type.
 * @param metadata Double pointer to the metadata.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} auxiliaryPicture is nullptr, or metadata is nullptr.
 *     <br>{@link IMAGE_UNSUPPORTED_METADATA} unsupported metadata type, or the metadata type does not match the
 *         auxiliary picture type.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureNative_GetMetadata(OH_AuxiliaryPictureNative *auxiliaryPicture,
    Image_MetadataType metadataType, OH_PictureMetadata **metadata);

/**
 * @brief Sets the metadata for an auxiliary picture.
 * 
 * @param auxiliaryPicture Pointer to an OH_AuxiliaryPictureNative object.
 * @param metadataType Metadata type.
 * @param metadata Pointer to the metadata.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} auxiliaryPicture is nullptr, or metadata is nullptr.
 *     <br>{@link IMAGE_UNSUPPORTED_METADATA} unsupported metadata type, or the metadata type does not match the
 *         auxiliary picture type.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureNative_SetMetadata(OH_AuxiliaryPictureNative *auxiliaryPicture,
    Image_MetadataType metadataType, OH_PictureMetadata *metadata);

/**
 * @brief Obtains the OH_PixelmapNative object of an auxiliary picture.
 *
 * @param auxiliaryPicture Pointer to an OH_AuxiliaryPictureNative object.
 * @param pixelmap Double pointer to the OH_PixelmapNative object obtained.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} auxiliaryPicture is nullptr, or pixelmap is nullptr.</li>
 *         <li>{@link IMAGE_GET_IMAGE_DATA_FAILED} fail to get the auxiliary picture or its pixelmap content.</li>
 *         <li>{@link IMAGE_ALLOC_FAILED} memory allocation failed.</li>
 *         </ul>
 * @release pixelmap_native/OH_PixelmapNative_Destroy {pixelmap}
 * @since 26.0.0
 */
Image_ErrorCode OH_AuxiliaryPictureNative_AcquirePixelmap(OH_AuxiliaryPictureNative *auxiliaryPicture,
    OH_PixelmapNative **pixelmap);

/**
 * @brief Releases the pointer to an OH_AuxiliaryPictureNative object.
 * 
 * @param picture Pointer to an OH_AuxiliaryPictureNative object.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} picture is nullptr.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureNative_Release(OH_AuxiliaryPictureNative *picture);

/**
 * @brief Creates an OH_AuxiliaryPictureInfo object.
 * 
 * @param info Double pointer to the OH_AuxiliaryPictureInfo object created.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} info is nullptr.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureInfo_Create(OH_AuxiliaryPictureInfo **info);

/**
 * @brief Obtains the auxiliary picture type in **OH_AuxiliaryPictureInfo**.
 * 
 * @param info Pointer to the OH_AuxiliaryPictureInfo object.
 * @param type Pointer to the type of the auxiliary picture.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} info is nullptr, or type is nullptr.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureInfo_GetType(OH_AuxiliaryPictureInfo *info, Image_AuxiliaryPictureType *type);

/**
 * @brief Sets the auxiliary picture type in **OH_AuxiliaryPictureInfo**.
 * 
 * @param info Pointer to the OH_AuxiliaryPictureInfo object.
 * @param type Type of the auxiliary picture.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} info is nullptr, or type is invalid.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureInfo_SetType(OH_AuxiliaryPictureInfo *info, Image_AuxiliaryPictureType type);

/**
 * @brief Obtains the image size in **OH_AuxiliaryPictureInfo**.
 * 
 * @param info Pointer to the OH_AuxiliaryPictureInfo object.
 * @param size Pointer to the size.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} info is nullptr, or size is nullptr.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureInfo_GetSize(OH_AuxiliaryPictureInfo *info, Image_Size *size);

/**
 * @brief Sets the image size in **OH_AuxiliaryPictureInfo**.
 * 
 * @param info Pointer to the OH_AuxiliaryPictureInfo object.
 * @param size Pointer to the size.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} info is nullptr, or size is nullptr.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureInfo_SetSize(OH_AuxiliaryPictureInfo *info, Image_Size *size);

/**
 * @brief Obtains the row stride in **OH_AuxiliaryPictureInfo**.
 * 
 * @param info Pointer to the OH_AuxiliaryPictureInfo object.
 * @param rowStride Pointer to the row stride, which is the number of bytes from one row of pixels in memory to the
 * next row of pixels in memory.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} info is nullptr, or rowStride is nullptr.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureInfo_GetRowStride(OH_AuxiliaryPictureInfo *info, uint32_t *rowStride);

/**
 * @brief Sets the row stride in **OH_AuxiliaryPictureInfo**.
 * 
 * @param info Pointer to the OH_AuxiliaryPictureInfo object.
 * @param rowStride Row stride, which is the number of bytes from one row of pixels in memory to the next row of pixels
 * in memory.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} info is nullptr, or rowStride is nullptr.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureInfo_SetRowStride(OH_AuxiliaryPictureInfo *info, uint32_t rowStride);

/**
 * @brief Obtains the pixel format in **OH_AuxiliaryPictureInfo**.
 * 
 * @param info Pointer to the OH_AuxiliaryPictureInfo object.
 * @param pixelFormat Pointer to the pixel format obtained.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} info is nullptr, or pixelFormat is nullptr.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureInfo_GetPixelFormat(OH_AuxiliaryPictureInfo *info, PIXEL_FORMAT *pixelFormat);

/**
 * @brief Sets the pixel format in **OH_AuxiliaryPictureInfo**.
 * 
 * @param info Pointer to the OH_AuxiliaryPictureInfo object.
 * @param pixelFormat Pixel format.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} info is nullptr.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureInfo_SetPixelFormat(OH_AuxiliaryPictureInfo *info, PIXEL_FORMAT pixelFormat);

/**
 * @brief Releases the pointer to an OH_AuxiliaryPictureInfo object.
 * 
 * @param info Pointer to the OH_AuxiliaryPictureInfo object.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} info is nullptr.
 * @since 13
 */
Image_ErrorCode OH_AuxiliaryPictureInfo_Release(OH_AuxiliaryPictureInfo *info);

/**
 * @brief **OH_DecomposeOptions** is the HDR decomposition option struct encapsulated at the native layer. It is
 * used to specify parameters used for HDR decomposition, such as the target pixel format.
 *
 * @systemapi
 * @since 26.0.0
 */
typedef struct OH_DecomposeOptions OH_DecomposeOptions;

/**
 * @brief Creates an OH_DecomposeOptions object.
 *
 * @param outOwnedOptions The pointer to an OH_DecomposeOptions object.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} outOwnedOptions is nullptr.</li>
 *         <li>{@link IMAGE_ALLOC_FAILED} memory allocation failed.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         </ul>
 * @release picture_native/OH_DecomposeOptions_Release {outOwnedOptions}
 * @systemapi
 * @since 26.0.0
 */
Image_ErrorCode OH_DecomposeOptions_Create(OH_DecomposeOptions **outOwnedOptions);

/**
 * @brief Sets whether to generate a full-size gainmap.
 *
 * @param options The pointer to an OH_DecomposeOptions object.
 * @param isFullSizeGainmap Whether to generate a full-size gainmap.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} options is nullptr.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         </ul>
 * @systemapi
 * @since 26.0.0
 */
Image_ErrorCode OH_DecomposeOptions_SetIsFullSizeGainmap(OH_DecomposeOptions *options,
    bool isFullSizeGainmap);

/**
 * @brief Gets whether to generate a full-size gainmap.
 *
 * @param options The pointer to an OH_DecomposeOptions object.
 * @param isFullSizeGainmap Pointer to the value indicating whether to generate a full-size gainmap.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} options or isFullSizeGainmap is nullptr.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         </ul>
 * @systemapi
 * @since 26.0.0
 */
Image_ErrorCode OH_DecomposeOptions_GetIsFullSizeGainmap(OH_DecomposeOptions *options,
    bool *isFullSizeGainmap);

/**
 * @brief Sets the desired pixel format of the SDR pixel map generated after HDR decomposition.
 *
 * @param options The pointer to an OH_DecomposeOptions object.
 * @param desiredPixelFormat The desired pixel format of the generated SDR pixel map, which can be set to
 *     RGBA_8888, NV12, or NV21.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} options is nullptr.</li>
 *         <li>{@link IMAGE_UNSUPPORTED_OPERATION} desiredPixelFormat is not supported.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         </ul>
 * @systemapi
 * @since 26.0.0
 */
Image_ErrorCode OH_DecomposeOptions_SetDesiredPixelFormat(OH_DecomposeOptions *options,
    int32_t desiredPixelFormat);

/**
 * @brief Gets the desired pixel format of the SDR pixel map generated after HDR decomposition.
 *
 * @param options The pointer to an OH_DecomposeOptions object.
 * @param desiredPixelFormat Pointer to the desired pixel format of the generated SDR pixel map.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} options or desiredPixelFormat is nullptr.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         </ul>
 * @systemapi
 * @since 26.0.0
 */
Image_ErrorCode OH_DecomposeOptions_GetDesiredPixelFormat(OH_DecomposeOptions *options,
    int32_t *desiredPixelFormat);

/**
 * @brief Releases an OH_DecomposeOptions object.
 *
 * @param options The pointer to an OH_DecomposeOptions object.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} options is nullptr.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         </ul>
 * @systemapi
 * @since 26.0.0
 */
Image_ErrorCode OH_DecomposeOptions_Release(OH_DecomposeOptions *options);

/**
 * @brief Decomposes an HDR pixel map into a Picture object which contains an SDR pixel map and a gainmap.
 *
 * @param hdrPixelmap The HDR pixel map to be decomposed.
 * @param options Options used to control HDR decomposition. This parameter is mandatory.
 * @param outOwnedPicture Pointer to the created Picture object.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} hdrPixelmap, options, or outOwnedPicture is nullptr.</li>
 *         <li>{@link IMAGE_UNSUPPORTED_OPERATION} the pixel map is not supported for decomposition.</li>
 *         <li>{@link IMAGE_DECOMPOSE_FAILED} the decomposition process failed.</li>
 *         <li>{@link IMAGE_ALLOC_FAILED} memory allocation failed.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         </ul>
 * @release picture_native/OH_PictureNative_Release {outOwnedPicture}
 * @systemapi
 * @since 26.0.0
 */
Image_ErrorCode OH_PictureNative_DecomposeToPicture(OH_PixelmapNative *hdrPixelmap, OH_DecomposeOptions *options,
    OH_PictureNative **outOwnedPicture);

/**
 * @brief Converts an {@link OH_PictureNative} object to an ArkTS <b>Picture</b> object represented by a napi_value.
 * The returned ArkTS Picture object holds its own strong reference to the same underlying Picture as pictureNative.
 * This function does not copy the main image, auxiliary pictures, or metadata.
 * @param env [in] The N-API environment in which the ArkTS Picture object is created.
 *     This parameter must not be nullptr. This function must be called on the thread associated with env.
 * @param pictureNative [in] Pointer to the OH_PictureNative object to convert.
 *     The pointer must not be nullptr, and the object must contain a valid underlying Picture.
 *     This function does not release or take ownership of pictureNative.
 *     Releasing pictureNative after a successful conversion does not invalidate the created ArkTS Picture object.
 * @param outPictureNapi [out] Pointer to a napi_value that receives a handle to the created ArkTS Picture object.
 *     The pointer must not be nullptr. The output value is valid only when IMAGE_SUCCESS is returned.
 *     Do not use the output value if the conversion fails. The handle is subject to N-API handle-scope rules.
 *     The lifetime of the ArkTS Picture object is governed by its release API and the runtime's garbage collection.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the conversion is successful.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} if env, pictureNative, or outPictureNapi is nullptr.</li>
 *         <li>{@link IMAGE_UNKNOWN_ERROR} if creation of the ArkTS Picture object fails.</li>
 *         <li>{@link OH_IMAGE_ERROR_NOT_SYSTEM_APPLICATION} if system API is called by a non-system application.</li>
 *         </ul>
 * @systemapi
 * @since 26.0.1
 */
Image_ErrorCode OH_PictureNative_ConvertPictureNativeToNapi(napi_env env, OH_PictureNative *pictureNative,
    napi_value *outPictureNapi);

/**
 * @brief Converts an ArkTS <b>Picture</b> object represented by a napi_value to an {@link OH_PictureNative} object.
 * The returned OH_PictureNative object and pictureNapi share the same underlying Picture object.
 * This function does not copy the main image, auxiliary pictures, or metadata.
 * @param env [in] The N-API environment to which pictureNapi belongs.
 *     This parameter must not be nullptr. This function must be called on the thread associated with env.
 * @param pictureNapi [in] A valid napi_value handle to the ArkTS Picture object to convert.
 *     The object must belong to env and must not have been explicitly released.
 *     This function does not release or take ownership of the input ArkTS Picture object.
 * @param outOwnedPictureNative [out] Pointer to an OH_PictureNative pointer variable that receives the newly created
 *     native object. The pointer must not be nullptr. The output variable is left unchanged on failure.
 *     The caller owns the OH_PictureNative object and must release it by calling {@link OH_PictureNative_Release} when
 *     it is no longer needed. Explicit release or garbage collection of the input ArkTS Picture object after a
 *     successful conversion does not invalidate the created OH_PictureNative object.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the operation is successful.</li>
 *         <li>{@link IMAGE_INVALID_PARAMETER} if env, pictureNapi, or outOwnedPictureNative is nullptr,
 *         pictureNapi is not an ArkTS Picture object, or the ArkTS Picture object has been released.</li>
 *         <li>{@link IMAGE_ALLOC_FAILED} if memory allocation fails.</li>
 *         <li>{@link IMAGE_UNKNOWN_ERROR} if an N-API operation fails while inspecting pictureNapi in env.</li>
 *         <li>{@link OH_IMAGE_ERROR_NOT_SYSTEM_APPLICATION} if a non-system application calls this system API.</li>
 *         </ul>
 * @release picture_native/OH_PictureNative_Release {outOwnedPictureNative}
 * @systemapi
 * @since 26.0.1
 */
Image_ErrorCode OH_PictureNative_ConvertPictureNativeFromNapi(napi_env env, napi_value pictureNapi,
    OH_PictureNative **outOwnedPictureNative);

#ifdef __cplusplus
};
#endif
/** @} */
#endif //INTERFACES_KITS_NATIVE_INCLUDE_IMAGE_PICTURE_NATIVE_H_

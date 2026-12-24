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
 * @file image_packer_native.h
 *
 * @brief The file declares the APIs for image encoding.
 * 
 * @library libimage_packer.so
 * @kit ImageKit
 * @syscap SystemCapability.Multimedia.Image.ImagePacker
 * @since 12
 */

#ifndef INTERFACES_KITS_NATIVE_INCLUDE_IMAGE_IMAGE_PACKER_NATIVE_H_
#define INTERFACES_KITS_NATIVE_INCLUDE_IMAGE_IMAGE_PACKER_NATIVE_H_
#include <stdbool.h>

#include "image_common.h"
#include "image_source_native.h"
#include "pixelmap_native.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief The struct describes the image packer, which is used to perform operations related to an image packer.
 * 
 * @since 12
 */
struct OH_ImagePackerNative;
typedef struct OH_ImagePackerNative OH_ImagePackerNative;

/**
 * @brief OH_PackingOptions is an image encoding option struct encapsulated at the native layer. It cannot be
 * manipulated directly; instead, functions shall be called to create and release the struct, and operate on its
 * specific fields.
 * 
 * @since 12
 */
struct OH_PackingOptions;
typedef struct OH_PackingOptions OH_PackingOptions;

/**
 * @brief OH_PackingOptionsForSequence is an image sequence encoding option struct encapsulated at the native layer. It
 * cannot be manipulated directly; instead, functions shall be called to create and release the struct, and operate on
 * its specific fields.
 * 
 * @since 18
 */
struct OH_PackingOptionsForSequence;

/**
 * @brief OH_PackingOptionsForSequence is an image sequence encoding option struct encapsulated at the native layer. It
 * cannot be manipulated directly; instead, functions shall be called to create and release the struct, and operate on
 * its specific fields.
 * 
 * @since 18
 */
typedef struct OH_PackingOptionsForSequence OH_PackingOptionsForSequence;

/**
 * @brief Enumerates the dynamic range for encoding.
 * 
 * @since 12
 */
typedef enum {
    /**
     * Packing according to the content of the image.
     */
    IMAGE_PACKER_DYNAMIC_RANGE_AUTO = 0,
    /**
     * Packing to standard dynamic range.
     */
    IMAGE_PACKER_DYNAMIC_RANGE_SDR = 1,
} IMAGE_PACKER_DYNAMIC_RANGE;

/**
 * @brief Creates the pointer to an OH_PackingOptions struct.
 * 
 * @param options Double pointer to the OH_PackingOptions struct created.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link IMAGE_BAD_PARAMETER} options is nullptr.</li>
 *         </ul>
 * @release image_packer_native/OH_PackingOptions_Release {options}
 * @since 12
 */
Image_ErrorCode OH_PackingOptions_Create(OH_PackingOptions **options);

/**
* @brief Gets the MIME type in the encoding parameter. The format.data obtained through this interface does not contain
* the character string terminator '\ 0'. Exercise caution when running this command. <br>Restriction: Both options and
* format cannot be null pointers. If the value of format->size is not 0, the value of format->size must be greater than
* or equal to the length of the current MIME type. When the interface returns a failure, format.data should not be
* read. <br>Resource management: After the interface is successfully executed, the format.data is allocated by the
* interface. After the interface is used, the caller should use free() to release the format.data. The format.data
* returned by this interface does not end with the character string terminator '\ 0'. To process the character string
* as a C character string, you are advised to use {@link OH_PackingOptions_GetMimeTypeWithNull}.
* @param options Pointer to OH_PackingOptions to be operated.
* @param format Image format. The format does not need to be manually initialized. The system allocates memory, but
*     the memory must be released after use. <br>The format.data obtained through this interface does not contain the
*     character string terminator '\ 0'. Check whether the actual data length exceeds the length of the applied buffer.
* @return <ul>
*     <li>{@link IMAGE_SUCCESS} Execution succeeded. </li>
*     <li>{@link IMAGE_BAD_PARAMETER} The parameter is incorrect. </li>
*     <li>{@link IMAGE_ALLOC_FAILED} Memory allocation failed. </li>
*     <li>{@link IMAGE_COPY_FAILED} Memory copy failed. </li>
*     </ul>
* @concurrency unsafe
* @since 12
*/
Image_ErrorCode OH_PackingOptions_GetMimeType(OH_PackingOptions *options,
    Image_MimeType *format);

/**
* @brief Obtains the MIME type in the packing options. The output **format.data** ends with the string terminator **\0**.
*
* @param options Pointer to an OH_PackingOptions struct.
* @param format Pointer to the MIME type.
* @return {@link IMAGE_SUCCESS} if the execution is successful.
*     <br>{@link IMAGE_PACKER_INVALID_PARAMETER} if options or format is nullptr.
* @concurrency unsafe
* @since 19
*/
Image_ErrorCode OH_PackingOptions_GetMimeTypeWithNull(OH_PackingOptions *options,
    Image_MimeType *format);

/**
 * @brief Sets the MIME type. <br>Application scenario: This parameter is used to set the target encoding format of
 * OH_PackingOptions. Before using OH_PackingOptions to encode ImageSource, PixelMap, or Picture, you must call this
 * interface to set the MIME type. If the MIME type is not set, the encoding interface returns a parameter error.
 * <br>The options, format, and format->data cannot be null pointers, and format->size must be greater than 0. The MIME
 * type required for subsequent encoding should be set. For API 20 or later, you can query the image formats supported
 * by encoding by calling {@link OH_ImagePackerNative_GetSupportedFormats}. <br>Resource management: The interface
 * copies the input MIME data and does not hold the format->data pointer transferred by the invoker. After the interface
 * is returned, the invoker still needs to manage the life cycle of the format.
 * @param options Pointer to OH_PackingOptions to be operated.
 * @param format
 * @return <ul>
 *     <li>{@link IMAGE_SUCCESS} Execution succeeded. </li>
 *     <li>{@link IMAGE_BAD_PARAMETER} The parameter is incorrect. </li>
 *     <li>{@link IMAGE_ALLOC_FAILED} Memory allocation failed. </li>
 *     <li>{@link IMAGE_COPY_FAILED} Memory copy failed. </li>
 *     </ul>
 * @concurrency unsafe
 * @since 12
 */
Image_ErrorCode OH_PackingOptions_SetMimeType(OH_PackingOptions *options,
    Image_MimeType *format);

/**
 * @brief Obtains the encoding quality.
 * 
 * @param options Pointer to an OH_PackingOptions struct.
 * @param quality Pointer to the encoding quality.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr, or quality is nullptr.
 * @concurrency unsafe
 * @since 12
 */
Image_ErrorCode OH_PackingOptions_GetQuality(OH_PackingOptions *options,
    uint32_t *quality);

/**
 * @brief Sets the encoding quality.
 * 
 * @param options Pointer to an OH_PackingOptions struct.
 * @param quality Encoding quality.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr.
 * @concurrency unsafe
 * @since 12
 */
Image_ErrorCode OH_PackingOptions_SetQuality(OH_PackingOptions *options,
    uint32_t quality);

/**
 * @brief Obtains the **needsPackProperties** parameter in the OH_PackingOptions struct.
 * 
 * @param options Pointer to an OH_PackingOptions struct.
 * @param needsPackProperties Whether to encode image property information (for example, Exif). The values include **true**
 * (yes) and **false** (no).
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr, or needsPackProperties is nullptr.
 * @concurrency unsafe
 * @since 12
 */
Image_ErrorCode OH_PackingOptions_GetNeedsPackProperties(OH_PackingOptions *options,
    bool *needsPackProperties);

/**
 * @brief Sets the **needsPackProperties** parameter in the OH_PackingOptions struct.
 * 
 * @param options Pointer to an OH_PackingOptions struct.
 * @param needsPackProperties Whether to encode image property information (for example, Exif). The values include **true**
 * (yes) and **false** (no).
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr.
 * @concurrency unsafe
 * @since 12
 */
Image_ErrorCode OH_PackingOptions_SetNeedsPackProperties(OH_PackingOptions *options,
    bool needsPackProperties);

/**
 * @brief Obtains the **needsPackDfxData** parameter in the OH_PackingOptions struct.
 * @systemapi
 * @param options Pointer to an OH_PackingOptions struct.
 * @param needsPackDfxData Whether to encode image DFX data. The values include **true** (yes) and **false** (no).
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link IMAGE_PACKER_INVALID_PARAMETER} options or needsPackDfxData is nullptr.</li>
 *         </ul>
 * @concurrency unsafe
 * @since 26.0.0
 */
Image_ErrorCode OH_PackingOptions_GetNeedsPackDfxData(OH_PackingOptions *options,
    bool *needsPackDfxData);

/**
 * @brief Sets the **needsPackDfxData** parameter in the OH_PackingOptions struct.
 * @systemapi
 * @param options Pointer to an OH_PackingOptions struct.
 * @param needsPackDfxData Whether to encode image DFX data. The values include **true** (yes) and **false** (no).
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link IMAGE_PACKER_INVALID_PARAMETER} options is nullptr.</li>
 *         </ul>
 * @concurrency unsafe
 * @since 26.0.0
 */
Image_ErrorCode OH_PackingOptions_SetNeedsPackDfxData(OH_PackingOptions *options,
    bool needsPackDfxData);

/**
 * @brief Sets the C2PA data size in the OH_PackingOptions structure to reserve the C2PA data space in the encoded
 * streams.
 * @systemapi
 * @param options [in] Pointer to the OH_PackingOptions structure, which cannot be null.
 * @param c2paDataSize [in] Size of the reserved space for C2PA data. The maximum value is 4, 194, and 304. The unit
 *     is byte. The default value is 0, indicating that no C2PA data space is reserved.
 * @return <ul>
 * <li>{@linkImage_SUCCESS} is returned if the operation is successful. </li>
 * <li>If a non-system application calls this system API, 202 is returned. </li>
 * Returns <li>{@link IMAGE_PACKER_INVALID_PARAMETER} if options is NULL. </li>
 * </ul>
 * @concurrency unsafe
 * @since 26.1.0
 */
Image_ErrorCode OH_PackingOptions_SetC2paDataSize(OH_PackingOptions *options, uint32_t c2paDataSize);

/**
 * @brief Obtains the C2PA data size in the OH_PackingOptions structure, in bytes.
 * @systemapi
 * @param options [in] Pointer to the OH_PackingOptions structure, which cannot be null.
 * @param c2paDataSize [out] Pointer to the size of the obtained C2PA data. The value cannot be null.
 * If the function fails, the value of c2paDataSize remains unchanged.
 * @return <ul>
 * <li>{@linkImage_SUCCESS} is returned if the operation is successful. </li>
 * <li>If a non-system application calls this system API, 202 is returned. </li>
 * Returns <li>{@link IMAGE_PACKER_INVALID_PARAMETER} if options or c2paDataSize is NULL. </li>
 * </ul>
 * @concurrency unsafe
 * @since 26.1.0
 */
Image_ErrorCode OH_PackingOptions_GetC2paDataSize(const OH_PackingOptions *options, uint32_t *c2paDataSize);

/**
 * @brief Obtains the desired dynamic range during encoding.
 *
 * @param options Pointer to an OH_PackingOptions struct.
 * @param desiredDynamicRange Desired dynamic range. For details about the available options, see {@link IMAGE_PACKER_DYNAMIC_RANGE}
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr, or desiredDynamicRange is nullptr.
 * @since 12
 * @concurrency unsafe
 */
Image_ErrorCode OH_PackingOptions_GetDesiredDynamicRange(OH_PackingOptions *options, int32_t* desiredDynamicRange);

/**
 * @brief Sets the desired dynamic range during encoding.
 * 
 * @param options Pointer to an OH_PackingOptions struct.
 * @param desiredDynamicRange Desired dynamic range. For details about the available options, see
 * {@link IMAGE_PACKER_DYNAMIC_RANGE}.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr.
 * @concurrency unsafe
 * @since 12
 */
Image_ErrorCode OH_PackingOptions_SetDesiredDynamicRange(OH_PackingOptions *options, int32_t desiredDynamicRange);

/**
 * @brief Releases the pointer to an OH_PackingOptions struct.
 * 
 * @param options Pointer to an OH_PackingOptions struct.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr.
 * @since 12
 */
Image_ErrorCode OH_PackingOptions_Release(OH_PackingOptions *options);

/**
 * @brief Creates the pointer to an OH_PackingOptionsForSequence struct.
 * 
 * @param options Double pointer to OH_PackingOptionsForSequence.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr.
 * @since 18
 */
Image_ErrorCode OH_PackingOptionsForSequence_Create(OH_PackingOptionsForSequence **options);

/**
 * @brief Sets the number of frames for image sequence encoding.
 * 
 * @param options Pointer to OH_PackingOptionsForSequence.
 * @param frameCount Number of frames.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr.
 * @concurrency unsafe
 * @since 18
 */
Image_ErrorCode OH_PackingOptionsForSequence_SetFrameCount(OH_PackingOptionsForSequence *options,
    uint32_t frameCount);

/**
 * @brief Obtains the number of frames for image sequence encoding.
 * 
 * @param options Pointer to OH_PackingOptionsForSequence.
 * @param frameCount Pointer to the number of frames.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options or frameCount is nullptr.
 * @concurrency unsafe
 * @since 18
 */
Image_ErrorCode OH_PackingOptionsForSequence_GetFrameCount(OH_PackingOptionsForSequence *options,
    uint32_t *frameCount);

/**
 * @brief Sets the delay time array for image sequence encoding.
 * 
 * @param options Pointer to OH_PackingOptionsForSequence.
 * @param delayTimeList Pointer to the delay time array.
 * @param delayTimeListLength Length of the delay time array.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options or delayTimeList is nullptr.
 * @concurrency unsafe
 * @since 18
 */
Image_ErrorCode OH_PackingOptionsForSequence_SetDelayTimeList(OH_PackingOptionsForSequence *options,
    int32_t *delayTimeList, size_t delayTimeListLength);

/**
 * @brief Obtains the delay time array for image sequence encoding.
 * 
 * @param options Pointer to OH_PackingOptionsForSequence.
 * @param delayTimeList Pointer to the delay time array.
 * @param delayTimeListLength Length of the delay time array.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options or delayTimeList is nullptr.
 * @concurrency unsafe
 * @since 18
 */
Image_ErrorCode OH_PackingOptionsForSequence_GetDelayTimeList(OH_PackingOptionsForSequence *options,
    int32_t *delayTimeList, size_t delayTimeListLength);

/**
 * @brief Sets the disposal type array for image sequence encoding.
 * 
 * @param options Pointer to OH_PackingOptionsForSequence.
 * @param disposalTypes Pointer to an array that defines how each image frame transitions. If the array length is less
 *     than **frameCount**, the last value in the array will be used for the remaining frames. The values can be:
 *     **0**: No operation is required.
 *     **1**: Keeps the image unchanged.
 *     **2**: Restores the background color.
 *     **3**: Restores to the previous state.
 * @param disposalTypesLength Length of the disposal type array.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options or disposalTypes is nullptr.
 * @concurrency unsafe
 * @since 18
 */
Image_ErrorCode OH_PackingOptionsForSequence_SetDisposalTypes(OH_PackingOptionsForSequence *options,
    uint32_t *disposalTypes, size_t disposalTypesLength);

/**
 * @brief Obtains the disposal type array for image sequence encoding.
 * 
 * @param options Pointer to OH_PackingOptionsForSequence.
 * @param disposalTypes Pointer to the disposal type array.
 * @param disposalTypesLength Length of the disposal type array.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options or disposalTypes is nullptr.
 * @concurrency unsafe
 * @since 18
 */
Image_ErrorCode OH_PackingOptionsForSequence_GetDisposalTypes(OH_PackingOptionsForSequence *options,
    uint32_t *disposalTypes, size_t disposalTypesLength);

/**
 * @brief Sets the number of loops for image sequence encoding. The value range is [0, 65535], where **0** means an
 * infinite loop. If this field is not carried, loop playback is not performed.
 * 
 * @param options Pointer to OH_PackingOptionsForSequence .
 * @param loopCount Number of loops.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr.
 * @concurrency unsafe
 * @since 18
 */
Image_ErrorCode OH_PackingOptionsForSequence_SetLoopCount(OH_PackingOptionsForSequence *options, uint32_t loopCount);

/**
 * @brief Obtains the number of loops for image sequence encoding.
 * 
 * @param options Pointer to OH_PackingOptionsForSequence.
 * @param loopCount Pointer to the number of loops.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options or loopCount is nullptr.
 * @concurrency unsafe
 * @since 18
 */
Image_ErrorCode OH_PackingOptionsForSequence_GetLoopCount(OH_PackingOptionsForSequence *options, uint32_t *loopCount);

/**
 * @brief Releases the pointer to an OH_PackingOptionsForSequence struct.
 * 
 * @param options Pointer to OH_PackingOptionsForSequence.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} options is nullptr.
 * @since 18
 */
Image_ErrorCode OH_PackingOptionsForSequence_Release(OH_PackingOptionsForSequence *options);

/**
 * @brief Creates the pointer to an OH_ImagePackerNative struct.
 * 
 * @param imagePacker Double pointer to OH_ImagePackerNative.
 * @return <ul>
 *         <li>{@link IMAGE_SUCCESS} if the execution is successful.</li>
 *         <li>{@link IMAGE_BAD_PARAMETER} imagePacker is nullptr.</li>
 *         </ul>
 * @release image_packer_native/OH_ImagePackerNative_Release {imagePacker}
 * @since 12
 */
Image_ErrorCode OH_ImagePackerNative_Create(OH_ImagePackerNative **imagePacker);

/**
 * @brief 
 * @param imagePacker Pointer to OH_ImagePackerNative to be operated.
 * @param imagePacker Pointer to OH_ImagePackerNative to be operated.
 * @param options Encoding option parameter.
 * @param imageSource Pointer to the ImageSource used for encoding.
 * @param outData Buffer for storing the output data of packed images.
 * @param size Size of the buffer for storing the output data of packed images.
 * @return <ul>
 *     <li>{@link IMAGE_SUCCESS} Execution succeeded. </li>
 *     <li>{@link IMAGE_BAD_PARAMETER} The parameter is incorrect. </li>
 *     <li>{@link IMAGE_ENCODE_FAILED} Encoding failed. </li>
 *     </ul>
 * @concurrency unsafe
 * @since 12
 */
Image_ErrorCode OH_ImagePackerNative_PackToDataFromImageSource(OH_ImagePackerNative *imagePacker,
    OH_PackingOptions *options, OH_ImageSourceNative *imageSource, uint8_t *outData, size_t *size);

/**
 * @brief Encodes the PixelMap to data in the specified format. <br>Application scenario: This method is applicable to
 * encoding the decoded, edited, drawn, or algorithm-processed PixelMap into memory data in JPEG, PNG, or WebP format
 * for uploading, caching, or writing files. <br>The imagePacker, options, pixelmap, outData, and size cannot be null
 * pointers. Before invoking, *size must be set to the capacity of outData. When the interface returns a failure, the
 * content in outData or the size output value should not be used. <br>Resource management: The outData is applied for
 * and released by the invoking party. Before calling, *size should be set to the size of the outData writable buffer.
 * After the interface is called successfully, *size is updated to the length of the actually written encoded data. The
 * life cycles of imagePacker, options, and pixelmap are still managed by the caller. This API does not release these
 * objects.
 * @param imagePacker Pointer to OH_ImagePackerNative to be operated.
 * @param options Encoding option parameter.
 * @param pixelmap 
 * @param outData Buffer for storing the output data of packed images.
 * @param size Size of the buffer for storing the output data of packed images.
 * @return <ul>
 *     <li>{@link IMAGE_SUCCESS} Execution succeeded. </li>
 *     <li>{@link IMAGE_BAD_PARAMETER} The parameter is incorrect. </li>
 *     <li>{@link IMAGE_ENCODE_FAILED} Encoding failed. </li>
 *     </ul>
 * @concurrency unsafe
 * @since 12
 */
Image_ErrorCode OH_ImagePackerNative_PackToDataFromPixelmap(OH_ImagePackerNative *imagePacker,
    OH_PackingOptions *options, OH_PixelmapNative *pixelmap, uint8_t *outData, size_t *size);

/**
 * @brief Encodes a picture into data in a specified format. <br>The imagePacker, options, picture, outData, and size
 * cannot be null pointers. Before calling, *size should be set to the capacity of outData. When the interface returns a
 * failure, the content in outData or the size output value should not be used. <br>Resource management: The outData is
 * applied for and released by the invoking party. Before calling, *size should be set to the size of the outData
 * writable buffer. After the interface is called successfully, *size is updated to the length of the actually written
 * encoded data. The life cycles of imagePacker, options, and picture are still managed by the caller. This API does not
 * release these objects.
 *
 * @param imagePacker Pointer to OH_ImagePackerNative to be operated.
 * @param options Encoding option parameter.
 * @param picture Pointer to the picture used for encoding.
 * @param outData Buffer for storing the output data of packed images.
 * @param size Size of the buffer for storing the output data of packed images.
 * @return <ul>
 *     <li>{@link IMAGE_SUCCESS} Execution succeeded. </li>
 *     <li>{@link IMAGE_BAD_PARAMETER} The parameter is incorrect. </li>
 *     <li>{@link IMAGE_ENCODE_FAILED} Encoding failed. </li>
 *     </ul>
 * @concurrency unsafe
 * @since 13
 */
Image_ErrorCode OH_ImagePackerNative_PackToDataFromPicture(OH_ImagePackerNative *imagePacker,
    OH_PackingOptions *options, OH_PictureNative *picture, uint8_t *outData, size_t *size);

/**
 * @brief Encodes a PixelMap sequence into data. <br>Application scenario: This scenario is applicable to encoding
 * multiple frames of PixelMap into GIF animation. Before encoding, you need to set parameters such as the number of
 * frames, delay time, and number of cycles by calling {@link OH_PackingOptionsForSequence}. <br>Restriction: When an
 * interface returns a failure, the content in outData or outDataSize should not be used. <br>Resource management: The
 * outData is applied for and released by the invoking party. The life cycle of the PixelMap objects in imagePacker,
 * options, and pixelmapSequence is still managed by the caller. This API does not release these objects.
 * @param imagePacker Pointer to OH_ImagePackerNative to be operated. The value cannot be NULL.
 * @param options Encoding option parameter, which cannot be null. The value of frameCount must be greater than 0.
 *     You need to set a valid delayTimeList. The value of loopCount ranges from 0 to 65535. Each delay in delayTimeList
 *     must be greater than 0 and less than or equal to 65535. The unit is 10 ms. Each value in disposalTypes must be
 *     less than or equal to 3.
 * @param pixelmapSequence Pointer to the PixelMap sequence used for encoding. The value cannot be NULL. The
 *     PixelMap pointer in the array is not allowed to be NULL.
 * @param sequenceLength Length of the PixelMap sequence used for encoding. The value must be greater than 0.
 * @param outData Buffer for storing encoded output data. The value cannot be NULL.
 * @param outDataSize Pointer to the size of the output buffer, in bytes. Before calling, *outDataSize should be set
 *     to the size of the outData writeable buffer. After the interface is called successfully, *outDataSize is updated
 *     to the length of the actually written encoded data.
 * @return <ul>
 *     <li>{@link IMAGE_SUCCESS} Execution succeeded. </li>
 *     <li>{@link IMAGE_BAD_PARAMETER} The parameter is incorrect. </li>
 *     <li>{@link IMAGE_ENCODE_FAILED} Encoding failed. </li>
 *     </ul>
 * @concurrency unsafe
 * @since 18
 */
Image_ErrorCode OH_ImagePackerNative_PackToDataFromPixelmapSequence(OH_ImagePackerNative *imagePacker,
    OH_PackingOptionsForSequence *options, OH_PixelmapNative **pixelmapSequence,
    size_t sequenceLength, uint8_t *outData, size_t *outDataSize);

/**
 * @brief 
 * @param imagePacker Pointer to OH_ImagePackerNative to be operated.
 * @param options 
 * @param imageSource Pointer to the ImageSource used for encoding.
 * @param fd Writable file descriptor, opened and closed by the caller.
 * @return <ul>
 *     <li>{@link IMAGE_SUCCESS} Execution succeeded. </li>
 *     <li>{@link IMAGE_BAD_PARAMETER} The parameter is incorrect. </li>
 *     <li>{@link IMAGE_ENCODE_FAILED} Encoding failed. </li>
 *     </ul>
 * @concurrency unsafe
 * @since 12
 */
Image_ErrorCode OH_ImagePackerNative_PackToFileFromImageSource(OH_ImagePackerNative *imagePacker,
    OH_PackingOptions *options, OH_ImageSourceNative *imageSource, int32_t fd);

/**
 * @brief Encode a PixelMap into a file. <br>Application scenario: This scenario is applicable to saving the processed
 * PixelMap as a file. Compared with {@link OH_ImagePackerNative_PackToDataFromPixelmap}, this interface does not
 * require the caller to allocate the output data buffer in advance. <br>Restrictions: The imagePacker, options, and
 * pixelmap cannot be null pointers. The fd must be a writable file descriptor. <br>Resource management: The fd must be
 * a writable file descriptor. The caller is responsible for opening and closing the file descriptor. The interface does
 * not release imagePacker, options, or pixelmap.
 *
 * @param imagePacker Pointer to OH_ImagePackerNative to be operated.
 * @param options 
 * @param pixelmap 
 * @param fd Writable file descriptor.
 * @return <ul>
 *     <li>{@link IMAGE_SUCCESS} Execution succeeded. </li>
 *     <li>{@link IMAGE_BAD_PARAMETER} The parameter is incorrect. </li>
 *     <li>{@link IMAGE_ENCODE_FAILED} Encoding failed. </li>
 *     </ul>
  * @concurrency unsafe
  * @since 12
 */
Image_ErrorCode OH_ImagePackerNative_PackToFileFromPixelmap(OH_ImagePackerNative *imagePacker,
    OH_PackingOptions *options, OH_PixelmapNative *pixelmap, int32_t fd);

/**
 * @brief 
 * @param imagePacker Pointer to OH_ImagePackerNative to be operated.
 * @param options 
 * @param picture Pointer to the picture used for encoding.
 * @param fd Writable file descriptor.
 * @return <ul>
 *     <li>{@link IMAGE_SUCCESS} Execution succeeded. </li>
 *     <li>{@link IMAGE_BAD_PARAMETER} The parameter is incorrect. </li>
 *     <li>{@link IMAGE_ENCODE_FAILED} Encoding failed. </li>
 *     </ul>
 * @concurrency unsafe
 * @since 13
 */
Image_ErrorCode OH_ImagePackerNative_PackToFileFromPicture(OH_ImagePackerNative *imagePacker,
    OH_PackingOptions *options, OH_PictureNative *picture, int32_t fd);

/**
 * @brief Encodes a PixelMap sequence into a file. <br> usage restriction: When an interface returns a failure message,
 * the content in the target file cannot be used. <br>Resource management: The caller is responsible for enabling and
 * disabling the FD. The interface does not release the PixelMap object in imagePacker, options, or pixelmapSequence.
 * @param imagePacker Pointer to OH_ImagePackerNative to be operated. The value cannot be NULL.
 * @param options Encoding option parameter, which cannot be null. The value of frameCount must be greater than 0.
 *     You need to set a valid delayTimeList. The value of loopCount ranges from 0 to 65535. Each delay time in the
 *     delayTimeList must be greater than 0 and no more than 65535. Each value in disposalTypes must be less than or
 *     equal to 3.
 * @param pixelmapSequence 	Pointer to the Pixelmap sequence used for encoding. The value cannot be NULL. The
 *     Pixelmap pointer used for encoding in an array is not allowed to be NULL.
 * @param sequenceLength Length of the Pixelmap sequence used for encoding. The value must be greater than 0.
 * @param fd Writable file descriptor.
 * @return <ul>
 *     <li>{@link IMAGE_SUCCESS} Execution succeeded. </li>
 *     <li>{@link IMAGE_BAD_PARAMETER} The parameter is incorrect. </li>
 *     <li>{@link IMAGE_ENCODE_FAILED} Encoding failed. </li>
 *     </ul>
 * @concurrency unsafe
 * @since 18
 */
Image_ErrorCode OH_ImagePackerNative_PackToFileFromPixelmapSequence(OH_ImagePackerNative *imagePacker,
    OH_PackingOptionsForSequence *options, OH_PixelmapNative **pixelmapSequence, size_t sequenceLength, int32_t fd);

/**
 * @brief Releases the pointer to an OH_ImagePackerNative struct.
 * 
 * @param imagePacker Pointer to OH_ImagePackerNative.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_BAD_PARAMETER} imagePacker is nullptr.
 * @since 12
 */
Image_ErrorCode OH_ImagePackerNative_Release(OH_ImagePackerNative *imagePacker);

/**
 * @brief Obtains the supported image formats that can be encoded.
 * 
 * @param supportedFormats Double pointer to the supported image formats.
 * @param length Pointer to the size of the array.
 * @return {@link IMAGE_SUCCESS} if the execution is successful.
 *     <br>{@link IMAGE_PACKER_INVALID_PARAMETER} if <b>supportedFormats</b> or <b>length</b> is empty.
 * @concurrency unsafe
 * @since 20
 */
Image_ErrorCode OH_ImagePackerNative_GetSupportedFormats(Image_MimeType** supportedFormats, size_t* length);

#ifdef __cplusplus
};
#endif
/** @} */
#endif // INTERFACES_KITS_NATIVE_INCLUDE_IMAGE_IMAGE_PACKER_NATIVE_H_
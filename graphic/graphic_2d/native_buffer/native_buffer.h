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
 * @brief Provides the NativeBuffer function. Through the interfaces provided by the, you can apply for, use, query
 * attributes, and release shared memory.
 *
 * @since 9
 */

/**
 * @file native_buffer.h 
 *
 * @brief Defines the functions for obtaining and using the NativeBuffer. Provides capabilities such as native buffer
 * creation and allocation, reference counting management, ION memory mapping, attribute configuration and query, color
 * space and metadata setting, and cross-process serialization transmission. It applies to scenarios such as graphics
 * rendering, image processing, and cross-process buffer sharing, helping developers efficiently manage graphics data
 * and prevent memory leakage.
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
 * @brief Usage of OH_NativeBuffer.
 *
 * @since 10
 */
typedef enum OH_NativeBuffer_Usage {
    /** @brief The CPU is readable.*/
    NATIVEBUFFER_USAGE_CPU_READ = (1ULL << 0),
    /** @brief The CPU is writable.*/
    NATIVEBUFFER_USAGE_CPU_WRITE = (1ULL << 1),
    /** @brief Direct memory access buffer.*/
    NATIVEBUFFER_USAGE_MEM_DMA = (1ULL << 3),
    /**
     * @brief Indicates the media memory area cache.
     * @since 20
     */
    NATIVEBUFFER_USAGE_MEM_MMZ_CACHE = (1ULL << 5),
    /**
     * @brief The GPU is writable.
     * @since 12
     */
    NATIVEBUFFER_USAGE_HW_RENDER = (1ULL << 8),
    /**
     * @brief GPU readable.
     * @since 12
     */
    NATIVEBUFFER_USAGE_HW_TEXTURE = (1ULL << 9),
    /**
     * @brief The CPU can be mapped directly.
     * @since 12
     */
    NATIVEBUFFER_USAGE_CPU_READ_OFTEN = (1ULL << 16),
    /**
     * @brief 512-byte alignment.
     * @since 12
     */
    NATIVEBUFFER_USAGE_ALIGNMENT_512 = (1ULL << 18)
} OH_NativeBuffer_Usage;

/**
 * @brief Color gamut of OH_NativeBuffer.
 *
 * @since 12
 */
typedef enum OH_NativeBuffer_ColorGamut {
    /** @brief Default gamut format.*/
    NATIVEBUFFER_COLOR_GAMUT_NATIVE = 0,
    /** @brief Standard BT601 color gamut format.*/
    NATIVEBUFFER_COLOR_GAMUT_STANDARD_BT601 = 1,
    /** @brief Standard BT709 color gamut format.*/
    NATIVEBUFFER_COLOR_GAMUT_STANDARD_BT709 = 2,
    /** @brief DCI P3 color gamut format.*/
    NATIVEBUFFER_COLOR_GAMUT_DCI_P3 = 3,
    /** @brief Indicates the SRGB color gamut format.*/
    NATIVEBUFFER_COLOR_GAMUT_SRGB = 4,
    /** @brief Adobe RGB color gamut format.*/
    NATIVEBUFFER_COLOR_GAMUT_ADOBE_RGB = 5,
    /** @brief Display P3 color gamut format.*/
    NATIVEBUFFER_COLOR_GAMUT_DISPLAY_P3 = 6,
    /** @brief BT2020 color gamut format.*/
    NATIVEBUFFER_COLOR_GAMUT_BT2020 = 7,
    /** @brief BT2100 PQ color gamut format.*/
    NATIVEBUFFER_COLOR_GAMUT_BT2100_PQ = 8,
    /** @brief BT2100 HLG color gamut format.*/
    NATIVEBUFFER_COLOR_GAMUT_BT2100_HLG = 9,
    /** @brief Display BT2020 color gamut format.*/
    NATIVEBUFFER_COLOR_GAMUT_DISPLAY_BT2020 = 10
} OH_NativeBuffer_ColorGamut;

/**
 * @brief Attribute configuration of OH_NativeBuffer, which is used to apply for a new OH_NativeBuffer instance or query
 * the attributes of an existing instance.
 *
 * @since 9
 */
typedef struct {
    /** @brief Width in pixels.*/
    int32_t width;
    /** @brief Height in pixels.*/
    int32_t height;
    /** @brief Pixel format. For details, see {@link OH_NativeBuffer_Format} enumeration.*/
    int32_t format;
    /** @brief Function description of the buffer. For details, see {@link OH_NativeBuffer_Usage} enumeration.*/
    int32_t usage;
    /**
     * @brief Output parameter, indicating the step of the local window buffer, in bytes.
     * @since 10
     */
    int32_t stride;
} OH_NativeBuffer_Config;

/**
 * @brief Information about the format of a single image plane.
 *
 * @since 12
 */
typedef struct {
    /** @brief Offset of the image plane, in bytes.*/
    uint64_t offset;
    /** @brief Distance from the first value in a row to the first value in the next row of an image, in bytes.*/
    uint32_t rowStride;
    /** @brief Distance from the first value in a column of an image to the first value in the next column, in bytes.*/
    uint32_t columnStride;
} OH_NativeBuffer_Plane;

/**
 * @brief Image plane format information of OH_NativeBuffer.
 *
 * @since 12
 */
typedef struct {
    /** @brief Number of different planes.*/
    uint32_t planeCount;
    /** @brief Image plane format information array.*/
    OH_NativeBuffer_Plane planes[4];
} OH_NativeBuffer_Planes;

/**
 * @brief Create an OH_NativeBuffer instance through OH_NativeBuffer_Config. A new OH_NativeBuffer instance is generated
 * each time you call OH_NativeBuffer_Config. This interface must be used together with the
 * {@link OH_NativeBuffer_Unreference} interface. Otherwise, memory leakage occurs. This interface is a non-thread-safe
 * interface.
 *
 * @param config [in] Pointer to the {@link OH_NativeBuffer_Config} type. It is used to set the attributes of
 *     OH_NativeBuffer, including the width, height, format, and usage.
 * @return If the creation is successful, a pointer to the {@link OH_NativeBuffer} structure instance is returned.
 *     Otherwise, NULL is returned.
 * @since 9
 */
OH_NativeBuffer* OH_NativeBuffer_Alloc(const OH_NativeBuffer_Config* config);

/**
 * @brief Increase the value of reference counting of the OH_NativeBuffer object by 1. This interface must be used
 * together with the {@link OH_NativeBuffer_Unreference} interface. Otherwise, memory leakage occurs. This interface is
 * a non-thread-safe interface.
 *
 * @param buffer [in] A pointer to the {@link OH_NativeBuffer} instance.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the buffer is a null pointer, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     </ul>
 * @since 9
 */
int32_t OH_NativeBuffer_Reference(OH_NativeBuffer *buffer);

/**
 * @brief The value of reference counting of the OH_NativeBuffer object is decreased by 1. When the reference count is
 * 0, the NativeBuffer object is destructed. This interface is a non-thread-safe interface.
 *
 * @param buffer [in] A pointer to the {@link OH_NativeBuffer} instance.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the buffer is a null pointer, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     </ul>
 * @since 9
 */
int32_t OH_NativeBuffer_Unreference(OH_NativeBuffer *buffer);

/**
 * @brief Obtains the attributes of OH_NativeBuffer. This interface is a non-thread-safe interface.
 *
 * @param buffer [in] A pointer to the {@link OH_NativeBuffer} instance.
 * @param config [out] A pointer to {@link OH_NativeBuffer_Config}, which is used to receive the attributes of
 *     OH_NativeBuffer.
 * @since 9
 */
void OH_NativeBuffer_GetConfig(OH_NativeBuffer *buffer, OH_NativeBuffer_Config* config);

/**
 * @brief Map the ION memory corresponding to OH_NativeBuffer to the process space. Note that the usage of
 * OH_NativeBuffer that invokes this interface must contain the {@link NATIVEBUFFER_USAGE_CPU_READ} attribute.
 * Otherwise, stability problems may occur. For the OH_NativeBuffer applied for through {@link OH_NativeBuffer_Alloc},
 * ensure that the config.usage parameter contains NativeBUFFER_USAGE_CPU_READ. For OH_NativeBuffer converted by
 * {@link OH_NativeBuffer_FromNativeWindowBuffer}, ensure that the value of USAGE set by
 * {@link OH_NativeWindow_NativeWindowHandleOpt} contains NativeBUFFER_USAGE_CPU_READ before the original
 * OH_NativeWindowBuffer is applied. This interface must be used together with the {@link OH_NativeBuffer_Unmap}
 * interface. This interface is a non-thread-safe interface.
 *
 * @param buffer [in] A pointer to the {@link OH_NativeBuffer} instance.
 * @param virAddr [out] A secondary pointer that points to the address of the virtual memory mapped to the current
 *     process.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When buffer or virAddr is a null pointer, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>When memory mapping fails, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 9
 */
int32_t OH_NativeBuffer_Map(OH_NativeBuffer *buffer, void **virAddr);

/**
 * @brief Remove the ION memory corresponding to OH_NativeBuffer from the process space. This interface is a
 * non-thread-safe interface.
 *
 * @param buffer [in] A pointer to the {@link OH_NativeBuffer} instance.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the buffer is a null pointer, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>When memory mapping fails to be canceled, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 9
 */
int32_t OH_NativeBuffer_Unmap(OH_NativeBuffer *buffer);

/**
 * @brief Obtains the sequence number of the OH_NativeBuffer. This interface is a non-thread-safe interface.
 *
 * @param buffer [in] A pointer to the {@link OH_NativeBuffer} instance.
 * @return Returns the unique sequence number of the corresponding OH_NativeBuffer.
 * @since 9
 */
uint32_t OH_NativeBuffer_GetSeqNum(OH_NativeBuffer *buffer);

/**
 * @brief Map the multi-channel ION memory corresponding to OH_NativeBuffer to the process space. Note that the usage of
 * OH_NativeBuffer that invokes this interface must contain the {@link NATIVEBUFFER_USAGE_CPU_READ} attribute.
 * Otherwise, stability problems may occur. This interface is a non-thread-safe interface.
 *
 * @param buffer [in] A pointer to the {@link OH_NativeBuffer} instance.
 * @param virAddr [out] A secondary pointer that points to the address of the virtual memory mapped to the current
 *     process.
 * @param outPlanes [out] A pointer to all image plane format information.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li> When buffer, virAddr, or outPlanes is a null pointer, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned.
 *     </li>
 *     <li>When the buffer is not initialized, {@link NATIVE_ERROR_INVALID_OPERATION} is returned. </li>
 *     <li>When memory mapping fails or image plane information fails to be obtained, {@link NATIVE_ERROR_HDI_ERROR} is
 *     returned. </li>
 *     <li>When the internal display buffer fails to be obtained, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeBuffer_MapPlanes(OH_NativeBuffer *buffer, void **virAddr, OH_NativeBuffer_Planes *outPlanes);

/**
 * @brief Converts an OHNativeWindowBuffer instance to an OH_NativeBuffer instance. This interface is a non-thread-safe
 * interface.
 *
 * @param nativeWindowBuffer [in] A pointer to the {@link OHNativeWindowBuffer} instance.
 * @param buffer [out] A secondary pointer to the {@link OH_NativeBuffer} instance.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the nativeWindowBuffer or buffer is a null pointer, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned.
 *     </li>
 *     <li>When the conversion fails(*buffer is a null pointer), {@link NATIVE_ERROR_INVALID_OPERATION} is returned.
 *     </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeBuffer_FromNativeWindowBuffer(OHNativeWindowBuffer *nativeWindowBuffer, OH_NativeBuffer **buffer);

/**
 * @brief Sets color space attributes for OH_NativeBuffer. This interface is a non-thread-safe interface.
 *
 * @param buffer [in] A pointer to the {@link OH_NativeBuffer} instance.
 * @param colorSpace [in] color space set for OH_NativeBuffer. The value is obtained from
 *     {@link OH_NativeBuffer_ColorSpace}.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the buffer is null or the colorSpace is not supported, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is
 *     returned. </li>
 *     <li>When the HDI interface does not support the color space, {@link NATIVE_ERROR_UNSUPPORTED} is returned. </li>
 *     <li>When the color space fails to be set, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 11
 */
int32_t OH_NativeBuffer_SetColorSpace(OH_NativeBuffer *buffer, OH_NativeBuffer_ColorSpace colorSpace);

/**
 * @brief Obtains the OH_NativeBuffer color space attribute. This interface is a non-thread-safe interface.
 *
 * @param buffer [in] A pointer to the {@link OH_NativeBuffer} instance.
 * @param colorSpace [out] color space set for OH_NativeBuffer. The value is obtained from
 *     {@link OH_NativeBuffer_ColorSpace}.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the buffer or colorSpace is a null pointer, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>When the HDI interface fails to be invoked, {@link NATIVE_ERROR_UNSUPPORTED} is returned. </li>
 *     <li>When obtaining the color space fails or the color space cannot be identified, {@link NATIVE_ERROR_UNKNOWN} is
 *     returned. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeBuffer_GetColorSpace(OH_NativeBuffer *buffer, OH_NativeBuffer_ColorSpace *colorSpace);

/**
 * @brief Sets the metadata attribute value for OH_NativeBuffer. This interface is a non-thread-safe interface.
 *
 * @param buffer [in] A pointer to the {@link OH_NativeBuffer} instance.
 * @param metadataKey [in] Metadata type of OH_NativeBuffer. The value is obtained from
 *     {@link OH_NativeBuffer_MetadataKey}.
 * @param size [in] uint8_t vector size. For details about the value range, see {@link OH_NativeBuffer_MetadataKey}.
 * @param metadata [in] Pointer to the uint8_t vector.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>If the buffer or metadata is a null pointer, the size is less than or equal to 0 or greater than 3000, the
 *     metadataKey is OH_HDR_METADATA_TYPE, and the type is not supported,
 *     Return {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>When metadataKey is not supported or metadata fails to be set, {@link NATIVE_ERROR_UNKNOWN} is returned.
 *     </li>
 *     <li>If the HDI interface does not support the metadata, {@link NATIVE_ERROR_UNSUPPORTED} is returned. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeBuffer_SetMetadataValue(OH_NativeBuffer *buffer, OH_NativeBuffer_MetadataKey metadataKey,
    int32_t size, uint8_t *metadata);

/**
 * @brief Obtains the value of the OH_NativeBuffer metadata attribute. This interface is a non-thread-safe interface.
 *
 * @param buffer [in] A pointer to the {@link OH_NativeBuffer} instance.
 * @param metadataKey [in] Metadata type of OH_NativeBuffer. The value is obtained from
 *     {@link OH_NativeBuffer_MetadataKey}.
 * @param size [out] size of the uint8_t vector. For details about the value range, see
 *     {@link OH_NativeBuffer_MetadataKey}.
 * @param metadata [out] Level-2 pointer to the uint8_t vector. After the interface is successfully called, the
 *     caller must release the pointer by using delete[].
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When buffer, metadata, or size is null, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>{@link NATIVE_ERROR_UNKNOWN} is returned when metadataKey is not supported, metadata is empty, metadata type
 *     cannot be identified, or memory copy fails. </li>
 *     <li>If the HDI interface does not support the metadata, {@link NATIVE_ERROR_UNSUPPORTED} is returned. </li>
 *     </ul>
 * @since 12
 */
int32_t OH_NativeBuffer_GetMetadataValue(OH_NativeBuffer *buffer, OH_NativeBuffer_MetadataKey metadataKey,
    int32_t *size, uint8_t **metadata);

/**
 * @brief Map the ION memory corresponding to {@link OH_NativeBuffer} to the process space, permanently blocking the
 * incoming fenceFd. If the interface is successfully invoked, the interface is not blocked. If the input fenceFd is
 * abnormal, the interface is not blocked. If the interface returns OK, the system closes fenceFd. You do not need to
 * close fenceFd. Otherwise, you need to close fenceFd. This interface must be used together with the
 * {@link OH_NativeBuffer_Unmap} interface. Note that the usage of {@link OH_NativeBuffer} that invokes this interface
 * must contain the {@link NATIVEBUFFER_USAGE_CPU_READ} attribute. Otherwise, stability problems may occur. This
 * interface is a non-thread-safe interface.
 *
 * @param buffer [in] A pointer to the {@link OH_NativeBuffer} instance.
 * @param fenceFd [in] File descriptor handle, which is used for concurrent synchronization control.
 * @param virAddr [out] A second-level pointer that points to the address of the virtual memory mapped to the
 *     current process.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li> When buffer or virAddr is a null pointer or fenceFd is less than 0, {@link NATIVE_ERROR_INVALID_ARGUMENTS}
 *     is returned. </li>
 *     <li>When memory mapping fails, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 23
 */
int32_t OH_NativeBuffer_MapWaitFence(OH_NativeBuffer *buffer, int32_t fenceFd, void **virAddr);

/**
 * @brief Writes the OH_NativeBuffer object to the IPC serialization object. This interface is a non-thread-safe
 * interface.
 *
 * @param buffer [in] A pointer to the {@link OH_NativeBuffer} instance.
 * @param parcel [out] A pointer to the {@link OHIPCParcel} structure instance, which is used as an output parameter.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the buffer is null, parcel is null, or parcel is invalid, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is
 *     returned. </li>
 *     <li>When the IPC fails to send messages, {@link NATIVE_ERROR_BINDER_ERROR} is returned. </li>
 *     <li>When the bottom-layer interface fails to be invoked, {@link NATIVE_ERROR_API_FAILED} is returned. </li>
 *     </ul>
 * @since 23
 */
int32_t OH_NativeBuffer_WriteToParcel(OH_NativeBuffer* buffer, OHIPCParcel* parcel);

/**
 * @brief Reads the OH_NativeBuffer object from the IPC serialization object. This API creates an OH_NativeBuffer. When
 * the OH_NativeBuffer object is used up, developers need to use this API together with the
 * {@link OH_NativeBuffer_Unreference} API. Otherwise, memory leakage occurs. This interface is a non-thread-safe
 * interface.
 *
 * @param parcel [in] A pointer to the {@link OHIPCParcel} structure instance.
 * @param buffer [out] A level-2 pointer pointing to the {@link OH_NativeBuffer} structure instance, which is used
 *     as an output parameter.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When parcel is null, invalid, or buffer is null, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     <li>When deserialization fails, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 23
 */
int32_t OH_NativeBuffer_ReadFromParcel(OHIPCParcel* parcel, OH_NativeBuffer** buffer);

/**
 * @brief Check whether the system supports the input {@link OH_NativeBuffer_Config} configuration information,
 * including the width, height, format, and usage. This interface is a non-thread-safe interface.
 *
 * @param config [in] OH_NativeBuffer_Config structure instance.
 * @param isSupported [out] The value true indicates that the system supports the input OH_NativeBuffer_Config
 *     configuration. The value false indicates that the system does not support the input OH_NativeBuffer_Config
 *     configuration and is used as an output parameter.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When isSupported is a null pointer, {@link NATIVE_ERROR_INVALID_ARGUMENTS} is returned. </li>
 *     </ul>
 * @since 23
 */
int32_t OH_NativeBuffer_IsSupported(OH_NativeBuffer_Config config, bool* isSupported);

/**
 * @brief Map the multi-channel ION memory corresponding to OH_NativeBuffer to the process space, and obtain
 * OH_NativeBuffer_Config corresponding to OH_NativeBuffer. This interface is a non-thread-safe interface.
 *
 * @param buffer [in] A pointer to the {@link OH_NativeBuffer} structure instance.
 * @param virAddr [out] A level-2 pointer to the address of the virtual memory mapped to the current process, which
 *     is used as an output parameter.
 * @param config [out] A pointer to the {@link OH_NativeBuffer_Config} structure instance, which is used as an
 *     output parameter.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When buffer, virAddr, or config is a null pointer, or conversion to SurfaceBuffer fails,
 *     Return {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>When memory mapping fails, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 23
 */
int32_t OH_NativeBuffer_MapAndGetConfig(OH_NativeBuffer* buffer, void** virAddr, OH_NativeBuffer_Config* config);

/**
 * @brief Sets the name of the DMA buffer corresponding to OH_NativeBuffer, which is used to locate the buffer source
 * during memory leakage check. A DMA buffer(Direct Memory Access buffer, direct memory access buffer) is a memory that
 * allows shared access between multiple processes and multiple hardware. The graphics buffer corresponding to
 * OH_NativeBuffer is allocated based on the kernel DMA-BUF mechanism. This interface is a non-thread-safe interface.
 *
 * @param buffer [in] A pointer to the {@link OH_NativeBuffer} structure instance.
 * @param name [in] Name of the input DMA buffer. The value must start with a letter and contain only letters and
 *     digits. The length cannot exceed 64 bytes. <!--RP1-->Development board <!--RP1End--> supports a maximum of 31
 *     bytes.
 * @return <ul>
 *     <li>When the interface is successfully executed, {@link NATIVE_ERROR_OK} is returned. </li>
 *     <li>When the buffer or name is a null pointer, the name is empty or exceeds the length limit, the name contains
 *     invalid characters, the buffer handle is invalid, or the file descriptor is invalid,
 *     Returns {@link NATIVE_ERROR_INVALID_ARGUMENTS}. </li>
 *     <li>When setting the DMA buffer name fails, {@link NATIVE_ERROR_UNKNOWN} is returned. </li>
 *     </ul>
 * @since 26.0.1
 */
int32_t OH_NativeBuffer_SetDmaBufferName(OH_NativeBuffer *buffer, const char *name);

/**
 * @brief Obtains the frame-by-frame screen information recorded on {@link OH_NativeBuffer}. The screen information is
 * set by the production end on the window where the buffer is generated. The screen information is written through the
 * {@link OH_NATIVEWINDOW_SET_SCREEN_INFO} opcode of the {@link OH_NativeWindow_NativeWindowHandleOpt} interface and
 * written to the corresponding buffer along with the frame when {@link OH_NativeWindow_NativeWindowFlushBuffer} is
 * called.
 *
 * @param buffer [in] Pointer to the {@link OH_NativeBuffer} structure.
 * @param currentFrameRect [out] Pointer to the {@link OH_NativeBuffer_ScreenInfoRect} structure, which is used to
 *     return the offset and size of the valid region of the current frame in the buffer.
 * @param originalRect [out] Pointer to the {@link OH_NativeBuffer_ScreenInfoRect} structure, which is used to
 *     return the offset and size of the original picture in the buffer in the screen coordinate system.
 * @param angle [out] It is used to return the rotation angle of the current frame relative to the original picture.
 *     The unit is degree(°). The default value is -1.0, indicating that the rotation angle is not set.
 * @return When the screen information is obtained successfully, {@link NATIVE_ERROR_OK} is returned.<br>
 *     When buffer, currentFrameRect, originalRect, or angle is NULL, <br>
 *     Return {@link NATIVE_ERROR_INVALID_ARGUMENTS}.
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
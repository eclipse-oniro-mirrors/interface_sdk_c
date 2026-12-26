/*
 * Copyright (C) 2026 Huawei Device Co., Ltd.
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
 * @addtogroup CodecBase
 * @{
 *
 * @brief The CodecBase module provides variables, properties, and functions
 * for audio and video muxer, demuxer, and basic encoding and decoding functions.
 *
 * @since 9
 */
/**
 * @file native_avcodec_videobase.h
 *
 * @brief Declare the Native API used for basic video encoding and decoding functions,
 * as well as video-specific configurations and parameters.
 *
 * @kit AVCodecKit
 * @library libnative_media_codecbase.so
 * @syscap SystemCapability.Multimedia.Media.CodecBase
 * @since 26.0.0
 */

#ifndef NATIVE_AVCODEC_VIDEOBASE_H
#define NATIVE_AVCODEC_VIDEOBASE_H
#include <stdint.h>
#include "native_avformat.h"
#include "native_averrors.h"
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Key for describing the top-coordinate (y) of a single ROI rectangle, value type is int32_t.
 *
 * The origin of the coordinate system is the top-left corner of the video.
 * The value range is [0, {@link OH_MD_KEY_VIDEO_METADATA_ROI_BOTTOM}).
 * This is a mandatory key used when configuring ROI parameters.
 *
 * @since 26.0.0
 */
extern const char *OH_MD_KEY_VIDEO_METADATA_ROI_TOP;

/**
 * @brief Key for describing the left-coordinate (x) of a single ROI rectangle, value type is int32_t.
 *
 * The origin of the coordinate system is the top-left corner of the video.
 * The value range is [0, {@link OH_MD_KEY_VIDEO_METADATA_ROI_RIGHT}).
 * This is a mandatory key used when configuring ROI parameters.
 *
 * @since 26.0.0
 */
extern const char *OH_MD_KEY_VIDEO_METADATA_ROI_LEFT;

/**
 * @brief Key for describing the bottom-coordinate (y) of a single ROI rectangle, value type is int32_t.
 *
 * The origin of the coordinate system is the top-left corner of the video.
 * The value range is ({@link OH_MD_KEY_VIDEO_METADATA_ROI_TOP}, {@link OH_MD_KEY_VIDEO_HEIGHT}].
 * This is a mandatory key used when configuring ROI parameters.
 *
 * @since 26.0.0
 */
extern const char *OH_MD_KEY_VIDEO_METADATA_ROI_BOTTOM;

/**
 * @brief Key for describing the right-coordinate (x) of a single ROI rectangle, value type is int32_t.
 *
 * The origin of the coordinate system is the top-left corner of the video.
 * The value range is ({@link OH_MD_KEY_VIDEO_METADATA_ROI_LEFT}, {@link OH_MD_KEY_VIDEO_WIDTH}].
 * This is a mandatory key used when configuring ROI parameters.
 *
 * @since 26.0.0
 */
extern const char *OH_MD_KEY_VIDEO_METADATA_ROI_RIGHT;

/**
 * @brief Pointer to the key that describes the relative quantization parameter (QP) offset value of a single ROI.
 * The value type is int32_t. The value range is [-51, 51]. This key is optional for ROI configuration. If
 * this key is not set, the encoder will use its default quantization parameter strategy for this region.
 *
 * @since 26.0.0
 */
extern const char *OH_MD_KEY_VIDEO_METADATA_ROI_DELTA_QP;

/**
 * @brief Key for describing the semantic label of a single ROI, value type is int32_t.
 *
 * The value must correspond to {@link OH_VideoMetadataRoiSemanticLabel}.
 * This is an optional key used when configuring ROI parameters.
 * If this key is not set, the region is treated with the default semantic processing strategy.
 *
 * @since 26.0.0
 */
extern const char *OH_MD_KEY_VIDEO_METADATA_ROI_SEM_LABEL;

/**
 * @brief Key that defines the enabling of joint capture and encoding low-power optimization.
 *
 * This key is the configuration switch for joint capture and encoding low-power optimization.
 *
 * Use {@link OH_AVFormat_SetIntValue} to set the enabling status: **1** indicates that joint capture and encoding
 * low-power optimization is enabled, and **0** (default) indicates that this capability is disabled.
 *
 * Usage constraints: This key is valid only for the video encoder and is an optional parameter. You can configure it
 * during initialization through {@link OH_VideoEncoder_Configure}, or enable it at runtime through
 * {@link OH_VideoEncoder_SetParameter}. Once enabled, the capture side adjusts the capture configuration policy based
 * on the encoding information to reduce overall power consumption.
 *
 * @since 26.0.1
 */
extern const char *OH_MD_KEY_VIDEO_ENCODER_WITH_LOWPOWER_CAMERA;

/**
 * @brief Key for enabling openGOP encoding. The value type is int32_t (0 or 1).
 * - **1**: OpenGOP (The key frame can be CRA (H.265), and subsequent frames can be referenced across GOPs.)
 * - **0** is closedGOP (The key frame is IDR, and subsequent frames cannot be referenced across GOPs.)
 * This key is optional and applies only to the video encoder. The default value is 0 (closed GOP).
 * OpenGOP is valid only on platforms that have the B-frame encoding {@link OH_MD_KEY_VIDEO_ENCODER_ENABLE_B_FRAME}
 * capability.
 * If the key is configured on unsupported platforms, {@link AV_ERR_INVALID_VAL} is returned.
 * It is recommended that developers reconfigure encoding parameters.
 * Or use the {@link OH_AVCapability_IsFeatureSupported} first.
 * Query the {@link OH_AVCapabilityFeature::VIDEO_ENCODER_OPEN_GOP} and configure the encoder
 * after confirming that the platform capability is supported.
 *
 * This key is optional for H.265 encoding and takes effect only in the {@link OH_VideoEncoder_Configure} configuration
 * phase.
 *
 * @since 26.1.0
 */
extern const char *OH_MD_KEY_VIDEO_ENCODER_ENABLE_OPEN_GOP;

/**
 * @brief Configures the key for decoding only I-frames. Value type: int32_t (0 or 1)
 * - **1**: The video decoder decodes only I frames.
 * - **0** (default value): The video decoder decodes all frames.
 * This key is an optional parameter for video decoding and applies only to video decoders.
 *
 * Returns {@link AV_ERR_INVALID_VAL} if the key is configured on an unsupported platform.
 * R&D engineers are advised to reconfigure decoding parameters.
 * Or use {@link OH_AVCapability_IsFeatureSupported} first.
 * Query the {@link OH_AVCapabilityFeature::VIDEO_DECODER_ONLY_I_FRAME} and configure the decoder,
 * This key takes effect only in the {@link OH_VideoDecoder_Configure} configuration.
 * Phase.
 * @since 26.1.0
 */
extern const char *OH_MD_KEY_VIDEO_DECODER_ONLY_I_FRAME;

/**
 * @brief The semantic labels for Region of Interest (ROI) in video encoding.
 *
 * @since 26.0.0
 */
typedef enum OH_VideoMetadataRoiSemanticLabel {
    /**
     * @brief Indicates an unspecified or unknown region.
     *
     * @since 26.0.0
     */
    OH_VIDEO_METADATA_ROI_SEM_LABEL_OTHER = 0,
    /**
     * @brief Indicates that the ROI contains a human face.
     *
     * @since 26.0.0
     */
    OH_VIDEO_METADATA_ROI_SEM_LABEL_FACE = 1
} OH_VideoMetadataRoiSemanticLabel;

/**
 * @brief Formats the region of interest (ROI) configuration from an OH_AVFormat handle
 * into a string and appends it to the target string.
 *
 * This function extracts ROI properties (such as coordinates, delta quantization parameter,
 * and semantic label) from the provided format handle, constructs the standard ROI string
 * representation, and seamlessly appends it to the string pointed to by roiStrInOut.
 * If *roiStrInOut is NULL, a new string is allocated; if not NULL, the existing string is
 * reallocated to append the new configuration.
 *
 * @note The caller takes ownership of the memory allocated for *roiStrInOut.
 *     The memory is allocated using the standard C library allocator (malloc/realloc).
 *     The caller must free the string using the matching standard C library deallocator (free)
 *     when it is no longer needed, and set the pointer to NULL to prevent double-free.
 *
 * @param roiStrInOut A double pointer to the target string. The pointer itself must not be NULL.
 *     If *roiStrInOut is NULL, a new string is allocated.
 * @param format The OH_AVFormat handle containing the ROI parameters to be appended, must not be NULL.
 * @return Result code.
 *     <br>Returns {@link AV_ERR_OK} if the string is successfully formatted and appended.
 *     <br>Returns {@link AV_ERR_INVALID_VAL} if the roiStrInOut pointer or format handle is NULL,
 *     or if the format lacks required ROI keys.
 *     <br>Returns {@link AV_ERR_NO_MEMORY} if internal memory allocation or reallocation fails.
 * @release free {roiStrInOut}
 * @since 26.0.0
 */
OH_AVErrCode OH_VideoMetadata_AppendRoiString(char **roiStrInOut, OH_AVFormat *format);

/**
 * @brief Pre-parse the ROI string to retrieve the number of valid ROI regions it contains.
 *
 * This API is not affected by specific backend capacity limits and identifies the number of ROI regions that meet the
 * rule requirements in the ROI string based on the syntax rules.
 *
 * @param roiStr Input ROI configuration string.
 * @param outCount Returns the number of valid ROI regions parsed from the string.
 * @return {@link AV_ERR_OK}: The operation is successful.
 *     <br>{@link AV_ERR_INVALID_VAL}: roiStr or outCount is NULL.
 * @since 26.0.0
 */
OH_AVErrCode OH_VideoMetadata_GetRoiCount(const char *roiStr, uint32_t *outCount);

/**
 * @brief Parses the ROI string and populates the caller-provided OH_AVFormat array.
 *
 * @note The caller takes ownership of every successfully created OH_AVFormat handle. Upon return,
 *     the valid handles are stored in the first *outCount elements of the outOwnedFormats array.
 *     - On full or partial success (*outCount > 0), the caller must individually destroy
 *     each valid handle using {@link OH_AVFormat_Destroy} to prevent memory leaks.
 *     - On total failure (*outCount == 0), no handles are created and no destruction is needed.
 *
 * @param roiStr The input ROI configuration string.
 * @param outOwnedFormats [OUT] A pointer array allocated by the caller to receive the parsed
 *     OH_AVFormat handles. The caller owns each non-NULL handle in this array.
 * @param maxCapacity [IN] Indicates the maximum physical capacity of the outOwnedFormats array to prevent
 *     out-of-bounds writes.
 * @param outCount [OUT] Returns the actual number of ROIs successfully parsed and populated into the array.
 * @return Result code.
 *     <br>Returns {@link AV_ERR_OK} if the operation is successful.
 *     <br>Returns {@link AV_ERR_INVALID_VAL} if roiStr, outOwnedFormats, or outCount is NULL.
 * @release media_foundation/OH_AVFormat_Destroy {outOwnedFormats}
 * @since 26.0.0
 */
OH_AVErrCode OH_VideoMetadata_ParseRoiString(const char *roiStr, OH_AVFormat **outOwnedFormats, uint32_t maxCapacity,
                                             uint32_t *outCount);

#ifdef __cplusplus
}
#endif
#endif // NATIVE_AVCODEC_VIDEOBASE_H
/** @} */
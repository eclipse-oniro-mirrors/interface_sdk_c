/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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
 * @addtogroup OHAudioSuite
 * @{
 *
 * @brief Provide the definition of the C interface for the audio module.
 *
 * @since 26.0.0
 * @version 1.0
 */
/**
 * @file native_audio_converter.h
 *
 * @brief Declare underlying data structure.
 *
 * @library libohaudiosuite.so
 * @syscap SystemCapability.Multimedia.Audio.SuiteEngine
 * @kit AudioKit
 * @since 26.0.0
 * @version 1.0
 */
#ifndef NATIVE_AUDIO_CONVERTER_H
#define NATIVE_AUDIO_CONVERTER_H
#include <stdint.h>
#include "multimedia/native_audio_channel_layout.h"
#include "native_audio_suite_base.h"
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Define the audio converter format info structure, used to describe basic audio format.
 *
 * @since 26.0.0
 */
typedef struct OH_AudioConverter_Format {
    /**
     * @brief Audio encoding format type.
     *
     * @since 26.0.0
     */
    OH_Audio_EncodingType encodingType;
    /**
     * @brief Audio sampling rate.
     *
     * @since 26.0.0
     */
    OH_Audio_SampleRate samplingRate;
    /**
     * @brief Audio channel layout.
     *
     * @since 26.0.0
     */
    OH_AudioChannelLayout channelLayout;
    /**
     * @brief Audio sample format.
     *
     * @since 26.0.0
     */
    OH_Audio_SampleFormat sampleFormat;
} OH_AudioConverter_Format;

/**
 * @brief Defines the extended format information of the audio converter.
 *
 * @systemapi
 * @since 26.1.0
 */
typedef struct OH_AudioSuite_ConverterFormatEx {
    /**
     * @brief Audio encoding format. The value is an enumerated value in {@link OH_Audio_EncodingType}.
     *
     * @since 26.1.0
     */
    OH_Audio_EncodingType encodingType;
    /**
     * @brief Audio sampling rate, in Hz. The sampling rate must range from 8000 Hz to 5644800 Hz and be an integer
     * multiple of 10 Hz. 11025 Hz is a special case and is not restricted by an integer multiple of 10 Hz.
     *
     * @since 26.1.0
     */
    int32_t samplingRate;
    /**
     * @brief Audio channel layout.
     *Value range:
     * <br>1 channel: {@link OH_AudioChannelLayout}.CH_LAYOUT_MONO
     * <br>2 channels: {@link OH_AudioChannelLayout}.CH_LAYOUT_STEREO, {@link OH_AudioChannelLayout}.
     * CH_LAYOUT_STEREO_DOWNMIX
     * <br>3 channels: {@link OH_AudioChannelLayout}.CH_LAYOUT_2POINT1, {@link OH_AudioChannelLayout}.CH_LAYOUT_3POINT0,
     * {@link OH_AudioChannelLayout}.CH_LAYOUT_SURROUND
     * <br>4 channels: {@link OH_AudioChannelLayout}.CH_LAYOUT_3POINT1, {@link OH_AudioChannelLayout}.CH_LAYOUT_4POINT0,
     * {@link OH_AudioChannelLayout}.CH_LAYOUT_QUAD_SIDE, {@link OH_AudioChannelLayout}.CH_LAYOUT_QUAD,
     * {@link OH_AudioChannelLayout}.CH_LAYOUT_2POINT0POINT2
     * <br>5 channels: {@link OH_AudioChannelLayout}.CH_LAYOUT_4POINT1, {@link OH_AudioChannelLayout}.CH_LAYOUT_5POINT0,
     * {@link OH_AudioChannelLayout}.CH_LAYOUT_5POINT0_BACK, {@link OH_AudioChannelLayout}.CH_LAYOUT_2POINT1POINT2,
     * {@link OH_AudioChannelLayout}.CH_LAYOUT_3POINT0POINT2
     * <br>6 channels: {@link OH_AudioChannelLayout}.CH_LAYOUT_5POINT1, {@link OH_AudioChannelLayout}.
     * CH_LAYOUT_5POINT1_BACK,
     * {@link OH_AudioChannelLayout}.CH_LAYOUT_6POINT0, {@link OH_AudioChannelLayout}.CH_LAYOUT_3POINT1POINT2,
     * {@link OH_AudioChannelLayout}.CH_LAYOUT_6POINT0_FRONT, {@link OH_AudioChannelLayout}.CH_LAYOUT_HEXAGONAL
     * <br>7 channels: {@link OH_AudioChannelLayout}.CH_LAYOUT_6POINT1, {@link OH_AudioChannelLayout}.
     * CH_LAYOUT_6POINT1_BACK,
     * {@link OH_AudioChannelLayout}.CH_LAYOUT_6POINT1_FRONT, {@link OH_AudioChannelLayout}.CH_LAYOUT_7POINT0,
     * {@link OH_AudioChannelLayout}.CH_LAYOUT_7POINT0_FRONT
     * <br>8 channels: {@link OH_AudioChannelLayout}.CH_LAYOUT_7POINT1, {@link OH_AudioChannelLayout}.CH_LAYOUT_OCTAGONAL,
     * {@link OH_AudioChannelLayout}.CH_LAYOUT_5POINT1POINT2, {@link OH_AudioChannelLayout}.CH_LAYOUT_7POINT1_WIDE,
     * {@link OH_AudioChannelLayout}.CH_LAYOUT_7POINT1_WIDE_BACK
     *
     *
     * @since 26.1.0
     */
    OH_AudioChannelLayout channelLayout;
    /**
     * @brief Audio sampling format. The value is an enumerated value in {@link OH_Audio_SampleFormat}.
     *
     * @since 26.1.0
     */
    OH_Audio_SampleFormat sampleFormat;
} OH_AudioSuite_ConverterFormatEx;

/**
 * @brief Defines the input data struct of the audio converter.
 *
 * @systemapi
 * @since 26.1.0
 */
typedef struct OH_AudioSuite_ConverterInputInfo {
    /**
     * @brief Pointer to the input audio data buffer, which points to the original audio data and is allocated by the
     * caller. The data type is determined by the sampling format {@link OH_Audio_SampleFormat}. Must remain valid
     * during a call to {@link OH_AudioSuite_ConverterDirectProcess}. Cannot be NULL.
     *
     * @since 26.1.0
     */
    const void *data;
    /**
     * @brief Number of bytes of the input audio data, that is, the length of the valid input data. Must be greater than
     * 0 and must be an integer multiple of the minimum number of input bytes returned by
     * {@link OH_AudioSuite_ConverterGetMinInOutSizes}.
     *
     * @since 26.1.0
     */
    uint32_t size;
} OH_AudioSuite_ConverterInputInfo;

/**
 * @brief Defines the output data structure for receiving audio conversion results. This structure is used to receive
 * audio data after format conversion in direct processing mode. The direct processing mode refers to the processing
 * mode in which the input data is transferred directly(not in callback mode).
 *
 * @systemapi
 * @since 26.1.0
 */
typedef struct OH_AudioSuite_ConverterOutputInfo {
    /**
     * @brief Pointer to the output audio data buffer, which is allocated by the caller. The conversion results are
     * written to this buffer. The specific data type is determined by the sampling format
     * {@link OH_Audio_SampleFormat}. Must remain valid during a call to {@link OH_AudioSuite_ConverterDirectProcess}.
     * Cannot be NULL.
     *
     * @since 26.1.0
     */
    void *data;
    /**
     * @brief Output buffer capacity, in bytes. The value must be greater than 0.
     *
     * @since 26.1.0
     */
    uint32_t size;
    /**
     * @brief [out] Size of data actually written to the output buffer, in bytes.
     * No initialization is required before this API is called. If the call fails, no content is written.
     *
     * @since 26.1.0
     */
    uint32_t writeSize;
} OH_AudioSuite_ConverterOutputInfo;

/**
 * @brief Declare the audio converter.
 * The handle of audio converter is used for audio converter related functions.
 *
 * @since 26.0.0
 */
typedef struct OH_AudioConverterStruct OH_AudioConverter;

/**
 * @brief Define the result of the function execution.
 *
 * @since 26.0.0
 */
typedef enum {
    /**
     * @error The call was successful.
     *
     * @since 26.0.0
     */
    AUDIOCONVERTER_SUCCESS = 0,
    /**
     * @error This means that the function was executed with an invalid input parameter.
     *
     * @since 26.0.0
     */
    AUDIOCONVERTER_ERROR_INVALID_PARAM = 1,
    /**
     * @error Unsupported audio format, such as unsupported encoding type, sample format etc.
     *
     * @since 26.0.0
     */
    AUDIOCONVERTER_ERROR_UNSUPPORTED_FORMAT = 2,
    /**
     * @error A system error has occurred.
     *
     * @since 26.0.0
     */
    AUDIOCONVERTER_ERROR_SYSTEM = 3,
    /**
     * @error Memory allocation failed.
     *
     * @since 26.0.0
     */
    AUDIOCONVERTER_ERROR_MEMORY_ALLOC_FAILED = 4,
    /**
     * @error Buffer capacity is insufficient.
     *
     * @since 26.0.0
     */
    AUDIOCONVERTER_ERROR_BUFFER_TOO_SMALL = 5,
    /**
     * @error Audio converter instance is not initialized.
     *
     * @since 26.0.0
     */
    AUDIOCONVERTER_ERROR_NOT_INITIALIZED = 6,
    /**
     * @error Callback is invalid.
     *
     * @since 26.0.0
     */
    AUDIOCONVERTER_ERROR_CALLBACK_INVALID = 7,
    /**
     * @error Callback is not set.
     *
     * @since 26.0.0
     */
    AUDIOCONVERTER_ERROR_CALLBACK_NOT_SET = 8,
    /**
     * @brief Permission verification failed. A non-system application invokes the system API.
     * @since 26.1.0
     */
    AUDIOCONVERTER_ERROR_NOT_SYSTEM_APP = 202,
    /**
     * @brief The operation is not supported. For example, if the input callback is set, the audio is processed by
     * directly passing in data.
     * @since 26.1.0
     */
    AUDIOCONVERTER_ERROR_UNSUPPORTED_OPERATION = 6800104,
} OH_AudioConverter_Result;

/**
 * @brief Request to create the audio converter.
 *
 * The converter instance created by this function must be explicitly destroyed via {@link OH_AudioConverter_Destroy}.
 * Supported audio format specifications (valid for Input/Output)
 * The converter only supports PCM (Pulse Code Modulation) audio formats.
 * Sample rate supports 8000 Hz, 11025 Hz, 12000 Hz, 16000 Hz, 22050 Hz, 24000 Hz, 32000 Hz, 44100 Hz, 48000 Hz,
 * 64000 Hz, 88200 Hz, 96000 Hz, 176400 Hz and 192000 Hz.
 * Channel layout supports {@link CH_LAYOUT_MONO}, {@link CH_LAYOUT_STEREO}, {@link CH_LAYOUT_STEREO_DOWNMIX},
 * {@link CH_LAYOUT_2POINT1}, {@link CH_LAYOUT_3POINT0}, {@link CH_LAYOUT_SURROUND}, {@link CH_LAYOUT_3POINT1},
 * {@link CH_LAYOUT_4POINT0}, {@link CH_LAYOUT_QUAD_SIDE}, {@link CH_LAYOUT_QUAD}, {@link CH_LAYOUT_2POINT0POINT2},
 * {@link CH_LAYOUT_4POINT1}, {@link CH_LAYOUT_5POINT0}, {@link CH_LAYOUT_5POINT0_BACK},
 * {@link CH_LAYOUT_2POINT1POINT2}, {@link CH_LAYOUT_3POINT0POINT2}, {@link CH_LAYOUT_5POINT1},
 * {@link CH_LAYOUT_5POINT1_BACK}, {@link CH_LAYOUT_6POINT0}, {@link CH_LAYOUT_3POINT1POINT2},
 * {@link CH_LAYOUT_6POINT0_FRONT}, {@link CH_LAYOUT_HEXAGONAL}, {@link CH_LAYOUT_6POINT1},
 * {@link CH_LAYOUT_6POINT1_BACK}, {@link CH_LAYOUT_6POINT1_FRONT}, {@link CH_LAYOUT_7POINT0},
 * {@link CH_LAYOUT_7POINT0_FRONT}, {@link CH_LAYOUT_7POINT1}, {@link CH_LAYOUT_OCTAGONAL},
 * {@link CH_LAYOUT_5POINT1POINT2}, {@link CH_LAYOUT_7POINT1_WIDE} and {@link CH_LAYOUT_7POINT1_WIDE_BACK}.
 * Sample format (bit depth) supports SAMPLE_U8 (8-bit unsigned PCM),
 * SAMPLE_S16LE (16-bit short little-endian PCM), SAMPLE_S24LE (24-bit short little-endian PCM),
 * SAMPLE_S32LE (32-bit short little-endian PCM), and SAMPLE_F32LE (32-bit float little-endian PCM).
 *
 * @param inputFormat Pointer to the input audio format configuration.
 * @param outputFormat Pointer to the output audio format configuration.
 * @param converter Pointer to a variable that receives the created audio converter instance.
 * @return <ul>
 *     <li>{@link AUDIOCONVERTER_SUCCESS} The audio format converter is successfully created and the subsequent process
 *     can be executed normally. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_INVALID_PARAM} The input parameter of the function is invalid. Check whether the
 *     input audio format converter pointer is a null pointer. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_UNSUPPORTED_FORMAT} The audio input/output format combination is not supported.
 *     The input or output format is out of the allowed range,
 *     Check the configured audio format. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_MEMORY_ALLOC_FAILED} Failed to create memory allocation for the audio format
 *     converter. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_SYSTEM} System error. Check whether the format conversion is performed using the
 *     destroyed audio format converter. </li>
 *     </ul>
 * @release OH_AudioConverter_Destroy {converter}
 * @since 26.0.0
 */
OH_AudioConverter_Result OH_AudioConverter_Create(
    const OH_AudioConverter_Format* inputFormat,
    const OH_AudioConverter_Format* outputFormat,
    OH_AudioConverter** converter);

/**
 * @brief Defines the status of the input audio data provided by the callback function
 * {@link OH_AudioConverter_RequestDataCallback}.
 * The converter uses this state to determine how to handle subsequent conversion logic. For example, continue fetching
 * data, pause or clear cached data.
 * <br>**Note: ** Even if the callback returns AUDIOCONVERTER_INPUT_DATA_FINISHED, OH_AudioConverter_Process must be
 * invoked repeatedly, until {@link OH_AudioConverter_Process} returns AUDIOCONVERTER_SUCCESS and
 * outputSize=0(indicating that all cached data has been processed).
 *
 * @since 26.0.0
 */
typedef enum {
    /**
     * @brief Valid input data is available and provided.
     *
     * @since 26.0.0
     */
    AUDIOCONVERTER_INPUT_HAVE_DATA = 1,
    /**
     * @brief No input data is available temporarily.
     *
     * @since 26.0.0
     */
    AUDIOCONVERTER_INPUT_NO_AVAILABLE_DATA = 2,
    /**
     * @brief The input data stream is complete.
     *
     * @since 26.0.0
     */
    AUDIOCONVERTER_INPUT_DATA_FINISHED = 3,
} OH_AudioConverter_InputStatus;

/**
 * @brief Callback function of request data.
 *
 * The converter invokes this callback to actively request input audio data during {@link OH_AudioConverter_Process}.
 * The caller must populate the output parameters (outInputData, outStatus) and return the valid size of input data.
 * The maximum data size returned by a single callback is 400KB.
 * The memory pointed to by outInputData must remain valid until {@link OH_AudioConverter_Process} returns.
 * @param userData User-defined data passed to the callback.
 * @param outInputData Pointer to a pointer that the callback sets to point to the input audio data buffer.
 * @param outStatus Set by the callback to inform the converter about the current state of input data availability.
 * @return Size of valid input data pointed to by outInputData.
 * @since 26.0.0
 */
typedef int32_t (*OH_AudioConverter_RequestDataCallback)(
    void* userData,
    const void** outInputData,
    OH_AudioConverter_InputStatus* outStatus
);

/**
 * @brief Sets a callback function for the converter request data. This function binds the callback function for the
 * input data of the audio converter. The callback function is called by {@link OH_AudioConverter_Process} to obtain the
 * input audio data for processing.
 *
 * @param converter Audio converter created bycalling {@link OH_AudioConverter_Create}.
 * @param callback Callback function used to write audio data.
 * @param userData Pointer to the app data structure to be passed to the callback function.
 * @return <ul>
 *     <li>{@link AUDIOCONVERTER_SUCCESS} The input callback function is set successfully, and the subsequent process
 *     can be performed normally. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_INVALID_PARAM} The input parameter is invalid.
 *     Check whether the passed pointer to the audio converter is a null pointer. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_NOT_INITIALIZED} The audio converter is not initialized.
 *     Check whether the current audio converter is valid. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_CALLBACK_INVALID} The callback function is invalid.
 *     Check whether the amount of data returned by the input callback function is within the allowed range. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_CALLBACK_NOT_SET} The callback function is not set. Check whether the pointer to
 *     the callback function is null. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_SYSTEM} A system error occurred. Check whether you are performing format
 *     conversion using a destroyed converter. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_UNSUPPORTED_OPERATION} Callback setting is not supported in the current
 *     process. [since 26.1.0]</li>
 *     </ul>
 * @since 26.0.0
 */
OH_AudioConverter_Result OH_AudioConverter_SetInputCallback(
    OH_AudioConverter* converter,
    OH_AudioConverter_RequestDataCallback callback,
    void* userData
);

/**
 * @brief Executes the audio format conversion processing function. This function performs the audio conversion process
 * to convert the input audio to the target format.
 * <br>**Note: ** This function must be invoked after {@link OH_AudioConverter_SetInputCallback},
 * and the output buffer to which the final conversion result is written must be allocated and managed by the caller.
 * This function must be called repeatedly even if the callback returns AUDIOCONVERTER_INPUT_DATA_FINISHED,
 * until AUDIOCONVERTER_SUCCESS is returned and outputSize is 0 (indicating that all cached data has been processed).
 *
 *
 * @param converter Reference created by {@link OH_AudioConverter_Create}.
 * @param outputData Pointer to the output buffer allocated by the caller to receive converted audio data.
 * @param outputCapacity Size of the output buffer in bytes specified by the user.
 * @param outputSize Size of output buffer the system really writes.
 *     Returns the number of bytes actually written on success.
 *     When {@link AUDIOCONVERTER_SUCCESS} is returned but outputSize is 0,
 *     it indicates that all buffered data has been fully flushed.
 * @return <ul>
 *     <li>{@link AUDIOCONVERTER_SUCCESS} PCM audio data format conversion succeeded, and subsequent processes can be
 *     performed normally. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_INVALID_PARAM} The input parameter of the function is invalid. Check whether the
 *     input audio format converter pointer is a null pointer. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_NOT_INITIALIZED} The audio format converter is not initialized. Check whether the
 *     current audio format converter is valid. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_CALLBACK_INVALID} The input callback function is invalid,
 *     check whether the amount of data returned by the input callback function is within the allowed range. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_CALLBACK_NOT_SET} The callback function is not set,
 *     check whether the callback function is successfully set and whether the function pointer is not empty. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_BUFFER_TOO_SMALL} Insufficient output buffer capacity,
 *     check whether the capacity of the buffer for storing output data is sufficient for storing one frame of output
 *     data. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_SYSTEM} System error. Check whether the format conversion is performed using the
 *     destroyed audio format converter. </li>
 *     </ul>
 * @since 26.0.0
 */
OH_AudioConverter_Result OH_AudioConverter_Process(
    OH_AudioConverter* converter,
    void* outputData,
    int32_t outputCapacity,
    int32_t* outputSize
);

/**
 * @brief Request to release the converter.
 *
 * @param converter Reference created by OH_AudioConverter_Create.
 * @since 26.0.0
 */
void OH_AudioConverter_Destroy(OH_AudioConverter* converter);

/**
 * @brief Create an audio converter that supports extended formats. The converter can directly transfer data for
 * processing without setting the data read callback function.
 *
 * @systemapi
 * @param inputFormat [in] Pointer to the input audio format. The value cannot be NULL, and the caller must ensure
 *     that the value is valid until the current call returns.
 * @param outputFormat [in] Pointer to the output audio format. The value cannot be NULL, and the caller must ensure
 *     that the value is valid until the current call returns.
 * @param outOwnedConverter [out] Pointer to the created audio converter instance. The instance is owned by the
 *     caller and must be released by calling {@link OH_AudioConverter_Destroy}. This pointer parameter cannot be NULL
 *     and does not need to be initialized in advance. When the call fails, nothing is written to the parameter.
 * @return <ul>
 *     <li>{@link AUDIOCONVERTER_SUCCESS} Execution succeeded. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_NOT_SYSTEM_APP} Permission verification failed because a non-system application
 *     uses the system API. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_INVALID_PARAM} The parameter is invalid. The possible causes are as follows:
 *     <br>1. The value of inputFormat is NULL.
 *     <br>2. The value of outputFormat is NULL.
 *     <br>3. outOwnedConverter is NULL. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_UNSUPPORTED_FORMAT} The audio format in inputFormat/outputFormat is not
 *     supported. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_MEMORY_ALLOC_FAILED} Memory allocation failed. </li>
 *     </ul>
 * @release OH_AudioConverter_Destroy {outOwnedConverter}
 * @since 26.1.0
 */
OH_AudioConverter_Result OH_AudioSuite_ConverterCreateEx(
    const OH_AudioSuite_ConverterFormatEx *inputFormat,
    const OH_AudioSuite_ConverterFormatEx *outputFormat,
    OH_AudioConverter **outOwnedConverter);

/**
 * @brief Calculate the minimum number of input bytes and the corresponding number of output bytes required to ensure
 * that the output is an integer number of samples. The minimum number of input bytes is determined by the input and
 * output formats set when the converter is created, and is related to the ratio of the sampling rate, number of
 * channels, and bit depth.
 * @systemapi
 * @param converter [in] Converter instance created by {@link OH_AudioSuite_ConverterCreateEx} or
 *     {@link OH_AudioConverter_Create}. Cannot be NULL and must remain valid for the duration of the call.
 * @param inputMinSize [out] Returns the minimum number of input bytes, in bytes. The value of inputMinSize cannot
 *     be NULL. The variable pointed to by inputMinSize does not need to be initialized. No content is written when the
 *     call fails.
 * @param outputMinSize [out] Returns the minimum number of output bytes. The unit is byte. The value of
 *     outputMinSize cannot be NULL. The variable pointed to by outputMinSize does not need to be initialized. No
 *     content is written when the call fails.
 * @return <ul>
 *     <li>{@link AUDIOCONVERTER_SUCCESS} Execution succeeded. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_NOT_SYSTEM_APP} Permission verification failed because a non-system application
 *     uses the system API. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_INVALID_PARAM} The parameter is invalid. The possible causes are as follows:
 *     <br>1. The converter is NULL.
 *     <br>2. The value of inputMinSize is NULL.
 *     <br>3. The value of outputMinSize is NULL. </li>
 *     </ul>
 * @since 26.1.0
 */
OH_AudioConverter_Result OH_AudioSuite_ConverterGetMinInOutSizes(
    OH_AudioConverter *converter, uint32_t *inputMinSize, uint32_t *outputMinSize);

/**
 * @brief Converts the audio format. The input data is directly transferred by the caller. This interface processes the
 * input data directly transferred by the caller. A maximum of 1000 ms audio data can be input each time the interface
 * is invoked. Only one data transfer mode can be selected for the same converter instance at a time: setting the input
 * callback through {@link OH_AudioConverter_SetInputCallback} or transferring data through this interface. When the
 * input sampling rate is different from the output sampling rate, the first call and the first call after each call
 * {@link OH_AudioSuite_ConverterFlush} are filled with silence data before the output data. If the sampling rates are
 * the same, no padding is required. The number of bytes filled with silence data can be obtained through
 * {@link OH_AudioSuite_ConverterGetDelaySize}.
 * @systemapi
 * @param converter [in] Converter instance created by {@link OH_AudioSuite_ConverterCreateEx} or
 *     {@link OH_AudioConverter_Create}. Cannot be NULL and must remain valid for the duration of the call.
 * @param inData [in] Pointer to the input audio data descriptor. The parameter cannot be null and must remain valid
 *     for the duration of this call. inData->size indicates the number of input bytes, which must be an integer
 *     multiple of the minimum number of input bytes returned by {@link OH_AudioSuite_ConverterGetMinInOutSizes}.
 * @param outData [in,out] Pointer to the output audio data descriptor. The parameter cannot be null and must
 *     remain valid for the duration of this call.
 *     <br>The caller must allocate the output buffer and set outData->data and outData->size.
 *     If inData->size is k times the minimum number of input bytes, outData->size cannot be less than k times the
 *     minimum number of output bytes,
 *     the minimum number of input bytes and the minimum number of output bytes are obtained from
 *     {@link OH_AudioSuite_ConverterGetMinInOutSizes}.
 *     <br>The conversion result is written to outData->data. The number of written bytes is returned through
 *     outData->writeSize.
 *     <br>When the call fails, nothing is written to outData->data.
 * @return <ul>
 *     <li>{@link AUDIOCONVERTER_SUCCESS} Execution succeeded. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_NOT_SYSTEM_APP} Permission verification failed because a non-system application
 *     uses the system API. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_INVALID_PARAM} The parameter is invalid. The possible causes are as follows:
 *     <br>1. The converter is NULL.
 *     <br>2. The value of inData is NULL.
 *     <br>3. inData->data is NULL.
 *     <br>4. The value of inData->size is 0.
 *     <br>5. inData->size is not an integer multiple of the minimum number of input bytes returned by
 *     {@link OH_AudioSuite_ConverterGetMinInOutSizes}.
 *     <br>6. The audio duration corresponding to inData->size exceeds 1000 ms.
 *     <br>7. The value of outData is NULL.
 *     <br>8. outData->data is NULL. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_UNSUPPORTED_OPERATION} The callback has been set through
 *     {@link OH_AudioConverter_SetInputCallback}. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_BUFFER_TOO_SMALL} Output buffer is insufficient. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_SYSTEM} An internal system error occurs. </li>
 *     </ul>
 * @since 26.1.0
 */
OH_AudioConverter_Result OH_AudioSuite_ConverterDirectProcess(
    OH_AudioConverter *converter,
    const OH_AudioSuite_ConverterInputInfo *inData,
    OH_AudioSuite_ConverterOutputInfo *outData);

/**
 * @brief Gets the number of bytes of mute data padded before the first output data during sampling rate conversion.
 * This function must be called after {@link OH_AudioSuite_ConverterDirectProcess} generates mute padding. Otherwise, 0
 * is returned. When {@link OH_AudioSuite_ConverterFlush} is called, the mute fill is re-created. Returns 0 when the
 * input and output sampling rates are the same.
 * @systemapi
 * @param converter [in] Converter instance created by {@link OH_AudioSuite_ConverterCreateEx} or
 *     {@link OH_AudioConverter_Create}. Cannot be NULL and must remain valid for the duration of the call.
 * @param delaySize [out] Returns the number of bytes of mute data that is padded before the first output data, in
 *     bytes. The value cannot be NULL and does not need to be initialized. No content is written when the call fails.
 * @return <ul>
 *     <li>{@link AUDIOCONVERTER_SUCCESS} Execution succeeded. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_NOT_SYSTEM_APP} Permission verification failed because a non-system application
 *     uses the system API. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_INVALID_PARAM} The parameter is invalid. The possible causes are as follows:
 *     <br>1. The converter is NULL.
 *     <br>2. The value of delaySize is NULL. </li>
 *     </ul>
 * @since 26.1.0
 */
OH_AudioConverter_Result OH_AudioSuite_ConverterGetDelaySize(OH_AudioConverter *converter, uint32_t *delaySize);

/**
 * @brief Clears the internal buffer and processing status of the audio converter. When the audio data is discontinuous(
 * for example, fast-forward or rewind) or a new audio stream is restarted before an audio stream is processed, you need
 * to call this API to restore the converter to the initial state. The post-call converter can directly receive new
 * audio data for conversion without destroying and rebuilding.
 * @systemapi
 * @param converter [in] Converter instance created by {@link OH_AudioSuite_ConverterCreateEx} or
 *     {@link OH_AudioConverter_Create}. Cannot be NULL and must remain valid for the duration of the call.
 * @return <ul>
 *     <li>{@link AUDIOCONVERTER_SUCCESS} Execution succeeded. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_NOT_SYSTEM_APP} Permission verification failed because a non-system application
 *     uses the system API. </li>
 *     <li>{@link AUDIOCONVERTER_ERROR_INVALID_PARAM} The parameter is invalid. The converter is NULL. </li>
 *     </ul>
 * @since 26.1.0
 */
OH_AudioConverter_Result OH_AudioSuite_ConverterFlush(OH_AudioConverter *converter);

#ifdef __cplusplus
}
#endif
/** @} */
#endif // NATIVE_AUDIO_CONVERTER_H

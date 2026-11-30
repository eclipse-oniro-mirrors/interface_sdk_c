/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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
 * @since 22
 * @version 1.0
 */
/**
 * @file native_audio_suite_engine.h
 *
 * @brief Declare audio suite engine related interfaces.
 *
 * This file provides interfaces for creating audioSuiteEngine, audioSuitePipeline, and audioSuiteNode.
 *
 * @library libohaudiosuite.so
 * @syscap SystemCapability.Multimedia.Audio.SuiteEngine
 * @kit AudioKit
 * @since 22
 * @version 1.0
 */
#ifndef NATIVE_AUDIO_SUITE_ENGINE_H
#define NATIVE_AUDIO_SUITE_ENGINE_H

#include <stdbool.h>
#include "native_audio_suite_base.h"

#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief Request to create the audio engine.
 *
 * @param audioSuiteEngine Pointer to a variable to receive audioSuiteEngine.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds,
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if audioSuiteEngine is nullptr,
 * or {@link #AUDIOSUITE_ERROR_INVALID_STATE} if the engine is already created.
 * or {@link #AUDIOSUITE_ERROR_MEMORY_ALLOC_FAILED} if memory allocation failed.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_Create(OH_AudioSuiteEngine** audioSuiteEngine);

/**
 * @brief Request to destroy the engine.
 *
 * @param audioSuiteEngine Reference created by OH_AudioSuiteEngine_Create.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds,
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if audioSuiteEngine is nullptr,
 * or {@link #AUDIOSUITE_ERROR_INVALID_STATE} if audioSuiteEngine has not been created.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_Destroy(OH_AudioSuiteEngine* audioSuiteEngine);

/**
 * @brief Request to create the pipeline.
 *
 * The pipeline is the unit within the engine responsible for executing audio editing,
 * the engine can create multiple pipelines, and one pipeline must include at least one input node and one output node.
 * When the pipeline operates in {@link #AUDIOSUITE_PIPELINE_EDIT_MODE}, it supports all effect nodes.
 * When the pipeline operates in {@link #AUDIOSUITE_PIPELINE_REALTIME_MODE},
 * before API version 23, it only supports the {@link EFFECT_NODE_TYPE_EQUALIZER} effect node,
 * in API version 23 and later, it supports all effect nodes.
 *
 * @param audioSuiteEngine Reference created by OH_AudioSuiteEngine_Create.
 * @param audioSuitePipeline Pointer to a variable to receive the pipeline.
 * @param workMode It indicates whether the pipeline is operating in Edit mode or real-time rendering mode.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is nullptr
 * or {@link #AUDIOSUITE_ERROR_ENGINE_NOT_EXIST} if the engine is not created.
 * or {@link #AUDIOSUITE_ERROR_CREATED_EXCEED_SYSTEM_LIMITS} if the number of created pipelines exceeds the upper limit.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_MEMORY_ALLOC_FAILED} if memory allocation failed.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_CreatePipeline(
    OH_AudioSuiteEngine* audioSuiteEngine,
    OH_AudioSuitePipeline** audioSuitePipeline, OH_AudioSuite_PipelineWorkMode workMode);

/**
 * @brief Request to destroy the pipeline.
 *
 * @param audioSuitePipeline Reference created by OH_AudioSuiteEngine_CreatePipeline.
 * @return <ul>
 *         <li>{@link #AUDIOSUITE_SUCCESS} if execution succeeds.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid,
 *             e.g. audioSuitePipeline is nullptr, e.t.c.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_PIPELINE_NOT_EXIST}
 *             if pipeline does not exist or has already been destroyed.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_DestroyPipeline(OH_AudioSuitePipeline* audioSuitePipeline);

/**
 * @brief Request to start the pipeline.
 *
 * @param audioSuitePipeline Reference created by OH_AudioSuiteEngine_CreatePipeline.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds,
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioSuitePipeline is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_PIPELINE_NOT_EXIST} if pipeline does not exist or has already been destroyed.
 * or {@link #AUDIOSUITE_ERROR_INVALID_STATE} if the pipeline is already in running state
 * or the node connection is abnormal.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_StartPipeline(OH_AudioSuitePipeline* audioSuitePipeline);

/**
 * @brief Stop the pipeline and clear the node cache.
 *
 * This function will not alter the connection relationships between nodes in the pipeline.
 * Once the pipeline is stopped, {@link OH_AudioSuiteEngine_RenderFrame}
 * should not be used for executing audio processing.
 *
 * @param audioSuitePipeline Reference created by OH_AudioSuiteEngine_CreatePipeline.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioSuitePipeline is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_PIPELINE_NOT_EXIST} if pipeline does not exist or has already been destroyed.
 * or {@link #AUDIOSUITE_ERROR_INVALID_STATE} if the pipeline is already in stopped state.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_StopPipeline(OH_AudioSuitePipeline* audioSuitePipeline);

/**
 * @brief Request to get one pipeline state
 *
 * @param audioSuitePipeline Reference created by OH_AudioSuiteEngine_CreatePipeline.
 * @param pipelineState Pipeline state, which will be returned as the output parameter.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioSuitePipeline is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_PIPELINE_NOT_EXIST} if pipeline does not exist or has already been destroyed.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetPipelineState(
    OH_AudioSuitePipeline* audioSuitePipeline, OH_AudioSuite_PipelineState* pipelineState);

/**
 * @brief The application uses this interface for audio data processing.
 *
 * The application needs to call this interface to retrieve the data processed with effects frame by frame.
 * After the application calls this interface,
 * the pipeline will sequentially fetch data from the output node forward, process the effects,
 * and ultimately fill the processed data into the audioData pointer passed by the application.
 * The pipeline will attempt to fill the data according to the requestFrameSize as much as possible,
 * and the actual size of the data processed by the pipeline will be returned to the application via responseSize.
 * The pipeline supports multiple input nodes,
 * each of which will obtain raw audio data from the application
 * through the data acquisition interface registered by the application.
 * When the application has handed over all the data prepared for each input node to the pipeline,
 * the application should pass a finish flag during the last callback.
 * Once all inputs in the pipeline have passed the finish flag,
 * the pipeline will inform the application through the finishedFlag in the OH_AudioSuiteEngine_RenderFrame interface
 * after processing is complete.
 * When finishedFlag is true, the application should no longer call this interface.
 *
 * @param audioSuitePipeline Reference created by OH_AudioSuiteEngine_CreatePipeline
 * @param audioData Audio data pointer, where user should read, unit is byte.
 * @param requestFrameSize Size of audio data user specified, unit is byte.
 * @param responseSize Size of audio data the system really writes.
 * @param finishedFlag This flag is used to indicate to the user whether all data processing has been completed.
 *     True means all data processing has been completed and the application should no longer call this interface.
 *     False means data processing is not yet completed.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is nullptr or not valid value.
 * or {@link #AUDIOSUITE_ERROR_PIPELINE_NOT_EXIST} if pipeline does not exist or has already been destroyed.
 * or {@link #AUDIOSUITE_ERROR_INVALID_STATE} if the pipeline is in the Stop state.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if in the last call, finishedFlag was set to true.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_RenderFrame(OH_AudioSuitePipeline* audioSuitePipeline,
    void* audioData, int32_t requestFrameSize, int32_t* responseSize, bool* finishedFlag);

/**
 * @brief The application uses this interface for audio data processing.
 *
 * For most nodes, a piece of data is obtained from the preceding node, processed,
 * and then passed on to the subsequent node.
 * For nodes with multiple outputs, such as the {@link EFFECT_MULTII_OUTPUT_NODE_TYPE_AUDIO_SEPARATION},
 * a piece of data is obtained from the preceding node, processed by an algorithm,
 * and then multiple pieces of data are passed on to the subsequent nodes.
 * If such nodes exist in the pipeline, this interface must be used to obtain the processed data.
 * The size of the audioDataArray should correspond one-to-one with the number of data outputs from the node.
 * For the audio source separation node, audioDataArray should have two elements:
 * the first element carries the vocal sound, and the second element carries the background sound.
 *
 * @param audioSuitePipeline Reference created by OH_AudioSuiteEngine_CreatePipeline.
 * @param audioDataArray Audio data array pointer, where user should read,
 * The size of each one-dimensional array should be consistent.
 * @param responseSize Size of audio data the system really writes,
 * The system ensures that the data size filled for each one-dimensional array is consistent, unit is byte.
 * @param finishedFlag This flag is used to indicate to the user whether all data processing has been completed.
 *     True means all data processing has been completed and the application should no longer call this interface.
 *     False means data processing is not yet completed.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is nullptr or not valid value.
 * or {@link #AUDIOSUITE_ERROR_PIPELINE_NOT_EXIST} if pipeline does not exist or has already been destroyed.
 * or {@link #AUDIOSUITE_ERROR_INVALID_STATE} if the pipeline is in the Stop state.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if in the last call, finishedFlag was set to true.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_MultiRenderFrame(OH_AudioSuitePipeline* audioSuitePipeline,
    OH_AudioDataArray* audioDataArray, int32_t* responseSize, bool* finishedFlag);

/**
 * @brief The application uses this interface for audio data and meta data processing.
 *
 * The application needs to set the audioData and metaData pointers in the metaFrame structure,
 * as well as the data sizes (audioDataSize and metaDataSize).
 * The actual sizes of the processed data will be returned through responseAudioSize and responseMetaSize.
 *
 * @systemapi
 * @param audioSuitePipeline Reference created by {@link OH_AudioSuiteEngine_CreatePipeline}.
 * @param metaFrame Pointer to audio meta data frame structure.
 * @param responseAudioSize Size of audio data the interface really write, unit is byte.
 * @param responseMetaSize Size of meta data the interface really write, unit is byte.
 * @param finishedFlag This flag is used to indicate to the user whether all data processing has been completed.
 *     True means all data processing has been completed and the application should no longer call this interface.
 *     False means data processing is not yet completed.
 * @return <ul>
 *         <li>{@link #AUDIOSUITE_SUCCESS} if execution succeeds.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is nullptr or not valid value.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_PIPELINE_NOT_EXIST}
 *             if pipeline does not exist or has already been destroyed.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_STATE} if the pipeline is in the Stop state.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if in the last call, finishedFlag was set to true.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuiteEngine_MetaRenderFrame(OH_AudioSuitePipeline* audioSuitePipeline,
    OH_AudioSuite_MetaFrame* metaFrame, int32_t* responseAudioSize, int32_t* responseMetaSize, bool* finishedFlag);

/**
 * @brief Create an audio node builder which can be used to create an audio node
 *
 * The builder is a tool used to create nodes, and it can be utilized to set the properties of the nodes to be created.
 * After creating a node, the builder can be reused.
 * However, it must be noted that if the attributes of the new node are inconsistent with the previous node,
 * the application must use OH_AudioSuiteNodeBuilder_Reset to reset the builder.
 *
 * @param builder The builder reference to the created result.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. builder is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_MEMORY_ALLOC_FAILED} if memory allocation failed.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteNodeBuilder_Create(OH_AudioNodeBuilder** builder);

/**
 * @brief Destroy audio node builder.
 *
 * This function must be called when you are done using the builder.
 *
 * @param builder Reference created by OH_AudioSuiteNodeBuilder_Create.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. builder is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteNodeBuilder_Destroy(OH_AudioNodeBuilder* builder);

/**
 * @brief Reset audio node builder.
 *
 * If the application intends to reuse the builder to add new nodes
 * and the properties of the new nodes differ from those of the previously created nodes,
 * the application must call this interface to clear all properties, such as audio node type, e.t.c.
 *
 * @param builder Reference created by OH_AudioSuiteNodeBuilder_Create.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. builder is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteNodeBuilder_Reset(OH_AudioNodeBuilder* builder);

/**
 * @brief Set the audio node type to be created by the builder.
 *
 * When creating a node, other parameters are validated based on the node type,
 * so this method needs to be executed for all types of nodes.
 *
 * @param builder Reference created by OH_AudioSuiteNodeBuilder_Create.
 * @param type Audio node type. {@link OH_AudioNode_Type}
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. builder is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteNodeBuilder_SetNodeType(OH_AudioNodeBuilder* builder, OH_AudioNode_Type type);

/**
 * @brief Set the audio node type to be created by the builder.
 *
 * @systemapi
 * @param builder Reference created by {@link OH_AudioSuiteNodeBuilder_Create}.
 * @param type Audio system node type. {@link OH_AudioSuite_SystemNodeType}
 * @return <ul>
 *         <li>{@link #AUDIOSUITE_SUCCESS} if execution succeeds.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. builder is nullptr, e.t.c.</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuiteNodeBuilderSystem_SetNodeType(
    OH_AudioNodeBuilder* builder, OH_AudioSuite_SystemNodeType type);

/**
 * @brief Set the audio format supported by the node.
 *
 * For {@link INPUT_NODE_TYPE_DEFAULT},
 * the set audioFormat is used to specify the format in which the application writes data.
 * For {@link OUTPUT_NODE_TYPE_DEFAULT},
 * the set audioFormat is used to specify the format in which the application ultimately wants to retrieve the data.
 * Other types of nodes do not support this setting.
 *
 * @param builder Reference created by OH_AudioSuiteNodeBuilder_Create.
 * @param audioFormat audio node format.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. builder is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_FORMAT} if an unsupported format is set in audioFormat.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteNodeBuilder_SetFormat(OH_AudioNodeBuilder* builder, OH_AudioFormat audioFormat);

/**
 * @brief Set the audio format supported by the node.
 *
 * @systemapi
 * @param builder Reference created by {@link OH_AudioSuiteNodeBuilder_Create}.
 * @param audioFormat audio node format.
 * @return <ul>
 *         <li>{@link #AUDIOSUITE_SUCCESS} if execution succeeds.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. builder is nullptr, e.t.c.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_UNSUPPORTED_FORMAT} if an unsupported format is set in audioFormat.</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuiteNodeBuilderSystem_SetFormat(
    OH_AudioNodeBuilder* builder, OH_AudioSuite_SystemNodeFormat audioFormat);

/**
 * @brief Callback function of request data, Only {@link INPUT_NODE_TYPE_DEFAULT} support this setting.
 *
 * This function allows the application to write partial data which ranges from 0 to the audioDataSize.
 * The application should fill the data according to the size of audioDataSize.
 * When all the data from the application has been passed to the pipeline through the callback,
 * the application should set finished to true in the last callback.
 * When finished is set to true, the pipeline will no longer call this interface to obtain data from the application.
 * This callback is triggered when the pipeline needs audio data from the input node during rendering process.
 * The callback is triggered repeatedly during {@link OH_AudioSuiteEngine_RenderFrame} execution until finished is set
 * to true.
 *
 * @param audioNode AudioNode where this callback occurs.
 * @param userData User data which is passed by user.
 * @param audioData Audio data pointer, where user should fill in audio data.
 * @param audioDataSize Size of audio data that user should fill in, unit is byte.
 * @param finished This boolean value indicates that all data
 * of the application has been consumed since last execute {@link OH_AudioSuiteEngine_StartPipeline}.
 *     True means all data of the application has been consumed and the pipeline will no longer call this interface.
 *     False means the application still has data to be passed to the pipeline.
 * @return Length of the valid data that has written into audioData buffer.
 * The return value must be in range of
 * [0, audioDataSize]. If the return value is less than 0,
 * the system changes it to 0. And, if the return value is
 * greater than audioDataSize, the system changes it to audioDataSize.
 * @since 22
 */
typedef int32_t (*OH_InputNode_RequestDataCallback)(
    OH_AudioNode* audioNode, void* userData, void* audioData, int32_t audioDataSize, bool* finished);

/**
 * @brief Set input node request data callback, Only {@link INPUT_NODE_TYPE_DEFAULT} support this setting.
 *
 * @param builder Reference created by OH_AudioSuiteNodeBuilder_Create.
 * @param callback Callback to functions that will write audio data.
 * @param userData Pointer to an application data structure that will be passed to the callback functions.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. builder is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteNodeBuilder_SetRequestDataCallback(
    OH_AudioNodeBuilder* builder, OH_InputNode_RequestDataCallback callback, void* userData);

/**
 * @brief Callback function of request meta data, Only {@link INPUT_NODE_TYPE_DEFAULT} support this setting.
 *
 * Each time the application or user invokes {@link OH_AudioSuiteEngine_MetaRenderFrame},
 * the callback is triggered once.
 *
 * @systemapi
 * @param audioNode AudioNode where this callback occurs.
 * @param userData User data which is passed by user.
 * @param metaFrame Pointer to audio meta data frame structure.
 * @param responseMetaDataSize Size of meta data the application really write, unit is byte.
 * @param finished This Boolean value indicates whether all audio data was successfully written.
 *     True means all audio data has been successfully written.
 *     False means there is still audio data to be written.
 * @return <ul>
 *         <li>Length of the valid audio data that has written into audioData buffer.
 *             The return value must be in range of [0, metaFrame->audioDataSize].</li>
 *         </ul>
 * @since 26.0.0
 */
typedef int32_t (*OH_InputNode_RequestMetaDataCallback)(OH_AudioNode* audioNode, void* userData,
    OH_AudioSuite_MetaFrame* metaFrame, int32_t* responseMetaDataSize, bool* finished);

/**
 * @brief Set input node request meta data callback with frame structure,
 * Only {@link INPUT_NODE_TYPE_DEFAULT} support this setting.
 * @systemapi
 * @param builder Reference created by {@link OH_AudioSuiteNodeBuilder_Create}.
 * @param callback Callback to functions that will write audio data and meta data.
 * @param userData Pointer to an application data structure that will be passed to the callback functions.
 * @return <ul>
 *         <li>{@link #AUDIOSUITE_SUCCESS} if execution succeeds.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. builder is nullptr, e.t.c.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuiteNodeBuilder_SetRequestMetaDataCallback(
    OH_AudioNodeBuilder* builder, OH_InputNode_RequestMetaDataCallback callback, void* userData);

/**
 * @brief Request to create audio node with audio node builder.
 *
 * When executing this function, the system will validate the parameters based on the audio node type in the builder.
 * The application can determine the cause of the error through the return value.
 *
 * @param audioSuitePipeline Reference created by OH_AudioSuiteEngine_CreatePipeline.
 * @param builder Audio node builder created by OH_AudioSuiteNodeBuilder_Create.
 * @param audioNode Pointer to a variable to receive the audio node.
 * @return <ul>
 *         <li>{@link #AUDIOSUITE_SUCCESS} if execution succeeds.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is nullptr or not valid value.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_CREATED_EXCEED_SYSTEM_LIMITS} the number of nodes
 *             of the current type exceeds the pipeline limit.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_REQUIRED_PARAMETERS_MISSING} if the input type is inputNode,
 *             but no callback function is set, e.t.c.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION}
 *             if the current constructor node type is output node but the Callback function was set,
 *             or the constructor node type is an effect node but the audio format or callback function was set.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_MEMORY_ALLOC_FAILED} if memory allocation failed.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_CreateNode(
    OH_AudioSuitePipeline* audioSuitePipeline, OH_AudioNodeBuilder* builder, OH_AudioNode** audioNode);

/**
 * @brief Destroy an audio node.
 *
 * Whether the node can be deleted depends on the state of the pipeline it belongs to.
 * If the pipeline is not in the stopped state and the node is in an active processing path,
 * the operation will return that deletion is not supported.
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds,
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is nullptr,
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_INVALID_STATE} if the pipeline is not stopped.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_DestroyNode(OH_AudioNode* audioNode);

/**
 * @brief Request to get audio node bypass status.
 *
 * Only effect node support bypass,
 * When application call this interface with an input node or output node,
 * it will return {@link #AUDIOSUITE_ERROR_INVALID_PARAM}
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param bypassStatus node bypass status, which will be returned as the output parameter,
 * When the value of bypassStatus is false, it indicates that the node has not been set to bypass;
 * when it is true, it means the node has been set to bypass.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not an effect node type.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetNodeBypassStatus(
    OH_AudioNode* audioNode, bool* bypassStatus);

/**
 * @brief Request to set the effect node bypass.
 *
 * This command can only be set on an effect node. when bypass is set true,
 * the effect node only passes data to the next node without performing any effect processing.
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param bypass This parameter determines whether the node merely forwards data transparently.
 *     True means the effect node only passes data to the next node without performing any effect processing.
 *     False means the effect node performs normal effect processing on the data.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if the audioNode is not an effect node.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_BypassEffectNode(OH_AudioNode* audioNode, bool bypass);

/**
 * @brief Set the audio format for input and output nodes, specify the audio format of the audio source for
 * the input node, or specify the target audio format for the output node.
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param audioFormat Audio Format.
 * @return <ul>
 *         <li>{@link #AUDIOSUITE_SUCCESS} if execution succeeds</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is nullptr.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if the audioNode is an effect node.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_UNSUPPORTED_FORMAT}
 *             if an unsupported format is set in audioFormat. [since 26.0.0]</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_STATE}
 *             if the pipeline where the node resides is not in the stop state.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetAudioFormat(OH_AudioNode* audioNode, OH_AudioFormat* audioFormat);

/**
 * @brief Set the audio format for input and output nodes, specify the audio format of the audio source for
 * the input node, or specify the target audio format for the output node.
 * @systemapi
 * @param audioNode Reference created by {@link OH_AudioSuiteEngine_CreateNode}.
 * @param audioFormat Audio Format.
 * @return <ul>
 *         <li>{@link #AUDIOSUITE_SUCCESS} if execution succeeds.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is nullptr.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if the audioNode is an effect node.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_STATE}
 *             if the pipeline where the node resides is not in the stop state.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuiteEngineSystem_SetAudioFormat(
    OH_AudioNode* audioNode, OH_AudioSuite_SystemNodeFormat* audioFormat);

/**
 * @brief Executing the connect command will link two nodes in sequence.
 *
 * Connect two nodes will alter the topology of the pipeline. This may result in partial data loss,
 * so it is recommended to perform this command when the engine is in stopped state.
 * Node connections follow a specific order: the input node is the starting point of the pipeline,
 * multiple effect nodes can be connected in between, and the output node is the endpoint of the pipeline.
 *
 * @param sourceAudioNode source node Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param destAudioNode dest node Reference created by OH_AudioSuiteEngine_CreateNode.
 * @return <ul>
 *         <li>{@link #AUDIOSUITE_SUCCESS} if execution succeeds.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid,
 *             e.g. sourceAudioNode is nullptr, e.t.c.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_STATE} if pipeline state is invalid,
 *             e.g. can not find output node, e.t.c.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_UNSUPPORTED_CONNECT}
 *             if connections between two node types are not supported.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_ConnectNodes(
    OH_AudioNode* sourceAudioNode, OH_AudioNode* destAudioNode);

/**
 * @brief Executing the disconnect command will sever the connection between two nodes.
 * This command alters the pipeline's topology and may result in partial data loss.
 * It is recommended to perform this operation when the engine is in a stopped state.
 *
 * @param sourceAudioNode Preceding audio node Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param destAudioNode Subsequent audio node Reference created by OH_AudioSuiteEngine_CreateNode.
 * @return <ul>
 *         <li>{@link #AUDIOSUITE_SUCCESS} if execution succeeds.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid,
 *             e.g. sourceAudioNode is nullptr, e.t.c.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_STATE} if pipeline state is invalid,
 *             e.g. can not find output node, e.t.c.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if sourceAudioNode and destAudioNode are the same node,
 *             e.t.c.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_DisconnectNodes(OH_AudioNode* sourceAudioNode, OH_AudioNode* destAudioNode);

/**
 * @brief Request to check whether the current system supports a specific node type.
 *
 * @param nodeType Audio node type. {@link OH_AudioNode_Type}
 * @param isSupported True means this node type is supported, False means this node type is not supported.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds,
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if param nullptr or not valid value.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_IsNodeTypeSupported(OH_AudioNode_Type nodeType, bool* isSupported);

/**
 * @brief Queries whether the system supports the creation of a specified system effect node type. You can call this API
 * before creating a node to process unsupported node types in advance.
 *
 * @systemapi
 * @param nodeType [in] Type of the system effect node to be queried.
 * @param isSupported [out] Query result, indicating whether the system effect node type is supported. true:
 *     supported; false: not supported. No initialization is required, and no content is written when the call fails.
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} Function executed successfully. </li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP}Permission verification failed because a non-system
 *         application uses the system API. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} parameter is invalid. The possible causes are as follows:
 *         <br>1. The nodeType value is not in the OH_AudioSuite_SystemNodeType enumeration.
 *         <br>2. isSupported is a null pointer. </li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM}Other exceptions occur in the system. </li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_IsSystemNodeTypeSupported(OH_AudioSuite_SystemNodeType nodeType, bool *isSupported);

/**
 * @brief Obtains the processing delay of the system effect node. A node needs to accumulate input data for a certain
 * period of time before generating output data. The delay is the delay between the output data and the input data.
 * @systemapi
 * @param audioNode [in] Handle of the system effect node, which is obtained through
 *     {@link OH_AudioSuiteEngine_CreateNode}. The node type is a value in the {@link OH_AudioSuite_SystemNodeType}
 *     enumeration.
 * @param latencyMs [out] Returns the processing delay of the system effect node, in milliseconds. No initialization
 *     is required, and no content is written when the call fails.
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} Function executed successfully. </li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP}Permission verification failed because a non-system
 *         application uses the system API. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} parameter is invalid. The possible causes are as follows:
 *         <br>1. The audioNode is a null pointer.
 *         <br>2. The latencyMs is a null pointer. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} node does not exist or has been destroyed. </li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION}Node type is not in
 *         {@link OH_AudioSuite_SystemNodeType} Enumeration. </li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM}Other exceptions occur in the system. </li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_GetSystemNodeLatency(OH_AudioNode *audioNode, int32_t *latencyMs);

/**
 * @brief Set equalizer frequency band gains of audio node.
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param frequencyBandGains The equalizer frequency band gains.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not an equalizer node.
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetEqualizerFrequencyBandGains(
    OH_AudioNode* audioNode, OH_EqualizerFrequencyBandGains frequencyBandGains);

/**
 * @brief Get equalizer frequency band gains of audio node.
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param frequencyBandGains Current equalizer frequency band gains of audioNode.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not an equalizer node.
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode or
 * frequencyBandGains is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetEqualizerFrequencyBandGains(
    OH_AudioNode* audioNode, OH_EqualizerFrequencyBandGains* frequencyBandGains);

/**
 * @brief Set sound field type of audio node.
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param soundFieldType The sound field type.
 * @return <ul>
           <li>{@link #AUDIOSUITE_SUCCESS} if execution succeeds.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a soundfield node.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetSoundFieldType(OH_AudioNode* audioNode, OH_SoundFieldType soundFieldType);

/**
 * @brief Get sound field type of audio node.
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param soundFieldType Current sound field type of audioNode.
 * @return <ul>
 *         <li>{@link #AUDIOSUITE_SUCCESS} if execution succeeds.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a soundfield node.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode or
 *             soundFieldType is nullptr, e.t.c.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetSoundFieldType(
    OH_AudioNode* audioNode, OH_SoundFieldType* soundFieldType);

/**
 * @brief Set environment type of audio node.
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param environmentType The environment type.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not an environment node.
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetEnvironmentType(
    OH_AudioNode* audioNode, OH_EnvironmentType environmentType);

/**
 * @brief Get environment type of audio node.
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param environmentType Current environment type of audioNode.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not an environment node.
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode or
 * environmentType is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetEnvironmentType(
    OH_AudioNode* audioNode, OH_EnvironmentType* environmentType);

/**
 * @brief Set voice beautifier type of audio node.
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param voiceBeautifierType the voice beautifier type.
 * @return <ul>
 *         <li>{@link #AUDIOSUITE_SUCCESS} if execution succeeds.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a voiceBeautifier node.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetVoiceBeautifierType(
    OH_AudioNode* audioNode, OH_VoiceBeautifierType voiceBeautifierType);

/**
 * @brief Get voice beautifier type of audio node.
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param voiceBeautifierType Current voice beautifier type of audioNode.
 * @return <ul>
*          <li>{@link #AUDIOSUITE_SUCCESS} if execution succeeds.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a voiceBeautifier node.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode or
 *             voiceBeautifierType is nullptr, e.t.c.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.</li></ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetVoiceBeautifierType(
    OH_AudioNode* audioNode, OH_VoiceBeautifierType* voiceBeautifierType);

/**
 * @brief Set position parameters for space rendering
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param position Position parameters.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a space render node.
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetSpaceRenderPositionParams(
    OH_AudioNode* audioNode, OH_AudioSuite_SpaceRenderPositionParams position);

/**
 * @brief Get position parameters for space rendering
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param position Position parameters.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a space render node.
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetSpaceRenderPositionParams(
    OH_AudioNode* audioNode, OH_AudioSuite_SpaceRenderPositionParams* position);

/**
 * @brief Set rotation parameters for space rendering
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param rotation Rotation parameters.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a space render node.
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetSpaceRenderRotationParams(
    OH_AudioNode* audioNode, OH_AudioSuite_SpaceRenderRotationParams rotation);

/**
 * @brief Get rotation parameters for space rendering
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param rotation Rotation parameters.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a space render node.
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetSpaceRenderRotationParams(
    OH_AudioNode* audioNode, OH_AudioSuite_SpaceRenderRotationParams* rotation);

/**
 * @brief Set extension parameters for space rendering
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param extension Extension parameters.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a space render node.
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetSpaceRenderExtensionParams(
    OH_AudioNode* audioNode, OH_AudioSuite_SpaceRenderExtensionParams extension);

/**
 * @brief Get extension parameters for space rendering
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param extension Extension parameters.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a space render node.
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetSpaceRenderExtensionParams(
    OH_AudioNode* audioNode, OH_AudioSuite_SpaceRenderExtensionParams* extension);

/**
 * @brief Set the tempo and pitch adjustment parameters.
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param speed value range: [0.5, 10.0] for Tempo, where 1.0 means normal tempo speed.
 * If the value is outside the valid range, {@link #AUDIOSUITE_ERROR_INVALID_PARAM} will be returned.
 * @param pitch value range: [0.1, 5.0] for Pitch, where 1.0 means normal pitch.
 * If the value is outside the valid range, {@link #AUDIOSUITE_ERROR_INVALID_PARAM} will be returned.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a tempo and pitch node.
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetTempoAndPitch(OH_AudioNode* audioNode, float speed, float pitch);

/**
 * @brief Get the tempo and pitch adjustment parameters.
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param speed value range: [0.5, 10.0] for Tempo.
 * @param pitch value range: [0.1, 5.0] for Pitch.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a tempo and pitch node.
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetTempoAndPitch(OH_AudioNode* audioNode, float* speed, float* pitch);

/**
 * @brief Set pure change voice option of audio node.
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param option Change voice option. {@link #OH_AudioSuite_PureVoiceChangeOption}
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a pure voice change node.
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetPureVoiceChangeOption(
    OH_AudioNode* audioNode, OH_AudioSuite_PureVoiceChangeOption option);

/**
 * @brief Get pure voice change option of audio node.
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param option Change voice option. {@link #OH_AudioSuite_PureVoiceChangeOption}
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a pure voice change node.
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetPureVoiceChangeOption(
    OH_AudioNode* audioNode, OH_AudioSuite_PureVoiceChangeOption* option);

/**
 * @brief Set general voice change type of audio node.
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param type Change voice type. {@link #OH_AudioSuite_GeneralVoiceChangeType}
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a general voice change node.
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetGeneralVoiceChangeType(
    OH_AudioNode* audioNode, OH_AudioSuite_GeneralVoiceChangeType type);

/**
 * @brief Get general voice change type of audio node.
 *
 * @param audioNode Reference created by OH_AudioSuiteEngine_CreateNode.
 * @param type Change voice type. {@link #OH_AudioSuite_GeneralVoiceChangeType}
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds
 * or {@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.
 * or {@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a general voice change node.
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.
 * or {@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetGeneralVoiceChangeType(
    OH_AudioNode* audioNode, OH_AudioSuite_GeneralVoiceChangeType* type);

/**
 * @brief Print AudioSuite runtime snapshot.
 *
 * @param audioSuiteEngine Pointer to the AudioSuiteEngine whose runtime snapshot needs to be displayed.
 * @param audioSuitePipeline Pointer to the AudioSuitePipeline whose runtime snapshot needs to be displayed.
 * If audioSuitePipeline is NULL: output all pipelines (all pipelines/nodes under the engine).
 * Otherwise, output only the snapshot of this pipeline and nodes.
 * @param fd is a file handle, indicates the location where the snapshot information is stored.
 * If the fd is less than 0, the snapshot information is stored in the log.
 * Otherwise, the snapshot is stored in the file pointed to by the fd handle in append mode.
 * @return {@link #AUDIOSUITE_SUCCESS} if execution succeeds,
 * or {@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is nullptr or not valid value.
 * or {@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.
 * @since 26.0.0
 */
OH_AudioSuite_Result OH_AudioSuite_PrintInfo(
    OH_AudioSuiteEngine* audioSuiteEngine, OH_AudioSuitePipeline* audioSuitePipeline, int fd);

/**
 * @brief Set param of system node.
 * @systemapi
 * @param audioNode Reference created by {@link OH_AudioSuiteEngine_CreateNode}.
 * @param param Parameter buffer.
 * @param paramSize Parameter buffer size.
 * @return <ul>
 *         <li>{@link #AUDIOSUITE_SUCCESS} if execution succeeds.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a system node.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuiteEngineSystem_SetNodeParam(
    OH_AudioNode* audioNode, uint8_t* param, uint32_t paramSize);

/**
 * @brief Get param of system node.
 * @systemapi
 * @param audioNode Reference created by {@link OH_AudioSuiteEngine_CreateNode}.
 * @param param Parameter buffer.
 * @param paramSize Parameter buffer size.
 * @return <ul>
 *         <li>{@link #AUDIOSUITE_SUCCESS} if execution succeeds.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a system node.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuiteEngineSystem_GetNodeParam(
    OH_AudioNode* audioNode, uint8_t* param, uint32_t paramSize);

/**
 * @brief Get input and output frame size of system node.
 * @systemapi
 * @param audioNode Reference created by {@link OH_AudioSuiteEngine_CreateNode}.
 * @param inSize Input frame size, unit is byte.
 * @param outSize Output frame size, unit is byte.
 * @return <ul>
 *         <li>{@link #AUDIOSUITE_SUCCESS} if execution succeeds.</li>
 *         <li>202 if a non-system application calls this system API.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_NODE_NOT_EXIST} if audioNode does not exist or has been destroyed.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} if audioNode is not a system node.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_INVALID_PARAM} if parameter is invalid, e.g. audioNode is nullptr, e.t.c.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_TIMEOUT} if an operation times out before completion.</li>
 *         <li>{@link #AUDIOSUITE_ERROR_SYSTEM} if the system has other abnormalities.</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuiteEngineSystem_GetNodeInOutSize(
    OH_AudioNode* audioNode, uint32_t* inSize, uint32_t* outSize);

/**
 * @brief Gets all style names supported by the metronome node. On devices that support metronome effect nodes, the list
 * always contains the "none" style. When this parameter is set to none, the node only adjusts the input audio speed,
 * and the output audio data does not contain the beat effect. When resources are not installed through
 * {@link OH_AudioSuite_InstallResource}, the list contains only "none". After the resource is installed, the list is a
 * union of none and the installed style.
 *
 * @systemapi
 * @param audioNode [in] Handle of the metronome node, which is obtained through {@link OH_AudioSuiteEngine_CreateNode}.
 * @param styleNames [out] Receive a list of supported metronome style names. For details, see
 *     {@link OH_AudioSuite_MetronomeStyleNames}. No initialization is required, and no content is written when the call
 *     fails.
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} Function executed successfully. </li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP}Permission verification failed because a non-system
 *         application uses the system API. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} parameter is invalid. The possible causes are as follows:
 *         <br>1. The audioNode is a null pointer.
 *         <br>2. styleNames is a null pointer. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} node does not exist or has been destroyed. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} node is not a metronome node. </li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM}Another exception occurs in the system. </li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_GetSupportedMetronomeStyles(
    OH_AudioNode *audioNode, OH_AudioSuite_MetronomeStyleNames *styleNames);

/**
 * @brief Sets the input audio analysis result for the metronome node. The profile is an analysis result of the input
 * audio, including beats(beats), downbeats(downbeats), song structure(song structure), and voice activity detection(
 * voice activity detection, VAD). This can only be set when the pipeline status is {@link OH_AudioSuite_PipelineState}.
 * AUDIOSUITE_PIPELINE_STOPPED. When the profile is not set, {@link OH_AudioSuiteEngine_StartPipeline} is called to
 * return {@link AUDIOSUITE_ERROR_INVALID_STATE}.
 *
 * @systemapi
 * @param audioNode [in] Handle of the metronome node, which is obtained through {@link OH_AudioSuiteEngine_CreateNode}.
 * @param profile [in] Pointer to the input audio analysis result.
 * @param profileSize [in] Profile content size, in bytes. The value ranges from 0 to 131072. That is, the maximum
 *     size is 128 KB.
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} Function executed successfully. </li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP}Permission verification failed because a non-system
 *         application uses the system API. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} parameter is invalid. The possible causes are as follows:
 *         <br>1. The audioNode is a null pointer.
 *         <br>2. The profile is a null pointer.
 *         <br>3. The value of profileSize is out of range. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} node does not exist or has been destroyed. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} node is not a metronome node, or the device does not
 *         provide a metronome algorithm. </li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE}The pipeline status is not
 *         {@link OH_AudioSuite_PipelineState}.AUDIOSUITE_PIPELINE_STOPPING: This API is invoked. </li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM}Other exceptions occur in the system. </li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_SetMetronomeProfile(
    OH_AudioNode *audioNode, const void *profile, int32_t profileSize);

/**
 * @brief Sets the style name of the metronome node. It can be set during pipeline operation or stop, and the new value
 * takes effect at the next frame boundary.
 * @systemapi
 * @param audioNode [in] Handle of the metronome node, which is obtained through {@link OH_AudioSuiteEngine_CreateNode}.
 * @param styleName [in] name of the metronome style to be set. It is one of the return values of
 *     {@link OH_AudioSuite_GetSupportedMetronomeStyles}.
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} Function executed successfully. </li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP}Permission verification failed because a non-system
 *         application uses the system API. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} parameter is invalid. The possible causes are as follows:
 *         <br>1. The audioNode is a null pointer.
 *         <br>2. StyleName is a null pointer.
 *         <br>3. styleName is not in the list of supported style names. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} node does not exist or has been destroyed. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} node is not a metronome node. </li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM}Another exception occurred in the system. </li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_SetMetronomeStyle(OH_AudioNode *audioNode, const char *styleName);

/**
 * @brief Gets the style name of the metronome node. Returns "none" when the metronome node does not set the style name
 * through {@link OH_AudioSuite_SetMetronomeStyle}.
 *
 * @systemapi
 * @param audioNode [in] Handle of the metronome node, which is obtained through {@link OH_AudioSuiteEngine_CreateNode}.
 * @param styleName [out] Returns the current style name, including the terminator. It is recommended that the size
 *     be allocated by {@link OH_AUDIO_SUITE_METRONOME_STYLE_NAME_MAX_LEN}byte. No initialization is required, and no
 *     content is written when the call fails.
 * @param styleNameSize [in] Size of the styleName buffer, in bytes. The value must be greater than 0.
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} Function executed successfully. </li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP}Permission verification failed because a non-system
 *         application uses the system API. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} parameter is invalid. The possible causes are as follows:
 *         <br>1. The audioNode is a null pointer.
 *         <br>2. The styleName is a null pointer.
 *         <br>3. The value of styleNameSize is 0 or less than the length of the current style name containing the
 *         terminator. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} node does not exist or has been destroyed. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} node is not a metronome node. </li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM}Other exceptions occur in the system. </li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_GetMetronomeStyle(OH_AudioNode *audioNode, char *styleName, uint32_t styleNameSize);

/**
 * @brief Sets the speed of the metronome node. The value 0 indicates that the input audio speed is not adjusted. If
 * bpm(beats per minute) is not set for a node through this interface, the default value is 0. It can be set during
 * pipeline operation or stop, and the new value takes effect at the next frame boundary.
 *
 * @systemapi
 * @param audioNode [in] Handle of the metronome node, which is obtained through {@link OH_AudioSuiteEngine_CreateNode}.
 * @param bpm [in] Speed of the metronome, in beats/minute. The value range is 0 or [100, 200].
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} Function executed successfully. </li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP}Permission verification failed because a non-system
 *         application uses the system API. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} parameter is invalid. The possible causes are as follows:
 *         <br>1. The audioNode is a null pointer.
 *         <br>2. The bpm is not in the valid range. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} node does not exist or has been destroyed. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} node is not a metronome node. </li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM}Another exception occurs in the system. </li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_SetMetronomeBpm(OH_AudioNode *audioNode, uint32_t bpm);

/**
 * @brief Gets the speed of the metronome node. Returns 0 when the metronome node does not set bpm via
 * {@link OH_AudioSuite_SetMetronomeBpm}.
 * @systemapi
 * @param audioNode [in] Handle of the metronome node, which is obtained through {@link OH_AudioSuiteEngine_CreateNode}.
 * @param bpm [out] Returns the metronome speed in beats per minute. No initialization is required, and no content
 *     is written when the call fails.
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} Function executed successfully. </li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP}Permission verification failed because a non-system
 *         application uses the system API. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} parameter is invalid. The possible causes are as follows:
 *         <br>1. The audioNode is a null pointer.
 *         <br>2. bpm is a null pointer. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} node does not exist or has been destroyed. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} node is not a metronome node. </li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM}Another exception occurs in the system. </li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_GetMetronomeBpm(OH_AudioNode *audioNode, uint32_t *bpm);

/**
 * @brief Sets the average loudness of the input audio for the metronome node. Input the average loudness of the audio,
 * and generate the audio loudness of the metronome based on the reference. This can only be set when the pipeline
 * status is {@link OH_AudioSuite_PipelineState}.AUDIOSUITE_PIPELINE_STOPPED.
 * @systemapi
 * @param audioNode [in] Handle of the metronome node, which is obtained through {@link OH_AudioSuiteEngine_CreateNode}.
 * @param inputLoudness [in] Average loudness of the input audio. The unit is LUFS. The value range is [–80.0, 0.0].
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} Function executed successfully. </li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP}Permission verification failed because a non-system
 *         application uses the system API. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} parameter is invalid. The possible causes are as follows:
 *         <br>1. The audioNode is a null pointer.
 *         <br>2. The inputLoudness is not in the range [-80.0, 0.0]. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} node does not exist or has been destroyed. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} node is not a metronome node. </li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE}The pipeline status is not
 *         {@link OH_AudioSuite_PipelineState}.AUDIOSUITE_PIPELINE_STOPPING: This API is invoked. </li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM}Other exceptions occur in the system. </li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_SetMetronomeInputLoudness(OH_AudioNode *audioNode, float inputLoudness);

/**
 * @brief Defines the callback method type when a resource installation request is completed. This interface is invoked
 * when callback is triggered after {@link OH_AudioSuite_InstallResource} is successfully invoked and the framework is
 * installed asynchronously. {@link OH_AudioSuite_InstallResource} does not trigger a callback when the call fails.
 *
 * @systemapi
 * @param userData [in] User data transferred to {@link OH_AudioSuite_InstallResource}.
 * @param type [in] Type of the resource to be installed.
 * @param errorCode [in] Overall installation result.
 * @since 26.1.0
 */
typedef void (*OH_AudioSuite_ResourceInstallCallback)(
    void *userData, OH_AudioSuite_ResourceType type, OH_AudioSuite_Result errorCode);

/**
 * @brief Install node resources to the audio editing system service. Installed resources are used by the algorithm of
 * the corresponding node when the pipeline is running. The interface delivers only tasks, and the final installation
 * result is reported through callback. If any file fails, the files that have been installed will be deleted. Each
 * resource type can be installed only once.
 *
 * @systemapi
 * @param type [in] Type of the resource to be installed.
 * @param files [in] Array of resource files to be installed.
 * @param size [in] Number of elements in the files array. The value ranges from 0 to 128.
 * @param callback [in] Callback for receiving the overall installation result.
 * @param userData [in] User data transferred to the callback. The value can be empty. Ensure that this parameter is
 *     valid when callback is invoked.
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} Function executed successfully. </li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP}Permission verification failed because a non-system
 *         application uses the system API. </li>
 *         The <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} parameter is invalid. The possible causes are as follows:
 *         <br>1. The type is invalid.
 *         <br>2. Files is a null pointer.
 *         <br>3. The callback is a null pointer.
 *         <br>4. The size is out of the valid range.
 *         <br>5. The fileName field is empty, contains path separators, or exceeds
 *         {@link OH_AUDIO_SUITE_RESOURCE_FILE_NAME_MAX_LEN}.
 *         <br>6. The value of fileSize cannot be greater than 0.
 *         7. The total size of all files exceeds 52428800 bytes (50 MB). </li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE} Resources have been installed for this type. </li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM}Another exception occurs in the system. </li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_InstallResource(OH_AudioSuite_ResourceType type,
    const OH_AudioSuite_ResourceFileInfo *files, uint32_t size,
    OH_AudioSuite_ResourceInstallCallback callback, void *userData);

#ifdef __cplusplus
}
#endif
/** @} */
#endif // NATIVE_AUDIO_SUITE_ENGINE_H

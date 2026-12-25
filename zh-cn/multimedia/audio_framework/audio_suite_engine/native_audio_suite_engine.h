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
 * @brief 提供音频编创相关C接口定义，包含多种专业级音频效果处理功能，服务于音频编辑和创作类应用场景。
 *
 * @since 22
 * @version 1.0
 */
/**
 * @file native_audio_suite_engine.h
 *
 * @brief 声明与音频编创相关接口。（包括引擎、管线、节点）。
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
 * @brief 创建音频编创引擎。
 *
 * @param audioSuiteEngine 音频编创引擎句柄，指向接收audioSuiteEngine变量的指针。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数audioSuiteEngine为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE} 引擎已经被初始化。</li>
 *         <li>{@link AUDIOSUITE_ERROR_MEMORY_ALLOC_FAILED} 内存申请失败。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_Create(OH_AudioSuiteEngine** audioSuiteEngine);

/**
 * @brief 销毁音频编创引擎句柄。
 *
 * @param audioSuiteEngine 音频编创引擎句柄，通过{@link OH_AudioSuiteEngine_Create}获取句柄。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数audioSuiteEngine为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE} 引擎已被去初始化、引擎未创建或引擎未初始化。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_Destroy(OH_AudioSuiteEngine* audioSuiteEngine);

/**
 * @brief 在当前音频编创引擎中创建1个管线。管线是引擎内负责音频编创的执行单元，1个引擎可创建多个管线。
 * <br>支持最多创建10条管线。在API版本26.0.0之前，实时预览管线最多创建1条；在API版本26.0.0及以后，
 * 不再对实时预览管线的数量做单独限制，但管线的总数仍不得超过10条。
 * <br>每个管线必须至少包含1个输入节点，有且只有1个输出节点。
 * <br>当管线在{@link OH_AudioSuite_PipelineWorkMode}.AUDIOSUITE_PIPELINE_EDIT_MODE模式下工作时，支持所有的效果节点。
 * <br>在API version 23之前，
 * 当管线在{@link OH_AudioSuite_PipelineWorkMode}.AUDIOSUITE_PIPELINE_REALTIME_MODE模式下工作时，仅支持
 * {@link OH_AudioNode_Type}.EFFECT_NODE_TYPE_EQUALIZER效果节点；
 * <br>在API version 23及以后，
 * 当管线在{@link OH_AudioSuite_PipelineWorkMode}.AUDIOSUITE_PIPELINE_REALTIME_MODE模式下工作时，支持所有效果节点。
 *
 * @param audioSuiteEngine 音频编创引擎句柄。通过{@link OH_AudioSuiteEngine_Create}获取句柄。
 * @param audioSuitePipeline 音频编创管线句柄。
 * @param workMode 管线工作模式。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM}
 *             参数audioSuiteEngine为空指针或参数audioSuitePipeline为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_ENGINE_NOT_EXIST} 未初始化引擎。</li>
 *         <li>{@link AUDIOSUITE_ERROR_CREATED_EXCEED_SYSTEM_LIMITS}
 *             创建管线数量超过系统最大数量限制（引擎最多创建10条管线）。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_MEMORY_ALLOC_FAILED} 内存申请失败。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_CreatePipeline(
    OH_AudioSuiteEngine* audioSuiteEngine,
    OH_AudioSuitePipeline** audioSuitePipeline, OH_AudioSuite_PipelineWorkMode workMode);

/**
 * @brief 销毁音频编创管线句柄。
 *
 * @param audioSuitePipeline 音频编创管线句柄。通过{@link OH_AudioSuiteEngine_CreatePipeline}获取需要销毁的句柄。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数audioSuitePipeline为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_PIPELINE_NOT_EXIST} 管线不存在或已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_DestroyPipeline(OH_AudioSuitePipeline* audioSuitePipeline);

/**
 * @brief 开始运行该管线，管线会进入{@link OH_AudioSuite_PipelineState}.AUDIOSUITE_PIPELINE_RUNNING运行状态。
 *
 * @param audioSuitePipeline 音频编创管线句柄。通过{@link OH_AudioSuiteEngine_CreatePipeline}获取句柄。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数audioSuitePipeline为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_PIPELINE_NOT_EXIST} 管线不存在或已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE} 管线已在运行或节点连接异常。可能的原因如下：
 *             1. 管线已经在运行状态；
 *             2. 当前管线中不存在输出类型节点；
 *             3. 起始节点不是输入类型节点。4. HOA（High-Order Ambisonics）音频格式的输入节点未连接HOA空间渲染节点，
 *             或HOA空间渲染节点的前置节点不是HOA格式的输入节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_StartPipeline(OH_AudioSuitePipeline* audioSuitePipeline);

/**
 * @brief 停止运行该管线，管线会进入{@link OH_AudioSuite_PipelineState}.AUDIOSUITE_PIPELINE_STOPPED停止状态。
 * 该函数不会改变管线中节点之间的连接关系，管线一旦被停止
 * ，{@link OH_AudioSuiteEngine_RenderFrame}就不能再进行音频处理。
 *
 * @param audioSuitePipeline 音频编创管线句柄。通过{@link OH_AudioSuiteEngine_CreatePipeline}获取句柄。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数audioSuitePipeline为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_PIPELINE_NOT_EXIST} 管线不存在或已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE} 管线已在停止状态。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_StopPipeline(OH_AudioSuitePipeline* audioSuitePipeline);

/**
 * @brief 获取当前管线的状态。
 *
 * @param audioSuitePipeline 音频编创管线句柄。通过{@link OH_AudioSuiteEngine_CreatePipeline}获取句柄。
 * @param pipelineState 管线状态的输出参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioSuitePipeline为空指针等。</li>
 *         <li>{@link AUDIOSUITE_ERROR_PIPELINE_NOT_EXIST} 管线不存在或已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetPipelineState(
    OH_AudioSuitePipeline* audioSuitePipeline, OH_AudioSuite_PipelineState* pipelineState);

/**
 * @brief 应用调用此接口获取管线处理后的音频数据（针对单输出效果节点）。
 *
 * @param audioSuitePipeline 音频编创管线句柄。通过{@link OH_AudioSuiteEngine_CreatePipeline}获取句柄。
 * @param audioData 获取音频需要写入的数据地址。
 * @param requestFrameSize audioData的内存字节大小，需大于0。
 * @param responseSize 管线写入audioData的音频数据大小，不会大于requestFrameSize，单位为字节(Byte)。
 * @param finishedFlag 标识当前管线是否渲染完成。
 *     true表示所有数据处理已完成，应用不应再调用此接口；false表示数据处理尚未完成。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数为空指针或无效值。可能的原因如下：
 *             1. 参数audioSuitePipeline为空指针；
 *             2. 参数audioData为空指针；
 *             3. 参数requestFrameSize小于等于0；
 *             4. 参数responseSize为空指针；
 *             5. 参数finishedFlag为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_PIPELINE_NOT_EXIST} 管线不存在或已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE} 管线不在运行状态。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION}
 *             管线渲染已完成（之前调用该接口时finishedFlag已写入为true）。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_RenderFrame(OH_AudioSuitePipeline* audioSuitePipeline,
    void* audioData, int32_t requestFrameSize, int32_t* responseSize, bool* finishedFlag);

/**
 * @brief 渲染该管线，获取管线处理后的音频数据。针对多输出效果节点，比如包含音源分离节点的管线，
 * audioDataArray的大小需与效果节点的输出数量一一对应（例如：音源分离节点需两个：第1个为人声，第2个为背景声）。
 *
 * @param audioSuitePipeline 音频编创管线句柄。通过{@link OH_AudioSuiteEngine_CreatePipeline}获取句柄。
 * @param audioDataArray 用户读取音频数据时所使用的数组指针，每个一维数组大小需一致。
 * @param responseSize 管线写入audioDataArray的音频数据大小。系统会确保每个一维数组被填充的数据大小一致，
 *     单位为字节(Byte)。
 * @param finishedFlag 标记当前管线是否渲染完成。
 *     true表示所有数据处理已完成，应用不应再调用此接口；false表示数据处理尚未完成。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数为空指针或无效值。可能的原因如下：
 *             1. 参数audioSuitePipeline为空指针；
 *             2. 参数audioDataArray为空指针；
 *             3. 参数audioDataArray中的某个成员为空指针；
 *             4. 参数audioDataArray中的requestFrameSize小于等于0；
 *             5. 参数responseSize为空指针；
 *             6. 参数finishedFlag为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_PIPELINE_NOT_EXIST} 管线不存在或已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE} 管线不在运行状态。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION}
 *             管线渲染已完成（之前调用该接口时finishedFlag已写入为true）。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_MultiRenderFrame(OH_AudioSuitePipeline* audioSuitePipeline,
    OH_AudioDataArray* audioDataArray, int32_t* responseSize, bool* finishedFlag);

/**
 * @brief 应用程序使用此接口进行音频数据和元数据处理。
 * 应用需在metaFrame结构体中指定audioData和metaData指针及其对应的大小（AudioDataSize和metaDataSize）。
 * <br>处理完成后，实际输出的数据大小将通过responseAudioSize和responseMetaSize返回。
 *
 * @systemapi
 * @param audioSuitePipeline 音频编创管线句柄。通过{@link OH_AudioSuiteEngine_CreatePipeline}获取。
 * @param metaFrame 音频元数据帧结构体指针。
 * @param responseAudioSize 接口实际写入的音频数据的大小，单位是字节(Byte)。
 * @param responseMetaSize 接口实际写入的元数据的大小，单位是字节(Byte)。
 * @param finishedFlag 该标志用于向用户指示是否已完成所有数据处理。
 *     true表示所有数据处理已完成，应用不应再调用此接口；false表示数据处理尚未完成。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>202 非系统应用调用了此系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数为空指针或其他非法值。</li>
 *         <li>{@link AUDIOSUITE_ERROR_PIPELINE_NOT_EXIST} 管线不存在或已被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE} 管线不在运行状态。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION}
 *             管线渲染已完成（之前调用该接口时finishedFlag已写入为true）。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuiteEngine_MetaRenderFrame(OH_AudioSuitePipeline* audioSuitePipeline,
    OH_AudioSuite_MetaFrame* metaFrame, int32_t* responseAudioSize, int32_t* responseMetaSize, bool* finishedFlag);

/**
 * @brief 获取一个音频编创节点构造器，用于配置并创建音频节点。构建器可复用，但若新节点属性与之前不同，
 * 必须使用{@link OH_AudioSuiteNodeBuilder_Reset}重置。
 *
 * @param builder 音频编创节点构造器句柄。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，builder为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_MEMORY_ALLOC_FAILED} 内存申请失败。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteNodeBuilder_Create(OH_AudioNodeBuilder** builder);

/**
 * @brief 销毁一个音频编创节点构造器。使用完构造器后必须调用此函数进行销毁。
 *
 * @param builder 音频编创节点构造器句柄。通过{@link OH_AudioSuiteNodeBuilder_Create}获取句柄。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，builder为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteNodeBuilder_Destroy(OH_AudioNodeBuilder* builder);

/**
 * @brief 重置一个音频编创节点构造器，同时将之前使用接口设置参数重置。若需复用构建器创建属性不同的新节点，
 * 必须调用此接口清除所有属性（如节点类型等）。
 *
 * @param builder 音频编创节点构造器句柄。通过{@link OH_AudioSuiteNodeBuilder_Create}获取句柄。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，builder为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteNodeBuilder_Reset(OH_AudioNodeBuilder* builder);

/**
 * @brief 设置当前节点构造器需要构造的节点类型。创建节点时会根据类型验证其他参数，所有节点类型的创建均需设置此属性。
 *
 * @param builder 音频编创节点构造器句柄。通过{@link OH_AudioSuiteNodeBuilder_Create}获取句柄。
 * @param type 节点类型。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 配置节点类型成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效，例如，builder为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteNodeBuilder_SetNodeType(OH_AudioNodeBuilder* builder, OH_AudioNode_Type type);

/**
 * @brief 设置要由构建器创建的音频节点类型。
 *
 * @systemapi
 * @param builder 音频编创节点构造器句柄。通过{@link OH_AudioSuiteNodeBuilder_Create}获取。
 * @param type {@link OH_AudioSuite_SystemNodeType}音频系统节点类型。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 配置节点类型成功。</li>
 *         <li>202 非系统应用调用了此系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效，例如，builder为空指针。</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuiteNodeBuilderSystem_SetNodeType(
    OH_AudioNodeBuilder* builder, OH_AudioSuite_SystemNodeType type);

/**
 * @brief 配置输入/输出节点的音频格式。只能在创建节点之前使用。对于输入节点，此函数可使应用指定写入数据的音频格式；
 * <br>对于输出节点，此函数可使应用指定其期望获取数据的音频格式；
 * <br>对于其他类型的节点则不支持调用此函数进行音频格式设置。
 *
 * @param builder 音频编创节点构造器句柄。通过{@link OH_AudioSuiteNodeBuilder_Create}获取句柄。
 * @param audioFormat 音频流格式。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效，例如，builder为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_FORMAT} audioFormat中的channelCount不支持。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteNodeBuilder_SetFormat(OH_AudioNodeBuilder* builder, OH_AudioFormat audioFormat);

/**
 * @brief 设置节点支持的音频格式。
 *
 * @systemapi
 * @param builder 音频编创节点构造器句柄。通过{@link OH_AudioSuiteNodeBuilder_Create}获取。
 * @param audioFormat 音频节点格式。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>202 非系统应用调用了此系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效，例如，builder为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_FORMAT} audioFormat中的某种音频格式不支持。</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuiteNodeBuilderSystem_SetFormat(
    OH_AudioNodeBuilder* builder, OH_AudioSuite_SystemNodeFormat audioFormat);

/**
 * @brief 定义输入节点请求数据的回调函数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param userData 用户使用的数据指针。系统调用此回调函数时，
 *     将使用{@link OH_AudioSuiteNodeBuilder_SetRequestDataCallback}接口传入的userData。
 * @param audioData 系统提供的内存地址，用于将需要处理的音频数据流写入（需由用户填充）。
 * @param audioDataSize audioData内存地址指向的音频数据大小，单位为字节(Byte)。
 * @param finished 标记audioNode节点需要处理的音频数据流是否已经写入完成。
 *     true表示应用的所有数据已被消费，pipeline将不再调用此接口；false表示应用仍有数据需要传递给pipeline。
 * @return 写入audioData缓冲区的有效数据长度，单位为字节(Byte)。
 *     <br>返回值范围必须在[0, audioDataSize]范围内，如果返回值小于0，系统会将其修改为0，
 *     <br>如果返回值大于audioDataSize，系统会将其修改为audioDataSize。
 * @since 22
 */
typedef int32_t (*OH_InputNode_RequestDataCallback)(
    OH_AudioNode* audioNode, void* userData, void* audioData, int32_t audioDataSize, bool* finished);

/**
 * @brief 配置当前输入节点构造器的写入音频数据回调函数。
 *
 * @param builder 音频编创节点构造器句柄。通过{@link OH_AudioSuiteNodeBuilder_Create}获取句柄。
 * @param callback 写入当前节点音频数据的回调接口。
 * @param userData 用户自定义数据，在回调函数callback中传入给用户。不使用时可传空指针。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 可能的原因如下：
 *             1. 参数builder为空指针；
 *             2. 参数callback为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteNodeBuilder_SetRequestDataCallback(
    OH_AudioNodeBuilder* builder, OH_InputNode_RequestDataCallback callback, void* userData);

/**
 * @brief 请求元数据的回调函数，仅{@link INPUT_NODE_TYPE_DEFAULT}支持此设置。
 * 每当应用程序或用户调用{@link OH_AudioSuiteEngine_MetaRenderFrame}时，
 * 则会触发一次回调。
 *
 * @systemapi
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取。
 * @param userData 由用户传递的用户数据指针。
 * @param metaFrame 音频元数据帧结构体指针。
 * @param responseMetaDataSize 应用程序实际写入的元数据的大小，单位是字节(Byte)。
 * @param finished 此布尔值表示是否已成功写入所有音频数据。
 *     true表示所有音频数据已成功写入；false表示仍有音频数据待写入。
 * @return 写入audio data缓冲区的有效音频数据长度，单位为字节(Byte)。
 *     <br>返回值范围为[0, metaFrame->AudioDataSize]。
 * @since 26.0.0
 */
typedef int32_t (*OH_InputNode_RequestMetaDataCallback)(OH_AudioNode* audioNode, void* userData,
    OH_AudioSuite_MetaFrame* metaFrame, int32_t* responseMetaDataSize, bool* finished);

/**
 * @brief 配置当前输入节点构造器的写入音频数据和元数据回调函数。只有{@link INPUT_NODE_TYPE_DEFAULT}支持该设置。
 *
 * @systemapi
 * @param builder 音频编创节点构造器句柄。通过{@link OH_AudioSuiteNodeBuilder_Create}获取。
 * @param callback 用户自定义数据，会在callback函数中将地址传入给用户，如果不使用，可以传入空指针。
 * @param userData 指向将传递给回调函数的应用程序数据结构的指针。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>202 非系统应用调用了此系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数非法，例如，参数builder为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuiteNodeBuilder_SetRequestMetaDataCallback(
    OH_AudioNodeBuilder* builder, OH_InputNode_RequestMetaDataCallback callback, void* userData);

/**
 * @brief 根据音频编创构造器在音频管线中构造一个音频节点。当执行此函数，
 * 系统会基于builder中设置的节点类型校验参数的合法性。
 * <br>应用可以通过返回值确定错误发生的原因。
 *
 * @param audioSuitePipeline 音频编创管线句柄。通过{@link OH_AudioSuiteEngine_CreatePipeline}获取句柄。
 * @param builder 音频编创节点构造器句柄。通过{@link OH_AudioSuiteNodeBuilder_Create}获取句柄。
 * @param audioNode 输出参数，用于返回创建的音频编创节点句柄的指针。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数为空指针或无效值。可能的原因如下：
 *             1. 参数audioSuitePipeline为空指针；
 *             2. 参数builder为空指针；
 *             3. 参数audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_CREATED_EXCEED_SYSTEM_LIMITS}
 *             当构建当前类型的节点数量超过管线限制。例如，在API version 24之前，创建效果类节点的数量超过5个；在API
 *             version 24及以后，创建效果类节点的数量超过15个。</li>
 *         <li>{@link AUDIOSUITE_ERROR_REQUIRED_PARAMETERS_MISSING}
 *             构建builder中type类型的节点时缺少必要参数。例如，builder未设置节点类型。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION}
 *             当前构造器节点类型为输出节点但设置了回调函数，或构造器节点类型为效果节点但设置了音频格式或回调函数。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_MEMORY_ALLOC_FAILED} 内存申请失败。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_CreateNode(
    OH_AudioSuitePipeline* audioSuitePipeline, OH_AudioNodeBuilder* builder, OH_AudioNode** audioNode);

/**
 * @brief 销毁一个音频编创节点。节点是否可以被销毁取决于它所属管线的状态，
 * 如果管线不处于{@link OH_AudioSuite_PipelineState}.AUDIOSUITE_PIPELINE_STOPPED停止状态，
 * 而节点处于管线处理路径中，将销毁失败。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE} 管线不在停止状态。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_DestroyNode(OH_AudioNode* audioNode);

/**
 * @brief 获取当前节点的效果使能状态。仅效果节点支持获取。
 * <br>若对输入或输出节点调用此接口，将返回AUDIOSUITE_ERROR_INVALID_PARAM错误码。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param bypassStatus 获取当前效果类节点使能状态，false表示未跳过节点处理，true表示已跳过节点处理。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数audioNode或bypassStatus为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非效果类节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetNodeBypassStatus(
    OH_AudioNode* audioNode, bool* bypassStatus);

/**
 * @brief 设置当前节点的效果使能状态（仅效果节点支持）。当bypass为true时，效果节点仅透传数据，不进行任何效果处理。
 * <br>当bypass为false时，效果节点进行对应的效果处理。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param bypass 当前效果类节点使能状态。
 *     true表示效果节点仅将数据透传给下一个节点，不执行任何效果处理；false表示效果节点对数据正常执行效果处理。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode为非效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_BypassEffectNode(OH_AudioNode* audioNode, bool bypass);

/**
 * @brief 配置输入/输出节点的音频格式，在创建节点之后使用，只有输入和输出节点能够设置。输入节点指定音源格式，
 * 输出节点指定目标格式。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param audioFormat 指向音频流格式的指针，用于设置音频格式信息。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数audioNode或audioFormat为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode是效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_FORMAT} （API版本26.0.0新增）参数audioFormat为不支持的格式。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE} 管线不在停止状态。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetAudioFormat(OH_AudioNode* audioNode, OH_AudioFormat* audioFormat);

/**
 * @brief 设置输入输出节点的音频格式，指定音频源的音频格式输入节点，或为输出节点指定目标音频格式。
 *
 * @systemapi
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取。
 * @param audioFormat 音频格式。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>202 非系统应用调用了此系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数为空指针或其他非法值。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或已被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} 节点是效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE} 管线不在停止状态。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuiteEngineSystem_SetAudioFormat(
    OH_AudioNode* audioNode, OH_AudioSuite_SystemNodeFormat* audioFormat);

/**
 * @brief 连接两个节点，数据流走向从sourceAudioNode到destAudioNode。连接节点将改变管线拓扑，可能导致部分数据丢失，
 * 建议在引擎停止状态下执行此操作。
 * <br>节点连接顺序：输入节点 -> 效果节点 -> 输出节点。
 *
 * @param sourceAudioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param destAudioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数sourceAudioNode或destAudioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_CONNECT} 节点之间不支持连接。可能的原因如下：
 *             1. 参数sourceAudioNode类型为输出类型节点；
 *             2. 参数destAudioNode类型为输入类型节点；
 *             3. 参数sourceAudioNode和destAudioNode为同一个节点；
 *             4. 参数sourceAudioNode为音源分离类型，但是destAudioNode类型不为输出类型节点；
 *             5. 参数sourceAudioNode和destAudioNode不为同一个管线中的节点；
 *             6. 管线状态为运行状态，但是destAudioNode不为mix类型节点；
 *             7. 管线状态为运行状态，destAudioNode为mix类型节点，但是sourceAudioNode节点未连接输入类型节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE} 管线为无效状态。例如，无法找到输出节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_ConnectNodes(
    OH_AudioNode* sourceAudioNode, OH_AudioNode* destAudioNode);

/**
 * @brief 断开两个节点的连接。此操作将改变管线拓扑并可能导致数据丢失，建议在引擎停止状态下执行。
 *
 * @param sourceAudioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param destAudioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数sourceAudioNode或destAudioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} 不支持操作。可能的原因如下：
 *             1. 参数sourceAudioNode类型为输出类型节点；
 *             2. 参数destAudioNode类型为输入类型节点；
 *             3. 参数sourceAudioNode和destAudioNode为同一个节点；
 *             4. 参数sourceAudioNode和destAudioNode不为同一个管线中的节点；
 *             5. 管线状态为运行状态，但是destAudioNode不为mix类型节点；
 *             6. 管线状态为运行状态，destAudioNode为mix类型节点，但是mix节点当前只连接了sourceAudioNode一个输入。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE} 管线为无效状态。例如，无法找到输出节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_DisconnectNodes(OH_AudioNode* sourceAudioNode, OH_AudioNode* destAudioNode);

/**
 * @brief 查询当前系统是否支持创建指定的节点类型，避免节点创建失败。调用该接口时不依赖引擎及管线状态，仅跟系统相关，
 * 无需创建引擎及管线。
 *
 * @param nodeType 待查的节点类型。
 * @param isSupported 表示是否支持当前节点的创建。false表示未支持，true表示已支持。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 查询函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM}
 *             传入非法参数。例如，入参nodeType不在OH_AudioNode_Type枚举类型范围内、isSupported为空指针等。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_IsNodeTypeSupported(OH_AudioNode_Type nodeType, bool* isSupported);

/**
 * @brief 查询系统是否支持创建指定的系统效果节点类型。
 * 可在创建节点前调用本接口，提前处理不支持的节点类型。
 *
 * @systemapi
 * @param nodeType [in] 需要查询的系统效果节点类型。
 * @param isSupported [out] 查询结果，表示是否支持该系统效果节点类型。true表示支持，false表示不支持。
 *     无需初始化，调用失败时不会写入内容。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP} 权限校验失败，非系统应用使用了系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效，可能原因如下：
 *         <br>1. nodeType不在OH_AudioSuite_SystemNodeType枚举内。
 *         <br>2. isSupported为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_IsSystemNodeTypeSupported(OH_AudioSuite_SystemNodeType nodeType, bool *isSupported);

/**
 * @brief 获取系统效果节点的处理时延。
 * 节点需要先积累一定时长的输入数据，才开始产出输出数据。输出数据相对输入数据滞后的时长，即为该时延。
 *
 * @systemapi
 * @param audioNode [in] 系统效果节点句柄，通过{@link OH_AudioSuiteEngine_CreateNode}获取，
 *     节点类型为{@link OH_AudioSuite_SystemNodeType}枚举中的值。
 * @param latencyMs [out] 返回系统效果节点的处理时延，单位为毫秒（ms）。无需初始化，调用失败时不会写入内容。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP} 权限校验失败，非系统应用使用了系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效，可能原因如下：
 *         <br>1. audioNode为空指针。
 *         <br>2. latencyMs为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或已被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} 节点类型不在
 *         {@link OH_AudioSuite_SystemNodeType}枚举内。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_GetSystemNodeLatency(OH_AudioNode *audioNode, int32_t *latencyMs);

/**
 * @brief 设置当前均衡器节点的频段增益效果。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param frequencyBandGains 均衡器节点的均衡参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非均衡器节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 可能的原因如下：
 *             1. 参数audioNode为空指针；
 *             2. 参数frequencyBandGains每个成员的值不在[-10, 10]范围内。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetEqualizerFrequencyBandGains(
    OH_AudioNode* audioNode, OH_EqualizerFrequencyBandGains frequencyBandGains);

/**
 * @brief 获取当前均衡器节点的频段增益效果。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param frequencyBandGains 均衡器节点的均衡参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非均衡器节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode或frequencyBandGains为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetEqualizerFrequencyBandGains(
    OH_AudioNode* audioNode, OH_EqualizerFrequencyBandGains* frequencyBandGains);

/**
 * @brief 设置声场效果节点的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param soundFieldType 声场效果节点的配置参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非声场节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetSoundFieldType(OH_AudioNode* audioNode, OH_SoundFieldType soundFieldType);

/**
 * @brief 获取声场效果节点的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param soundFieldType 声场效果节点的配置参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非soundFieldType节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode或soundFieldType为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetSoundFieldType(
    OH_AudioNode* audioNode, OH_SoundFieldType* soundFieldType);

/**
 * @brief 设置环境效果节点的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param environmentType 环境效果节点的配置参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非环境节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetEnvironmentType(
    OH_AudioNode* audioNode, OH_EnvironmentType environmentType);

/**
 * @brief 获取环境效果节点的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param environmentType 环境效果节点的配置参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非环境效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode或environmentType为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetEnvironmentType(
    OH_AudioNode* audioNode, OH_EnvironmentType* environmentType);

/**
 * @brief 设置声音美化效果节点的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param voiceBeautifierType 声音美化效果节点的配置参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非声音美化效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetVoiceBeautifierType(
    OH_AudioNode* audioNode, OH_VoiceBeautifierType voiceBeautifierType);

/**
 * @brief 获取声音美化效果节点的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param voiceBeautifierType 声音美化效果节点的配置参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非声音美化效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode或voiceBeautifierType为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 22
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetVoiceBeautifierType(
    OH_AudioNode* audioNode, OH_VoiceBeautifierType* voiceBeautifierType);

/**
 * @brief 设置空间渲染效果节点固定摆位模式的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param position 空间渲染效果节点固定摆位模式的配置参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非空间渲染效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetSpaceRenderPositionParams(
    OH_AudioNode* audioNode, OH_AudioSuite_SpaceRenderPositionParams position);

/**
 * @brief 获取空间渲染效果节点固定摆位模式的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param position 空间渲染效果节点固定摆位模式的配置参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非空间渲染效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetSpaceRenderPositionParams(
    OH_AudioNode* audioNode, OH_AudioSuite_SpaceRenderPositionParams* position);

/**
 * @brief 设置空间渲染效果节点旋转模式的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param rotation 空间渲染效果节点旋转模式的配置参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非空间渲染效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetSpaceRenderRotationParams(
    OH_AudioNode* audioNode, OH_AudioSuite_SpaceRenderRotationParams rotation);

/**
 * @brief 获取空间渲染效果节点旋转模式的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param rotation 空间渲染效果节点旋转模式的配置参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非空间渲染效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetSpaceRenderRotationParams(
    OH_AudioNode* audioNode, OH_AudioSuite_SpaceRenderRotationParams* rotation);

/**
 * @brief 设置空间渲染效果节点扩展模式的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param extension 空间渲染效果节点扩展模式的配置参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非空间渲染效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetSpaceRenderExtensionParams(
    OH_AudioNode* audioNode, OH_AudioSuite_SpaceRenderExtensionParams extension);

/**
 * @brief 获取空间渲染效果节点扩展模式的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param extension 空间渲染效果节点扩展模式的配置参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非空间渲染效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetSpaceRenderExtensionParams(
    OH_AudioNode* audioNode, OH_AudioSuite_SpaceRenderExtensionParams* extension);

/**
 * @brief 设置变速变调效果节点的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param speed 变速参数。取值范围为[0.5, 10.0]。
 * @param pitch 变调参数。取值范围为[0.1, 5.0]。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非变速变调效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetTempoAndPitch(OH_AudioNode* audioNode, float speed, float pitch);

/**
 * @brief 获取变速变调效果节点的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param speed 变速参数。取值范围为[0.5, 10.0]。
 * @param pitch 变调参数。取值范围为[0.1, 5.0]。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非变速变调效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetTempoAndPitch(OH_AudioNode* audioNode, float* speed, float* pitch);

/**
 * @brief 设置传统变声节点的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param option 传统变声效果节点的配置参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非传统变声效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetPureVoiceChangeOption(
    OH_AudioNode* audioNode, OH_AudioSuite_PureVoiceChangeOption option);

/**
 * @brief 获取传统变声节点的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param option 传统变声效果节点的配置参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非传统变声效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetPureVoiceChangeOption(
    OH_AudioNode* audioNode, OH_AudioSuite_PureVoiceChangeOption* option);

/**
 * @brief 设置通用变声节点的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param type 通用变声节点的配置参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非通用变声效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_SetGeneralVoiceChangeType(
    OH_AudioNode* audioNode, OH_AudioSuite_GeneralVoiceChangeType type);

/**
 * @brief 获取通用变声节点的配置参数。
 *
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取句柄。
 * @param type 通用变声节点的配置参数。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或者当前节点已经被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} audioNode节点类型为非通用变声效果节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效。例如，audioNode为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 23
 */
OH_AudioSuite_Result OH_AudioSuiteEngine_GetGeneralVoiceChangeType(
    OH_AudioNode* audioNode, OH_AudioSuite_GeneralVoiceChangeType* type);

/**
 * @brief 打印AudioSuite运行时快照。
 *
 * @param audioSuiteEngine 指向需要显示运行时快照的AudioSuiteEngine的指针。
 * @param audioSuitePipeline 指向需要显示运行时快照的AudioSuitePipeline的指针。
 *     <br>如果audioSuitePipeline为空，输出所有管线（引擎下的所有管线/节点）。否则，仅输出此管线和节点的快照。
 * @param fd 文件句柄，表示快照信息存储的位置。
 *     <br>如果fd小于0，快照信息存储在日志中。否则，快照将以追加模式存储在由fd句柄指向的文件中。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数为空指针或无效值。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统存在其他异常。</li>
 *         </ul>
 * @since 26.0.0
 */
OH_AudioSuite_Result OH_AudioSuite_PrintInfo(
    OH_AudioSuiteEngine* audioSuiteEngine, OH_AudioSuitePipeline* audioSuitePipeline, int fd);

/**
 * @brief 设置系统节点的参数。
 *
 * @systemapi
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取。
 * @param param 参数缓冲区。
 * @param paramSize 参数缓冲区大小。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>202 非系统应用调用了此系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或已被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} 节点为非系统类型节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数为空指针或其他非法值。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuiteEngineSystem_SetNodeParam(
    OH_AudioNode* audioNode, uint8_t* param, uint32_t paramSize);

/**
 * @brief 获取系统节点的参数。
 *
 * @systemapi
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取。
 * @param param 参数缓冲区。
 * @param paramSize 参数缓冲区大小。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>202 非系统应用调用了此系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 音频节点不存在或已被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} 节点为非系统类型节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数为空指针或其他非法值。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuiteEngineSystem_GetNodeParam(
    OH_AudioNode* audioNode, uint8_t* param, uint32_t paramSize);

/**
 * @brief 获取系统节点的输入和输出帧大小。
 *
 * @systemapi
 * @param audioNode 音频编创节点句柄。通过{@link OH_AudioSuiteEngine_CreateNode}获取。
 * @param inSize 输入帧大小，单位为字节(Byte)。
 * @param outSize 输出帧大小，单位为字节(Byte)。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>202 非系统应用调用了此系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 音频节点不存在或已被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} 节点为非系统类型节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数为空指针或其他非法值。</li>
 *         <li>{@link AUDIOSUITE_ERROR_TIMEOUT} 操作处理超时。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 26.0.0
 */
int32_t OH_AudioSuiteEngineSystem_GetNodeInOutSize(
    OH_AudioNode* audioNode, uint32_t* inSize, uint32_t* outSize);

/**
 * @brief 获取节拍器节点支持的所有风格名。
 * 在支持节拍器效果节点的设备上，列表始终包含“none”风格。设置为“none”风格时，节点仅对输入音频做变速，
 * 输出音频数据不包含节拍效果。未通过{@link OH_AudioSuite_InstallResource}安装资源时，列表仅含“none”。
 * 安装资源后，列表为“none”与已安装风格的并集。
 *
 * @systemapi
 * @param audioNode [in] 节拍器节点句柄，通过{@link OH_AudioSuiteEngine_CreateNode}获取。
 * @param styleNames [out] 接收支持的节拍器风格名列表，参见{@link OH_AudioSuite_MetronomeStyleNames}。
 *     无需初始化，调用失败时不会写入内容。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP} 权限校验失败，非系统应用使用了系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效，可能原因如下：
 *         <br>1. audioNode为空指针。
 *         <br>2. styleNames为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或已被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} 节点不是节拍器节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_GetSupportedMetronomeStyles(
    OH_AudioNode *audioNode, OH_AudioSuite_MetronomeStyleNames *styleNames);

/**
 * @brief 设置节拍器节点的输入音频分析结果。
 * profile是输入音频的分析结果，包含节拍（beats）、强拍（downbeats）、歌曲结构（song structure）、
 * 人声活动检测结果（voice activity detection，VAD）。只能在管线状态为
 * {@link OH_AudioSuite_PipelineState}.AUDIOSUITE_PIPELINE_STOPPED时设置。
 * 未设置profile时调用{@link OH_AudioSuiteEngine_StartPipeline}返回{@link AUDIOSUITE_ERROR_INVALID_STATE}。
 *
 * @systemapi
 * @param audioNode [in] 节拍器节点句柄，通过{@link OH_AudioSuiteEngine_CreateNode}获取。
 * @param profile [in] 指向输入音频分析结果的指针。
 * @param profileSize [in] profile内容的大小，单位为字节（Byte），取值范围为(0, 131072]，即最大128KB。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP} 权限校验失败，非系统应用使用了系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效，可能原因如下：
 *         <br>1. audioNode为空指针。
 *         <br>2. profile为空指针。
 *         <br>3. profileSize超出取值范围。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或已被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} 节点不是节拍器节点，或设备未提供节拍器算法。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE} 管线状态不为
 *         {@link OH_AudioSuite_PipelineState}.AUDIOSUITE_PIPELINE_STOPPED时调用本接口。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_SetMetronomeProfile(
    OH_AudioNode *audioNode, const void *profile, int32_t profileSize);

/**
 * @brief 设置节拍器节点的风格名。
 * 管线运行或停止期间均可设置，新值在下一帧边界生效。
 *
 * @systemapi
 * @param audioNode [in] 节拍器节点句柄，通过{@link OH_AudioSuiteEngine_CreateNode}获取。
 * @param styleName [in] 待设置的节拍器风格名，为{@link OH_AudioSuite_GetSupportedMetronomeStyles}返回值之一。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP} 权限校验失败，非系统应用使用了系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效，可能原因如下：
 *         <br>1. audioNode为空指针。
 *         <br>2. styleName为空指针。
 *         <br>3. styleName不在支持的风格名列表中。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或已被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} 节点不是节拍器节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_SetMetronomeStyle(OH_AudioNode *audioNode, const char *styleName);

/**
 * @brief 获取节拍器节点的风格名。
 * 节拍器节点未通过{@link OH_AudioSuite_SetMetronomeStyle}设置风格名时，返回“none”。
 *
 * @systemapi
 * @param audioNode [in] 节拍器节点句柄，通过{@link OH_AudioSuiteEngine_CreateNode}获取。
 * @param styleName [out] 返回当前的风格名，包含结束符，
 *     建议按{@link OH_AUDIO_SUITE_METRONOME_STYLE_NAME_MAX_LEN}字节分配大小。无需初始化，调用失败时不会写入内容。
 * @param styleNameSize [in] styleName缓冲区的大小，单位为字节（Byte），必须大于0。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP} 权限校验失败，非系统应用使用了系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效，可能原因如下：
 *         <br>1. audioNode为空指针。
 *         <br>2. styleName为空指针。
 *         <br>3. styleNameSize为0或小于当前风格名含结束符的长度。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或已被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} 节点不是节拍器节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_GetMetronomeStyle(OH_AudioNode *audioNode, char *styleName, uint32_t styleNameSize);

/**
 * @brief 设置节拍器节点的速度。
 * 取值0表示不对输入音频做速度调整。如果节点未通过该接口设置bpm（beats per minute），则默认值为0。
 * 管线运行或停止期间均可设置，新值在下一帧边界生效。
 *
 * @systemapi
 * @param audioNode [in] 节拍器节点句柄，通过{@link OH_AudioSuiteEngine_CreateNode}获取。
 * @param bpm [in] 节拍器速度，单位为拍/分钟。有效范围为0或者[100, 200]。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP} 权限校验失败，非系统应用使用了系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效，可能原因如下：
 *         <br>1. audioNode为空指针。
 *         <br>2. bpm不在有效范围内。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或已被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} 节点不是节拍器节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_SetMetronomeBpm(OH_AudioNode *audioNode, uint32_t bpm);

/**
 * @brief 获取节拍器节点的速度。
 * 节拍器节点未通过{@link OH_AudioSuite_SetMetronomeBpm}设置bpm时，返回0。
 *
 * @systemapi
 * @param audioNode [in] 节拍器节点句柄，通过{@link OH_AudioSuiteEngine_CreateNode}获取。
 * @param bpm [out] 返回节拍器速度，单位为拍/分钟。无需初始化，调用失败时不会写入内容。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP} 权限校验失败，非系统应用使用了系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效，可能原因如下：
 *         <br>1. audioNode为空指针。
 *         <br>2. bpm为空指针。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或已被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} 节点不是节拍器节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_GetMetronomeBpm(OH_AudioNode *audioNode, uint32_t *bpm);

/**
 * @brief 设置节拍器节点的输入音频平均响度。
 * 输入音频的平均响度，生成节拍器的音频响度以此为参考生成。
 * 只能在管线状态为{@link OH_AudioSuite_PipelineState}.AUDIOSUITE_PIPELINE_STOPPED时设置。
 *
 * @systemapi
 * @param audioNode [in] 节拍器节点句柄，通过{@link OH_AudioSuiteEngine_CreateNode}获取。
 * @param inputLoudness [in] 输入音频的平均响度，单位为LUFS（Loudness Units relative to Full Scale），
 *     取值范围为[-80.0, 0.0]。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP} 权限校验失败，非系统应用使用了系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效，可能原因如下：
 *         <br>1. audioNode为空指针。
 *         <br>2. inputLoudness不在[-80.0, 0.0]范围内。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NODE_NOT_EXIST} 节点不存在或已被销毁。</li>
 *         <li>{@link AUDIOSUITE_ERROR_UNSUPPORTED_OPERATION} 节点不是节拍器节点。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE} 管线状态不为
 *         {@link OH_AudioSuite_PipelineState}.AUDIOSUITE_PIPELINE_STOPPED时调用本接口。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
 *         </ul>
 * @since 26.1.0
 */
OH_AudioSuite_Result OH_AudioSuite_SetMetronomeInputLoudness(OH_AudioNode *audioNode, float inputLoudness);

/**
 * @brief 定义资源安装请求完成时的回调方法类型。
 * {@link OH_AudioSuite_InstallResource}调用成功、框架异步安装完成后，触发回调时调用。
 * {@link OH_AudioSuite_InstallResource}调用失败时不触发回调。
 *
 * @systemapi
 * @param userData [in] 传递给{@link OH_AudioSuite_InstallResource}的用户数据。
 * @param type [in] 安装的资源类型。
 * @param errorCode [in] 安装的整体结果。
 * @since 26.1.0
 */
typedef void (*OH_AudioSuite_ResourceInstallCallback)(
    void *userData, OH_AudioSuite_ResourceType type, OH_AudioSuite_Result errorCode);

/**
 * @brief 将节点资源安装到音频编创系统服务。
 * 安装的资源供管线运行时对应节点的算法使用。接口仅下发任务，最终安装结果通过callback回调上报。
 * 任一文件失败时，本次已安装的文件会被清理。每个资源类型仅可安装一次，不支持重复安装。
 *
 * @systemapi
 * @param type [in] 待安装的资源类型。
 * @param files [in] 待安装的资源文件数组。
 * @param size [in] files数组的元素个数，支持范围(0, 128]。
 * @param callback [in] 接收整体安装结果的回调。
 * @param userData [in] 传递给callback的用户数据，可以为空。需要确保在callback调用时有效。
 * @return <ul>
 *         <li>{@link AUDIOSUITE_SUCCESS} 函数执行成功。</li>
 *         <li>{@link AUDIOSUITE_ERROR_NOT_SYSTEM_APP} 权限校验失败，非系统应用使用了系统API。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_PARAM} 参数无效，可能原因如下：
 *         <br>1. type无效。
 *         <br>2. files为空指针。
 *         <br>3. callback为空指针。
 *         <br>4. size不在有效范围。
 *         <br>5. fileName为空、含路径分隔符或长度超过{@link OH_AUDIO_SUITE_RESOURCE_FILE_NAME_MAX_LEN}。
 *         <br>6. fileSize不大于0。
 *         <br>7. 所有文件总大小超过52428800字节（50MB）。</li>
 *         <li>{@link AUDIOSUITE_ERROR_INVALID_STATE} 该类型已安装过资源。</li>
 *         <li>{@link AUDIOSUITE_ERROR_SYSTEM} 系统发生其他异常。</li>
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

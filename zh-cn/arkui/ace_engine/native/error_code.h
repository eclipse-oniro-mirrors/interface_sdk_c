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
 * @addtogroup ArkUI_NativeModule
 * @{
 *
 * @brief 提供ArkUI在Native侧的UI能力，如UI组件创建、销毁、树节点操作、属性设置、事件监听等。
 *
 * @since 12
 */

/**
 * @file error_code.h
 *
 * @brief 定义ArkUI Native API的错误码枚举值，用于表示接口调用结果或失败原因。
 *
 * @library libace_ndk.z.so
 * @syscap SystemCapability.ArkUI.ArkUI.Full
 * @include <arkui/error_code.h>
 * @kit ArkUI
 * @since 12
 */

#ifndef ARKUI_NATIVE_ERROR_CODE_H
#define ARKUI_NATIVE_ERROR_CODE_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 定义错误码枚举值。
 *
 * @since 12
 */
typedef enum {
    /**
     * @brief 无错误。
     *
     * @since 12
     */
    ARKUI_ERROR_CODE_NO_ERROR = 0,
    /**
     * @brief 参数错误。
     *
     * @since 12
     */
    ARKUI_ERROR_CODE_PARAM_INVALID = 401,
    /**
     * @brief 接口初始化错误。
     *
     * @since 18
     */
    ARKUI_ERROR_CODE_CAPI_INIT_ERROR = 500,
    /**
     * @brief 出现内部错误，例如内部环境错误导致失败，或者由于内部执行失败导致操作失败。
     *
     * @since 15
     */
    ARKUI_ERROR_CODE_INTERNAL_ERROR = 100001,
    /**
     * @brief 参数错误。错误码的详细介绍请参见{@link 100023 参数错误}。
     *
     * @since 21
     */
    ARKUI_ERROR_CODE_PARAM_ERROR = 100023,
    /**
     * @brief 当前XComponent状态异常，方法调用失败。错误码的详细介绍请参见{@link XComponent组件错误码}。
     *
     * @since 18
     */
    ARKUI_ERROR_CODE_XCOMPONENT_STATE_INVALID = 103501,
    /**
     * @brief 当前XComponent不支持所请求的操作。错误码的详细介绍请参见{@link XComponent组件错误码}。
     *
     * @since 26.1.0
     */
    ARKUI_ERROR_CODE_XCOMPONENT_NOT_SUPPORTED = 103502,
    /**
     * @brief 组件不支持特定的属性或者事件。错误码的详细介绍请参见{@link 交互事件错误码}。
     *
     * @since 12
     */
    ARKUI_ERROR_CODE_ATTRIBUTE_OR_EVENT_NOT_SUPPORTED = 106102,
    /**
     * @brief 不支持对ArkTS创建的节点执行对应的操作。错误码的详细介绍请参见{@link 106103 对应的操作不支持ArkTS创建的节点}。
     *
     * @since 12
     */
    ARKUI_ERROR_CODE_ARKTS_NODE_NOT_SUPPORTED = 106103,
    /**
     * @brief 懒加载适配器未绑定到组件上。错误码的详细介绍请参见{@link 106104 适配器未绑定}。
     *
     * @since 12
     */
    ARKUI_ERROR_CODE_ADAPTER_NOT_BOUND = 106104,
    /**
     * @brief 适配器已存在。错误码的详细介绍请参见{@link 106105 适配器已存在}。
     *
     * @since 12
     */
    ARKUI_ERROR_CODE_ADAPTER_EXIST = 106105,
    /**
     * @brief 对应节点已存在子节点，无法添加适配器。错误码的详细介绍请参见{@link 106106 子节点已存在}。
     *
     * @since 12
     */
    ARKUI_ERROR_CODE_CHILD_NODE_EXIST = 106106,
    /**
     * @brief 组件事件中参数长度超限。错误码的详细介绍请参见{@link 106107 参数下标越界}。
     *
     * @since 12
     */
    ARKUI_ERROR_CODE_NODE_EVENT_PARAM_INDEX_OUT_OF_RANGE = 106107,
    /**
     * @brief 组件事件中不存在该数据。错误码的详细介绍请参见{@link 106108 数据不存在}。
     *
     * @since 12
     */
    ARKUI_ERROR_CODE_NODE_EVENT_PARAM_INVALID = 106108,
    /**
     * @brief 组件事件不支持返回值。错误码的详细介绍请参见{@link 106109 不支持返回值}。
     *
     * @since 12
     */
    ARKUI_ERROR_CODE_NODE_EVENT_NO_RETURN = 106109,
    /**
     * @brief 暂不支持该事件类型。错误码的详细介绍请参见{@link 106110 暂不支持该事件类型}。
     *
     * @since 21
     */
    ARKUI_ERROR_CODE_NODE_UNSUPPORTED_EVENT_TYPE = 106110,
    /**
     * @brief 传入的索引值非法。
     * 错误码的详细介绍请参见{@link 106200 传入的索引值非法}。
     *
     * @since 12
     */
    ARKUI_ERROR_CODE_NODE_INDEX_INVALID = 106200,
    /**
     * @brief 查询路由导航信息失败。
     * 错误码的详细介绍请参见{@link 106201 查询路由导航信息失败}。
     *
     * @since 12
     */
    ARKUI_ERROR_CODE_GET_INFO_FAILED = 106201,
    /**
     * @brief 传入的buffer size异常（数据过大）。
     * 错误码的详细介绍请参见{@link 106202 传入的buffer size异常}。
     *
     * @since 12
     */
    ARKUI_ERROR_CODE_BUFFER_SIZE_ERROR = 106202,
    /**
     * @brief 传入的节点未挂载到组件树上。错误码的详细介绍请参见{@link 106203 传入的节点未挂载到组件树上}。
     *
     * @since 15
     */
    ARKUI_ERROR_CODE_NODE_NOT_ON_MAIN_TREE = 106203,
    /**
     * @brief 不支持在非UI线程操作传入的节点。错误码的详细介绍请参见{@link 106204 不支持在非UI线程操作传入的节点}。
     *
     * @since 22
     */
    ARKUI_ERROR_CODE_NODE_ON_INVALID_THREAD = 106204,
    /**
     * @brief 反色能力入参错误。错误码的详细介绍请参见{@link 106205 反色能力入参错误}。
     *
     * @since 20
     */
    ARKUI_ERROR_CODE_FORCE_DARK_CONFIG_INVALID = 106205,
    /**
     * @brief 节点已被接纳为附属节点。错误码的详细介绍请参见{@link 106206 节点已被接纳为附属节点}。
     *
     * @since 22
     */
    ARKUI_ERROR_CODE_NODE_IS_ADOPTED = 106206,
    /**
     * @brief 被接纳的节点已有父节点。错误码的详细介绍请参见{@link 106207 被接纳的附属节点已有父节点}。
     *
     * @since 22
     */
    ARKUI_ERROR_CODE_NODE_HAS_PARENT = 106207,
    /**
     * @brief 节点无法被接纳为附属节点。错误码的详细介绍请参见{@link 106208 节点无法被接纳为附属节点}。
     *
     * @since 22
     */
    ARKUI_ERROR_CODE_NODE_CAN_NOT_BE_ADOPTED = 106208,
    /**
     * @brief 节点无法接纳其他节点。错误码的详细介绍请参见{@link 106209 节点无法接纳其他节点}。
     *
     * @since 22
     */
    ARKUI_ERROR_CODE_NODE_CAN_NOT_ADOPT_TO = 106209,
    /**
     * @brief 节点不是被目标节点接纳的附属节点。错误码的详细介绍请参见{@link 106210 节点不是被目标节点接纳的附属节点}。
     *
     * @since 22
     */
    ARKUI_ERROR_CODE_NODE_IS_NOT_IN_ADOPTED_CHILDREN = 106210,
    /**
     * @brief 无法获取属性，因为之前未设置该属性。
     *
     * @since 26.0.1
     */
    ARKUI_ERROR_CODE_NO_ATTRIBUTE_FOUND = 106211,
    /**
     * @brief 子动画参数无效。
     *
     * @since 26.0.1
     */
    ARKUI_ERROR_CODE_SUB_ANIMATION_INVALID = 106212,
    /**
     * @brief 在{@link ArkUI_ContextHandle}上未找到指定的动画组。
     *
     * @since 26.0.1
     */
    ARKUI_ERROR_CODE_ANIMATION_GROUP_NOT_FOUND = 106213,
    /**
     * @brief 检测到同一线程上对动画组接口的重入调用。
     *
     * @since 26.0.1
     */
    ARKUI_ERROR_CODE_ANIMATION_GROUP_REENTRANT_CALL = 106214,
    /**
     * @brief 动画组未处于操作所需的状态。
     *
     * @since 26.0.1
     */
    ARKUI_ERROR_CODE_ANIMATION_GROUP_INVALID_STATE = 106215,
    /**
     * @brief 解析的目标节点不属于注册动画组时传入的context所在的UIContext。
     * @since 26.0.1
     */
    ARKUI_ERROR_CODE_TARGET_NODE_NOT_IN_SAME_CONTEXT = 106216,
    /**
     * @brief 当前节点不是自定义节点。错误码的详细介绍请参见{@link 渲染节点错误码}。
     *
     * @since 20
     */
    ARKUI_ERROR_CODE_NOT_CUSTOM_NODE = 106401,
    /**
     * @brief 当前节点已存在子节点。错误码的详细介绍请参见{@link 渲染节点错误码}。
     *
     * @since 20
     */
    ARKUI_ERROR_CODE_CHILD_EXISTED = 106402,
    /**
     * @brief 当前渲染节点存在父组件。错误码的详细介绍请参见{@link 渲染节点错误码}。
     *
     * @since 20
     */
    ARKUI_ERROR_CODE_RENDER_PARENT_EXISTED = 106403,
    /**
     * @brief 未找到对应的渲染子节点。错误码的详细介绍请参见{@link 渲染节点错误码}。
     *
     * @since 20
     */
    ARKUI_ERROR_CODE_RENDER_CHILD_NOT_EXIST = 106404,
    /**
     * @brief 参数值超出范围。错误码的详细介绍请参见{@link 渲染节点错误码}。
     *
     * @since 20
     */
    ARKUI_ERROR_CODE_PARAM_OUT_OF_RANGE = 106405,
    /**
     * @brief 当前渲染节点从{@link FrameNode}中获取。错误码的详细介绍请参见{@link 106406 当前渲染节点从FrameNode中获取}。
     *
     * @since 22
     */
    ARKUI_ERROR_CODE_RENDER_IS_FROM_FRAME_NODE = 106406,
    /**
     * @brief 当前渲染节点从{@link FrameNode}中获取且该{@link FrameNode}已被取消接纳为附属节点或销毁。错误码的详细介绍请参见
     * {@link 106407 当前渲染节点从FrameNode中获取且该FrameNode已被取消接纳为附属节点或销毁}。
     *
     * @since 22
     */
    ARKUI_ERROR_CODE_RENDER_HAS_INVALID_FRAME_NODE = 106407,
    /**
     * @brief 当前节点不处于被接纳状态。错误码的详细介绍请参见{@link 106408 当前节点不处于被接纳状态}。
     *
     * @since 22
     */
    ARKUI_ERROR_CODE_RENDER_NOT_ADOPTED_NODE = 106408,
    /**
     * @brief 上一次命令未完成。
     *
     * @since 26.1.0
     */
    ARKUI_ERROR_CODE_COMMAND_UNFINISHED = 106409,
    /**
     * @brief 未找到目标节点。
     *
     * @since 26.1.0
     */
    ARKUI_ERROR_CODE_NODE_NOT_FOUND = 106410,
    /**
     * @brief 结果数据过大。
     *
     * @since 26.1.0
     */
    ARKUI_ERROR_CODE_RESULT_TOO_LARGE = 106411,
    /**
     * @brief 资源已耗尽。
     *
     * @since 26.1.0
     */
    ARKUI_ERROR_CODE_RESOURCE_EXHAUSTED = 106412,
    /**
     * @brief 节点ID重复。
     *
     * @since 26.1.0
     */
    ARKUI_ERROR_CODE_DUPLICATE_NODE_ID = 106413,
    /**
     * @brief 部分集合项失败。
     *
     * @since 26.1.0
     */
    ARKUI_ERROR_CODE_COLLECTION_PARTIAL_FAILED = 106414,
    /**
     * @brief 集合项未找到。
     *
     * @since 26.1.0
     */
    ARKUI_ERROR_CODE_COLLECTION_ITEM_NOT_FOUND = 106415,
    /**
     * @brief 集合项已被取出使用。
     *
     * @since 26.1.0
     */
    ARKUI_ERROR_CODE_COLLECTION_ITEM_ALREADY_TAKEN = 106416,
    /**
     * @brief 当前节点无法获得焦点。错误码的详细介绍请参见{@link 150001 节点无法获得焦点}。
     *
     * @since 15
     */
    ARKUI_ERROR_CODE_FOCUS_NON_FOCUSABLE = 150001,
    /**
     * @brief 当前节点对应的祖先节点中存在无法获得焦点的节点。错误码的详细介绍请参见{@link 150002 祖先节点无法获得焦点}。
     *
     * @since 15
     */
    ARKUI_ERROR_CODE_FOCUS_NON_FOCUSABLE_ANCESTOR = 150002,
    /**
     * @brief 当前节点不存在。错误码的详细介绍请参见{@link 150003 节点不存在}。
     *
     * @since 15
     */
    ARKUI_ERROR_CODE_FOCUS_NON_EXISTENT = 150003,
    /**
     * @brief 截图超时。错误码的详细介绍请参见{@link 截图错误码}。
     *
     * @since 15
     */
    ARKUI_ERROR_CODE_COMPONENT_SNAPSHOT_TIMEOUT = 160002,
    /**
     * @brief 截图选项不支持的色彩空间或动态范围模式。错误码的详细介绍请参见{@link 截图错误码}。
     *
     * @since 23
     */
    ARKUI_ERROR_CODE_COMPONENT_SNAPSHOT_MODE_NOT_SUPPORTED = 160003,
    /**
     * @brief 离屏节点截图不支持色彩空间或动态范围模式的isAuto参数设置为true。错误码的详细介绍请参见{@link 截图错误码}。
     *
     * @since 23
     */
    ARKUI_ERROR_CODE_COMPONENT_SNAPSHOT_AUTO_NOT_SUPPORTED = 160004,
    /**
     * @brief 非滚动类容器。错误码的详细介绍请参见{@link 交互事件错误码}。
     *
     * @since 12
     */
    ARKUI_ERROR_CODE_NON_SCROLLABLE_CONTAINER = 180001,
    /**
     * @brief 存储区大小不足。错误码的详细介绍请参见{@link 交互事件错误码}。
     *
     * @since 12
     */
    ARKUI_ERROR_CODE_BUFFER_SIZE_NOT_ENOUGH = 180002,
    /**
     * @brief 该事件不是克隆事件。错误码的详细介绍请参见{@link 交互事件错误码}。
     *
     * @since 15
     */
    ARKUI_ERROR_CODE_NOT_CLONED_POINTER_EVENT = 180003,
    /**
     * @brief 组件状态异常。错误码的详细介绍请参见{@link 交互事件错误码}。
     *
     * @since 15
     */
    ARKUI_ERROR_CODE_POST_CLONED_COMPONENT_STATUS_ABNORMAL = 180004,
    /**
     * @brief 未命中可响应事件的组件。错误码的详细介绍请参见{@link 交互事件错误码}。
     *
     * @since 15
     */
    ARKUI_ERROR_CODE_POST_CLONED_NO_COMPONENT_HIT_TO_RESPOND_TO_THE_EVENT = 180005,
    /**
     * @brief 接口不支持此输入事件类型。
     *
     * @since 20
     */
    ARKUI_ERROR_INPUT_EVENT_TYPE_NOT_SUPPORTED = 180006,
    /**
     * @brief 无效的属性字符串。错误码的详细介绍请参见{@link 属性字符串错误码}。
     *
     * @since 14
     */
    ARKUI_ERROR_CODE_INVALID_STYLED_STRING = 180101,
    /**
     * @brief 无效的UIContext对象。错误码的详细介绍请参见{@link UI上下文错误码}。
     *
     * @since 18
     */
    ARKUI_ERROR_CODE_UI_CONTEXT_INVALID = 190001,
    /**
     * @brief 无效的回调函数。错误码的详细介绍请参见{@link UI上下文错误码}。
     *
     * @since 18
     */
    ARKUI_ERROR_CODE_CALLBACK_INVALID = 190002,
    /**
     * @brief 不支持手势识别器类型。错误码的详细介绍请参见{@link 交互事件错误码}。
     *
     * @since 18
     */
    ARKUI_ERROR_CODE_RECOGNIZER_TYPE_NOT_SUPPORTED = 180102,
    /**
     * @brief 当前阶段不允许该操作。错误码的详细介绍请参见{@link 拖拽事件错误码}。
     *
     * @since 19
     */
    ARKUI_ERROR_CODE_DRAG_DROP_OPERATION_NOT_ALLOWED = 190004,
    /**
     * @brief 节点挂载失败导致无法打开对话框。错误码的详细介绍请参见{@link 弹窗错误码}。
     *
     * @since 26.0.1
     */
    ARKUI_ERROR_CODE_DIALOG_NODE_MOUNT_FAILURE = 103306,
    /**
     * @brief 子窗口创建失败导致无法打开对话框。错误码的详细介绍请参见{@link 弹窗错误码}。
     *
     * @since 26.0.1
     */
    ARKUI_ERROR_CODE_DIALOG_SUBWINDOW_CREATE_FAILURE = 103308,
} ArkUI_ErrorCode;

#ifdef __cplusplus
}
#endif

#endif // ARKUI_NATIVE_ERROR_CODE_H
/** @} */

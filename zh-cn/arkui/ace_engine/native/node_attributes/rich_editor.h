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
 * @brief 定义文本编辑器相关的结构体、枚举和函数。文本编辑器提供富文本编辑能力，支持自定义文本选择菜单、属性字符串控制器、段落样式和文本样式设置，以及触感反馈控制等功能，适用于需要在应用中实现富文本编辑和自定义交互菜单的场景。
 *
 * @since 24
 */

/**
 * @file rich_editor.h
 *
 * @brief 定义文本编辑器相关的结构体、枚举和函数。文本编辑器提供富文本编辑能力，支持自定义文本选择菜单、属性字符串控制器、段落样式和文本样式设置，以及触感反馈控制等功能，适用于需要在应用中实现富文本编辑和自定义交互菜单的场景。
 *
 * @library libace_ndk.z.so
 * @syscap SystemCapability.ArkUI.ArkUI.Full
 * @kit ArkUI
 * @include <arkui/node_attributes/rich_editor.h>
 * @since 24
 */

#ifndef ARKUI_NATIVE_NODE_ATTRIBUTES_RICH_EDITOR_H
#define ARKUI_NATIVE_NODE_ATTRIBUTES_RICH_EDITOR_H

#include <stdint.h>
#include <stdbool.h>
#include "text_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 定义文本编辑器的文本选择菜单选项，用于自定义文本编辑器中文本选择菜单内容，支持开发者根据业务需求添加、替换或移除菜单项，
 * 适用于需要定制化文本选择菜单的场景，例如添加"翻译"、"搜索"、"分享"等自定义操作项，或替换默认的菜单选项。
 *
 * @since 24
 */
typedef struct OH_ArkUI_TextEditorSelectionMenuOptions OH_ArkUI_TextEditorSelectionMenuOptions;

/**
 * @brief 定义文本编辑器无输入时的提示文本选项。当文本编辑器内容为空时，将根据此选项显示占位提示文本；用户输入内容后，占位提示文本自动隐藏，适用于需要为用户提供输入引导的场景。
 *
 * @since 24
 */
typedef struct OH_ArkUI_TextEditorPlaceholderOptions OH_ArkUI_TextEditorPlaceholderOptions;

/**
 * @brief 定义文本编辑器的属性字符串控制器，支持属性字符串的设置与获取、输入样式设置、光标控制等操作，可用于调整光标位置、设置选区、获取预览文本、向后删除等。
 *
 * @since 24
 */
typedef struct OH_ArkUI_TextEditorStyledStringController OH_ArkUI_TextEditorStyledStringController;

/**
 * @brief 定义文本编辑器的段落样式，用于描述文本编辑器中段落的格式属性，调用相关接口可对段落样式进行设置和获取。适用于需要设置段落对齐、缩进、行间距等样式属性的场景。
 *
 * @since 24
 */
typedef struct OH_ArkUI_TextEditorParagraphStyle OH_ArkUI_TextEditorParagraphStyle;

/**
 * @brief 定义文本编辑器的文本样式，支持设置字体、颜色、大小等文本属性，适用于文本编辑器内容样式控制的场景，可帮助开发者灵活定制编辑器中文本的显示效果。例如在富文本编辑器中设置不同段落或文本的字体、颜色、大小等样式。
 *
 * @since 24
 */
typedef struct OH_ArkUI_TextEditorTextStyle OH_ArkUI_TextEditorTextStyle;

/**
 * @brief 触感反馈模式枚举，用于控制文本编辑器在用户交互（如长按、拖拽等操作）时的触感反馈行为。
 *
 * @since 24
 */
typedef enum {
    /**
     * @brief 无振动效果。
     *
     * @since 24
     */
    OH_ARKUI_HAPTIC_FEEDBACK_MODE_DISABLED = 0,
    /**
     * @brief 有振动效果。
     *
     * @since 24
     */
    OH_ARKUI_HAPTIC_FEEDBACK_MODE_ENABLED = 1,
    /**
     * @brief 跟随系统的振动效果。
     *
     * @since 24
     */
    OH_ARKUI_HAPTIC_FEEDBACK_MODE_AUTO = 2
} OH_ArkUI_HapticFeedbackMode;

/**
 * @brief 自定义文本选择菜单span类型枚举，用于标识文本编辑器中文本选择菜单的span类型。不同span类型对应不同的内容结构，影响自定义菜单的显示和交互行为。
 * 例如，当用户选中纯文本内容时使用OH_ARKUI_TEXT_EDITOR_SPAN_TYPE_TEXT类型，选中包含图文等混合内容时使用OH_ARKUI_TEXT_EDITOR_SPAN_TYPE_MIXED类型，
 * 需要自定义菜单项布局时使用OH_ARKUI_TEXT_EDITOR_SPAN_TYPE_BUILDER类型。
 *
 * @since 24
 */
typedef enum {
    /**
     * @brief 文本span。
     *
     * @since 24
     */
    OH_ARKUI_TEXT_EDITOR_SPAN_TYPE_TEXT = 0,
    /**
     * @brief 图片span。
     *
     * @since 24
     */
    OH_ARKUI_TEXT_EDITOR_SPAN_TYPE_IMAGE = 1,
    /**
     * @brief 混合span。
     *
     * @since 24
     */
    OH_ARKUI_TEXT_EDITOR_SPAN_TYPE_MIXED = 2,
    /**
     * @brief 自定义布局span。
     *
     * @since 24
     */
    OH_ARKUI_TEXT_EDITOR_SPAN_TYPE_BUILDER = 3,
    /**
     * @brief 默认span。
     *
     * @since 24
     */
    OH_ARKUI_TEXT_EDITOR_SPAN_TYPE_DEFAULT = 4
} OH_ArkUI_TextEditorSpanType;

/**
 * @brief 自定义文本选择菜单响应类型枚举，用于标识触发菜单弹出的交互方式。不同响应类型对应不同的用户操作（如右键点击、长按、鼠标选中），可根据响应类型定制不同的菜单内容。
 *
 * @since 24
 */
typedef enum {
    /**
     * @brief 通过鼠标右键触发菜单弹出。
     *
     * @since 24
     */
    OH_ARKUI_TEXT_EDITOR_RESPONSE_TYPE_RIGHT_CLICK = 0,
    /**
     * @brief 通过长按触发菜单弹出。
     *
     * @since 24
     */
    OH_ARKUI_TEXT_EDITOR_RESPONSE_TYPE_LONG_PRESS = 1,
    /**
     * @brief 通过鼠标选中触发菜单弹出。
     *
     * @since 24
     */
    OH_ARKUI_TEXT_EDITOR_RESPONSE_TYPE_SELECT = 2,
    /**
     * @brief 默认响应类型。
     *
     * @since 24
     */
    OH_ARKUI_TEXT_EDITOR_RESPONSE_TYPE_DEFAULT = 3
} OH_ArkUI_TextEditorResponseType;

/**
 * @brief 文本菜单类型枚举，用于区分文本编辑器中不同类型的弹出菜单，包括文本选择菜单和预览菜单。
 * 不同菜单类型分别对应不同的交互场景和菜单展示方式。例如，文本选择菜单在用户选中文字时弹出，用于复制、删除等文本操作；
 * 预览菜单在用户长按图片时弹出，用于触发图片内容拖拽预览以及复制、删除等操作。
 *
 * @since 24
 */
typedef enum {
    /**
     * @brief 文本选择菜单。
     *
     * @since 24
     */
    OH_ARKUI_TEXT_EDITOR_SELECTION_MENU = 0,
    /**
     * @brief 预览菜单。
     *
     * @since 24
     */
    OH_ARKUI_TEXT_EDITOR_PREVIEW_MENU = 1
} OH_ArkUI_TextMenuType;

/**
 * @brief 文本编辑器输入类型枚举，用于指定文本编辑器的输入模式。
 *
 * @since 26.1.0
 */
typedef enum {
    /**
     * @brief 普通输入模式。
     *
     * @since 26.1.0
     */
    OH_ARKUI_TEXT_EDITOR_TYPE_NORMAL = 0,
    /**
     * @brief 数字输入模式。
     *
     * @since 26.1.0
     */
    OH_ARKUI_TEXT_EDITOR_TYPE_NUMBER = 2,
    /**
     * @brief 电话号码输入模式。
     *
     * @since 26.1.0
     */
    OH_ARKUI_TEXT_EDITOR_TYPE_PHONE_NUMBER = 3,
    /**
     * @brief 邮箱地址输入模式。
     *
     * @since 26.1.0
     */
    OH_ARKUI_TEXT_EDITOR_TYPE_EMAIL = 5,
    /**
     * @brief 密码输入模式。
     *
     * @since 26.1.0
     */
    OH_ARKUI_TEXT_EDITOR_TYPE_PASSWORD = 7,
    /**
     * @brief 数字密码输入模式。
     *
     * @since 26.1.0
     */
    OH_ARKUI_TEXT_EDITOR_TYPE_NUMBER_PASSWORD = 8,
    /**
     * @brief 锁屏密码输入模式。
     *
     * @since 26.1.0
     */
    OH_ARKUI_TEXT_EDITOR_TYPE_SCREEN_LOCK_PASSWORD = 9,
    /**
     * @brief 用户名输入模式。
     *
     * @since 26.1.0
     */
    OH_ARKUI_TEXT_EDITOR_TYPE_USER_NAME = 10,
    /**
     * @brief 新密码输入模式。
     *
     * @since 26.1.0
     */
    OH_ARKUI_TEXT_EDITOR_TYPE_NEW_PASSWORD = 11,
    /**
     * @brief 带小数点的数字输入模式。
     *
     * @since 26.1.0
     */
    OH_ARKUI_TEXT_EDITOR_TYPE_NUMBER_DECIMAL = 12,
    /**
     * @brief 一次性验证码输入模式。
     *
     * @since 26.1.0
     */
    OH_ARKUI_TEXT_EDITOR_TYPE_ONE_TIME_CODE = 14,
} OH_ArkUI_TextEditorType;

/**
 * @brief 创建一个无输入时的提示文本的选项对象。当该对象不再使用时，请调用{@link OH_ArkUI_TextEditorPlaceholderOptions_Destroy}销毁。
 *
 * @return 指向{@link OH_ArkUI_TextEditorPlaceholderOptions}对象的指针。
 * @since 24
 */
OH_ArkUI_TextEditorPlaceholderOptions* OH_ArkUI_TextEditorPlaceholderOptions_Create();

/**
 * @brief 销毁无输入时的提示文本的选项对象。
 *
 * @param options 指向{@link OH_ArkUI_TextEditorPlaceholderOptions}对象的指针。
 * @since 24
 */
void OH_ArkUI_TextEditorPlaceholderOptions_Destroy(OH_ArkUI_TextEditorPlaceholderOptions* options);

/**
 * @brief 创建一个属性字符串控制器对象，用于在需要通过属性字符串管理富文本内容（如混合排版文本与图片、动态设置段落或字符样式等场景）时控制文本编辑器的属性字符串。当该对象不再使用时，请调用
 * {@link OH_ArkUI_TextEditorStyledStringController_Destroy}销毁。
 *
 * @return 指向{@link OH_ArkUI_TextEditorStyledStringController}对象的指针。
 * @since 24
 */
OH_ArkUI_TextEditorStyledStringController* OH_ArkUI_TextEditorStyledStringController_Create();

/**
 * @brief 销毁属性字符串控制器。
 *
 * @param controller 指向{@link OH_ArkUI_TextEditorStyledStringController}对象的指针。
 * @since 24
 */
void OH_ArkUI_TextEditorStyledStringController_Destroy(OH_ArkUI_TextEditorStyledStringController* controller);

/**
 * @brief 创建一个段落样式对象。当该对象不再使用时，请调用{@link OH_ArkUI_TextEditorParagraphStyle_Destroy}销毁。
 *
 * @return 指向{@link OH_ArkUI_TextEditorParagraphStyle}对象的指针。
 * @since 24
 */
OH_ArkUI_TextEditorParagraphStyle* OH_ArkUI_TextEditorParagraphStyle_Create();

/**
 * @brief 销毁段落样式对象。
 *
 * @param style 指向{@link OH_ArkUI_TextEditorParagraphStyle}对象的指针。
 * @since 24
 */
void OH_ArkUI_TextEditorParagraphStyle_Destroy(OH_ArkUI_TextEditorParagraphStyle* style);

/**
 * @brief 创建一个文本样式对象。当该对象不再使用时，请调用{@link OH_ArkUI_TextEditorTextStyle_Destroy}销毁。
 *
 * @return 指向{@link OH_ArkUI_TextEditorTextStyle}对象的指针。
 * @since 24
 */
OH_ArkUI_TextEditorTextStyle* OH_ArkUI_TextEditorTextStyle_Create();

/**
 * @brief 销毁文本样式对象。
 *
 * @param style 指向{@link OH_ArkUI_TextEditorTextStyle}对象的指针。
 * @since 24
 */
void OH_ArkUI_TextEditorTextStyle_Destroy(OH_ArkUI_TextEditorTextStyle* style);

/**
 * @brief 创建一个文本编辑器文本选择菜单选项对象。当该对象不再使用时，请调用{@link OH_ArkUI_TextEditorSelectionMenuOptions_Destroy}销毁。
 *
 * @return 指向{@link OH_ArkUI_TextEditorSelectionMenuOptions}对象的指针。
 * @since 24
 */
OH_ArkUI_TextEditorSelectionMenuOptions* OH_ArkUI_TextEditorSelectionMenuOptions_Create();

/**
 * @brief 销毁文本编辑器文本选择菜单选项对象。
 *
 * @param options 指向{@link OH_ArkUI_TextEditorSelectionMenuOptions}对象的指针。
 * @since 24
 */
void OH_ArkUI_TextEditorSelectionMenuOptions_Destroy(OH_ArkUI_TextEditorSelectionMenuOptions* options);

#ifdef __cplusplus
}
#endif

#endif // ARKUI_NATIVE_NODE_ATTRIBUTES_RICH_EDITOR_H
/** @} */

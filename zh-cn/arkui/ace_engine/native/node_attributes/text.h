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
 * @brief 定义Text相关的枚举和接口，用于配置文本样式、控制跑马灯效果、实现文本实体识别以及管理文本控制器等功能。适用于需要自定义文本显示效果、实现动态文本交互、识别文本中特殊实体（如地址、电话号码）以及精确控制文本字体粗细
 *        等场景。通过这些配置接口，开发者可以灵活控制文本组件的显示效果和交互行为，提升用户体验。
 *
 * @since 12
 */

/**
 * @file text.h
 *
 * @brief 定义Text相关的枚举和接口，用于配置文本样式、控制跑马灯效果、实现文本实体识别以及管理文本控制器等功能。适用于需要自定义文本显示效果、实现动态文本交互、识别文本中特殊实体（如地址、电话号码）
 * 以及精确控制文本字体粗细等场景。通过这些配置接口，开发者可以灵活控制文本组件的显示效果和交互行为，提升用户体验。
 *
 * @library libace_ndk.z.so
 * @syscap SystemCapability.ArkUI.ArkUI.Full
 * @kit ArkUI
 * @include <arkui/node_attributes/text.h>
 * @since 12
 */

#ifndef ARKUI_NATIVE_NODE_ATTRIBUTES_TEXT_H
#define ARKUI_NATIVE_NODE_ATTRIBUTES_TEXT_H

#include <stdint.h>
#include <stdbool.h>
#include "../error_code.h"
#include "text_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 定义字体样式枚举值。
 *
 * @since 12
 */
typedef enum {
    /**
     * 标准字体样式。
     */
    ARKUI_FONT_STYLE_NORMAL = 0,
    /**
     * 斜体字体样式。
     */
    ARKUI_FONT_STYLE_ITALIC
} ArkUI_FontStyle;

/**
 * @brief 定义字体粗细/字重枚举值。
 *
 * @since 12
 */
typedef enum {
    /** 100 */
    ARKUI_FONT_WEIGHT_W100 = 0,
    /** 200 */
    ARKUI_FONT_WEIGHT_W200,
    /** 300 */
    ARKUI_FONT_WEIGHT_W300,
    /** 400 */
    ARKUI_FONT_WEIGHT_W400,
    /** 500 */
    ARKUI_FONT_WEIGHT_W500,
    /** 600 */
    ARKUI_FONT_WEIGHT_W600,
    /** 700 */
    ARKUI_FONT_WEIGHT_W700,
    /** 800 */
    ARKUI_FONT_WEIGHT_W800,
    /** 900 */
    ARKUI_FONT_WEIGHT_W900,
    /**
     * 字体较粗。
     */
    ARKUI_FONT_WEIGHT_BOLD,
    /**
     * 字体粗细正常，与ARKUI_FONT_WEIGHT_NORMAL相同。
     */
    ARKUI_FONT_WEIGHT_NORMAL,
    /**
     * 字体非常粗。
     */
    ARKUI_FONT_WEIGHT_BOLDER,
    /**
     * 字体较细。
     */
    ARKUI_FONT_WEIGHT_LIGHTER,
    /**
     * 字体粗细适中。
     */
    ARKUI_FONT_WEIGHT_MEDIUM,
    /**
     * 字体粗细正常，与ARKUI_FONT_WEIGHT_NORMAL相同。
     */
    ARKUI_FONT_WEIGHT_REGULAR
} ArkUI_FontWeight;

/**
 * @brief 定义文本自适应高度的方式。
 *
 * @since 12
 */
typedef enum {
    /**
     * 设置文本高度自适应方式为以MaxLines优先。优先保持最大行数（maxLines）设置，当文本内容超出显示区域时，优先满足maxLines限制，超出部分可能被截断或通过其他方式处理。
     */
    ARKUI_TEXT_HEIGHT_ADAPTIVE_POLICY_MAX_LINES_FIRST = 0,
    /**
     * 设置文本高度自适应方式为以缩小字体优先。当文本内容超出显示区域时，优先通过缩小字体大小来适应高度限制，确保文本完整显示，字体大小会在允许范围内自动调整。
     */
    ARKUI_TEXT_HEIGHT_ADAPTIVE_POLICY_MIN_FONT_SIZE_FIRST,
    /**
     * 设置文本高度自适应方式为以布局约束（高度）优先。严格遵循布局约束的高度设置，不自动调整文本高度或字体大小，超出部分可能被截断或通过其他方式处理。
     */
    ARKUI_TEXT_HEIGHT_ADAPTIVE_POLICY_LAYOUT_CONSTRAINT_FIRST
} ArkUI_TextHeightAdaptivePolicy;

/**
 * @brief 定义文本识别的实体类型。
 *
 * @since 12
 */
typedef enum {
    /**
     * 电话号码。
     */
    ARKUI_TEXT_DATA_DETECTOR_TYPE_PHONE_NUMBER = 0,
    /**
     * 链接。
     */
    ARKUI_TEXT_DATA_DETECTOR_TYPE_URL,
    /**
     * 邮箱。
     */
    ARKUI_TEXT_DATA_DETECTOR_TYPE_EMAIL,
    /**
     * 地址。
     */
    ARKUI_TEXT_DATA_DETECTOR_TYPE_ADDRESS
} ArkUI_TextDataDetectorType;

/**
 * @brief 定义文本实体识别的配置，通过设置需要识别的实体类型（如电话号码、网址、邮箱、地址、日期等），在文本组件中启用对应的实体检测功能，检测到的实体将以可交互形式呈现。适用于聊天消息中自动识别联系方式、文档中提取链接等场景。
 *
 * @since 24
 */
typedef struct OH_ArkUI_TextDataDetectorConfig OH_ArkUI_TextDataDetectorConfig;

/**
 * @brief 定义跑马灯启动策略枚举。
 *
 * @since 23
 */
typedef enum {
    /**
     * 默认持续滚动。
     */
    ARKUI_MARQUEESTARTPOLICY_DEFAULT = 0,
    /**
     * 获焦以及鼠标悬浮时开始滚动。
     */
    ARKUI_MARQUEESTARTPOLICY_ONFOCUS = 1
} ArkUI_MarqueeStartPolicy;

/**
 * @brief 定义跑马灯更新策略枚举。
 *
 * @since 23
 */
typedef enum {
    /**
     * 跑马灯组件属性更新后，从开始位置，运行跑马灯效果。
     */
    ARKUI_MARQUEEUPDATEPOLICY_DEFAULT = 0,
    /**
     * 跑马灯组件属性更新后，保持当前位置，运行跑马灯效果。
     */
    ARKUI_MARQUEEUPDATEPOLICY_PRESERVEPOSITION = 1
} ArkUI_MarqueeUpdatePolicy;

/**
 * @brief 定义文本跑马灯模式配置项，用于配置文本跑马灯效果的各项显示参数。适用于需要在有限空间内循环展示较长文本内容的场景，如通知栏滚动消息、标题滚动展示等，可有效解决文本超出显示区域时的展示问题。
 *
 * @since 23
 */
typedef struct ArkUI_TextMarqueeOptions ArkUI_TextMarqueeOptions;

/**
 * @brief 定义文本组件的控制器，用于在Native侧对文本组件进行控制和交互。
 *        可通过{@link OH_ArkUI_TextController_Create}创建控制器对象，创建后必须在使用完毕后调用{@link OH_ArkUI_TextController_Destroy}
 *        接口销毁对象以释放资源，二者必须成对使用，否则会导致内存泄漏。
 *        创建控制器后，可使用{@link OH_ArkUI_TextController_SetStyledString}等接口设置文本组件的属性字符串，
 *        实现对文本内容的动态管理和样式控制。适用于需要在Native层操作文本组件的场景。
 *
 * @since 26.0.0
 */
typedef struct OH_ArkUI_TextController OH_ArkUI_TextController;

/**
 * @brief 定义文本的字体粗细配置，适用于需要精确控制文本字体粗细或需要文本字体粗细跟随设备字体设置变化的应用场景。可以通过{@link OH_ArkUI_FontWeightConfigs_Create}
 * 接口创建文本字体粗细配置对象，使用完毕后必须调用{@link OH_ArkUI_FontWeightConfigs_Destroy}接口销毁对象以释放资源，避免内存泄漏。配置创建后，可通过以下接口进行设置和查询：通过
 * {@link OH_ArkUI_FontWeightConfigs_SetEnableVariableFontWeight}接口设置是否启用可变字重调节，通过
 * {@link OH_ArkUI_FontWeightConfigs_GetEnableVariableFontWeight}接口获取是否启用了可变字重调节，通过
 * {@link OH_ArkUI_FontWeightConfigs_SetEnableDeviceFontWeightCategory}接口设置文本字体粗细是否跟随设备的字体粗细级别更新，通过
 * {@link OH_ArkUI_FontWeightConfigs_GetEnableDeviceFontWeightCategory}接口获取文本字体粗细是否跟随设备的字体粗细级别更新。当该配置对象被使用且不为空指针时，
 * 若用户未通过接口显式设置，各项配置将使用默认值（可变字重调节默认为禁用，文本字体粗细跟随设备字体粗细级别更新默认为启用）。当该配置为空指针时，不应用默认值，文本字体粗细行为与父组件保持一致。
 *
 * @since 24
 */
typedef struct OH_ArkUI_FontWeightConfigs OH_ArkUI_FontWeightConfigs;

/**
 * @brief 定义文本的字体配置，当前支持通过相关接口设置和获取字体粗细配置，适用于需要自定义字体粗细显示效果的场景。
 *        可以通过{@link OH_ArkUI_FontConfigs_Create}接口创建字体配置对象，通过{@link OH_ArkUI_FontConfigs_Destroy}接口销毁字体配置对象。
 *        配置创建后通过{@link OH_ArkUI_FontConfigs_SetFontWeightConfigs}接口设置字体粗细配置，
 *        通过{@link OH_ArkUI_FontConfigs_GetFontWeightConfigs}接口获取字体粗细配置。
 *
 * @since 24
 */
typedef struct OH_ArkUI_FontConfigs OH_ArkUI_FontConfigs;

/**
 * @brief 创建文本跑马灯模式配置项。当该对象不再使用时，请调用{@link OH_ArkUI_TextMarqueeOptions_Dispose}销毁，以释放资源避免内存泄漏。
 *
 * @return 返回指向文本跑马灯模式配置项对象的指针。如果创建失败，返回空指针。使用后需调用{@link OH_ArkUI_TextMarqueeOptions_Dispose}销毁。
 * @since 23
 */
ArkUI_TextMarqueeOptions* OH_ArkUI_TextMarqueeOptions_Create();

/**
 * @brief 销毁文本跑马灯模式配置项指针。与{@link OH_ArkUI_TextMarqueeOptions_Create}成对使用，否则会导致内存泄漏。
 *
 * @param option 需要销毁的文本跑马灯模式配置项对象指针。
 * @since 23
 */
void OH_ArkUI_TextMarqueeOptions_Dispose(ArkUI_TextMarqueeOptions* option);

/**
 * @brief 设置文本跑马灯模式配置项是否播放。
 *
 * @param option 文本跑马灯模式配置项。
 * @param start 是否播放。true表示播放，false表示不播放。默认值：true。
 * @since 23
 */
void OH_ArkUI_TextMarqueeOptions_SetStart(ArkUI_TextMarqueeOptions* option, bool start);

/**
 * @brief 获取文本跑马灯模式配置项是否播放。
 *
 * @param option 文本跑马灯模式配置项。
 * @return 是否播放。true表示播放，false表示不播放。
 * @since 23
 */
bool OH_ArkUI_TextMarqueeOptions_GetStart(ArkUI_TextMarqueeOptions* option);

/**
 * @brief 设置文本跑马灯模式配置项的步长。
 *
 * @param option 文本跑马灯模式配置项。
 * @param step 步长。单位：vp。取值范围：(0, 文本长度]，超出取值范围时取4.0vp。默认值：4.0vp。设置步长后，跑马灯每次移动的距离为该步长值，步长越大滚动速度越快。
 * @since 23
 */
void OH_ArkUI_TextMarqueeOptions_SetStep(ArkUI_TextMarqueeOptions* option, float step);

/**
 * @brief 获取文本跑马灯模式配置项的步长。
 *
 * @param option 文本跑马灯模式配置项。
 * @return 步长。单位：vp。
 * @since 23
 */
float OH_ArkUI_TextMarqueeOptions_GetStep(ArkUI_TextMarqueeOptions* option);

/**
 * @brief 设置文本跑马灯模式配置项的首尾间距。
 *
 * @param option 文本跑马灯模式配置项。
 * @param spacing 首尾间距。单位：vp。取值范围：[0, +∞)，超出取值范围时取48.0vp。默认值：48.0vp。设置后，跑马灯滚动一轮结束时，首尾文字之间的间隔距离为该间距值。建议根据显示区域宽度设置。
 * @since 23
 */
void OH_ArkUI_TextMarqueeOptions_SetSpacing(ArkUI_TextMarqueeOptions* option, float spacing);

/**
 * @brief 获取文本跑马灯模式配置项的首尾间距。
 *
 * @param option 文本跑马灯模式配置项。
 * @return 首尾间距。单位：vp。
 * @since 23
 */
float OH_ArkUI_TextMarqueeOptions_GetSpacing(ArkUI_TextMarqueeOptions* option);

/**
 * @brief 设置文本跑马灯模式配置项的重复滚动次数，小于等于零时无限循环。
 *
 * @param option 文本跑马灯模式配置项。
 * @param loop 重复滚动的次数。小于等于零时无限循环。
 * @since 23
 */
void OH_ArkUI_TextMarqueeOptions_SetLoop(ArkUI_TextMarqueeOptions* option, int32_t loop);

/**
 * @brief 获取文本跑马灯模式配置项的重复滚动的次数。
 *
 * @param option 文本跑马灯模式配置项。
 * @return 重复滚动的次数。
 * @since 23
 */
int32_t OH_ArkUI_TextMarqueeOptions_GetLoop(ArkUI_TextMarqueeOptions* option);

/**
 * @brief 设置文本跑马灯模式配置项的运行方向。
 *
 * @param option 文本跑马灯模式配置项。
 * @param fromStart 跑马灯运行方向。true表示从头开始滚动，false表示反向滚动。默认值：true。
 * @since 23
 */
void OH_ArkUI_TextMarqueeOptions_SetFromStart(ArkUI_TextMarqueeOptions* option, bool fromStart);

/**
 * @brief 获取文本跑马灯模式配置项的运行方向。
 *
 * @param option 文本跑马灯模式配置项。
 * @return 跑马灯运行方向。true表示从头开始滚动，false表示反向滚动。
 * @since 23
 */
bool OH_ArkUI_TextMarqueeOptions_GetFromStart(ArkUI_TextMarqueeOptions* option);

/**
 * @brief 设置文本跑马灯模式配置项的每轮滚动延迟时间。
 *
 * @param option 文本跑马灯模式配置项。
 * @param delay 每轮滚动延迟时间，单位为毫秒。取值范围：[0, +∞)。默认值：0。
 * @since 23
 */
void OH_ArkUI_TextMarqueeOptions_SetDelay(ArkUI_TextMarqueeOptions* option, int32_t delay);

/**
 * @brief 获取文本跑马灯模式配置项的每轮滚动延迟时间。
 *
 * @param option 文本跑马灯模式配置项。
 * @return 每轮滚动延迟时间，单位为毫秒。
 * @since 23
 */
int32_t OH_ArkUI_TextMarqueeOptions_GetDelay(ArkUI_TextMarqueeOptions* option);

/**
 * @brief 设置文本跑马灯模式配置项是否支持文字超长时的渐隐效果。当Text内容超出显示范围时，未完全展现的文字边缘将应用渐隐效果。
 * <br>若两端均有文字未完全显示，则两端同时应用渐隐效果。
 * <br>在渐隐效果开启状态下，{@link ArkUI_NodeAttributeType}中的NODE_CLIP属性将自动锁定为true，不允许设置为false。
 *
 * @param option 文本跑马灯模式配置项。
 * @param fadeout 跑马灯是否支持文字超长时的渐隐效果。
 *     <br>true表示支持渐隐效果，此时NODE_CLIP属性将自动锁定为true，不允许设置为false。
 *     <br>false表示不支持渐隐效果。
 * @since 23
 */
void OH_ArkUI_TextMarqueeOptions_SetFadeout(ArkUI_TextMarqueeOptions* option, bool fadeout);

/**
 * @brief 获取文本跑马灯模式配置项是否支持文字超长时的渐隐效果。
 *
 * @param option 文本跑马灯模式配置项。
 * @return 是否支持文字超长时的渐隐效果。true表示支持渐隐效果，false表示不支持渐隐效果。
 * @since 23
 */
bool OH_ArkUI_TextMarqueeOptions_GetFadeout(ArkUI_TextMarqueeOptions* option);

/**
 * @brief 设置文本跑马灯模式配置项的启动策略。
 *
 * @param option 文本跑马灯模式配置项。
 * @param startPolicy 启动策略。
 * @since 23
 */
void OH_ArkUI_TextMarqueeOptions_SetStartPolicy(ArkUI_TextMarqueeOptions* option, ArkUI_MarqueeStartPolicy startPolicy);

/**
 * @brief 获取文本跑马灯模式配置项的启动策略。
 *
 * @param option 文本跑马灯模式配置项。
 * @return 启动策略。
 * @since 23
 */
ArkUI_MarqueeStartPolicy OH_ArkUI_TextMarqueeOptions_GetStartPolicy(ArkUI_TextMarqueeOptions* option);

/**
 * @brief 设置文本跑马灯模式配置项的更新策略。
 *
 * @param option 文本跑马灯模式配置项。
 * @param updatePolicy 更新策略。
 * @since 23
 */
void OH_ArkUI_TextMarqueeOptions_SetUpdatePolicy(ArkUI_TextMarqueeOptions* option,
    ArkUI_MarqueeUpdatePolicy updatePolicy);

/**
 * @brief 获取文本跑马灯模式配置项的更新策略。
 *
 * @param option 文本跑马灯模式配置项。
 * @return 更新策略。
 * @since 23
 */
ArkUI_MarqueeUpdatePolicy OH_ArkUI_TextMarqueeOptions_GetUpdatePolicy(ArkUI_TextMarqueeOptions* option);

/**
 * @brief 创建一个文本实体识别配置对象。当该对象不再使用时，请调用{@link OH_ArkUI_TextDataDetectorConfig_Destroy}销毁，以释放资源避免内存泄漏。
 *
 * @return 指向{@link OH_ArkUI_TextDataDetectorConfig}对象的指针。如果创建失败，返回空指针。
 *         使用后需调用{@link OH_ArkUI_TextDataDetectorConfig_Destroy}销毁。
 * @since 24
 */
OH_ArkUI_TextDataDetectorConfig* OH_ArkUI_TextDataDetectorConfig_Create();

/**
 * @brief 销毁文本实体识别配置对象。
 *
 * @param config 指向{@link OH_ArkUI_TextDataDetectorConfig}对象的指针。
 * @since 24
 */
void OH_ArkUI_TextDataDetectorConfig_Destroy(OH_ArkUI_TextDataDetectorConfig* config);

/**
 * @brief 创建一个文本控制器对象。当该对象不再使用时，请调用{@link OH_ArkUI_TextController_Destroy}销毁，以释放资源避免内存泄漏。
 *
 * @return 指向文本组件控制器对象的指针。如果创建失败，返回空指针。使用后需调用{@link OH_ArkUI_TextController_Destroy}销毁。
 * @since 26.0.0
 */
OH_ArkUI_TextController* OH_ArkUI_TextController_Create();

/**
 * @brief 销毁文本控制器对象。与{@link OH_ArkUI_TextController_Create}成对使用，否则会导致内存泄漏。
 *
 * @param controller 指向文本组件控制器对象的指针。
 * @since 26.0.0
 */
void OH_ArkUI_TextController_Destroy(OH_ArkUI_TextController* controller);

/**
 * @brief 创建文本字体粗细配置对象。当该对象不再使用时，请调用{@link OH_ArkUI_FontWeightConfigs_Destroy}销毁，以释放资源避免内存泄漏。
 *
 * @return 指向文本字体粗细配置对象的指针。如果创建失败，返回空指针。使用后需调用{@link OH_ArkUI_FontWeightConfigs_Destroy}销毁。当配置对象为空指针时，不应用默认值，
 *     文本字体粗细行为与父组件保持一致。
 * @since 24
 */
OH_ArkUI_FontWeightConfigs* OH_ArkUI_FontWeightConfigs_Create();

/**
 * @brief 销毁文本字体粗细配置对象。与{@link OH_ArkUI_FontWeightConfigs_Create}成对使用，否则会导致内存泄漏。
 *        若该对象已被SetFontWeightConfigs设置到FontConfigs中，应在销毁FontConfigs之后再销毁FontWeightConfigs，
 *        或在确保FontConfigs不再使用后再销毁FontWeightConfigs，以避免FontConfigs持有无效指针。
 *
 * @param option 指向要销毁的文本字体粗细配置对象的指针。
 * @since 24
 */
void OH_ArkUI_FontWeightConfigs_Destroy(OH_ArkUI_FontWeightConfigs* option);

/**
 * @brief 设置是否启用可变字重调节。可变字重调节允许字体在100到900之间以任意整数值显示字重，实现更细腻的字体粗细控制。
 *
 * @param option 指向待修改的文本字体粗细配置对象的指针。
 * @param enable 是否启用可变字重调节。
 *               true表示启用可变字重调节。此时如果设置的字重weight取值为[100, 900]范围内任意整数，则字重取值为weight，否则取默认值400。
 *               false表示禁用可变字重调节。此时如果设置的字重weight取值为[100, 900]范围内的整百数值，字重取值为weight；weight是非整百数值时，字重取默认值400。
 *               默认值为false。
 * @since 24
 */
void OH_ArkUI_FontWeightConfigs_SetEnableVariableFontWeight(OH_ArkUI_FontWeightConfigs* option, bool enable);

/**
 * @brief 获取文本字体粗细配置对象是否启用了可变字重调节。
 *
 * @param option 指向文本字体粗细配置对象的指针。
 * @return 是否启用可变字重调节。
 *     <br>true表示启用可变字重调节。此时如果通过相关接口设置的字重weight取值为[100, 900]范围内任意整数，则字重取值为weight，否则取默认值400。
 *     <br>false表示禁用可变字重调节。此时如果设置的字重weight取值为[100, 900]范围内的整百数值，字重取值为weight；weight是非整百数值时，字重取默认值400。
 *     <br>字重weight取值为[100, 900]范围外的值，字重取默认值400。
 * @since 24
 */
bool OH_ArkUI_FontWeightConfigs_GetEnableVariableFontWeight(OH_ArkUI_FontWeightConfigs* option);

/**
 * @brief 设置设备的字体粗细级别改变时文本字体粗细是否自动更新。设备的字体粗细级别是指系统设置中的全局字体粗细配置，用户可在系统设置中调整。
 *
 * @param option 指向待修改的文本字体粗细配置对象的指针。
 * @param enable 是否启用文本字体粗细跟随设备的字体粗细级别更新。true表示当设备的字体粗细级别改变时，文本字体粗细将自动更新。false表示当设备的字体粗细级别改变时，文本字体粗细不会自动更新。默认值为true。
 * @since 24
 */
void OH_ArkUI_FontWeightConfigs_SetEnableDeviceFontWeightCategory(OH_ArkUI_FontWeightConfigs* option, bool enable);

/**
 * @brief 获取文本字体粗细是否跟随设备的字体粗细级别更新。
 *
 * @param option 指向文本字体粗细配置对象的指针。
 * @return 文本字体粗细是否跟随设备的字体粗细级别更新。
 *     <br>true表示当设备的字体粗细级别改变时，文本字体粗细将自动更新。
 *     <br>false表示当设备的字体粗细级别改变时，文本字体粗细不会自动更新。
 * @since 24
 */
bool OH_ArkUI_FontWeightConfigs_GetEnableDeviceFontWeightCategory(OH_ArkUI_FontWeightConfigs* option);

/**
 * @brief 创建文本字体配置对象。当该对象不再使用时，请调用{@link OH_ArkUI_FontConfigs_Destroy}销毁，以释放资源避免内存泄漏。
 *
 * @return 返回指向文本字体配置对象的指针。如果创建失败，返回空指针。使用后需调用{@link OH_ArkUI_FontConfigs_Destroy}销毁。
 * @since 24
 */
OH_ArkUI_FontConfigs* OH_ArkUI_FontConfigs_Create();

/**
 * @brief 销毁文本字体配置对象。与{@link OH_ArkUI_FontConfigs_Create}成对使用，否则会导致内存泄漏。销毁FontConfigs前，
 *        应先销毁通过SetFontWeightConfigs设置的FontWeightConfigs对象（如果不再使用），或确保FontWeightConfigs的生命周期长于FontConfigs，以避免悬空指针问题。
 *
 * @param option 指向要销毁的文本字体配置对象的指针。
 * @since 24
 */
void OH_ArkUI_FontConfigs_Destroy(OH_ArkUI_FontConfigs* option);

/**
 * @brief 设置文本字体配置对象的文本字体粗细配置。
 *
 * @param option 指向待修改的文本字体配置对象的指针。
 * @param fontWeightConfigs 文本字体粗细配置。
 *        当该配置不为空指针时，若用户未显式设置，各项配置将使用默认值（可变字重调节默认为禁用，文本字体粗细跟随设备字体粗细级别更新默认为启用）；字重weight可通过相关接口设置，取值范围为[100, 900]。
 *        当该配置为空指针时，不应用上述默认值，文本字体粗细行为与父组件保持一致。
 * @since 24
 */
void OH_ArkUI_FontConfigs_SetFontWeightConfigs(OH_ArkUI_FontConfigs* option,
    OH_ArkUI_FontWeightConfigs* fontWeightConfigs);

/**
 * @brief 获取文本字体配置对象的文本字体粗细配置。
 *
 * @param option 指向文本字体配置对象的指针。若未设置或设置时为空指针，则返回空指针。
 * @return 文本字体粗细配置。
 * @since 24
 */
OH_ArkUI_FontWeightConfigs* OH_ArkUI_FontConfigs_GetFontWeightConfigs(OH_ArkUI_FontConfigs* option);

/**
 * @brief 定义文本行间距选项对象，用于配置文本行间距是否仅在行与行之间生效。可以通过{@link OH_ArkUI_NativeModule_LineSpacingOptions_Create}接口创建行间距选项对象，
 * 创建后必须在使用完毕后调用{@link OH_ArkUI_NativeModule_LineSpacingOptions_Destroy}接口销毁对象以释放资源。二者必须成对使用，否则会导致内存泄漏。创建对象后，可使用
 * {@link OH_ArkUI_NativeModule_LineSpacingOptions_SetOnlyBetweenLines}接口设置行间距是否仅在行与行之间生效，通过
 * {@link OH_ArkUI_NativeModule_LineSpacingOptions_GetOnlyBetweenLines}接口获取行间距配置。适用于需要精确控制文本行间距显示效果的场景，
 * 如排版要求首尾行不加行间距的文本显示。
 *
 * @since 26.0.1
 */
typedef struct OH_ArkUI_NativeModule_LineSpacingOptions OH_ArkUI_NativeModule_LineSpacingOptions;

/**
 * @brief 创建文本行间距选项对象。使用完毕后需要调用{@link OH_ArkUI_NativeModule_LineSpacingOptions_Destroy}销毁对象。
 *
 * @return 返回指向{@link OH_ArkUI_NativeModule_LineSpacingOptions}对象的指针。
 * @release OH_ArkUI_NativeModule_LineSpacingOptions_Destroy {return}
 * @since 26.0.1
 */
OH_ArkUI_NativeModule_LineSpacingOptions *OH_ArkUI_NativeModule_LineSpacingOptions_Create();

/**
 * @brief 销毁文本行间距选项对象。
 *
 * @param options 指向{@link OH_ArkUI_NativeModule_LineSpacingOptions}对象的指针。
 * @since 26.0.1
 */
void OH_ArkUI_NativeModule_LineSpacingOptions_Destroy(OH_ArkUI_NativeModule_LineSpacingOptions *options);

/**
 * @brief 设置文本行间距选项的onlyBetweenLines参数。当设置为true时，行间距仅在行之间应用，首行上方和尾行下方无额外的行间距。当设置为false时，首行上方和尾行下方也会存在行间距。
 *
 * @param options 指向{@link OH_ArkUI_NativeModule_LineSpacingOptions}对象的指针。
 * @param onlyBetweenLines 行间距是否仅在行与行之间应用。true表示仅在行之间应用行间距，false表示首行上方和尾行下方也会存在行间距。 默认值为false。
 * @return {@link ARKUI_ERROR_CODE_NO_ERROR} 表示操作成功。{@link ARKUI_ERROR_CODE_PARAM_INVALID} 表示options参数为空。
 * @since 26.0.1
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_LineSpacingOptions_SetOnlyBetweenLines(
    OH_ArkUI_NativeModule_LineSpacingOptions *options, bool onlyBetweenLines);

/**
 * @brief 获取文本行间距选项的onlyBetweenLines参数。
 *
 * @param options 指向{@link OH_ArkUI_NativeModule_LineSpacingOptions}对象的指针。
 * @param onlyBetweenLines 输出参数，指向bool类型变量的指针，用于接收值。true表示仅在行之间应用行间距，false表示首行上方和尾行下方也会存在行间距。默认值为false。
 * @return {@link ARKUI_ERROR_CODE_NO_ERROR} 表示操作成功。{@link ARKUI_ERROR_CODE_PARAM_INVALID} 表示任意参数为空。
 * @since 26.0.1
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_LineSpacingOptions_GetOnlyBetweenLines(
    const OH_ArkUI_NativeModule_LineSpacingOptions *options, bool *onlyBetweenLines);

#ifdef __cplusplus
}
#endif

#endif // ARKUI_NATIVE_NODE_ATTRIBUTES_TEXT_H
/** @} */

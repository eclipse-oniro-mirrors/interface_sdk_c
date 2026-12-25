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
 * @brief Defines a set of TextArea enum and interface.
 *
 * @since 12
 */

/**
 * @file text_area.h
 *
 * @brief Defines enumerations related to **TextArea**. The **TextArea** component is used for receiving multi-line
 * text input. The enumerated values specify different input types, which affect the validation rules for input content,
 *  such as basic input, pure numbers, phone numbers, email addresses, and verification codes. You can select the
 * appropriate enumerated value based on the form type, and the system will automatically provide corresponding content
 * validation, thereby optimizing the user input experience and ensuring the correctness of the data format.
 *
 * @library libace_ndk.z.so
 * @syscap SystemCapability.ArkUI.ArkUI.Full
 * @kit ArkUI
 * @include <arkui/node_attributes/text_area.h>
 * @since 12
 */

#ifndef ARKUI_NATIVE_NODE_ATTRIBUTES_TEXT_AREA_H
#define ARKUI_NATIVE_NODE_ATTRIBUTES_TEXT_AREA_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Enumerates the input types of multi-line text. Different enumerated values specify the input types of the **
 * TextArea** component and affect the validation rules for the input content.
 *
 * @since 12
 */
typedef enum {
    /** Normal input type with no special restrictions. */
    ARKUI_TEXTAREA_TYPE_NORMAL = 0,
    /** Number input mode. */
    ARKUI_TEXTAREA_TYPE_NUMBER = 2,
    /** Phone number input type.<br>It supports digits, spaces, +, -, *, #, (, ), with no length limit. */
    ARKUI_TEXTAREA_TYPE_PHONE_NUMBER = 3,
    /** Email address input type.<br>It supports digits, letters, underscores, dots, !, #, $, %, &amp;, ', *, +, -, /,
     * =, ?, ^, `, \{, \|, \}, ~, and @ (only one @ allowed). The email address must follow the basic format: the part
     * before @ is the username, and the part after @ is the domain. */
    ARKUI_TEXTAREA_TYPE_EMAIL = 5,
    /**
     * Verification code input type with no special restrictions. In this type, the system input method is shown by
     * default when the component gains focus.
     * @since 20
     */
    ARKUI_TEXTAREA_TYPE_ONE_TIME_CODE = 14
} ArkUI_TextAreaType;

#ifdef __cplusplus
}
#endif

#endif // ARKUI_NATIVE_NODE_ATTRIBUTES_TEXT_AREA_H
/** @} */
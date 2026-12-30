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
 * @brief ArkUI Custom Node event type on the native side.
 *
 * @since 12
 */
/**
 * @file custom_attributes.h
 *
 * @brief Provides custom node event definitions for <b>NativeNode</b> APIs.
 *
 * @library libace_ndk.z.so
 * @syscap SystemCapability.ArkUI.ArkUI.Full
 * @include <arkui/node_attributes/custom_attributes.h>
 * @kit ArkUI
 * @since 12
 */

#ifndef ARKUI_NATIVE_NODE_ATTRIBUTES_CUSTOM_ATTRIBUTES_H
#define ARKUI_NATIVE_NODE_ATTRIBUTES_CUSTOM_ATTRIBUTES_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Enumerates custom component event types.
 *
 * @since 12
 */
typedef enum {
    /**
     * @brief User-defined measurement type.
     *
     * @since 12
     */
    ARKUI_NODE_CUSTOM_EVENT_ON_MEASURE = 1 << 0,
    /**
     * Custom layout.
     * @since 12
     */
    ARKUI_NODE_CUSTOM_EVENT_ON_LAYOUT = 1 << 1,
    /**
     * @brief Customize the content layer drawing type.
     *
     * @since 12
     */
    ARKUI_NODE_CUSTOM_EVENT_ON_DRAW = 1 << 2,
    /**
     * @brief Customize the foreground drawing type.
     *
     * @since 12
     */
    ARKUI_NODE_CUSTOM_EVENT_ON_FOREGROUND_DRAW = 1 << 3,
    /**
     * Custom overlay layer drawing.
     * @since 12
     */
    ARKUI_NODE_CUSTOM_EVENT_ON_OVERLAY_DRAW = 1 << 4,
    /**
     * @brief Customize the foreground drawing type of the content layer.
     *
     * @since 20
     */
    ARKUI_NODE_CUSTOM_EVENT_ON_DRAW_FRONT = 1 << 5,
    /**
     * Custom content layer background drawing.
     * @since 20
     */
    ARKUI_NODE_CUSTOM_EVENT_ON_DRAW_BEHIND = 1 << 6
} ArkUI_NodeCustomEventType;

#ifdef __cplusplus
}
#endif

#endif // ARKUI_NATIVE_NODE_ATTRIBUTES_CUSTOM_ATTRIBUTES_H
/** @} */
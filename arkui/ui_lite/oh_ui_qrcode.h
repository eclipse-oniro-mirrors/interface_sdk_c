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
 * @file oh_ui_qrcode.h
 * @brief Defines the C API for the QR code widget.
 *
 * A QR code view renders a scannable QR code from a text string.
 * Call {@link OH_UI_Qrcode_SetContent} before {@link OH_UI_Qrcode_SetColors};
 * changing colors re-applies the last-set content.
 *
 * @syscap SystemCapability.ArkUI.ArkUI.Lite
 * @include <arkui/oh_ui_qrcode.h>
 * @library libohui_lite.so
 * @kit ArkUI
 * @since 26.0.1
 */

#ifndef OH_UI_QRCODE_H
#define OH_UI_QRCODE_H

#include "oh_ui_view.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Creates a QR code view.
 *
 * @return Pointer to the created handle, or NULL on failure.
 *     Free with {@link OH_UI_View_Delete}.
 * @since 26.0.1
 */
OH_UI_ViewHandle* OH_UI_Qrcode_Create(void);

/**
 * @brief Sets the QR code content.
 *
 * The text is copied internally. The QR code is rendered with default
 * colors (white background, black foreground) until
 * {@link OH_UI_Qrcode_SetColors} is called.
 *
 * @param qrcode [in] Handle from {@link OH_UI_Qrcode_Create}.
 * @param text [in] Null-terminated content string to encode.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the content is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if qrcode is not a QR code view or text is NULL.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating the state or copied content fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Qrcode_SetContent(OH_UI_ViewHandle* qrcode, const char* text);

/**
 * @brief Sets the foreground and background colors of the QR code.
 *
 * Re-applies the content set by {@link OH_UI_Qrcode_SetContent} with the
 * new colors. Returns {@link OH_UI_ERR_INVALID_PARAM} if no content has
 * been set yet.
 *
 * @param qrcode [in] Handle from {@link OH_UI_Qrcode_Create}.
 * @param backgroundColor [in] Background color in ARGB format.
 * @param qrColor [in] Foreground (QR module) color in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the colors are set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if qrcode is not a QR code view or no content is set.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Qrcode_SetColors(OH_UI_ViewHandle* qrcode, uint32 backgroundColor, uint32 qrColor);

#ifdef __cplusplus
}
#endif

#endif /* OH_UI_QRCODE_H */

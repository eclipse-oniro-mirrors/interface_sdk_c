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
 * @file oh_ui_spannable.h
 * @brief Defines the C API for rich text (spannable string) support.
 *
 * A spannable string allows mixed styling (font size, foreground color,
 * background color, bold/italic) within a single text label. The typical
 * usage is:
 * 1. Create a spannable via {@link OH_UI_Spannable_Create}.
 * 2. Set the text via {@link OH_UI_Spannable_SetText}.
 * 3. Apply style ranges via the Set*Range functions.
 * 4. Apply the spannable to a label via {@link OH_UI_Label_SetSpannableText}.
 * 5. Delete the spannable (the label deep-copies the content).
 *
 * Range indices (start, end) are UTF-8 byte offsets into the text
 * set by {@link OH_UI_Spannable_SetText}. {@link OH_UI_Spannable_SetText}
 * must be called before any range function; range functions validate
 * against the current text length and return {@link OH_UI_ERR_INVALID_PARAM}
 * on out-of-bounds indices.
 *
 * @syscap SystemCapability.ArkUI.ArkUI.Lite
 * @include <arkui/oh_ui_spannable.h>
 * @library libohui_lite.so
 * @kit ArkUI
 * @since 26.0.1
 */

#ifndef OH_UI_SPANNABLE_H
#define OH_UI_SPANNABLE_H

#include "oh_ui_view.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Opaque handle for a spannable string.
 * @since 26.0.1
 */
typedef struct OH_UI_Spannable OH_UI_Spannable;

/**
 * @brief Text style for a spannable range.
 * @since 26.0.1
 */
typedef enum {
    /**
     * @brief Normal text style.
     * @since 26.0.1
     */
    OH_UI_TEXT_STYLE_NORMAL = 0,
    /**
     * @brief Italic text style.
     * @since 26.0.1
     */
    OH_UI_TEXT_STYLE_ITALIC = 1,
    /**
     * @brief Bold text style.
     * @since 26.0.1
     */
    OH_UI_TEXT_STYLE_BOLD = 2,
    /**
     * @brief Bold italic text style.
     * @since 26.0.1
     */
    OH_UI_TEXT_STYLE_BOLD_ITALIC = 3,
} OH_UI_TextStyle;

/**
 * @brief Creates a spannable string.
 *
 * @return Pointer to the created spannable, or NULL on failure.
 *     Free with {@link OH_UI_Spannable_Delete}.
 * @since 26.0.1
 */
OH_UI_Spannable* OH_UI_Spannable_Create(void);

/**
 * @brief Destroys a spannable string and releases its resources.
 *
 * After a spannable has been applied to a label via
 * {@link OH_UI_Label_SetSpannableText}, the label holds a deep copy and
 * the spannable can be safely deleted.
 *
 * @param spannable [in] Pointer to the spannable to destroy.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the operation succeeds.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the spannable is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Spannable_Delete(OH_UI_Spannable* spannable);

/**
 * @brief Sets the text content of a spannable.
 *
 * Must be called before any range function. The text is copied internally.
 * Calling this again replaces the text and invalidates prior ranges.
 *
 * @param spannable [in] Pointer to the spannable.
 * @param text [in] Null-terminated UTF-8 text string.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the operation succeeds.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the spannable or text is invalid,
 *         the text exceeds 65535 bytes, or copying fails.</li>
 *         <li>{@link OH_UI_ERR_NO_MEMORY} if allocating a copy of the text fails.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Spannable_SetText(OH_UI_Spannable* spannable, const char* text);

/**
 * @brief Sets the font size for a range of the spannable text.
 *
 * @param spannable [in] Pointer to the spannable.
 * @param size [in] Font size in pixels.
 * @param start [in] Start byte offset (inclusive) into the UTF-8 text.
 * @param end [in] End byte offset (exclusive) into the UTF-8 text.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the operation succeeds.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the spannable or range is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Spannable_SetFontSize(OH_UI_Spannable* spannable, uint8 size, uint32 start, uint32 end);

/**
 * @brief Sets the foreground (text) color for a range of the spannable text.
 *
 * @param spannable [in] Pointer to the spannable.
 * @param color [in] Foreground color in ARGB format.
 * @param start [in] Start byte offset (inclusive).
 * @param end [in] End byte offset (exclusive).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the operation succeeds.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the spannable or range is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Spannable_SetForegroundColor(OH_UI_Spannable* spannable, uint32 color, uint32 start, uint32 end);

/**
 * @brief Sets the background color for a range of the spannable text.
 *
 * @param spannable [in] Pointer to the spannable.
 * @param color [in] Background color in ARGB format.
 * @param start [in] Start byte offset (inclusive).
 * @param end [in] End byte offset (exclusive).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the operation succeeds.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the spannable or range is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Spannable_SetBackgroundColor(OH_UI_Spannable* spannable, uint32 color, uint32 start, uint32 end);

/**
 * @brief Sets the text style (normal/italic/bold/bold-italic) for a range.
 *
 * @param spannable [in] Pointer to the spannable.
 * @param style [in] The text style.
 * @param start [in] Start byte offset (inclusive).
 * @param end [in] End byte offset (exclusive).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the operation succeeds.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the spannable, range or style is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Spannable_SetStyleRange(OH_UI_Spannable* spannable, OH_UI_TextStyle style,
    uint32 start, uint32 end);

/**
 * @brief Applies a spannable string to a label view (deep copy).
 *
 * The label deep-copies the text and all style ranges from the spannable.
 * After this call, the caller may immediately delete or reuse the spannable.
 *
 * @param label [in] Handle of a label created via {@link OH_UI_Label_Create}.
 * @param spannable [in] Pointer to the spannable to apply.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the operation succeeds.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the label is invalid or the spannable
 *         has no text or is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Label_SetSpannableText(OH_UI_ViewHandle* label, OH_UI_Spannable* spannable);

/**
 * @brief Removes text and all style ranges and restores default font scaling.
 * @param spannable [in] Pointer to the spannable.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the spannable is reset.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the spannable is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Spannable_Reset(OH_UI_Spannable* spannable);

/**
 * @brief Sets the line background color for a UTF-8 byte range.
 * @param spannable [in] Pointer to the spannable.
 * @param color [in] Line background color in ARGB format.
 * @param start [in] Start byte offset (inclusive).
 * @param end [in] End byte offset (exclusive).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the color is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the spannable or range is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Spannable_SetLineBackgroundColor(OH_UI_Spannable* spannable, uint32 color,
    uint32 start, uint32 end);

/**
 * @brief Sets the font ID for a UTF-8 byte range.
 * @param spannable [in] Pointer to the spannable.
 * @param fontId [in] Font ID.
 * @param start [in] Start byte offset (inclusive).
 * @param end [in] End byte offset (exclusive).
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the font ID is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the spannable or range is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Spannable_SetFontId(OH_UI_Spannable* spannable, uint16 fontId, uint32 start, uint32 end);

/**
 * @brief Sets the font size scale for the spannable.
 * @param spannable [in] Pointer to the spannable.
 * @param ratio [in] Font size scale.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the font size scale is set.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the spannable or ratio is invalid.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if font scaling is disabled in the product.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Spannable_SetFontSizeScale(OH_UI_Spannable* spannable, float ratio);

/**
 * @brief Gets the text style at a UTF-8 byte offset.
 * @param spannable [in] Pointer to the spannable.
 * @param offset [in] UTF-8 byte offset.
 * @param style [out] Output text style.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the operation succeeds.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if no corresponding style is set at the offset.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the spannable, offset or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Spannable_GetTextStyle(OH_UI_Spannable* spannable, uint32 offset, OH_UI_TextStyle* style);

/**
 * @brief Gets the font size at a UTF-8 byte offset.
 * @param spannable [in] Pointer to the spannable.
 * @param offset [in] UTF-8 byte offset.
 * @param size [out] Output font size.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the operation succeeds.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if no corresponding style is set at the offset.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the spannable, offset or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Spannable_GetFontSize(OH_UI_Spannable* spannable, uint32 offset, uint8* size);

/**
 * @brief Gets the font ID at a UTF-8 byte offset.
 * @param spannable [in] Pointer to the spannable.
 * @param offset [in] UTF-8 byte offset.
 * @param fontId [out] Output font ID.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the operation succeeds.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if no corresponding style is set at the offset.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the spannable, offset or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Spannable_GetFontId(OH_UI_Spannable* spannable, uint32 offset, uint16* fontId);

/**
 * @brief Gets the foreground color at a UTF-8 byte offset.
 * @param spannable [in] Pointer to the spannable.
 * @param offset [in] UTF-8 byte offset.
 * @param color [out] Output color in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the operation succeeds.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if no corresponding style is set at the offset.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the spannable, offset or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Spannable_GetForegroundColor(OH_UI_Spannable* spannable, uint32 offset, uint32* color);

/**
 * @brief Gets the background color at a UTF-8 byte offset.
 * @param spannable [in] Pointer to the spannable.
 * @param offset [in] UTF-8 byte offset.
 * @param color [out] Output color in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the operation succeeds.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if no corresponding style is set at the offset.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the spannable, offset or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Spannable_GetBackgroundColor(OH_UI_Spannable* spannable, uint32 offset, uint32* color);

/**
 * @brief Gets the line background color at a UTF-8 byte offset.
 * @param spannable [in] Pointer to the spannable.
 * @param offset [in] UTF-8 byte offset.
 * @param color [out] Output color in ARGB format.
 * @return <ul>
 *         <li>{@link OH_UI_ERR_OK} if the operation succeeds.</li>
 *         <li>{@link OH_UI_ERR_NOT_SUPPORTED} if no corresponding style is set at the offset.</li>
 *         <li>{@link OH_UI_ERR_INVALID_PARAM} if the spannable, offset or output pointer is invalid.</li>
 *         </ul>
 * @since 26.0.1
 */
OH_UI_ErrCode OH_UI_Spannable_GetLineBackgroundColor(OH_UI_Spannable* spannable, uint32 offset, uint32* color);

#ifdef __cplusplus
}
#endif

#endif /* OH_UI_SPANNABLE_H */

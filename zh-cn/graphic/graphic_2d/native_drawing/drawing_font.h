/*
 * Copyright (c) 2023-2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * @addtogroup Drawing
 * @{
 *
 * @brief Drawing模块提供包括2D图形渲染、文字绘制和图片显示等功能函数。
 * <br>本模块采用屏幕物理像素单位px。
 * <br>本模块为单线程模型策略，需要调用方自行管理线程安全和上下文状态的切换。
 *
 * @since 11
 * @version 1.0
 */
/**
 * @file drawing_font.h
 *
 * @brief 文件中定义了与字体相关的功能函数。
 * <br>本模块为单线程模型策略，需要调用方自行管理线程安全和上下文状态的切换。
 *
 * @kit ArkGraphics2D
 * @library libnative_drawing.so
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @since 11
 * @version 1.0
 */

#ifndef C_INCLUDE_DRAWING_FONT_H
#define C_INCLUDE_DRAWING_FONT_H

#include "drawing_error_code.h"
#include "drawing_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 用于创建一个字型对象。
 *
 * @return 函数会返回一个指针，指针指向创建的字型对象OH_Drawing_Font。
 * @since 11
 * @version 1.0
 */
OH_Drawing_Font* OH_Drawing_FontCreate(void);

/**
 * @brief 字型轮廓效果类型枚举。
 *
 * @since 12
 * @version 1.0
 */
typedef enum {
    /**
     * @brief 不修改字型轮廓。
     *
     * @since 12
     */
    FONT_HINTING_NONE,
    /**
     * @brief 最小限度修改字型轮廓以改善对比度。
     *
     * @since 12
     */
    FONT_HINTING_SLIGHT,
    /**
     * @brief 修改字型轮廓以提高对比度。
     *
     * @since 12
     */
    FONT_HINTING_NORMAL,
    /**
     * @brief 修改字型轮廓以获得最大对比度。
     *
     * @since 12
     */
    FONT_HINTING_FULL,
} OH_Drawing_FontHinting;

/**
 * @brief 字型边缘效果类型枚举。
 *
 * @since 12
 * @version 1.0
 */
typedef enum {
    /**
     * @brief 无抗锯齿处理。
     *
     * @since 12
     */
    FONT_EDGING_ALIAS,
    /**
     * @brief 使用抗锯齿来平滑字型边缘。
     *
     * @since 12
     */
    FONT_EDGING_ANTI_ALIAS,
    /**
     * @brief 使用次像素级别的抗锯齿来平滑字型边缘，可以获得更加平滑的字型渲染效果。
     *
     * @since 12
     */
    FONT_EDGING_SUBPIXEL_ANTI_ALIAS,
} OH_Drawing_FontEdging;

/**
 * @brief 定义字体回退信息结构体，包含一组使用相同回退字体的字形数组。
 *
 * @since 26.0.1
 */
typedef struct {
    /**
     * @brief 指向匹配到的字体对象的指针。
     *
     * @since 26.0.1
     */
    OH_Drawing_Typeface *typeface;
    /**
     * @brief 指向字形ID数组的指针。
     *
     * @since 26.0.1
     */
    uint16_t *glyphIds;
    /**
     * @brief 字形ID数组glyphIds的大小。
     *
     * @since 26.0.1
     */
    uint32_t glyphCount;
} OH_Drawing_TypefaceFallbackInfo;

/**
 * @brief 当前画布矩阵轴对齐时，将字型基线设置为是否与像素对齐。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param baselineSnap 指示字型基线是否和像素对齐。true表示对齐，false表示不对齐。
 * @since 12
 * @version 1.0
 */
void OH_Drawing_FontSetBaselineSnap(OH_Drawing_Font* font, bool baselineSnap);

/**
 * @brief 当前画布矩阵轴对齐时，获取字型基线是否与像素对齐。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @return 返回字型基线是否与像素对齐。true为对齐，false为没有对齐。
 * @since 12
 * @version 1.0
 */
bool OH_Drawing_FontIsBaselineSnap(const OH_Drawing_Font* font);

/**
 * @brief 用于设置字型是否使用亚像素渲染。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param isSubpixel 字型是否使用亚像素渲染。true为使用，false为不使用。
 * @since 12
 * @version 1.0
 */
void OH_Drawing_FontSetSubpixel(OH_Drawing_Font* font, bool isSubpixel);

/**
 * @brief 获取字型是否使用亚像素渲染。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @return 返回字型是否使用亚像素渲染。true为使用，false为不使用。
 * @since 12
 * @version 1.0
 */
bool OH_Drawing_FontIsSubpixel(const OH_Drawing_Font* font);

/**
 * @brief 用于设置是否自动调整字型轮廓。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param isForceAutoHinting 是否自动调整字型轮廓。true为自动调整，false为不自动调整。
 * @since 12
 * @version 1.0
 */
void OH_Drawing_FontSetForceAutoHinting(OH_Drawing_Font* font, bool isForceAutoHinting);

/**
 * @brief 获取字型轮廓是否自动调整。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @return 返回字型轮廓是否自动调整。true为自动调整，false为不自动调整。
 * @since 12
 * @version 1.0
 */
bool OH_Drawing_FontIsForceAutoHinting(const OH_Drawing_Font* font);

/**
 * @brief 用于给字型设置字体。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param typeface 指向字体对象的指针，为NULL会使用系统默认字体对象。
 * @since 11
 * @version 1.0
 */
void OH_Drawing_FontSetTypeface(OH_Drawing_Font* font, OH_Drawing_Typeface* typeface);

/**
 * @brief 获取字体对象。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @return 函数返回一个指针，指向字体对象OH_Drawing_Typeface。
 * @since 12
 * @version 1.0
 */
OH_Drawing_Typeface* OH_Drawing_FontGetTypeface(OH_Drawing_Font* font);

/**
 * @brief 用于给字型对象设置文字大小。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param textSize 文字大小，单位为物理像素px，该参数为浮点数，为负数时字体大小会被置为0。字体大小为0时，
 * 绘制的文字不会显示。
 * @since 11
 * @version 1.0
 */
void OH_Drawing_FontSetTextSize(OH_Drawing_Font* font, float textSize);

/**
 * @brief 获取字型对象的文字大小。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @return 返回一个浮点数，表示文字大小。
 * @since 12
 * @version 1.0
 */
float OH_Drawing_FontGetTextSize(const OH_Drawing_Font* font);

/**
 * @brief 获取文本所表示的字符数量。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font、text任意一个为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param text 文本存储首地址。
 * @param byteLength 文本长度，单位为字节。如果此字节长度大于text字符串的字节长度，会发生未定义行为。
 * @param encoding 文本编码类型OH_Drawing_TextEncoding。
 * @return 返回文本所表示的字符数量，非负整数。
 * @since 12
 * @version 1.0
 */
int OH_Drawing_FontCountText(
    OH_Drawing_Font* font, const void* text, size_t byteLength, OH_Drawing_TextEncoding encoding);

/**
 * @brief 用于将文本转换为字形索引。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font、text、
 * glyphs任意一个为NULL或者byteLength等于0或者maxGlyphCount小于等于0时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param text 文本存储首地址。
 * @param byteLength 文本长度，单位为字节。
 * @param encoding 文本编码类型OH_Drawing_TextEncoding。
 * @param glyphs 字形索引存储首地址，用于存储得到的字形索引。
 * @param maxGlyphCount 文本所表示的最大字形数量。
 * @return 返回字形索引数量。
 * @since 12
 * @version 1.0
 */
uint32_t OH_Drawing_FontTextToGlyphs(const OH_Drawing_Font* font, const void* text, uint32_t byteLength,
    OH_Drawing_TextEncoding encoding, uint16_t* glyphs, int maxGlyphCount);

/**
 * @brief 将文本转换为字形索引，支持字体回退。若当前字型的字体不支持某些字符时，会自动从系统中查找回退字体。
 * 文本会被切分为多个使用相同字体的分段。如果未找到任何回退字体，则仍使用当前字型的字体。
 *
 * @param font [入参] 指向字型对象OH_Drawing_Font的指针。
 * @param text [入参] 文本存储首地址。
 * @param byteLength [入参] 文本长度，单位为字节。
 * @param encoding [入参] 文本编码类型OH_Drawing_TextEncoding。
 * @param typefaceFallbackInfo [出参] 指向OH_Drawing_TypefaceFallbackInfo数组首元素的指针。
 * 作为出参使用。当不再需要时，使用{@link OH_Drawing_FontTypefaceFallbackInfoDestroy}释放该数组。
 * @param infosCount [出参] 存储OH_Drawing_TypefaceFallbackInfo对象数组的大小。作为出参使用。
 * @return 返回OH_DRAWING_SUCCESS，表示执行成功。
 *     <br>返回OH_DRAWING_ERROR_INCORRECT_PARAMETER，表示参数font、text、typefaceFallbackInfo、infosCount任意一个为空，或者byteLength为0。
 *     <br>返回OH_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE，表示encoding不在枚举范围内。
 *     <br>返回OH_DRAWING_ERROR_ALLOCATION_FAILED，表示数组内存分配失败。
 * @release drawing_font/OH_Drawing_FontTypefaceFallbackInfoDestroy {typefaceFallbackInfo}
 * @since 26.0.1
 */
OH_Drawing_ErrorCode OH_Drawing_FontTextToGlyphsWithFallback(const OH_Drawing_Font *font, const void *text,
    uint32_t byteLength, OH_Drawing_TextEncoding encoding, OH_Drawing_TypefaceFallbackInfo **typefaceFallbackInfo,
    uint32_t *infosCount);

/**
 * @brief 用于获取字形数组中每个字形的宽度。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font、glyphs、widths任意一个为NULL或者count小于等于0时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param glyphs 字形索引存储首地址。
 * @param count 字形索引的数量，大小与glyphs数组大小保持一致。
 * @param widths 字形宽度存储首地址，用于存储得到的字形宽度。单位为物理像素px。
 * @since 12
 * @version 1.0
 */
void OH_Drawing_FontGetWidths(const OH_Drawing_Font* font, const uint16_t* glyphs, int count, float* widths);

/**
 * @brief 用于测量单个字符的宽度。当前字型中的字体不支持待测量字符时，退化到使用系统字体测量字符宽度。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param str 待测量的单个字符。可以传入字符串，但只会以UTF-8编码解析并测量字符串中的首个字符。
 * @param textWidth 用于存储得到的字符宽度。单位为物理像素px。
 * @return 函数返回执行错误码。
 *     <br>返回OH_DRAWING_SUCCESS，表示执行成功。
 *     <br>返回OH_DRAWING_ERROR_INVALID_PARAMETER，表示参数font、str、textWidth任意一个为NULL或者str的长度为0。
 * @since 12
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_FontMeasureSingleCharacter(
    const OH_Drawing_Font* font, const char* str, float* textWidth);

/**
 * @brief 用于测量单个字符的宽度，字符带有字体特征。当前字型中的字体不支持待测量字符时，退化到使用系统字体测量字符宽度。
 *
 * @param font 指向字型对象{@link OH_Drawing_Font}的指针。
 * @param str 待测量的单个字符。可以传入字符串，但只会以UTF-8编码解析并测量字符串中的首个字符。
 * @param fontFeatures 指向字体特征容器对象{@link OH_Drawing_FontFeatures}的指针。
 * 容器中未加入任何字体特征时使用TTF(TrueType Font)文件中预设的字体特征。
 * @param textWidth 用于存储得到的字符宽度，作为出参使用。单位为物理像素px。
 * @return 函数返回执行结果。
 *     <br>返回OH_DRAWING_SUCCESS，表示执行成功。
 *     <br>返回OH_DRAWING_ERROR_INVALID_PARAMETER，表示参数font、str、
 * fontFeatures或者textWidth任意一个为空指针或者str的长度为0。
 * @since 20
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_FontMeasureSingleCharacterWithFeatures(
    const OH_Drawing_Font* font, const char* str, const OH_Drawing_FontFeatures* fontFeatures, float* textWidth);

/**
 * @brief 用于获取文本的宽度和边界框。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param text 指向文本的指针。
 * @param byteLength 表示以字节为单位的文本长度。如果此字节长度大于text字符串的字节长度，会发生未定义行为。
 * @param encoding 文本编码类型。
 * @param bounds 用于承载获取的边界框，可以为NULL，为NULL时不返回边界框信息，仅返回文本宽度。
 * @param textWidth 用于存储得到的文本宽度，作为出参使用。单位为物理像素px。
 * @return 函数返回执行错误码。
 *     <br>返回OH_DRAWING_SUCCESS，表示执行成功。
 *     <br>返回OH_DRAWING_ERROR_INVALID_PARAMETER，表示参数font，text，textWidth至少有一个为空，或者byteLength为0。
 * @since 12
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_FontMeasureText(const OH_Drawing_Font* font, const void* text, size_t byteLength,
    OH_Drawing_TextEncoding encoding, OH_Drawing_Rect* bounds, float* textWidth);

/**
 * @brief 获取文本的宽度和边界框，支持字体回退。
 * 若当前字型的字体不支持某些字符时，会自动从系统中查找回退字体。如果未找到任何回退字体，则仍使用当前字型的字体。
 *
 * @param font [入参] 指向字型对象OH_Drawing_Font的指针。
 * @param text [入参] 指向文本的指针。
 * @param byteLength [入参] 文本长度，单位为字节。
 * @param encoding [入参] 文本编码类型。
 * @param bounds [出参] 用于承载获取的边界框，可以为NULL，为NULL时不返回边界框信息，仅返回文本宽度。作为出参使用。
 * @param textWidth [出参] 用于存储得到的文本宽度，单位为物理像素px。作为出参使用。
 * @return 返回OH_DRAWING_SUCCESS，表示执行成功。
 *     <br>返回OH_DRAWING_ERROR_INCORRECT_PARAMETER，表示参数font、text、textWidth至少有一个为空，或者byteLength为0。
 *     <br>返回OH_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE，表示encoding不在枚举范围内。
 * @since 26.0.1
 */
OH_Drawing_ErrorCode OH_Drawing_FontMeasureTextWithFallback(const OH_Drawing_Font *font, const void *text,
    uint32_t byteLength, OH_Drawing_TextEncoding encoding, OH_Drawing_Rect *bounds, float *textWidth);

/**
 * @brief 使用画刷或画笔获取文本的宽度和边界框。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param text 指向文本的指针。
 * @param byteLength 表示以字节为单位的文本长度。
 * @param encoding 文本编码类型。
 * @param brush 指向画刷对象OH_Drawing_Brush的指针。
 * @param pen 指向画笔对象OH_Drawing_Pen的指针。
 * @param bounds 用于承载获取的边界框，可以为NULL，为NULL时不返回边界框信息，仅返回文本宽度。
 * @param textWidth 用于存储得到的文本宽度，作为出参使用。单位为物理像素px。
 * @return 函数返回执行错误码。
 *     <br>返回OH_DRAWING_SUCCESS，表示执行成功。
 *     <br>返回OH_DRAWING_ERROR_INVALID_PARAMETER，表示参数font、text、textWidth至少有一个为空，或者byteLength为0，
 * 或者brush和pen同时不为空。
 * @since 19
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_FontMeasureTextWithBrushOrPen(const OH_Drawing_Font* font, const void* text,
    size_t byteLength, OH_Drawing_TextEncoding encoding, const OH_Drawing_Brush* brush, const OH_Drawing_Pen* pen,
    OH_Drawing_Rect* bounds, float* textWidth);

/**
 * @brief 使用画刷或画笔获取文本的宽度和边界框，支持字体回退。
 * 若当前字型的字体不支持文本中的某些字符（无对应字形）时，会自动从系统字体中查找能支持该字符的回退字体，
 * 并使用回退字体测量该字符宽度；若未找到回退字体，则仍使用当前字型的字体进行测量。
 *
 * @param font [入参] 指向字型对象OH_Drawing_Font的指针。
 * @param text [入参] 指向文本的指针。
 * @param byteLength [入参]  文本长度，单位为字节。如果此字节长度大于text字符串的字节长度，会发生未定义行为。
 * @param encoding [入参] 文本编码类型。
 * @param brush [入参] 指向画刷对象OH_Drawing_Brush的指针。
 * @param pen [入参] 指向画笔对象OH_Drawing_Pen的指针。
 * @param bounds [出参] 用于承载获取的边界框，可以为NULL，为NULL时不返回边界框信息，仅返回文本宽度。作为出参使用。
 * @param textWidth [出参] 用于存储得到的文本宽度，单位为物理像素px。作为出参使用。
 * @return 返回OH_DRAWING_SUCCESS，表示执行成功。
 *     <br>返回OH_DRAWING_ERROR_INCORRECT_PARAMETER，表示参数font、text、textWidth至少有一个为空，或者byteLength为0，或者brush和pen同时存在。
 *     <br>返回OH_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE，表示encoding不在枚举范围内。
 * @since 26.0.1
 */
OH_Drawing_ErrorCode OH_Drawing_FontMeasureTextWithBrushOrPenWithFallback(const OH_Drawing_Font *font,
    const void *text, uint32_t byteLength, OH_Drawing_TextEncoding encoding, const OH_Drawing_Brush *brush,
    const OH_Drawing_Pen *pen, OH_Drawing_Rect *bounds, float *textWidth);

/**
 * @brief 用于获取字形数组中每个字形的宽度和边界框。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param glyphs 字形索引存储首地址。
 * @param count 字形索引的数量，大小与glyphs数组大小保持一致。
 * @param brush 指向画刷对象OH_Drawing_Brush的指针，用于指定画刷样式以获取字形的宽度和边界框。
 * @param pen 指向画笔对象OH_Drawing_Pen的指针，用于指定画笔样式以获取字形的宽度和边界框。
 * @param widths 字形宽度存储首地址，用于存储得到的字形宽度，作为返回值返回给调用者。单位为物理像素px。
 * @param bounds 字形边界框存储首地址，用于存储得到的字形边界框，作为出参使用。
 * @return 函数返回执行错误码。
 *     <br>返回OH_DRAWING_SUCCESS，表示执行成功。
 *     <br>返回OH_DRAWING_ERROR_INVALID_PARAMETER，表示参数font、glyphs至少有一个为空，或者count不大于0，
 * 或者brush和pen同时不为空，或者widths和bounds同时为空。
 * @since 19
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_FontGetWidthsBounds(const OH_Drawing_Font* font, const uint16_t* glyphs, int count,
    const OH_Drawing_Brush* brush, const OH_Drawing_Pen* pen, float* widths, OH_Drawing_Array* bounds);

/**
 * @brief 用于从指定的原点开始，获取每个字形的相对位置。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param glyphs 字形索引存储首地址。
 * @param count 字形索引的数量，大小与glyphs数组大小保持一致。
 * @param origin 指向第一个字形的位置，可以为NULL，为NULL默认从(0, 0)开始。
 * @param points 字形相对位置存储首地址，用于存储得到的字形相对位置，作为返回值返回给调用者。
 * @return 函数返回执行错误码。
 *     <br>返回OH_DRAWING_SUCCESS，表示执行成功。
 *     <br>返回OH_DRAWING_ERROR_INVALID_PARAMETER，表示参数font、glyphs、points至少有一个为空，或者count不大于0。
 * @since 19
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_FontGetPos(const OH_Drawing_Font* font, const uint16_t* glyphs, int count,
    const OH_Drawing_Point* origin, OH_Drawing_Point2D* points);

/**
 * @brief 用于获取推荐的字型行间距。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param spacing 推荐的字型行间距，作为返回值返回给调用者。单位为物理像素px。
 * @return 函数返回执行错误码。
 *     <br>返回OH_DRAWING_SUCCESS，表示执行成功。
 *     <br>返回OH_DRAWING_ERROR_INVALID_PARAMETER，表示参数font、spacing至少有一个为空。
 * @since 19
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_FontGetSpacing(const OH_Drawing_Font* font, float* spacing);

/**
 * @brief 用于设置线性可缩放字型。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param isLinearText true为使能线性可缩放字型，false为不使能。
 * @since 11
 * @version 1.0
 */
void OH_Drawing_FontSetLinearText(OH_Drawing_Font* font, bool isLinearText);

/**
 * @brief 获取字型对象是否使用线性缩放。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @return 返回字型对象是否使用线性缩放，true为使用，false为不使用。
 * @since 12
 * @version 1.0
 */
bool OH_Drawing_FontIsLinearText(const OH_Drawing_Font* font);

/**
 * @brief 用于给字型设置文本倾斜。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param skewX X轴相对于Y轴的倾斜度。
 * @since 11
 * @version 1.0
 */
void OH_Drawing_FontSetTextSkewX(OH_Drawing_Font* font, float skewX);

/**
 * @brief 获取字型文本在x轴上的倾斜度。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @return 返回一个浮点数，表示x轴上的文本倾斜度。
 * @since 12
 * @version 1.0
 */
float OH_Drawing_FontGetTextSkewX(const OH_Drawing_Font* font);

/**
 * @brief 用于设置增加描边宽度以近似粗体字体效果。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param isFakeBoldText true为使能增加描边宽度，false为不使能。
 * @since 11
 * @version 1.0
 */
void OH_Drawing_FontSetFakeBoldText(OH_Drawing_Font* font, bool isFakeBoldText);

/**
 * @brief 获取是否增加描边宽度以接近粗体字体。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @return 返回是否增加描边宽度以接近粗体字体。true为增加，false为不增加。
 * @since 12
 * @version 1.0
 */
bool OH_Drawing_FontIsFakeBoldText(const OH_Drawing_Font* font);

/**
 * @brief 用于设置字型在x轴上的缩放比例。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param scaleX 文本在x轴上的缩放比例。
 * @since 12
 * @version 1.0
 */
void OH_Drawing_FontSetScaleX(OH_Drawing_Font* font, float scaleX);

/**
 * @brief 获取字型在x轴上的缩放比例。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @return 返回文本在x轴上的缩放比例。
 * @since 12
 * @version 1.0
 */
float OH_Drawing_FontGetScaleX(const OH_Drawing_Font* font);

/**
 * @brief 用于设置字型轮廓效果。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER；
 * <br>fontHinting不在枚举范围内时返回OH_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param fontHinting 字型轮廓效果枚举类型OH_Drawing_FontHinting。
 * @since 12
 * @version 1.0
 */
void OH_Drawing_FontSetHinting(OH_Drawing_Font* font, OH_Drawing_FontHinting fontHinting);

/**
 * @brief 获取字型轮廓效果枚举类型。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @return 返回字型轮廓效果枚举类型OH_Drawing_FontHinting。
 * @since 12
 * @version 1.0
 */
OH_Drawing_FontHinting OH_Drawing_FontGetHinting(const OH_Drawing_Font* font);

/**
 * @brief 用于设置字型是否转换成位图处理。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param isEmbeddedBitmaps 设置字型是否转换成位图处理，true表示转换成位图处理，false表示不转换成位图处理。
 * @since 12
 * @version 1.0
 */
void OH_Drawing_FontSetEmbeddedBitmaps(OH_Drawing_Font* font, bool isEmbeddedBitmaps);

/**
 * @brief 获取字型是否转换成位图处理。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @return 返回字型是否转换成位图处理，true表示转换成位图处理，false表示不转换成位图处理。
 * @since 12
 * @version 1.0
 */
bool OH_Drawing_FontIsEmbeddedBitmaps(const OH_Drawing_Font* font);

/**
 * @brief 用于设置字型边缘效果。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER；
 * <br>fontEdging不在枚举范围内时返回OH_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param fontEdging 字型边缘效果枚举类型OH_Drawing_FontEdging。
 * @since 12
 * @version 1.0
 */
void OH_Drawing_FontSetEdging(OH_Drawing_Font* font, OH_Drawing_FontEdging fontEdging);

/**
 * @brief 获取字型边缘效果。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @return 返回字型边缘效果。
 * @since 12
 * @version 1.0
 */
OH_Drawing_FontEdging OH_Drawing_FontGetEdging(const OH_Drawing_Font* font);

/**
 * @brief 用于销毁字型对象并回收该对象占有的内存。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @since 11
 * @version 1.0
 */
void OH_Drawing_FontDestroy(OH_Drawing_Font* font);


/**
 * @brief 定义字体度量信息的结构体。
 *
 * @since 12
 * @version 1.0
 */
typedef struct OH_Drawing_Font_Metrics {
    /**
     * @brief 指示哪些度量是有效的。
     *
     * @since 12
     */
    uint32_t flags;
    /**
     * @brief 字符最高点到基线的最大距离。
     *
     * @since 12
     */
    float top;
    /**
     * @brief 字符最高点到基线的推荐距离。
     *
     * @since 12
     */
    float ascent;
    /**
     * @brief 字符最低点到基线的推荐距离。
     *
     * @since 12
     */
    float descent;
    /**
     * @brief 字符最低点到基线的最大距离。
     *
     * @since 12
     */
    float bottom;
    /**
     * @brief 行间距。
     *
     * @since 12
     */
    float leading;
    /**
     * @brief 平均字符宽度，如果未知则为零。
     *
     * @since 12
     */
    float avgCharWidth;
    /**
     * @brief 最大字符宽度，如果未知则为零。
     *
     * @since 12
     */
    float maxCharWidth;
    /**
     * @brief 任何字形边界框原点左侧的最大范围，通常为负值；不推荐使用可变字体。
     *
     * @since 12
     */
    float xMin;
    /**
     * @brief 任何字形边界框原点右侧的最大范围，通常为负值；不推荐使用可变字体。
     *
     * @since 12
     */
    float xMax;
    /**
     * @brief 小写字母的高度，如果未知则为零，通常为负数。
     *
     * @since 12
     */
    float xHeight;
    /**
     * @brief 大写字母的高度，如果未知则为零，通常为负数。
     *
     * @since 12
     */
    float capHeight;
    /**
     * @brief 下划线粗细。
     *
     * @since 12
     */
    float underlineThickness;
    /**
     * @brief 表示下划线的位置，即从基线到文字下方笔画顶部的垂直距离，通常为正值。
     *
     * @since 12
     */
    float underlinePosition;
    /**
     * @brief 删除线粗细。
     *
     * @since 12
     */
    float strikeoutThickness;
    /**
     * @brief 表示删除线的位置，即从基线到文字上方笔画底部的垂直距离，通常为负值。
     *
     * @since 12
     */
    float strikeoutPosition;
} OH_Drawing_Font_Metrics;

/**
 * @brief 获取字体度量信息。
 * <br>本接口会产生错误码，可以通过{@link OH_Drawing_ErrorCodeGet}查看错误码的取值。
 * <br>font、fontMetrics任意一个为NULL时返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param fontMetrics 指向字体度量信息对象OH_Drawing_Font_Metrics的指针。
 * @return 函数返回一个浮点数变量，表示建议的行间距。
 * @since 12
 * @version 1.0
 */
float OH_Drawing_FontGetMetrics(OH_Drawing_Font* font, OH_Drawing_Font_Metrics* fontMetrics);

/**
 * @brief 获取字型指定字形索引的矩形边界。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param glyphs 字形索引数组。
 * @param count 字形数组的长度。
 * @param bounds 矩形边界数组，用于存储得到的字形矩形边界，作为出参使用。数组元素个数必须不少于count，
 * 否则返回OH_DRAWING_ERROR_INVALID_PARAMETER。
 * @return 函数返回执行错误码。
 *     <br>返回OH_DRAWING_SUCCESS，表示执行成功。
 *     <br>返回OH_DRAWING_ERROR_INVALID_PARAMETER，表示参数font、glyphs或bounds为空，或者count为零，
 * 或者bounds数组元素个数少于count。
 * @since 18
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_FontGetBounds(
    const OH_Drawing_Font* font, const uint16_t* glyphs, uint32_t count, OH_Drawing_Array* bounds);

/**
 * @brief 获取字型指定字形索引的轮廓路径。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param glyph 指定的字形索引，必须为当前字型中存在的有效字形索引，否则返回错误。
 * @param path 指向路径对象OH_Drawing_Path的指针，用于存储得到的字形路径。
 * @return 函数返回执行错误码。
 *     <br>返回OH_DRAWING_SUCCESS，表示执行成功。
 *     <br>返回OH_DRAWING_ERROR_INVALID_PARAMETER，表示参数font或者path为空， 或者指定glyph不存在。
 * @since 18
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_FontGetPathForGlyph(const OH_Drawing_Font* font, uint16_t glyph, OH_Drawing_Path* path);

/**
 * @brief 获取文字轮廓路径。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param text 指向要获取轮廓路径的文本字符串。
 * @param byteLength 指示文本的字节长度。如果此字节长度大于text字符串的字节长度，会发生未定义行为。
 * @param encoding 指示文本编码格式，支持 UTF-8、UTF-16、UTF-32，以及字形索引，具体类型格式可见OH_Drawing_TextEncoding。
 * @param x 指示文本在绘图区域内以原点为起始位置的X坐标，单位为物理像素px。
 * @param y 指示文本在绘图区域内以原点为起始位置的Y坐标，单位为物理像素px。
 * @param path 返回获取到的文字轮廓路径对象，作为出参使用。
 * @return 函数返回执行错误码。
 *     <br>返回OH_DRAWING_SUCCESS，表示执行成功。
 *     <br>返回OH_DRAWING_ERROR_INVALID_PARAMETER，表示参数font、text或path任意一个为空指针。
 * @since 18
 */

OH_Drawing_ErrorCode OH_Drawing_FontGetTextPath(const OH_Drawing_Font* font, const void* text, size_t byteLength,
    OH_Drawing_TextEncoding encoding, float x, float y, OH_Drawing_Path* path);

/**
 * @brief 获取文字轮廓路径，支持字体回退。
 *
 * @param font 指示字型对象{@link OH_Drawing_Font}的指针。
 * @param text 指示要获取轮廓路径的文本字符串。
 * @param byteLength 指示要获取对应文本路径的字节长度，如果此字节长度大于text字符串的字节长度，会发生未定义行为。
 * @param encoding 指示文本编码格式，支持 UTF-8、UTF-16、UTF-32，以及字形索引。
 * @param x 指示文本在绘图区域内以原点为起始位置的X坐标。
 * @param y 指示文本在绘图区域内以原点为起始位置的Y坐标。
 * @param path 返回获取到的文字轮廓路径对象，作为出参使用。
 * @return 函数返回执行结果。
 *     <br>如果操作成功，则返回OH_DRAWING_SUCCESS。
 *     <br>如果font、text或path中的任何一个为空指针，或者byteLength为0，则返回OH_DRAWING_ERROR_INCORRECT_PARAMETER。
 * @since 26.0.0
 */
OH_Drawing_ErrorCode OH_Drawing_FontGetTextPathWithFallback(const OH_Drawing_Font* font, const void* text,
    size_t byteLength, OH_Drawing_TextEncoding encoding, float x, float y, OH_Drawing_Path* path);

/**
 * @brief 用于创建一个字体特征容器对象。
 *
 * @return 函数会返回一个指针，指向创建的字体特征容器对象OH_Drawing_FontFeatures。
 *     <br>如果返回的对象指针为空，则表示字体特征容器对象创建失败。失败的原因可能为：没有可用的内存。
 * @since 20
 * @version 1.0
 */
OH_Drawing_FontFeatures* OH_Drawing_FontFeaturesCreate(void);

/**
 * @brief 向字体特征容器对象中添加一个字体特征。
 *
 * @param fontFeatures 指向字体特征容器对象OH_Drawing_FontFeatures的指针。
 * @param name 字体特征的名称。常见的字体特征名称包含liga、frac、case等，需要对应的ttf文件支持才能生效。
 * @param value 字体特征的数值。建议通过字体查看工具或查阅字体文档，确定具体的有效取值范围。
 * @return 函数返回执行结果。
 *     <br>返回OH_DRAWING_SUCCESS，表示执行成功。
 *     <br>返回OH_DRAWING_ERROR_INVALID_PARAMETER，表示参数fontFeatures或name为空指针。
 * @since 20
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_FontFeaturesAddFeature(
    OH_Drawing_FontFeatures* fontFeatures, const char* name, float value);

/**
 * @brief 用于销毁字体特征容器对象并回收该对象占有的内存。
 *
 * @param fontFeatures 指向字体特征容器对象OH_Drawing_FontFeatures的指针。
 * @return 函数返回执行结果。
 *     <br>返回OH_DRAWING_SUCCESS，表示执行成功。
 *     <br>返回OH_DRAWING_ERROR_INVALID_PARAMETER，表示参数fontFeatures为空指针。
 * @since 20
 * @version 1.0
 */
OH_Drawing_ErrorCode OH_Drawing_FontFeaturesDestroy(OH_Drawing_FontFeatures* fontFeatures);

/**
 * @brief 释放OH_Drawing_TypefaceFallbackInfo对象数组并回收该数组占用的内存。
 * 本函数会销毁数组中的字体和字形IDs，并释放数组本身。count必须与创建数组时返回的数量完全一致，传入其他值将导致未定义行为。
 *
 * @param infos [入参] 指向OH_Drawing_TypefaceFallbackInfo对象数组的指针。
 * @param count [入参] 数组的大小。
 * @return 返回{@link OH_DRAWING_SUCCESS}，表示执行成功。
 *     <br>返回{@link OH_DRAWING_ERROR_INCORRECT_PARAMETER}，表示infos为空或者count为0。
 * @since 26.0.1
 */
OH_Drawing_ErrorCode OH_Drawing_FontTypefaceFallbackInfoDestroy(OH_Drawing_TypefaceFallbackInfo *infos, uint32_t count);

/**
 * @brief 设置字型中的字体是否跟随主题字体。设置跟随主题字体后，若系统启用主题字体并且字型未被设置字体，
 * 字型会使用该主题字体。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param followed 字型中的字体是否跟随主题字体，true表示跟随主题字体，false表示不跟随主题字体。
 * @return 函数返回执行错误码。
 *     <br>返回OH_DRAWING_SUCCESS，表示执行成功。
 *     <br>返回OH_DRAWING_ERROR_INVALID_PARAMETER，表示参数font为空。
 * @since 15
 */
OH_Drawing_ErrorCode OH_Drawing_FontSetThemeFontFollowed(OH_Drawing_Font* font, bool followed);

/**
 * @brief 获取字型中的字体是否跟随主题字体。默认不跟随主题字体。
 *
 * @param font 指向字型对象OH_Drawing_Font的指针。
 * @param followed 返回字型中的字体是否跟随主题字体的结果，true表示跟随主题字体，false表示不跟随主题字体。作为出参使用。
 * @return 函数返回执行错误码。
 *     <br>返回OH_DRAWING_SUCCESS，表示执行成功。
 *     <br>返回OH_DRAWING_ERROR_INVALID_PARAMETER，表示参数font或者followed其中一个为空。
 * @since 15
 */
OH_Drawing_ErrorCode OH_Drawing_FontIsThemeFontFollowed(const OH_Drawing_Font* font, bool* followed);

#ifdef __cplusplus
}
#endif
/** @} */
#endif
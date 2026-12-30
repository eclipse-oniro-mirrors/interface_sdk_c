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
 * @brief Defines the shared immutable JSON data object used by the UI perception and control APIs
 * for in-app intelligent agents and UI automation data collection scenarios. JSON is adopted as the
 * mainstream structured format for cross-language and cross-process consumption, as an alternative
 * to a large set of field accessors.
 *
 * @since 26.1.0
 */

/**
 * @file ui_json_wrapper.h
 *
 * @brief Declares the shared JSON data object for APIs such as UI perception and control.
 *
 * Errors are reported through the documented return values. errno is not an error-reporting channel
 * for these APIs; its value after a call is unspecified and must not be used to determine success or failure.
 *
 * These functions may be called from any thread, including the UI thread, within the object's
 * documented lifetime. Read-only queries on the same live object may run concurrently. The caller
 * must serialize destruction with all uses of that object and its borrowed data. Operations on
 * independent objects may run concurrently. These functions do not invoke application callbacks;
 * they may be called from callbacks when the ownership and lifetime requirements are met.
 * They are not async-signal-safe and must not be called from a signal handler.
 * Queries read local memory synchronously; creation and destruction also allocate or free memory.
 * There is no asynchronous completion or cancellation operation, and no maximum allocator latency is guaranteed.
 *
 * @syscap SystemCapability.ArkUI.ArkUI.Full
 * @include <arkui/ui_json_wrapper.h>
 * @library libace_ndk.z.so
 * @kit ArkUI
 * @since 26.1.0
 */

#ifndef ARKUI_NATIVE_UI_JSON_WRAPPER_H
#define ARKUI_NATIVE_UI_JSON_WRAPPER_H

#include <stdint.h>

#include "error_code.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 定义内部结构不对外公开的不可变JSON数据对象。
 *
 * 该对象保存一个JSON字符串，既用于承载框架传递的UI感知数据，也用于承载应用注入的UI控制命令。
 *
 * 该对象不使用引用计数。复制对象指针仅产生借用别名，不会创建独立对象或增加所有权。
 * 对象的所有者必须且只能销毁该对象一次。销毁后，所有别名及数据指针均失效，不得再次使用或销毁。
 *
 * @since 26.1.0
 */
typedef struct OH_ArkUI_NativeModule_UIJsonWrapper OH_ArkUI_NativeModule_UIJsonWrapper;

/**
 * @brief 根据调用方提供的JSON字符串创建JSON数据对象。
 *
 * 传入的字符串会被复制到对象中。调用方拥有所创建对象的所有权，
 * 并且必须在不再使用时调用{@link OH_ArkUI_NativeModule_UIJsonWrapperDestroy}释放该对象。
 * 复制返回的指针不会延长对象生命周期，也不会产生新的所有者。
 * 对象销毁后，该指针及其所有别名均失效，不得再次使用或销毁。
 *
 * 传入的字符串必须表示有效的JSON对象， * 传入的字符串必须表示有效的JSON对象。本函数仅复制传入的字符串，不解析也不校验JSON内容，
 * 副本按原样保存。
 *
 * 注意：传入的data字符串仍归调用方所有。销毁本接口返回的JSON封装对象，
 * 不会代替调用方释放data所指向的内存。
 * 参数错误需要修正输入后再重试。大小溢出或内存分配失败时，应减小输入或释放资源后再重试，避免忙循环。
 * 失败时不会转移任何对象的所有权，有效的输出参数所指向的对象指针为NULL。
 *
 * @param data [in] 指向UTF-8编码JSON字符串的指针。不能为NULL，且必须在整个调用期间保持有效。
 *     被调用方不会保留该指针，也不解析或校验字符串内容，按原样复制。空字符串无效。
 *     至少size个字节必须可读。输入无需以空字符结尾，创建的对象会追加自己的结束空字符。
 *     JSON文本中不得包含嵌入的空字节，U+0000应使用JSON转义表示。
 * @param size [in] 从data复制的字节数，不包括结尾的空字符。
 *     本函数按size复制字节，不校验实际字符串长度，并在副本末尾追加空字符。
 *     size必须大于0，传入0时返回{@link ARKUI_ERROR_CODE_PARAM_INVALID}。
 * @param outOwned [out] 用于接收创建成功的对象的输出参数。调用方拥有返回对象的所有权，
 *     必须调用{@link OH_ArkUI_NativeModule_UIJsonWrapperDestroy}释放该对象。
 *     outOwned不能为NULL，其指向的对象指针无需初始化；创建失败时，该对象指针被设置为NULL。
 * @return <ul>
 *     <li>{@link ARKUI_ERROR_CODE_NO_ERROR} 操作成功。</li>
 *     <li>{@link ARKUI_ERROR_CODE_PARAM_INVALID} data或outOwned为NULL，或size为0。</li>
 *     <li>{@link ARKUI_ERROR_CODE_INTERNAL_ERROR} 包含结束空字符的缓冲区大小在当前架构上无法表示，
 *         或内存分配、数据复制失败。</li>
 *     </ul>
 * @release ui_json_wrapper/OH_ArkUI_NativeModule_UIJsonWrapperDestroy {outOwned}
 * @since 26.1.0
 */
ArkUI_ErrorCode OH_ArkUI_NativeModule_UIJsonWrapperCreate(const char *data, uint32_t size,
    OH_ArkUI_NativeModule_UIJsonWrapper **outOwned);

/**
 * @brief 获取对象保存的JSON字符串。
 *
 * 返回的字符串为只读字符串，以空字符结尾。字符串所在的内存归JSON对象所有，在该对象销毁前一直有效。
 * 调用方不得修改或释放返回的字符串。
 *
 * @param json [in] JSON数据对象，不能为NULL。
 *     该对象为借用对象，必须在整个调用期间保持有效，被调用方不会保留该对象。
 * @return <ul>
 *     <li>借用的JSON字符串指针，调用方不得修改或释放该指针。</li>
 *     <li>json为NULL时返回NULL。</li>
 *     </ul>
 * @since 26.1.0
 */
const char *OH_ArkUI_NativeModule_UIJsonWrapperGetData(const OH_ArkUI_NativeModule_UIJsonWrapper *json);

/**
 * @brief 获取JSON字符串的字节长度。
 *
 * 返回的长度不包含末尾的空字符。
 *
 * 传入NULL时未获取到对象的长度。重试前应提供有效且尚未销毁的对象，使用相同NULL参数重试无法成功。
 * 本查询不分配或释放资源。
 *
 * @param json [in] JSON数据对象，不能为NULL。
 *     该对象为借用对象，必须在整个调用期间保持有效，被调用方不会保留该对象。
 * @return <ul>
 *     <li>JSON字符串的字节长度，不包含末尾的空字符。</li>
 *     <li>json为NULL时返回0。</li>
 *     </ul>
 * @since 26.1.0
 */
uint32_t OH_ArkUI_NativeModule_UIJsonWrapperGetSize(const OH_ArkUI_NativeModule_UIJsonWrapper *json);

/**
 * @brief 销毁JSON数据对象并释放其资源。
 *
 * 传入NULL时不执行任何操作。调用本函数后，
 * {@link OH_ArkUI_NativeModule_UIJsonWrapperGetData}返回的所有指针均失效。
 *
 * 注意：仅可对调用方明确拥有所有权的JSON封装对象调用本函数，
 * 例如通过{@link OH_ArkUI_NativeModule_UIJsonWrapperCreate}创建的对象，
 * 或通过所有权转移函数明确取得所有权的对象。
 * 不得使用本函数释放由系统构造并传出的JSON封装对象，
 * 例如通过{@link OH_ArkUI_NativeModule_UIInfoCollectionInteractionJsonCallback}传入的对象。
 *
 * @param json [in] 要销毁的JSON数据对象，可以为NULL；传入NULL时不执行任何操作。
 *     调用方必须拥有该对象的所有权。销毁后，对象及其所有别名立即失效，不得再次使用或销毁。
 *     不得将借用对象传给本函数。
 * @since 26.1.0
 */
void OH_ArkUI_NativeModule_UIJsonWrapperDestroy(OH_ArkUI_NativeModule_UIJsonWrapper *json);

/**
 * @brief 定义JSON输出格式的枚举类型。
 *
 * @since 26.1.0
 */
typedef enum {
    /**
     * @brief 输出不含多余空白字符的规范JSON。
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVE_MODULE_UI_JSON_COMPACT = 0,
    /**
     * @brief 输出带有两个空格缩进和换行符的JSON。
     *
     * @since 26.1.0
     */
    OH_ARKUI_NATIVE_MODULE_UI_JSON_PRETTY = 1
} OH_ArkUI_NativeModule_UIJsonFormat;

#ifdef __cplusplus
};
#endif

#endif // ARKUI_NATIVE_UI_JSON_WRAPPER_H
/** @} */
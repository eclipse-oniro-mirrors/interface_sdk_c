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
 * @addtogroup i18n
 * @{
 *
 * @brief 为应用提供国际化能力，依赖libohi18n.z.so。
 * @since 22
 */

/**
 * @file timezone.h
 *
 * @brief 完整的时区规则，包括起始时区规则、起始时间戳数组定义的时区规则和每年生效的时区规则，能够全面描述时区的历史和未来规则。
 *
 * @library libohi18n.so
 * @kit LocalizationKit
 * @syscap SystemCapability.Global.I18n
 * @since 22
 */

#ifndef GLOBAL_I18N_TIMEZONE_H
#define GLOBAL_I18N_TIMEZONE_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "errorcode.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 日期规则类型的枚举。
 *
 * @since 22
 */
typedef enum DateRuleType {
    /**
     * @brief 当月的第几天，以2025年为例，十月十六日为：十月的第十六天。
     */
    DOM = 0,

    /**
     * @brief 当月的第几个星期几，以2025年为例，十月十六日为：十月的第三个星期四。
     */
    DOW = 1,

    /**
     * @brief 当月第几天之后的第一个星期几，以2025年为例，十月十六日为：十月第十三天/十四天/十五天之后的第一个星期四。
     */
    DOW_GEQ_DOM = 2,
    
    /**
     * @brief 当月第几天之前的最后一个星期几，以2025年为例，十月十六日为：十月第二十天之前的最后一个星期四。
     */
    DOW_LEQ_DOM = 3
} DateRuleType;

/**
 * @brief 时间规则类型的枚举。
 *
 * @syscap SystemCapability.Global.I18n
 * @since 22
 */
typedef enum TimeRuleType {
    /**
     * @brief 本地时钟时间（不考虑时区偏移）。
     */
    WALL_TIME = 0,
    
    /**
     * @brief 本地标准时间（不考虑夏令时偏移）。
     */
    STANDARD_TIME = 1,

    /**
     * @brief 世界标准时间（UTC时间）。
     */
    UTC_TIME = 2,
} TimeRuleType;

/**
 * @brief 时间日期规则。
 *
 * @since 22
 */
typedef struct DateTimeRule {
    /**
     * @brief 月份。月份从0开始计数，0表示一月。
     */
    int32_t month;

    /**
     * @brief 当月的第几天。
     */
    int32_t dayOfMonth;

    /**
     * @brief 当周的第几天。
     */
    int32_t dayOfWeek;
    
    /**
     * @brief 当月的第几周。
     */
    int32_t weekInMonth;

    /**
     * @brief 从当天凌晨0点开始到当前时间的毫秒值。
     */
    int32_t millisInDay;

    /**
     * @brief 日期规则类型。
     */
    DateRuleType dateRuleType;

    /**
     * @brief 时间规则类型。
     */
    TimeRuleType timeRuleType;
} DateTimeRule;

/**
 * @brief 起始时区规则。
 *
 * @since 22
 */
typedef struct InitialTimeZoneRule {
    /**
     * @brief 时区的原始偏移量，单位为毫秒（ms）。
     */
    int32_t rawOffset;

    /**
     * @brief 夏令时的偏移量，单位为毫秒（ms）。
     */
    int32_t dstSavings;
} InitialTimeZoneRule;

/**
 * @brief 起始时间戳数组定义的时区规则。
 *
 * @since 22
 */
typedef struct TimeArrayTimeZoneRule {
    /**
     * @brief 时区规则的名称。
     */
    char* name;

    /**
     * @brief 时区的原始偏移量，单位为毫秒（ms）。
     */
    int32_t rawOffset;

    /**
     * @brief 夏令时的偏移量，单位为毫秒（ms）。
     */
    int32_t dstSavings;

    /**
     * @brief 规则生效的起始时间戳数组，起始时间戳单位为毫秒（ms）。
     */
    double* startTimes;

    /**
     * @brief 规则生效的起始时间戳数组的大小。
     */
    int32_t numStartTimes;

    /**
     * @brief 时间规则类型。
     */
    TimeRuleType timeRuleType;
} TimeArrayTimeZoneRule;

/**
 * @brief 每年生效时区规则的年份最大值。
 *
 * @since 22
 */
#define MAX_YEAR_IN_ANNUAL_TIMEZONE_RULE 0x7fffffff

/**
 * @brief 每年生效的时区规则。
 *
 * @since 22
 */
typedef struct AnnualTimeZoneRule {
    /**
     * @brief 时区规则的名称。
     */
    char* name;
    
    /**
     * @brief 时区规则生效的起始年份。
     */
    int32_t startYear;

    /**
     * @brief 时区规则生效的终止年份。
     */
    int32_t endYear;

    /**
     * @brief 时区的原始偏移量，单位为毫秒（ms）。
     */
    int32_t rawOffset;

    /**
     * @brief 夏令时的偏移量，单位为毫秒（ms）。
     */
    int32_t dstSavings;

    /**
     * @brief 时间日期规则。
     */
    DateTimeRule dateTimeRule;
} AnnualTimeZoneRule;

/**
 * @brief 完整的时区规则，包括起始时区规则、起始时间戳数组定义的时区规则和每年生效的时区规则，能够全面描述时区的历史和未来规则。
 *
 * @since 22
 */
typedef struct TimeZoneRules {
    /**
     * @brief 起始时区规则。
     */
    InitialTimeZoneRule initial;

    /**
     * @brief 起始时间戳数组定义的时区规则数组。
     */
    TimeArrayTimeZoneRule* timeArrayRules;

    /**
     * @brief 每年生效的时区规则数组。
     */
    AnnualTimeZoneRule* annualRules;

    /**
     * @brief 起始时间戳数组定义的时区规则数组的大小。
     */
    size_t numTimeArrayRules;

    /**
     * @brief 每年生效的时区规则数组的大小。
     */
    size_t numAnnualRules;
} TimeZoneRules;

/**
 * @brief 通过时区ID，获取完整的时区规则。
 *
 * @param timeZoneID 时区ID，例如“Asia/Shanghai”。
 * @param rules 与时区ID对应的完整时区规则TimeZoneRules。
 * @return {@link SUCCESS} 0 - 成功。
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - 传入参数无效。
 *         {@link UNEXPECTED_ERROR} 8900050 - 预期之外的错误，例如内存错误。
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetTimeZoneRules(const char* timeZoneID, TimeZoneRules* rules);

/**
 * @brief 用于传入查询的信息，并接收查询的结果。
 *
 * @since 22
 */
typedef struct TimeZoneRuleQuery {
    /**
     * @brief 查询的基准时间，单位为毫秒（ms），采用Unix时间戳格式。
     */
    double base;

    /**
     * @brief 上一次的时区原始偏移量，单位为毫秒（ms）。
     */
    int32_t prevRawOffset;

    /**
     * @brief 上一次的夏令时偏移量，单位为毫秒（ms）。
     */
    int32_t prevDSTSavings;

    /**
     * @brief 查询结果是否包含基准时间。true：查询结果包含基准时间；false：查询结果不包含基准时间。
     */
    bool inclusive;

    /**
     * @brief 查询结果，单位为毫秒（ms），采用Unix时间戳格式。
     */
    double result;
} TimeZoneRuleQuery;

/**
 * @brief 根据TimeArrayTimeZoneRule，获取时区规则的首次生效时间。
 *
 * @param rule 起始时间戳数组定义的时区规则[TimeArrayTimeZoneRule]{@link TimeArrayTimeZoneRule}。
 * @param query 用于传入查询的信息，并接收查询的结果。
 * @return {@link SUCCESS} 0 - 成功。
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - 传入参数无效。
 *         {@link UNEXPECTED_ERROR} 8900050 - 预期之外的错误，例如内存错误。
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetFirstStartFromTimeArrayTimeZoneRule(TimeArrayTimeZoneRule* rule, TimeZoneRuleQuery* query);

/**
 * @brief 根据AnnualTimeZoneRule，获取时区规则的首次生效时间。
 *
 * @param rule 每年生效的时区规则[AnnualTimeZoneRule]{@link AnnualTimeZoneRule}。
 * @param query 用于传入查询的信息，并接收查询的结果。
 * @return {@link SUCCESS} 0 - 成功。
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - 传入参数无效。
 *         {@link UNEXPECTED_ERROR} 8900050 - 预期之外的错误，例如内存错误。
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetFirstStartFromAnnualTimeZoneRule(AnnualTimeZoneRule* rule, TimeZoneRuleQuery* query);

/**
 * @brief 根据TimeArrayTimeZoneRule，获取时区规则的最后一次生效时间。
 *
 * @param rule 起始时间戳数组定义的时区规则[TimeArrayTimeZoneRule]{@link TimeArrayTimeZoneRule}。
 * @param query 用于传入查询的信息，并接收查询的结果。
 * @return {@link SUCCESS} 0 - 成功。
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - 传入参数无效。
 *         {@link UNEXPECTED_ERROR} 8900050 - 预期之外的错误，例如内存错误。
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetFinalStartFromTimeArrayTimeZoneRule(TimeArrayTimeZoneRule* rule, TimeZoneRuleQuery* query);

/**
 * @brief 根据AnnualTimeZoneRule，获取时区规则的最后一次生效时间。
 *
 * @param rule 每年生效的时区规则[AnnualTimeZoneRule]{@link AnnualTimeZoneRule}。
 * @param query 用于传入查询的信息，并接收查询的结果。
 * @return {@link SUCCESS} 0 - 成功。
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - 传入参数无效。
 *         {@link UNEXPECTED_ERROR} 8900050 - 预期之外的错误，例如内存错误。
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetFinalStartFromAnnualTimeZoneRule(AnnualTimeZoneRule* rule, TimeZoneRuleQuery* query);

/**
 * @brief 根据TimeArrayTimeZoneRule，获取时区规则在基准时间之后的下一次生效时间。
 *
 * @param rule 起始时间戳数组定义的时区规则[TimeArrayTimeZoneRule]{@link TimeArrayTimeZoneRule}。
 * @param query 用于传入查询的信息，并接收查询的结果。
 * @return {@link SUCCESS} 0 - 成功。
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - 传入参数无效。
 *         {@link UNEXPECTED_ERROR} 8900050 - 预期之外的错误，例如内存错误。
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetNextStartFromTimeArrayTimeZoneRule(TimeArrayTimeZoneRule* rule, TimeZoneRuleQuery* query);

/**
 * @brief 根据AnnualTimeZoneRule，获取时区规则在基准时间之后的下一次生效时间。
 *
 * @param rule 每年生效的时区规则[AnnualTimeZoneRule]{@link AnnualTimeZoneRule}。
 * @param query 用于传入查询的信息，并接收查询的结果。
 * @return {@link SUCCESS} 0 - 成功。
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - 传入参数无效。
 *         {@link UNEXPECTED_ERROR} 8900050 - 预期之外的错误，例如内存错误。
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetNextStartFromAnnualTimeZoneRule(AnnualTimeZoneRule* rule, TimeZoneRuleQuery* query);

/**
 * @brief 根据TimeArrayTimeZoneRule，获取时区规则在基准时间之前的上一次生效时间。
 *
 * @param rule 起始时间戳数组定义的时区规则[TimeArrayTimeZoneRule]{@link TimeArrayTimeZoneRule}。
 * @param query 用于传入查询的信息，并接收查询的结果。
 * @return {@link SUCCESS} 0 - 成功。
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - 传入参数无效。
 *         {@link UNEXPECTED_ERROR} 8900050 - 预期之外的错误，例如内存错误。
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetPrevStartFromTimeArrayTimeZoneRule(TimeArrayTimeZoneRule* rule, TimeZoneRuleQuery* query);

/**
 * @brief 根据AnnualTimeZoneRule，获取时区规则在基准时间之前的上一次生效时间。
 *
 * @param rule 每年生效的时区规则[AnnualTimeZoneRule]{@link AnnualTimeZoneRule}。
 * @param query 用于传入查询的信息，并接收查询的结果。
 * @return {@link SUCCESS} 0 - 成功。
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - 传入参数无效。
 *         {@link UNEXPECTED_ERROR} 8900050 - 预期之外的错误，例如内存错误。
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetPrevStartFromAnnualTimeZoneRule(AnnualTimeZoneRule* rule, TimeZoneRuleQuery* query);

/**
 * @brief 根据TimeArrayTimeZoneRule，获取时区规则指定索引的起始时间。
 *
 * @param rule 起始时间戳数组定义的时区规则[TimeArrayTimeZoneRule]{@link TimeArrayTimeZoneRule}。
 * @param index 起始时间的索引。取值范围：[0, rule.numStartTimes - 1]。
 * @param result 规则生效的起始时间，单位为毫秒（ms），采用Unix时间戳格式。
 * @return {@link SUCCESS} 0 - 成功。
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - 传入参数无效。
 *         {@link UNEXPECTED_ERROR} 8900050 - 预期之外的错误，例如内存错误。
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetStartTimeAt(TimeArrayTimeZoneRule* rule, int32_t index, double* result);

/**
 * @brief 根据AnnualTimeZoneRule，获取时区规则在指定年份的生效时间。
 *
 * @param rule 每年生效的时区规则[AnnualTimeZoneRule]{@link AnnualTimeZoneRule}。
 * @param year 查询的年份。
 * @param query 用于传入查询的信息，并接收查询的结果。
 * @return {@link SUCCESS} 0 - 成功。
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - 传入参数无效。
 *         {@link UNEXPECTED_ERROR} 8900050 - 预期之外的错误，例如内存错误。
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetStartInYear(AnnualTimeZoneRule* rule, int32_t year, TimeZoneRuleQuery* query);

/**
 * @brief 表示时区对象，提供时区相关的能力，包括时区名称翻译、偏移量获取和跳变规则获取等。
 *
 * @since 26.1.0
 */
typedef struct OH_i18n_TimeZone OH_i18n_TimeZone;

/**
 * @brief 表示时区对象数组，提供元素个数查询、元素访问和销毁能力。数组及其中的TimeZone对象由系统统一管理，调用方无需逐个释放。
 *
 * @since 26.1.0
 */
typedef struct OH_i18n_TimeZoneArray OH_i18n_TimeZoneArray;

/**
 * @brief 表示时区规则对象，提供查询时区跳变规则的能力。
 *
 * @since 26.1.0
 */
typedef struct OH_i18n_ZoneRules OH_i18n_ZoneRules;

/**
 * @brief 表示时区偏移转换对象，提供解析时区跳变规则的能力。
 *
 * @since 26.1.0
 */
typedef struct OH_i18n_ZoneOffsetTransition OH_i18n_ZoneOffsetTransition;

/**
 * @brief 表示字符串数组，提供元素个数查询、元素访问和销毁能力。数组及其中的字符串由系统统一管理，调用方无需逐个释放。
 *
 * @since 26.1.0
 */
typedef struct OH_i18n_StringArray OH_i18n_StringArray;

/**
 * @brief 获取字符串数组中的元素个数。
 *
 * @param array [in] 表示指向字符串数组句柄的指针。
 * @param count [out] 表示指向元素个数的指针。
 * @return 返回执行结果
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_StringArray_GetCount(const OH_i18n_StringArray *array, int32_t *count);

/**
 * @brief 获取字符串数组中指定索引的元素。
 *
 * @param array [in] 表示指向字符串数组句柄的指针。
 * @param index [in] 表示元素索引。取值范围：[0, count - 1]。
 * @param value [out] 表示指向字符串的指针。该字符串由数组句柄持有，为只读引用；
 *        调用方不得free，其生命周期与array相同。
 * @return 返回执行结果
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_StringArray_Get(const OH_i18n_StringArray *array, int32_t index, const char **value);

/**
 * @brief 销毁字符串数组句柄，并释放数组及其中的所有字符串。
 *
 * @param array [in] 表示要销毁的字符串数组句柄。函数返回后该句柄不再有效。
 * @return 返回执行结果
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_StringArray_Destroy(OH_i18n_StringArray *array);

/**
 * @brief 获取时区对象数组中的元素个数。
 *
 * @param timeZoneArray [in] 表示指向时区对象数组句柄的指针。
 * @param count [out] 表示指向元素个数的指针。
 * @return 返回执行结果
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZoneArray_GetCount(const OH_i18n_TimeZoneArray *timeZoneArray, int32_t *count);

/**
 * @brief 获取时区对象数组中指定索引的元素。
 *
 * @param timeZoneArray [in] 表示指向时区对象数组句柄的指针。
 * @param index [in] 表示元素索引。取值范围：[0, count - 1]。
 * @param timeZone [out] 表示指向TimeZone对象的指针。该对象由数组句柄持有，为只读引用；
 *        调用方不得调用{@link OH_i18n_TimeZone_DestroyTimeZone}释放，其生命周期与array相同。
 * @return 返回执行结果
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZoneArray_Get(const OH_i18n_TimeZoneArray *timeZoneArray, int32_t index,
    const OH_i18n_TimeZone **timeZone);

/**
 * @brief 销毁时区对象数组句柄，并释放数组及其中所有的TimeZone对象。
 *
 * @param timeZoneArray [in] 表示要销毁的时区对象数组句柄。函数返回后该句柄不再有效。
 * @return 返回执行结果
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZoneArray_Destroy(OH_i18n_TimeZoneArray *timeZoneArray);

/**
 * @brief 创建与指定时区ID对应的TimeZone对象。
 *
 * @param zoneID [in] 表示时区 ID，例如**Asia/Shanghai**。该值不能为 NULL。
 *        如果值为空字符串，则使用系统时区。
 * @param timeZone [out] 表示指向所创建TimeZone对象的指针。使用{@link OH_i18n_TimeZone_DestroyTimeZone}释放。
 * @return 返回执行结果 
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @release OH_i18n_TimeZone_DestroyTimeZone {timeZone}
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_CreateTimeZoneFromID(const char *zoneID, OH_i18n_TimeZone **timeZone);

/**
 * @brief 销毁TimeZone对象并释放内存。
 *
 * @param timeZone [in] 表示要销毁的TimeZone对象指针，函数返回后该指针不再有效。
 * @return 返回执行结果 
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_DestroyTimeZone(OH_i18n_TimeZone *timeZone);

/**
 * @brief 获取指定TimeZone对象的ID。
 *
 * @param timeZone [in] 表示指向TimeZone对象的指针。
 * @param zoneID [out] 表示指向所获取时区ID的指针。
 *        由malloc()分配内存，使用free(*zoneID)释放字符串，随后将*zoneID置为NULL。
 * @return 返回执行结果 
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *           <li>{@link UNEXPECTED_ERROR} 8900050 - 意外错误，例如内存错误。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_GetID(const OH_i18n_TimeZone *timeZone, char **zoneID);

/**
 * @brief 获取指定TimeZone对象在指定语言下的显示名称。
 *
 * @param timeZone [in] 表示指向TimeZone对象的指针。
 * @param locale [in] 表示系统区域设置，由语言、文字和国家/地区组成。
 *        如果值为空，则使用当前系统区域设置。
 * @param isDST [in] 表示是否显示夏令时信息。**true**表示显示，**false**表示不显示，默认值为false。
 * @param displayName [out] 表示指向所获取显示名称的指针。
 *        由malloc()分配内存，使用free(*displayName)释放字符串，随后将*displayName置为NULL。
 * @return 返回执行结果 
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *           <li>{@link UNEXPECTED_ERROR} 8900050 - 意外错误，例如内存错误。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_GetDisplayName(const OH_i18n_TimeZone *timeZone, const char *locale, bool isDST,
    char **displayName);

/**
 * @brief 获取指定TimeZone对象的原始偏移量。
 *
 * @param timeZone [in] 表示指向TimeZone对象的指针。
 * @param rawOffset [out] 表示指向所获取时区原始偏移量的指针，单位毫秒（ms）。
 * @return 返回执行结果 
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_GetRawOffset(const OH_i18n_TimeZone *timeZone, int32_t *rawOffset);

/**
 * @brief 获取指定TimeZone对象在指定时间的偏移量。
 *
 * @param timeZone [in] 表示指向TimeZone对象的指针。
 * @param date [in] 表示指定时间，单位毫秒（ms）。默认值为当前系统时间。
 * @param offset [out] 表示指向所获取时区偏移量的指针，单位毫秒（ms）。
 *        使用夏令时时，偏移量为原始偏移量加夏令时偏移量。
 * @return 返回执行结果 
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_GetOffset(const OH_i18n_TimeZone *timeZone, double date, int32_t *offset);

/**
 * @brief 获取系统支持的时区ID列表。
 *
 * @param zoneIDArray [out] 表示指向所获取字符串数组句柄的指针。
 *        使用{@link OH_i18n_StringArray_Destroy}释放。
 * @return 返回执行结果
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @release OH_i18n_StringArray_Destroy {zoneIDArray}
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_GetAvailableIDs(OH_i18n_StringArray **zoneIDArray);

/**
 * @brief 获取系统支持的时区城市ID列表。
 *
 * @param cityIDArray [out] 表示指向所获取字符串数组句柄的指针。
 *        使用{@link OH_i18n_StringArray_Destroy}释放。
 * @return 返回执行结果
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @release OH_i18n_StringArray_Destroy {cityIDArray}
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_GetAvailableZoneCityIDs(OH_i18n_StringArray **cityIDArray);

/**
 * @brief 获取指定时区城市在指定语言下的显示名称。
 *
 * @param cityID [in] 表示时区城市ID。
 * @param locale [in] 表示系统区域设置，由语言、文字和国家/地区组成。
 * @param displayName [out] 表示指向所获取城市显示名称的指针。
 *        由malloc()分配内存，使用free(*displayName)释放字符串，随后将*displayName置为NULL。
 * @return 返回执行结果 
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *           <li>{@link UNEXPECTED_ERROR} 8900050 - 意外错误，例如内存错误。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_GetCityDisplayName(const char *cityID, const char *locale, char **displayName);

/**
 * @brief 创建与指定时区城市对应的TimeZone对象。
 *
 * @param cityID [in] 表示时区城市ID。该值必须是系统支持的时区城市ID。
 * @param timeZone [out] 表示指向所创建TimeZone对象的指针。使用{@link OH_i18n_TimeZone_DestroyTimeZone}释放。
 * @return 返回执行结果 
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @release OH_i18n_TimeZone_DestroyTimeZone {timeZone}
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_CreateTimeZoneFromCity(const char *cityID, OH_i18n_TimeZone **timeZone);

/**
 * @brief 创建与指定位置对应的时区对象数组。
 *
 * @param longitude [in] 表示经度。取值范围为 [-180, 179.9)。正值表示东经，负值表示西经。
 * @param latitude [in] 表示纬度。取值范围为 [-90, 89.9)。正值表示北纬，负值表示南纬。
 * @param timeZoneArray [out] 表示指向所获取时区对象数组句柄的指针。
 *        无匹配时区时返回空数组（元素个数为0），不返回NULL。
 *        使用{@link OH_i18n_TimeZoneArray_Destroy}释放。
 * @return 返回执行结果
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @release OH_i18n_TimeZoneArray_Destroy {timeZoneArray}
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZoneArray_CreateTimeZoneArrayByLocation(double longitude, double latitude,
    OH_i18n_TimeZoneArray **timeZoneArray);

/**
 * @brief 设置当前应用的默认时区。
 *
 * @param zoneID [in] 表示要为应用设置的时区ID，例如**Asia/Shanghai**。
 * @return 返回执行结果 
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_SetAppDefaultTimeZoneById(const char* zoneID);

/**
 * @brief 获取应用所使用的默认时区对象。
 *
 * @param timeZone [out] 表示指向TimeZone对象的指针。该对象是由系统内部管理的只读引用；
 *        不得通过调用{@link OH_i18n_TimeZone_DestroyTimeZone}释放它，也不得free。
 *        如果已通过调用{@link OH_i18n_TimeZone_SetAppDefaultTimeZoneById}设置了默认时区，
 *        则返回所设置的时区对象；否则返回系统时区对象。
 * @return 返回执行结果 
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *           <li>{@link UNEXPECTED_ERROR} 8900050 - 意外错误，例如内存错误。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_GetAppDefaultTimeZone(OH_i18n_TimeZone **timeZone);

/**
 * @brief 获取指定TimeZone对象的时区转换规则。
 *
 * @param timeZone [in] 表示指向TimeZone对象的指针。
 * @param zoneRules [out] 表示指向所获取时区转换规则的指针。使用{@link OH_i18n_ZoneRules_DestroyZoneRules}释放。
 * @return 返回执行结果 
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @release OH_i18n_ZoneRules_DestroyZoneRules {zoneRules}
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_ZoneRules_CreateZoneRules(const OH_i18n_TimeZone *timeZone, OH_i18n_ZoneRules **zoneRules);

/**
 * @brief 销毁ZoneRules对象并释放内存。
 *
 * @param zoneRules [in] 表示要销毁的ZoneRules对象指针。
 * @return 返回执行结果 
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_ZoneRules_DestroyZoneRules(OH_i18n_ZoneRules *zoneRules);

/**
 * @brief 获取指定时区规则的下一个转换对象。
 *
 * @param zoneRules [in] 表示指向ZoneRules对象的指针。
 * @param date [in] 表示下一次转换的时间戳，单位毫秒（ms）。默认值为当前系统时间。
 * @param transition [out] 表示指向所获取ZoneOffsetTransition对象的指针。
 *        如果不存在转换，则该值为NULL。使用{@link OH_i18n_ZoneOffsetTransition_DestroyTransition}释放。
 * @return 返回执行结果 
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *           <li>{@link UNEXPECTED_ERROR} 8900050 - 意外错误，例如内存错误。</li>
 *         </ul>
 * @release OH_i18n_ZoneOffsetTransition_DestroyTransition {transition}
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_ZoneRules_CreateNextTransition(const OH_i18n_ZoneRules *zoneRules, double date,
    OH_i18n_ZoneOffsetTransition **transition);

/**
 * @brief 获取时区转换点的时间戳。
 *
 * @param transition [in] 表示指向ZoneOffsetTransition对象的指针。
 * @param milliseconds [out] 表示指向所获取转换点时间戳的指针，单位毫秒（ms）。
 * @return 返回执行结果 
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_ZoneOffsetTransition_GetMilliseconds(const OH_i18n_ZoneOffsetTransition* transition,
    double* milliseconds);

/**
 * @brief 销毁ZoneOffsetTransition对象并释放内存。
 *
 * @param transition [in] 表示要销毁的ZoneOffsetTransition对象指针，函数返回后该指针不再有效。
 * @return 返回执行结果 
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_ZoneOffsetTransition_DestroyTransition(OH_i18n_ZoneOffsetTransition *transition);

/**
 * @brief 获取时区转换前的偏移量。
 *
 * @param transition [in] 表示指向ZoneOffsetTransition对象的指针。
 * @param offsetBefore [out] 表示指向所获取转换前偏移量的指针，单位毫秒（ms）。
 * @return 返回执行结果 
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_ZoneOffsetTransition_GetOffsetBefore(const OH_i18n_ZoneOffsetTransition* transition,
    int32_t* offsetBefore);

/**
 * @brief 获取时区转换后的偏移量。
 *
 * @param transition [in] 表示指向ZoneOffsetTransition对象的指针。
 * @param offsetAfter [out] 表示指向所获取转换后偏移量的指针，单位毫秒（ms）。
 * @return 返回执行结果 
 *         <ul>
 *           <li>{@link SUCCESS} 0 - 成功。</li>
 *           <li>{@link ERROR_INVALID_PARAMETER} 8900001 - 参数校验失败。</li>
 *         </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_ZoneOffsetTransition_GetOffsetAfter(const OH_i18n_ZoneOffsetTransition* transition,
    int32_t* offsetAfter);

#ifdef __cplusplus
};
#endif
#endif // GLOBAL_I18N_TIMEZONE_H
/** @} */

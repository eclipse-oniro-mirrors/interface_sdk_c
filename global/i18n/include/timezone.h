/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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
 * @brief Provides internationalization APIs for application localization, and relies on libohi18n.z.so when used.
 * @since 22
 */

/**
 * @file timezone.h
 *
 * @brief Provides the capability of obtaining time zone information.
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
 * @brief Enumerates the types of rules for defining dates.
 *
 * @since 22
 */
typedef enum DateRuleType {
    /**
     * @brief Indicates that day of the month. For example, October 16 in 2025 is the 16th day of October.
     */
    DOM = 0,

    /**
     * @brief Indicates that weekday of the month. For example, October 16 in 2025 is the third Thursday of October.
     */
    DOW = 1,

    /**
     * @brief Indicates that first weekday after the specified day of the month.
     * For example, October 16 in 2025 is the first Thursday after the 13th, 14th, or 15th day of October.
     */
    DOW_GEQ_DOM = 2,
    
    /**
     * @brief Indicates that last weekday before the specified day of the month.
     * For example, October 16 in 2025 is the last Thursday before the 20th day of October.
     */
    DOW_LEQ_DOM = 3
} DateRuleType;

/**
 * @brief Enumerates the types of rules for defining time.
 *
 * @since 22
 */
typedef enum TimeRuleType {
    /**
     * @brief Indicates that local clock time (not subject to time zone offset).
     */
    WALL_TIME = 0,
    
    /**
     * @brief Indicates that local standard time (not subject to DST offset).
     */
    STANDARD_TIME = 1,

    /**
     * @brief Indicates that world standard time (UTC time).
     */
    UTC_TIME = 2,
} TimeRuleType;

/**
 * @brief Defines the date and time rules to specify a date and time.
 *
 * @since 22
 */
typedef struct DateTimeRule {
    /**
     * @brief Indicates the month. The month starts from **0**, indicating January.
     */
    int32_t month;

    /**
     * @brief Indicates the day of a month.
     */
    int32_t dayOfMonth;

    /**
     * @brief Indicates the day of a week.
     */
    int32_t dayOfWeek;
    
    /**
     * @brief Indicates the week in a month.
     */
    int32_t weekInMonth;

    /**
     * @brief Indicates the millisecond value from 00:00 on the current day to the current time.
     */
    int32_t millisInDay;

    /**
     * @brief Indicates the date rule type.
     */
    DateRuleType dateRuleType;

    /**
     * @brief Indicates the time rule type.
     */
    TimeRuleType timeRuleType;
} DateTimeRule;

/**
 * @brief Defines the initial rule of a timezone which has no clear start time.
 *
 * @since 22
 */
typedef struct InitialTimeZoneRule {
    /**
     * @brief Indicates the raw offset of the time zone, in milliseconds.
     */
    int32_t rawOffset;

    /**
     * @brief Indicates the daylight saving time offset, in milliseconds.
     */
    int32_t dstSavings;
} InitialTimeZoneRule;

/**
 * @brief Defines time zone rule defined by the start timestamp array.
 *
 * @since 22
 */
typedef struct TimeArrayTimeZoneRule {
    /**
     * @brief Indicates the name of the time zone rule.
     */
    char* name;

    /**
     * @brief Indicates the raw offset of the time zone, in milliseconds.
     */
    int32_t rawOffset;

    /**
     * @brief Indicates the daylight saving time offset, in milliseconds.
     */
    int32_t dstSavings;

    /**
     * @brief Indicates the array of start timestamps when the rule takes effect. The timestamp unit is milliseconds.
     * The caller is responsible for releasing the array.
     */
    double* startTimes;

    /**
     * @brief Indicates the size of the start timestamp array of the rule.
     */
    int32_t numStartTimes;

    /**
     * @brief Indicates the TimeRule of the rule to specify the time.
     */
    TimeRuleType timeRuleType;
} TimeArrayTimeZoneRule;

/**
 * @brief Indicates the maximum year when the rule takes effective in AnnualTimeZoneRule.
 *
 * @since 22
 */
#define MAX_YEAR_IN_ANNUAL_TIMEZONE_RULE 0x7fffffff

/**
 * @brief Defines the time zone rule that takes effect annually.
 *
 * @since 22
 */
typedef struct AnnualTimeZoneRule {
    /**
     * @brief Indicates the name of the time zone rule.
     */
    char* name;
    
    /**
     * @brief Indicates the start year when the rule takes effective.
     */
    int32_t startYear;

    /**
     * @brief Indicates the end year when the rule takes effective.
     */
    int32_t endYear;

    /**
     * @brief Indicates the raw offset of the time zone, in milliseconds.
     */
    int32_t rawOffset;

    /**
     * @brief Indicates the daylight saving time offset, in milliseconds.
     */
    int32_t dstSavings;

    /**
     * @brief Indicates the rule of time and date.
     */
    DateTimeRule dateTimeRule;
} AnnualTimeZoneRule;

/**
 * @brief A complete time zone rule includes the start time zone rule, time zone rule defined by the start timestamp
 * array, and time zone rule that takes effect every year. It can comprehensively describe both the historical and
 * future rules of a time zone.
 *
 * @since 22
 */
typedef struct TimeZoneRules {
    /**
     * @brief Indicates the InitialTimeZoneRule of a timezone.
     */
    InitialTimeZoneRule initial;

    /**
     * @brief Indicates the TimeArrayTimeZoneRules of a timezone. The caller is responsible for releasing the array.
     */
    TimeArrayTimeZoneRule* timeArrayRules;

    /**
     * @brief Indicates the AnnualTimeZoneRules of a timezone. The caller is responsible for releasing the array.
     */
    AnnualTimeZoneRule* annualRules;

    /**
     * @brief Indicates the size of the time zone rule array defined by the start timestamp array.
     */
    size_t numTimeArrayRules;

    /**
     * @brief Indicates the size of the time zone rule array that takes effect annually.
     */
    size_t numAnnualRules;
} TimeZoneRules;

/**
 * @brief Obtains the timezone rules by timezone ID.
 *
 * @param timeZoneID Indicates the timezone ID, such as **Asia/Shanghai**.
 * @param rules Indicates the TimeZoneRules{@link TimeZoneRules} of timezoneID.
 * @return {@link SUCCESS} 0 - Success.
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - Invalid parameter. Possible causes: Parameter verification failed.
 *         {@link UNEXPECTED_ERROR} 8900050 - Unexpected error, such as memory error.
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetTimeZoneRules(const char* timeZoneID, TimeZoneRules* rules);

/**
 * @brief Used to input the query information and receive the query result.
 *
 * @since 22
 */
typedef struct TimeZoneRuleQuery {
    /**
     * @brief Indicates the reference time for the query, in milliseconds. The value is Unix timestamp.
     */
    double base;

    /**
     * @brief Indicates the previous raw offset of the time zone, in milliseconds.
     */
    int32_t prevRawOffset;

    /**
     * @brief Indicates the previous daylight saving time offset, in milliseconds.
     */
    int32_t prevDSTSavings;

    /**
     * @brief Indicates whether the query result contains the base time. The value **true** indicates that the query
     * result contains the base time. The value **false** indicates the opposite.
     */
    bool inclusive;

    /**
     * @brief Indicates the query result, in milliseconds. The value is Unix timestamp.
     */
    double result;
} TimeZoneRuleQuery;

/**
 * @brief Obtains the time when the TimeArrayTimeZoneRule first took effect.
 *
 * @param rule Indicates the rule defined by TimeArrayTimeZoneRule{@link TimeArrayTimeZoneRule}.
 * @param query Indicates the query information and query result.
 * @return {@link SUCCESS} 0 - Success.
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - Invalid parameter. Possible causes:
 *     Parameter verification failed.
 *         {@link UNEXPECTED_ERROR} 8900050 - Unexpected error, such as memory error.
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetFirstStartFromTimeArrayTimeZoneRule(TimeArrayTimeZoneRule* rule, TimeZoneRuleQuery* query);

/**
 * @brief Obtains the time when the AnnualTimeZoneRule first took effect.
 *
 * @param rule Indicates the rule defined by AnnualTimeZoneRule{@link AnnualTimeZoneRule}.
 * @param query Indicates the query information and query result.
 * @return {@link SUCCESS} 0 - Success.
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - Invalid parameter. Possible causes:
 *     Parameter verification failed.
 *         {@link UNEXPECTED_ERROR} 8900050 - Unexpected error, such as memory error.
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetFirstStartFromAnnualTimeZoneRule(AnnualTimeZoneRule* rule, TimeZoneRuleQuery* query);

/**
 * @brief Obtains the time when the TimeArrayTimeZoneRule final took effect.
 *
 * @param rule Indicates the rule defined by TimeArrayTimeZoneRule{@link TimeArrayTimeZoneRule}.
 * @param query Indicates the query information and query result.
 * @return {@link SUCCESS} 0 - Success.
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - Invalid parameter. Possible causes:
 *     Parameter verification failed.
 *         {@link UNEXPECTED_ERROR} 8900050 - Unexpected error, such as memory error.
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetFinalStartFromTimeArrayTimeZoneRule(TimeArrayTimeZoneRule* rule, TimeZoneRuleQuery* query);

/**
 * @brief Obtains the time when the AnnualTimeZoneRule final took effect.
 *
 * @param rule Indicates the rule defined by AnnualTimeZoneRule{@link AnnualTimeZoneRule}.
 * @param query Indicates the query information and query result.
 * @return {@link SUCCESS} 0 - Success.
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - Invalid parameter. Possible causes:
 *     Parameter verification failed.
 *         {@link UNEXPECTED_ERROR} 8900050 - Unexpected error, such as memory error.
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetFinalStartFromAnnualTimeZoneRule(AnnualTimeZoneRule* rule, TimeZoneRuleQuery* query);

/**
 * @brief Obtains the time when the TimeArrayTimeZoneRule next took effect.
 *
 * @param rule Indicates the rule defined by TimeArrayTimeZoneRule{@link TimeArrayTimeZoneRule}.
 * @param query Indicates the query information and query result.
 * @return {@link SUCCESS} 0 - Success.
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - Invalid parameter. Possible causes:
 *     Parameter verification failed.
 *         {@link UNEXPECTED_ERROR} 8900050 - Unexpected error, such as memory error.
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetNextStartFromTimeArrayTimeZoneRule(TimeArrayTimeZoneRule* rule, TimeZoneRuleQuery* query);

/**
 * @brief Obtains the time when the AnnualTimeZoneRule next took effect.
 *
 * @param rule Indicates the rule defined by AnnualTimeZoneRule{@link AnnualTimeZoneRule}.
 * @param query Indicates the query information and query result.
 * @return {@link SUCCESS} 0 - Success.
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - Invalid parameter. Possible causes:
 *     Parameter verification failed.
 *         {@link UNEXPECTED_ERROR} 8900050 - Unexpected error, such as memory error.
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetNextStartFromAnnualTimeZoneRule(AnnualTimeZoneRule* rule, TimeZoneRuleQuery* query);

/**
 * @brief Obtains the time when the TimeArrayTimeZoneRule previous took effect.
 *
 * @param rule Indicates the rule defined by TimeArrayTimeZoneRule{@link TimeArrayTimeZoneRule}.
 * @param query Indicates the query information and query result.
 * @return {@link SUCCESS} 0 - Success.
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - Invalid parameter. Possible causes:
 *     Parameter verification failed.
 *         {@link UNEXPECTED_ERROR} 8900050 - Unexpected error, such as memory error.
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetPrevStartFromTimeArrayTimeZoneRule(TimeArrayTimeZoneRule* rule, TimeZoneRuleQuery* query);

/**
 * @brief Obtains the time when the AnnualTimeZoneRule previous took effect.
 *
 * @param rule Indicates the rule defined by AnnualTimeZoneRule{@link AnnualTimeZoneRule}.
 * @param query Indicates the query information and query result.
 * @return {@link SUCCESS} 0 - Success.
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - Invalid parameter. Possible causes:
 *     Parameter verification failed.
 *         {@link UNEXPECTED_ERROR} 8900050 - Unexpected error, such as memory error.
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetPrevStartFromAnnualTimeZoneRule(AnnualTimeZoneRule* rule, TimeZoneRuleQuery* query);

/**
 * @brief Obtain the effective start time of a specific rule in the TimeArrayTimeZoneRule.
 *
 * @param rule Indicates the rule defined by TimeArrayTimeZoneRule{@link TimeArrayTimeZoneRule}.
 * @param index Index of the start time. Value range: [0, rule.numStartTimes - 1].
 * @param result Time when the rule takes effect, in milliseconds. The value is Unix timestamp.
 * @return {@link SUCCESS} 0 - Success.
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - Invalid parameter. Possible causes:
 *     Parameter verification failed.
 *         {@link UNEXPECTED_ERROR} 8900050 - Unexpected error, such as memory error.
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetStartTimeAt(TimeArrayTimeZoneRule* rule, int32_t index, double* result);

/**
 * @brief Obtain the effective start time of a specific rule for target year in the AnnualTimeZoneRule.
 *
 * @param rule Indicates the rule defined by AnnualTimeZoneRule{@link AnnualTimeZoneRule}.
 * @param year Indicates the year used to get the rule defined by AnnualTimeZoneRule.
 * @param query Indicates the query information and result.
 * @return {@link SUCCESS} 0 - Success.
 *         {@link ERROR_INVALID_PARAMETER} 8900001 - Invalid parameter. Possible causes:
 *     Parameter verification failed.
 *         {@link UNEXPECTED_ERROR} 8900050 - Unexpected error, such as memory error.
 * @since 22
 */
I18n_ErrorCode OH_i18n_GetStartInYear(AnnualTimeZoneRule* rule, int32_t year, TimeZoneRuleQuery* query);

/**
 * @brief Indicates a time zone object, which provides time zone-related capabilities, including time zone name
 * translation, offset obtaining, and transition rule obtaining.
 *
 * @since 26.1.0
 */
typedef struct OH_i18n_TimeZone OH_i18n_TimeZone;

/**
 * @brief Indicates the array of time zone objects, which provides the capability of querying the number of elements,
 * accessing elements, and destroying elements. Arrays and the TimeZone objects in them are managed by the system in a
 * unified manner. The caller does not need to release them one by one.
 *
 * @since 26.1.0
 */
typedef struct OH_i18n_TimeZoneArray OH_i18n_TimeZoneArray;

/**
 * @brief Indicates a time zone rule object, which provides the capability of querying time zone change rules.
 *
 * @since 26.1.0
 */
typedef struct OH_i18n_ZoneRules OH_i18n_ZoneRules;

/**
 * @brief Indicates the time zone offset conversion object, which provides the capability of parsing time zone change
 * rules.
 *
 * @since 26.1.0
 */
typedef struct OH_i18n_ZoneOffsetTransition OH_i18n_ZoneOffsetTransition;

/**
 * @brief Indicates a character string array, which provides the capability of querying the number of elements,
 * accessing elements, and destroying elements. Arrays and their character strings are managed by the system in a
 * unified manner. The caller does not need to release them one by one.
 *
 * @since 26.1.0
 */
typedef struct OH_i18n_StringArray OH_i18n_StringArray;

/**
 * @brief Gets the number of elements in a string array.
 *
 * @param array [in] Pointer to the string array handle.
 * @param count [out] indicates the pointer to the number of elements.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_StringArray_GetCount(const OH_i18n_StringArray *array, int32_t *count);

/**
 * @brief Gets the element in a string array with the specified index.
 *
 * @param array [in] Pointer to the string array handle.
 * @param index [in] indicates the element index. Value range: [0, count - 1].
 * @param value [out] indicates a pointer to a character string. The string is held by an array handle and is a
 *     read-only reference; The caller cannot be free. The life cycle of the caller is the same as that of the array.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_StringArray_Get(const OH_i18n_StringArray *array, int32_t index, const char **value);

/**
 * @brief Destroys the string array handle and frees the array and all the strings in it.
 *
 * @param array [in] indicates the handle of the string array to be destroyed. The handle is no longer valid after
 *     the function returns.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_StringArray_Destroy(OH_i18n_StringArray *array);

/**
 * @brief Obtains the number of elements in the time zone object array.
 *
 * @param timeZoneArray [in] Pointer to the handle of the time zone object array.
 * @param count [out] indicates the pointer to the number of elements.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZoneArray_GetCount(const OH_i18n_TimeZoneArray *timeZoneArray, int32_t *count);

/**
 * @brief Gets the element of the specified index in an array of time zone objects.
 *
 * @param timeZoneArray [in] Pointer to the handle of the time zone object array.
 * @param index [in] indicates the element index. Value range: [0, count - 1].
 * @param timeZone [out] indicates the pointer to the TimeZone object. This object is held by an array handle and is
 *     a read-only reference; The caller must not call {@link OH_i18n_TimeZone_DestroyTimeZone} free, which has the same
 *     life cycle as array.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZoneArray_Get(const OH_i18n_TimeZoneArray *timeZoneArray, int32_t index,
    const OH_i18n_TimeZone **timeZone);

/**
 * @brief Destroys the time zone object array handle and releases the array and all TimeZone objects in the array.
 *
 * @param timeZoneArray [in] indicates the array handle of the time zone object to be destroyed. The handle is no
 *     longer valid after the function returns.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZoneArray_Destroy(OH_i18n_TimeZoneArray *timeZoneArray);

/**
 * @brief Creates the TimeZone object corresponding to the specified time zone ID.
 *
 * @param zoneID [in] indicates the time zone ID, for example, **Asia/Shanghai**. The value cannot be NULL. If the
 *     value is an empty string, the system time zone is used.
 * @param timeZone [out] indicates the pointer to the created TimeZone object. Use
 *     {@link OH_i18n_TimeZone_DestroyTimeZone} to release.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @release OH_i18n_TimeZone_DestroyTimeZone {timeZone}
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_CreateTimeZoneFromID(const char *zoneID, OH_i18n_TimeZone **timeZone);

/**
 * @brief Destroys the TimeZone object and frees up memory.
 *
 * @param timeZone [in] Pointer to the TimeZone object to be destroyed. After the function is returned, the pointer
 *     is no longer valid.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_DestroyTimeZone(OH_i18n_TimeZone *timeZone);

/**
 * @brief Obtains the ID of a specified TimeZone object.
 *
 * @param timeZone [in] Pointer to the TimeZone object.
 * @param zoneID [out] indicates the pointer to the obtained time zone ID. Memory is allocated by malloc(), free(
 *     *zoneID) is used to free the string, and *zoneID is set to NULL.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     <li>{@link UNEXPECTED_ERROR} 8900050 - Unexpected error, such as a memory error. </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_GetID(const OH_i18n_TimeZone *timeZone, char **zoneID);

/**
 * @brief Gets the display name of a specified TimeZone object in a specified language.
 *
 * @param timeZone [in] Pointer to the TimeZone object.
 * @param locale [in] indicates the system locale, which consists of the language, text, and country/region. If the
 *     value is blank, the current system locale is used.
 * @param isDST [in] indicates whether to display the DST information. **true** indicates that the information is
 *     displayed, and **false** indicates that the information is not displayed. The default value is false.
 * @param displayName [out] indicates a pointer to the obtained display name. Memory is allocated by malloc(), free(
 *     *displayName) is used to free the string, and *displayName is set to NULL.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     <li>{@link UNEXPECTED_ERROR} 8900050 - Unexpected error, such as a memory error. </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_GetDisplayName(const OH_i18n_TimeZone *timeZone, const char *locale, bool isDST,
    char **displayName);

/**
 * @brief Gets the original offset of the specified TimeZone object.
 *
 * @param timeZone [in] Pointer to the TimeZone object.
 * @param rawOffset [out] indicates the pointer to the original offset of the obtained time zone, in milliseconds.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_GetRawOffset(const OH_i18n_TimeZone *timeZone, int32_t *rawOffset);

/**
 * @brief Obtains the offset of a specified TimeZone object at a specified time.
 *
 * @param timeZone [in] Pointer to the TimeZone object.
 * @param date [in] indicates the specified time, in milliseconds. The default value is the current system time.
 * @param offset [out] indicates the pointer to the obtained time zone offset, in milliseconds. If the DST is used,
 *     the offset is the original offset plus the DST offset.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_GetOffset(const OH_i18n_TimeZone *timeZone, double date, int32_t *offset);

/**
 * @brief Obtains the list of time zone IDs supported by the system.
 *
 * @param zoneIDArray [out] indicates the pointer to the handle of the obtained string array. Use
 *     {@link OH_i18n_StringArray_Destroy} to release.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @release OH_i18n_StringArray_Destroy {zoneIDArray}
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_GetAvailableIDs(OH_i18n_StringArray **zoneIDArray);

/**
 * @brief This interface is used to obtain the list of time zone city IDs supported by the system.
 *
 * @param cityIDArray [out] indicates the pointer to the handle of the obtained string array. Use
 *     {@link OH_i18n_StringArray_Destroy} to release.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @release OH_i18n_StringArray_Destroy {cityIDArray}
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_GetAvailableZoneCityIDs(OH_i18n_StringArray **cityIDArray);

/**
 * @brief Obtains the display name of a city in a specified time zone in a specified language.
 *
 * @param cityID [in] indicates the city ID of the time zone.
 * @param locale [in] indicates the system locale, which consists of the language, text, and country/region.
 * @param displayName [out] indicates the pointer to the display name of the obtained city. Memory is allocated by
 *     malloc(), free(*displayName) is used to free the string, and *displayName is set to NULL.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     <li>{@link UNEXPECTED_ERROR} 8900050 - Unexpected error, such as a memory error. </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_GetCityDisplayName(const char *cityID, const char *locale, char **displayName);

/**
 * @brief Create a TimeZone object corresponding to the city in the specified time zone.
 *
 * @param cityID [in] indicates the city ID of the time zone. The value must be the city ID of the time zone
 *     supported by the system.
 * @param timeZone [out] indicates the pointer to the created TimeZone object. Use
 *     {@link OH_i18n_TimeZone_DestroyTimeZone} to release.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @release OH_i18n_TimeZone_DestroyTimeZone {timeZone}
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_CreateTimeZoneFromCity(const char *cityID, OH_i18n_TimeZone **timeZone);

/**
 * @brief Creates an array of time zone objects corresponding to the specified location.
 *
 * @param longitude [in] indicates the longitude. The value range is[-180, 179.9). A positive value indicates east
 *     longitude and a negative value indicates west longitude.
 * @param latitude [in] indicates the latitude. The value range is[-90, 89.9). Positive values indicate north
 *     latitude and negative values indicate south latitude.
 * @param timeZoneArray [out] indicates the pointer to the array handle of the obtained time zone object. If no time
 *     zone is matched, an empty array is returned(the number of elements is 0). NULL is not returned. Use
 *     {@link OH_i18n_TimeZoneArray_Destroy} to release.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @release OH_i18n_TimeZoneArray_Destroy {timeZoneArray}
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZoneArray_CreateTimeZoneArrayByLocation(double longitude, double latitude,
    OH_i18n_TimeZoneArray **timeZoneArray);

/**
 * @brief Sets the default time zone for the current application.
 *
 * @param zoneID [in] indicates the time zone ID to be set for the application, for example, **Asia/Shanghai**.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_SetAppDefaultTimeZoneById(const char* zoneID);

/**
 * @brief Obtains the default time zone object used by the application.
 *
 * @param timeZone [out] indicates the pointer to the TimeZone object. The object is a read-only reference managed
 *     by the system internally. It must not be freed by calling {@link OH_i18n_TimeZone_DestroyTimeZone}, nor free. If
 *     the default time zone has been set by calling {@link OH_i18n_TimeZone_SetAppDefaultTimeZoneById}, the set time
 *     zone object is returned. Otherwise, the system time zone object is returned.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     <li>{@link UNEXPECTED_ERROR} 8900050 - Unexpected error, such as a memory error. </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_TimeZone_GetAppDefaultTimeZone(OH_i18n_TimeZone **timeZone);

/**
 * @brief Obtains the time zone conversion rule of a specified TimeZone object.
 *
 * @param timeZone [in] Pointer to the TimeZone object.
 * @param zoneRules [out] indicates the pointer to the obtained time zone conversion rule. Use
 *     {@link OH_i18n_ZoneRules_DestroyZoneRules} to release.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @release OH_i18n_ZoneRules_DestroyZoneRules {zoneRules}
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_ZoneRules_CreateZoneRules(const OH_i18n_TimeZone *timeZone, OH_i18n_ZoneRules **zoneRules);

/**
 * @brief Destroys the ZoneRules object and frees up memory.
 *
 * @param zoneRules [in] Pointer to the ZoneRules object to be destroyed.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_ZoneRules_DestroyZoneRules(OH_i18n_ZoneRules *zoneRules);

/**
 * @brief Gets the next transformation object of the specified time zone rule.
 *
 * @param zoneRules [in] Pointer to the ZoneRules object.
 * @param date [in] indicates the timestamp of the next conversion, in milliseconds. The default value is the
 *     current system time.
 * @param transition [out] indicates the pointer to the obtained ZoneOffsetTransition object. If no conversion
 *     exists, the value is NULL. Use {@link OH_i18n_ZoneOffsetTransition_DestroyTransition} to release.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     <li>{@link UNEXPECTED_ERROR} 8900050 - Unexpected error, such as a memory error. </li>
 *     </ul>
 * @release OH_i18n_ZoneOffsetTransition_DestroyTransition {transition}
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_ZoneRules_CreateNextTransition(const OH_i18n_ZoneRules *zoneRules, double date,
    OH_i18n_ZoneOffsetTransition **transition);

/**
 * @brief Obtains the timestamp of the time zone conversion point.
 *
 * @param transition [in] Pointer to the ZoneOffsetTransition object.
 * @param milliseconds [out] indicates the pointer to the timestamp of the obtained conversion point, in milliseconds.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_ZoneOffsetTransition_GetMilliseconds(const OH_i18n_ZoneOffsetTransition* transition,
    double* milliseconds);

/**
 * @brief Destroys the ZoneOffsetTransition object and releases memory.
 *
 * @param transition [in] Pointer to the ZoneOffsetTransition object to be destroyed. After the function is
 *     returned, the pointer is no longer valid.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_ZoneOffsetTransition_DestroyTransition(OH_i18n_ZoneOffsetTransition *transition);

/**
 * @brief Obtains the offset before time zone conversion.
 *
 * @param transition [in] Pointer to the ZoneOffsetTransition object.
 * @param offsetBefore [out] indicates the pointer to the obtained offset before conversion, in milliseconds.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_ZoneOffsetTransition_GetOffsetBefore(const OH_i18n_ZoneOffsetTransition* transition,
    int32_t* offsetBefore);

/**
 * @brief Obtains the offset after time zone conversion.
 *
 * @param transition [in] Pointer to the ZoneOffsetTransition object.
 * @param offsetAfter [out] indicates the pointer to the obtained converted offset, in milliseconds.
 * @return Return the execution result.
 *     <ul>
 *     <li>{@link SUCCESS} 0 - Success. </li>
 *     <li>{@link ERROR_INVALID_PARAMETER} 8900001 - Parameter verification failed.
 *     </li>
 *     </ul>
 * @since 26.1.0
 */
I18n_ErrorCode OH_i18n_ZoneOffsetTransition_GetOffsetAfter(const OH_i18n_ZoneOffsetTransition* transition,
    int32_t* offsetAfter);

#ifdef __cplusplus
};
#endif
#endif // GLOBAL_I18N_TIMEZONE_H
/** @} */

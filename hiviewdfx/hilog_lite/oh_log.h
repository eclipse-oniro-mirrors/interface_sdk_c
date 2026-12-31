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
 * @file oh_log.h
 * @brief Declares HiLog APIs for application logging.
 * @library libohlog_lite.so
 * @kit PerformanceAnalysisKit
 * @syscap SystemCapability.HiviewDFX.HiLog.Lite
 * @since 26.1.0
 */

#ifndef OH_LOG_H
#define OH_LOG_H

#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>

#ifndef LOG_DOMAIN
#define LOG_DOMAIN 0
#endif
#ifndef LOG_TAG
#define LOG_TAG NULL
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Log levels. A bare name such as OH_LOG_INFO denotes the level.
 * Use OH_LOG_INFO(type, ...) to write a message at that level.
 *
 * @since 26.1.0
 */
typedef enum {
    OH_LOG_DEBUG = 3,
    OH_LOG_INFO = 4,
    OH_LOG_WARN = 5,
    OH_LOG_ERROR = 6,
    OH_LOG_FATAL = 7,
} OH_LogLevel;

/**
 * @brief Log type for app-level logging.
 *
 * @since 26.1.0
 */
typedef enum {
    OH_LOG_APP = 0
} OH_LogType;

/**
 * @brief Sets the minimum log level for output.
 *
 * The process-wide minimum for Lite C API calls defaults to OH_LOG_DEBUG.
 * Invalid levels are ignored.
 *
 * @param level The minimum log level.
 * @syscap SystemCapability.HiviewDFX.HiLog.Lite
 * @since 26.1.0
 */
void OH_LOG_SetMinLogLevel(OH_LogLevel level);

/**
 * @brief Prints a formatted log message.
 *
 * The Lite log macros forward the format string and arguments and discard the return value.
 * The call is accepted only when type is OH_LOG_APP, tag and fmt are non-NULL, and level is
 * in the range [OH_LOG_DEBUG, OH_LOG_FATAL]. If the accepted level is lower than the
 * threshold set by OH_LOG_SetMinLogLevel, the message is filtered without output.
 *
 * @param type The log type (OH_LOG_APP).
 * @param level The log level (OH_LOG_DEBUG through OH_LOG_FATAL).
 * @param domain The log domain.
 * @param tag The log tag; must not be NULL.
 * @param fmt The format string; must not be NULL.
 * @param ... The format arguments.
 * @return Returns the backend write result (a positive byte count) when the log is written,
 *     returns 0 when the message is filtered by the current minimum level,
 *     returns -1 when type/tag/fmt/level is invalid, and passes through other
 *     non-positive HiLog backend results when writing fails.
 * @syscap SystemCapability.HiviewDFX.HiLog.Lite
 * @since 26.1.0
 */
int OH_LOG_Print(OH_LogType type, OH_LogLevel level, unsigned int domain,
    const char *tag, const char *fmt, ...);

/**
 * @brief App-level debug log macro (with type parameter).
 *
 * @param type The log type (typically OH_LOG_APP).
 * @param ... The format string followed by optional format arguments.
 * @since 26.1.0
 */
#define OH_LOG_DEBUG(type, ...) \
    ((void)OH_LOG_Print((type), OH_LOG_DEBUG, LOG_DOMAIN, LOG_TAG, __VA_ARGS__))

/**
 * @brief App-level info log macro (with type parameter).
 *
 * @param type The log type.
 * @param ... The format string followed by optional format arguments.
 * @since 26.1.0
 */
#define OH_LOG_INFO(type, ...) \
    ((void)OH_LOG_Print((type), OH_LOG_INFO, LOG_DOMAIN, LOG_TAG, __VA_ARGS__))

/**
 * @brief App-level warning log macro (with type parameter).
 *
 * @param type The log type.
 * @param ... The format string followed by optional format arguments.
 * @since 26.1.0
 */
#define OH_LOG_WARN(type, ...) \
    ((void)OH_LOG_Print((type), OH_LOG_WARN, LOG_DOMAIN, LOG_TAG, __VA_ARGS__))

/**
 * @brief App-level error log macro (with type parameter).
 *
 * @param type The log type.
 * @param ... The format string followed by optional format arguments.
 * @since 26.1.0
 */
#define OH_LOG_ERROR(type, ...) \
    ((void)OH_LOG_Print((type), OH_LOG_ERROR, LOG_DOMAIN, LOG_TAG, __VA_ARGS__))

/**
 * @brief App-level fatal log macro (with type parameter).
 *
 * @param type The log type.
 * @param ... The format string followed by optional format arguments.
 * @since 26.1.0
 */
#define OH_LOG_FATAL(type, ...) \
    ((void)OH_LOG_Print((type), OH_LOG_FATAL, LOG_DOMAIN, LOG_TAG, __VA_ARGS__))

#ifdef __cplusplus
}
#endif

#endif /* OH_LOG_H */

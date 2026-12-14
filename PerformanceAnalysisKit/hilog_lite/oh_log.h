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
 * @syscap SystemCapability.HiviewDFX.HiLog.Lite
 * @since 26.1.0
 */

#ifndef OH_LOG_H
#define OH_LOG_H

#include <stdint.h>
#include <stddef.h>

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
 * @brief Log levels.
 *
 * @since 26.1.0
 */
typedef enum {
    OH_LOG_LEVEL_DEBUG = 3,
    OH_LOG_LEVEL_INFO = 4,
    OH_LOG_LEVEL_WARN = 5,
    OH_LOG_LEVEL_ERROR = 6,
    OH_LOG_LEVEL_FATAL = 7,
} OH_LOG_Level;

/**
 * @brief Log type for app-level logging.
 *
 * @since 26.1.0
 */
#define OH_LOG_TYPE_APP 0

/**
 * @brief Sets the minimum log level for output.
 *
 * Logs below this level will not be output.
 *
 * @param level The minimum log level.
 * Invalid levels leave the current minimum unchanged.
 * @syscap SystemCapability.HiviewDFX.HiLog.Lite
 * @systemapi
 * @since 26.1.0
 */
void OH_LOG_SetMinLogLevel(OH_LOG_Level level);

/**
 * @brief Prints a formatted log message.
 *
 * The Lite log macros forward their arguments to this function.
 *
 * @param type The log type, OH_LOG_TYPE_APP.
 * @param level The log level.
 * @param domain The log domain.
 * @param tag The log tag.
 * @param fmt The format string.
 * @param ... The format arguments.
 * @return Number of bytes written, 0 for filtered logs or when the backend skips the write,
 * or a negative value on error.
 * @syscap SystemCapability.HiviewDFX.HiLog.Lite
 * @since 26.1.0
 */
int32_t OH_LOG_Print(int32_t type, OH_LOG_Level level, uint32_t domain,
    const char *tag, const char *fmt, ...);

/**
 * @brief App-level debug log macro (with type parameter).
 *
 * @param type The log type (typically OH_LOG_TYPE_APP).
 * @param fmt The format string.
 * @param ... The format arguments.
 * @since 26.1.0
 */
#define OH_LOG_DEBUG(type, fmt, ...) \
    OH_LOG_Print((type), OH_LOG_LEVEL_DEBUG, LOG_DOMAIN, LOG_TAG, (fmt), ##__VA_ARGS__)

/**
 * @brief App-level info log macro (with type parameter).
 *
 * @param type The log type.
 * @param fmt The format string.
 * @param ... The format arguments.
 * @since 26.1.0
 */
#define OH_LOG_INFO(type, fmt, ...) \
    OH_LOG_Print((type), OH_LOG_LEVEL_INFO, LOG_DOMAIN, LOG_TAG, (fmt), ##__VA_ARGS__)

/**
 * @brief App-level warning log macro (with type parameter).
 *
 * @param type The log type.
 * @param fmt The format string.
 * @param ... The format arguments.
 * @since 26.1.0
 */
#define OH_LOG_WARN(type, fmt, ...) \
    OH_LOG_Print((type), OH_LOG_LEVEL_WARN, LOG_DOMAIN, LOG_TAG, (fmt), ##__VA_ARGS__)

/**
 * @brief App-level error log macro (with type parameter).
 *
 * @param type The log type.
 * @param fmt The format string.
 * @param ... The format arguments.
 * @since 26.1.0
 */
#define OH_LOG_ERROR(type, fmt, ...) \
    OH_LOG_Print((type), OH_LOG_LEVEL_ERROR, LOG_DOMAIN, LOG_TAG, (fmt), ##__VA_ARGS__)

/**
 * @brief App-level fatal log macro (with type parameter).
 *
 * @param type The log type.
 * @param fmt The format string.
 * @param ... The format arguments.
 * @since 26.1.0
 */
#define OH_LOG_FATAL(type, fmt, ...) \
    OH_LOG_Print((type), OH_LOG_LEVEL_FATAL, LOG_DOMAIN, LOG_TAG, (fmt), ##__VA_ARGS__)

#ifdef __cplusplus
}
#endif

#endif /* OH_LOG_H */

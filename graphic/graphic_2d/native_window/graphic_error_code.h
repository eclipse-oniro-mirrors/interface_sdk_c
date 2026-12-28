/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
 * @addtogroup NativeWindow
 * @{
 *
 * @brief Define error codes.
 * @since 12
 */

/**
 * @file graphic_error_code.h 
 *
 * @brief Define error codes.
 *
 * @kit ArkGraphics2D
 * @library libnative_window.so
 * @syscap SystemCapability.Graphic.Graphic2D.NativeWindow
 * @since 12
 */

#ifndef INCLUDE_GRAPHIC_ERROR_CODE_H
#define INCLUDE_GRAPHIC_ERROR_CODE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Interface error code description (for query only).
 * @since 12
 */
typedef enum OHNativeErrorCode {
    /** @brief Succeeded.*/
    NATIVE_ERROR_OK = 0,
    /**
     * @brief Memory operation error.
     * @since 15
     */
    NATIVE_ERROR_MEM_OPERATION_ERROR = 30001000,
    /**
     * @brief The input parameter is invalid.
     */
    NATIVE_ERROR_INVALID_ARGUMENTS = 40001000,
    /** @brief You are not authorized to perform this operation.*/
    NATIVE_ERROR_NO_PERMISSION = 40301000,
    /** @brief No available buffer is available.*/
    NATIVE_ERROR_NO_BUFFER = 40601000,
    /**
     * @brief 
Invalid operation.
     * @since 26.0.0
     */
    NATIVE_ERROR_INVALID_OPERATION = 41201000,
    /** @brief The consumer does not exist.*/
    NATIVE_ERROR_NO_CONSUMER = 41202000,
    /** @brief Not initialized.*/
    NATIVE_ERROR_NOT_INIT = 41203000,
    /** @brief The consumer has been connected.*/
    NATIVE_ERROR_CONSUMER_CONNECTED = 41206000,
    /** @brief The buffer status does not meet the expectation.*/
    NATIVE_ERROR_BUFFER_STATE_INVALID = 41207000,
    /** @brief The buffer is already in the cache queue.*/
    NATIVE_ERROR_BUFFER_IN_CACHE = 41208000,
    /** @brief The queue is full.*/
    NATIVE_ERROR_BUFFER_QUEUE_FULL = 41209000,
    /** @brief The buffer is not in the cache queue.*/
    NATIVE_ERROR_BUFFER_NOT_IN_CACHE = 41210000,
    /** @brief The consumer has been disconnected.*/
    NATIVE_ERROR_CONSUMER_DISCONNECTED = 41211000,
    /** @brief The listener callback function is not registered on the consumer.*/
    NATIVE_ERROR_CONSUMER_NO_LISTENER_REGISTERED = 41212000,
    /** @brief The current device or platform does not support this function.*/
    NATIVE_ERROR_UNSUPPORTED = 50102000,
    /**
     * @brief The underlying API fails to be invoked.
     * @since 26.1.0
     */
    NATIVE_ERROR_API_FAILED = 50001000,
    /** @brief Unknown error. Please check the log.*/
    NATIVE_ERROR_UNKNOWN = 50002000,
    /** @brief Failed to invoke the HDI interface.*/
    NATIVE_ERROR_HDI_ERROR = 50007000,
    /** @brief Cross-process communication failed.*/
    NATIVE_ERROR_BINDER_ERROR = 50401000,
    /** @brief The EGL environment is abnormal.*/
    NATIVE_ERROR_EGL_STATE_UNKNOWN = 60001000,
    /** @brief Failed to invoke the EGL interface.*/
    NATIVE_ERROR_EGL_API_FAILED = 60002000
} OHNativeErrorCode;

#ifdef __cplusplus
}
#endif

/** @} */
#endif // INCLUDE_GRAPHIC_ERROR_CODE_H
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
 * @file oh_errno.h
 * @brief Defines unified error codes for OpenHarmony C APIs.
 * @syscap SystemCapability.Kernel.Core.Lite
 * @include <Kernel/runtime_lite/oh_errno.h>
 * @library NA
 * @kit KernelEnhanceKit
 * @since 26.0.1
 */

#ifndef OH_ERRNO_H
#define OH_ERRNO_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Operation succeeded.
 * @since 26.0.1
 */
#define OH_ERR_OK              0
/**
 * @brief Invalid parameter.
 * @since 26.0.1
 */
#define OH_ERR_INVALID_PARAM   401
/**
 * @brief Operation is not supported.
 * @since 26.0.1
 */
#define OH_ERR_NOT_SUPPORTED   801
/**
 * @brief Out of memory.
 * @since 26.0.1
 */
#define OH_ERR_NO_MEMORY       802
/**
 * @brief Permission denied.
 * @since 26.0.1
 */
#define OH_ERR_PERMISSION_DENIED 403
/**
 * @brief Not initialized.
 * @since 26.0.1
 */
#define OH_ERR_INIT            1001
/**
 * @brief Unknown error.
 * @since 26.0.1
 */
#define OH_ERR_UNKNOWN         9999

#ifdef __cplusplus
}
#endif

#endif /* OH_ERRNO_H */

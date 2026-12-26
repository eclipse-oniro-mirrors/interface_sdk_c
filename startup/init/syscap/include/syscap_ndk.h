/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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
 * @addtogroup SyscapNdk
 * @{
 *
 * @brief Provides APIs for querying system capabilities.
 *
 * @since 8
 */

/**
 * @file syscap_ndk.h
 * @brief Provides the API for querying whether a single system capability (SystemCapability) is supported.
 * You can query at runtime whether a device supports a specific system capability to implement differentiated
 * feature adaptation.
 * Typical use cases include adapting features to different device models, controlling feature degradation
 * switches, and branching conditional features. This API is lightweight and efficient, helping you avoid crashes
 * caused by calling APIs that the device does not support, and improving app compatibility and stability across
 * different devices.
 * @include <syscap_ndk.h>
 * @library NA
 * @kit BasicServicesKit
 * @syscap SystemCapability.Startup.SystemInfo
 * @since 8
 */

#ifndef SYSCAP_NDK_H
#define SYSCAP_NDK_H

#include <stdbool.h>

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

/**
 * @brief Returns whether the specified system capability is supported. The value **true** indicates that it is
 * supported, and **false** indicates that it is not. The **cap** parameter specifies the system capability name
 * in the format of "SystemCapability.xxx.xxx".
 * <br>A system capability (SystemCapability, or SysCap for short) refers to each relatively independent feature
 * in the operating system. Different devices have different system capability sets, and each system capability
 * corresponds to one or more APIs. You can determine whether an API can be used based on the system capability.
 * @param cap Pointer to the SysCap to check.
 * @return Checks whether a SysCap is supported.
 *     <br>A system capability (SystemCapability, or SysCap for short) refers to each relatively independent
 *     feature in the operating system. Different devices have different system capability sets, and each system
 *     capability corresponds to one or more APIs. You can determine whether an API can be used by checking
 *     SysCap support.
 * @since 8
 */
bool canIUse(const char *cap);

#ifdef __cplusplus
#if __cplusplus
}
#endif // #if __cplusplus
#endif // #ifdef __cplusplus
#endif //SYSCAP_NDK_H
/** @} */

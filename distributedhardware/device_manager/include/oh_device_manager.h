/*
 * Copyright (c) 2025-2026 Huawei Device Co., Ltd.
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
 * @addtogroup DeviceManager
 * @{
 *
 * @brief Distributed device management module, used to obtain basic information about trusted
 * devices and local devices.
 * Trusted devices refer to devices that have established trust relationships through device
 * authentication. Basic information includes device name, device type, device identifier, device
 * status, etc.
 * This module provides functions such as device discovery, device binding, device information
 * query, and device status monitoring. It is applicable to scenarios such as distributed
 * cross-device collaboration and device interconnection, enabling service collaboration and
 * data sharing.
 *
 * Developers can use the APIs provided by this module to obtain device information and complete
 * development tasks related to distributed device management. For module design logic and usage
 * instructions, see the Distributed Device Management Development Guide.
 * @since 20
 */
/**
 * @file oh_device_manager.h
 *
 * @brief Provides APIs to obtain information about trusted devices and local devices.
 *
 * @syscap SystemCapability.DistributedHardware.DeviceManager
 * @include <distributedhardware/device_manager/oh_device_manager.h>
 * @library libdevicemanager_ndk.so
 * @kit DistributedServiceKit
 *
 * @since 20
 */

#ifndef OH_DEVICE_MANAGER_H
#define OH_DEVICE_MANAGER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** The deprecated API below uses a C++ reference parameter, so it is visible to C++ compilations only. */
#ifdef __cplusplus
/**
  * @brief Gets the display name of the local device. The device display name involves user privacy. A privacy statement
  * must be provided to declare the usage of the device display name. This interface can be invoked only by C++. For C
  * projects, use {@link OH_DeviceManager_GetLocalDeviceNameC}. During migration, the len parameter is changed from
  * reference to address(&len -> *len).
  * @permission ohos.permission.READ_LOCAL_DEVICE_NAME
  * @param localDeviceName [out] indicates the address pointer of the display name string of the local device. Run
  *     delete[] to release memory(delete[] *localDeviceName;). If the application has the
  *     ohos.permission.READ_LOCAL_DEVICE_NAME permission, the device display name is returned. Otherwise, the default
  *     device name is returned.
  * @param len [out] indicates the length of the display name of the local device, in bytes.
  * @return Return the execution error code. For details about the definition of error codes, see
  *     {@link DeviceManager_ErrorCode}.<ul>
  *         <li>{@link ERR_OK}: indicates that the operation is successful. </li>
  *         <li>{@link DM_ERR_FAILED}: indicates that the function fails to be executed. </li>
  *         <li>{@link DM_ERR_OBTAIN_SERVICE}: indicates that the device management service fails to be obtained. </li>
  *         <li>{@link DM_ERR_OBTAIN_BUNDLE_NAME}: indicates that the bundle name fails to be obtained. </li>
  *         <li>{@link ERR_INVALID_PARAMETER}: indicates that the localDeviceName parameter is a null pointer or
  *         *localDeviceName is a non-null pointer. </li>
  *         </ul>
  * @since 20
  * @deprecated since 26.0.0
  * @useinstead OH_DeviceManager_GetLocalDeviceNameC
  */
int32_t OH_DeviceManager_GetLocalDeviceName(char **localDeviceName, unsigned int &len);

#endif

/**
  * @brief Gets the display name of the local device. The device display name involves user privacy. A privacy statement
  * must be provided to declare the usage of the device display name.
  *
  * @permission ohos.permission.READ_LOCAL_DEVICE_NAME
  * @param localDeviceName [out] indicates the address pointer of the display name string of the local device. Run
  *     delete[] to release memory(delete[] *localDeviceName;). If the application has the
  *     ohos.permission.READ_LOCAL_DEVICE_NAME permission, the device display name is returned. Otherwise, the default
  *     device name is returned.
  * @param len [out] Pointer to the address of the display name of the local device, in bytes.
  * @return Return the execution error code. For details about the definition of error codes, see
  *     {@link DeviceManager_ErrorCode}.<ul>
  *         <li>{@link ERR_OK}: indicates that the operation is successful. </li>
  *         <li>{@link DM_ERR_FAILED}: indicates that the function fails to be executed. </li>
  *         <li>{@link DM_ERR_OBTAIN_SERVICE}: indicates that the device management service fails to be obtained. </li>
  *         <li>{@link DM_ERR_OBTAIN_BUNDLE_NAME}: indicates that the bundle name fails to be obtained. </li>
  *         <li>{@link ERR_INVALID_PARAMETER}: indicates that the localDeviceName parameter is a null pointer,
  *         *localDeviceName is a non-null pointer, or len is a null pointer. </li>
  *         </ul>
  * @since 26.0.0
  */
int32_t OH_DeviceManager_GetLocalDeviceNameC(char **localDeviceName, unsigned int *len);

#ifdef __cplusplus
}
#endif

/** @} */
#endif

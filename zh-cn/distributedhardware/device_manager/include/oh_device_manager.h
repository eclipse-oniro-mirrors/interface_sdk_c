/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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
 * @brief 分布式设备管理模块，用于获取可信设备和本地设备的基本信息。
 * 可信设备指已通过设备认证建立信任关系的设备，基本信息包括设备名称、设备类型、设备标识、设备状态等。
 * 该模块提供设备发现、设备绑定、设备信息查询、设备状态监听等功能，适用于分布式跨设备协同、设备互联等场景，实现业务协同与数据共享。
 *
 * 开发者可通过该模块提供的接口获取设备信息，完成分布式设备管理相关的开发任务。模块设计逻辑和使用说明，请参见分布式设备管理开发指导。
 * @since 20
 */
/**
 * @file oh_device_manager.h
 *
 * @brief 提供访问可信设备和本地设备信息的接口。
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

/** 下方废弃接口使用C++引用参数，仅对C++编译单元可见。 */
#ifdef __cplusplus
/**
  * @brief 获取本地设备显示名。
  * 设备显示名称涉及用户的隐私数据，需要应用提供相关隐私声明，声明设备显示名的用途。
  * 该接口仅支持C++调用，C工程请使用{@link OH_DeviceManager_GetLocalDeviceNameC}；
  * 迁移时len参数由引用改为传地址（&len -> *len）。
  *
  * @permission ohos.permission.READ_LOCAL_DEVICE_NAME
  * @param localDeviceName [out] 表示本地设备显示名字符串的地址指针。
  *     使用后需要使用delete[]释放内存（delete[] *localDeviceName;）。
  *     应用具备 ohos.permission.READ_LOCAL_DEVICE_NAME 权限，返回设备显示名称；否则返回设备默认名称。
  * @param len [out] 表示本地设备显示名的长度，单位：字节。
  * @return 返回执行的错误码。错误码定义详见{@link DeviceManager_ErrorCode}。 <ul>
  *         <li>{@link ERR_OK}，表示执行成功。</li>
  *         <li>{@link DM_ERR_FAILED}，表示函数执行失败。</li>
  *         <li>{@link DM_ERR_OBTAIN_SERVICE}，表示获取设备管理服务失败。</li>
  *         <li>{@link DM_ERR_OBTAIN_BUNDLE_NAME}，表示获取bundleName失败。</li>
  *         <li>{@link ERR_INVALID_PARAMETER}，表示参数localDeviceName是空指针或者*localDeviceName是非空指针。</li>
  *         </ul>
  * @since 20
  * @deprecated since 26.0.0
  * @useinstead OH_DeviceManager_GetLocalDeviceNameC
  */
int32_t OH_DeviceManager_GetLocalDeviceName(char **localDeviceName, unsigned int &len);

#endif

/**
  * @brief 获取本地设备显示名。
  * 设备显示名称涉及用户的隐私数据，需要应用提供相关隐私声明，声明设备显示名的用途。
  *
  * @permission ohos.permission.READ_LOCAL_DEVICE_NAME
  * @param localDeviceName [out] 表示本地设备显示名字符串的地址指针。
  *     使用后需要使用delete[]释放内存（delete[] *localDeviceName;）。
  *     应用具备 ohos.permission.READ_LOCAL_DEVICE_NAME 权限，返回设备显示名称；否则返回设备默认名称。
  * @param len [out] 表示本地设备显示名字符串长度的地址指针，单位：字节。
  * @return 返回执行的错误码。错误码定义详见{@link DeviceManager_ErrorCode}。 <ul>
  *         <li>{@link ERR_OK}，表示执行成功。</li>
  *         <li>{@link DM_ERR_FAILED}，表示函数执行失败。</li>
  *         <li>{@link DM_ERR_OBTAIN_SERVICE}，表示获取设备管理服务失败。</li>
  *         <li>{@link DM_ERR_OBTAIN_BUNDLE_NAME}，表示获取bundleName失败。</li>
  *         <li>{@link ERR_INVALID_PARAMETER}，表示参数localDeviceName是空指针或者*localDeviceName是非空指针或者len是空指针。</li>
  *         </ul>
  * @since 26.0.0
  */
int32_t OH_DeviceManager_GetLocalDeviceNameC(char **localDeviceName, unsigned int *len);

#ifdef __cplusplus
}
#endif

/** @} */
#endif

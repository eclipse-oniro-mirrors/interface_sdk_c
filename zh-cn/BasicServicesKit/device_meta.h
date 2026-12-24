/*
 * Copyright (c) 2026-2026 Huawei Device Co., Ltd.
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
 * @addtogroup DeviceMeta
 * @{
 *
 * @brief GetDeviceID info
 *
 * @since 26.0.1
 */

/**
 * @file device_meta.h
 *
 * @brief GetDevice Info API
 *
 * @syscap SystemCapability.Startup.SystemInfo.Slim
 * @library libdevice_meta_ndk.so
 * @kit BasicServicesKit
 * @since 26.0.1
 */

#ifndef OH_DEVICE_META_API_H
#define OH_DEVICE_META_API_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 读取设备ID。
 *
 * 读取设备ID，长度大于32字节。
 * @param deviceID 【out】指针类型，指向获取到的设备ID。需要提前申请空间。
 * @param deviceIdLen [out]deviceID不能小于32字节。
 * @since 26.0.1
 */
void OH_DeviceMeta_GetDeviceID(uint8_t *deviceID, uint32_t *deviceIdLen);

#ifdef __cplusplus
}
#endif
#endif  // OH_DEVICE_META_API_H
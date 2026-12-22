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
/*
 * @addtogroup BoardInfo
 * @{
 *
 * @brief Provides APIs for querying hardware device information.
 * 
 * @since 26.1.0
 */
/*
 * @file boardinfo.h
 * @brief Declares the APIs for querying hardware device information.
 * @syscap SystemCapability.Startup.BoardInfo
 * @include <boardinfo.h>
 * @library libboardinfo.so
 * @kit BasicServicesKit
 * @since 26.1.0
 */

#ifndef BOARDINFO_CSDK_H
#define BOARDINFO_CSDK_H

#include <stdint.h>

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

/**
 * @brief Obtains the CPU ID of the device.
 *
 * @return Pointer to the CPU ID of the device. The value is of the string type.
 * @since 26.1.0
 */
const char *OH_BoardInfo_GetCpuId(void);
 
/**
 * @brief Obtains the device serial number. The value length is 16. The buffer capacity cannot be less than 17 bytes (including the terminator).
 *
 * ** Required Permissions **:ohos.permission.ACCESS_BOARD_INFO
 *
 * @param boardSn [out] Board serial number The buffer capacity cannot be less than 17 bytes (including the terminator).
 *
 * @return <ul>
 *         <li>**0**if the operation is successful. </li>
 *         <li>**201** If the caller does not have the **ohos.permission.ACCESS_BOARD_INFO** permission. </li>
 *         <li>**401** If the input parameter passed by the caller is null or invalid. </li>
 *         </ul>
 * @permission ohos.permission.ACCESS_BOARD_INFO
 * @since 26.1.0
 */
int32_t OH_BoardInfo_GetBoardSn(char *boardSn);

#ifdef __cplusplus
#if __cplusplus
}
#endif // #if __cplusplus
#endif // #ifdef __cplusplus
#endif // BOARDINFO_CSDK_H
/** @} */
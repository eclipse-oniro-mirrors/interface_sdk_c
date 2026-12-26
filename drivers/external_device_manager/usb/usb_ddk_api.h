/*
 * Copyright (c) 2023-2026 Huawei Device Co., Ltd.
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
 * @addtogroup UsbDdk
 * @{
 *
 * @brief Provides USB DDK APIs to open and close USB interfaces, perform
 * synchronous and asynchronous data transfer over USB pipes, and implement
 * control transfer and interrupt transfer. This module is applicable to scenarios
 * where underlying interaction and data communication with USB devices are required,
 * helping you efficiently develop USB device drivers.
 *
 * @syscap SystemCapability.Driver.USB.Extension
 * @since 10
 */

/**
 * @file usb_ddk_api.h
 *
 * @brief Declares the USB DDK APIs used by the host to access the device. These APIs provide functions such as USB
 * device management, configuration, and data transmission, helping developers implement underlying interaction and
 * data communication with the USB device.
 *
 * @include <usb/usb_ddk_api.h>
 * @kit DriverDevelopmentKit
 * @library libusb_ndk.z.so
 * @syscap SystemCapability.Driver.USB.Extension
 * @since 10
 */

#ifndef USB_DDK_API_H
#define USB_DDK_API_H

#include <stdint.h>

#include "ddk/ddk_types.h"
#include "usb_ddk_types.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * @brief Initializes the USB DDK. This method must be called before all other USB DDK methods. After using the DDK,
 * call {@link OH_Usb_Release} or {@link OH_Usb_ReleaseResource} to release resources.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @return {@link USB_DDK_SUCCESS}: The operation is successful.
 *     <br>{@link USB_DDK_INVALID_OPERATION}: The USB DDK service connection fails, or an internal error occurs.
 *     <br>{@link USB_DDK_NO_PERM}: The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_MEMORY_ERROR}: The memory allocation fails. Check the memory size and validity.
 * @since 10
 * @version 1.0
 */
int32_t OH_Usb_Init(void);

/**
 * @brief Releases the USB DDK. This method is used to correctly release resources when the USB DDK is no longer used.
 * It can only be called after {@link OH_Usb_Init} is called to complete initialization.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @since 10
 * @version 1.0
 */
void OH_Usb_Release(void);

/**
 * @brief Releases the USB DDK. This method is used to correctly release resources when the USB DDK is no longer used.
 * It can only be called after {@link OH_Usb_Init} is called to complete initialization. This method returns an integer
 * value, which can be used to determine the execution result.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @return {@link USB_DDK_SUCCESS}: The operation is successful.
 *     <br>{@link USB_DDK_NO_PERM}: The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_OPERATION}: The USB DDK service connection fails. Call {@link OH_Usb_Init} to
 *     complete initialization first.
 * @since 18
 * @version 1.0
 */
int32_t OH_Usb_ReleaseResource(void);

/**
 * @brief Obtains the device descriptor. Ensure that the input pointer parameter is valid.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @param deviceId Device ID, which can be obtained through {@link OH_Usb_GetDevices}. It represents the device
 *     whose descriptor is to be obtained.
 * @param desc Output parameter used to receive the obtained device descriptor. For details, see
 *     {@link UsbDeviceDescriptor}.
 * @return {@link USB_DDK_SUCCESS}: The operation is successful.
 *     <br>{@link USB_DDK_NO_PERM}: The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_OPERATION}: The USB DDK service connection fails. Call {@link OH_Usb_Init} to
 *     complete initialization first.
 *     <br>{@link USB_DDK_INVALID_PARAMETER}: The input **desc** is a null pointer. Check the parameter validity.
 * @since 10
 * @version 1.0
 */
int32_t OH_Usb_GetDeviceDescriptor(uint64_t deviceId, struct UsbDeviceDescriptor *desc);

/**
 * @brief Obtains the configuration descriptor. To prevent memory leak, use {@link OH_Usb_FreeConfigDescriptor()} to
 * release a descriptor after use.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @param deviceId Device ID, which can be obtained through {@link OH_Usb_GetDevices}. It represents the device
 *     whose configuration descriptor is to be obtained.
 * @param configIndex Configuration index, corresponding to the **bConfigurationValue** field in the USB
 *     configuration descriptor.
 * @param config Output parameter used to receive the obtained configuration descriptor, including the standard
 *     configuration descriptor defined in the USB protocol, as well as the associated interface descriptors and
 *     endpoint descriptors.
 * @return {@link USB_DDK_SUCCESS}: The operation is successful.
 *     <br>{@link USB_DDK_NO_PERM}: The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_OPERATION}: The USB DDK service connection fails. Call {@link OH_Usb_Init} to
 *     complete initialization first.
 *     <br>{@link USB_DDK_INVALID_PARAMETER}: The input **config** is a null pointer. Check the parameter validity.
 *     <br>{@link USB_DDK_IO_FAILED}: A data I/O exception occurs. Check the parameters and device specifications.
 *     <br>{@link USB_DDK_MEMORY_ERROR}: The memory allocation fails. Check the memory size and validity.
 * @since 10
 * @version 1.0
 */
int32_t OH_Usb_GetConfigDescriptor(
    uint64_t deviceId, uint8_t configIndex, struct UsbDdkConfigDescriptor **const config);

/**
 * @brief Releases the configuration descriptor. To prevent memory leak, use this API to release the configuration
 * descriptor after use.
 *
 * @param config Configuration descriptor obtained through {@link OH_Usb_GetConfigDescriptor}.
 * @since 10
 * @version 1.0
 */
void OH_Usb_FreeConfigDescriptor(struct UsbDdkConfigDescriptor *const config);

/**
 * @brief Claims a USB interface exclusively. After calling this method to claim the interface, you must
 * call {@link OH_Usb_ReleaseInterface} to release the interface after use. Otherwise, the interface resources
 * cannot be released.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @param deviceId Device ID, which can be obtained through {@link OH_Usb_GetDevices}. It represents the device to
 *     operate.
 * @param interfaceIndex Interface index, which corresponds to **bInterfaceNumber** in the USB protocol.
 * @param interfaceHandle Output parameter used to receive the claimed interface operation handle. After the
 *     interface is successfully claimed, this parameter is assigned a value.
 * @return {@link USB_DDK_SUCCESS}: The operation is successful.
 *     <br>{@link USB_DDK_NO_PERM}: The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_OPERATION}: The USB DDK service connection fails. Call {@link OH_Usb_Init} to
 *     complete initialization first.
 *     <br>{@link USB_DDK_INVALID_PARAMETER}: The input **interfaceHandle** is a null pointer. Check the parameter
 *     validity.
 *     <br>{@link USB_DDK_MEMORY_ERROR}: The memory to be allocated exceeds the limit. Check the memory size and
 *     validity.
 * @since 10
 * @version 1.0
 */
int32_t OH_Usb_ClaimInterface(uint64_t deviceId, uint8_t interfaceIndex, uint64_t *interfaceHandle);

/**
 * @brief Releases the USB interface that is claimed exclusively. Before calling this method, you must call
 * {@link OH_Usb_ClaimInterface} to claim the interface and obtain the interface handle.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @param interfaceHandle Interface operation handle, representing the interface to release. It must be obtained
 *     through {@link OH_Usb_ClaimInterface}.
 * @return {@link USB_DDK_SUCCESS}: The operation is successful.
 *     <br>{@link USB_DDK_NO_PERM}: The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_OPERATION}: The USB DDK service connection fails. Call {@link OH_Usb_Init} to
 *     complete initialization first.
 *     <br>{@link USB_DDK_INVALID_PARAMETER}: One or more parameters are invalid. Check the parameter validity.
 * @since 10
 * @version 1.0
 */
int32_t OH_Usb_ReleaseInterface(uint64_t interfaceHandle);

/**
 * @brief Activates the alternate setting of a USB interface. Call this method when the interface working mode needs to
 * be changed.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @param interfaceHandle Interface operation handle, which needs to be obtained through {@link OH_Usb_ClaimInterface}.
 * @param settingIndex Alternate setting index, corresponding to the **bAlternateSetting** field in the USB protocol
 *     interface descriptor.
 * @return {@link USB_DDK_SUCCESS}: The operation is successful.
 *     <br>{@link USB_DDK_NO_PERM}: The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_OPERATION}: The USB DDK service connection fails. Call {@link OH_Usb_Init} to
 *     complete initialization first.
 *     <br>{@link USB_DDK_INVALID_PARAMETER}: One or more parameters are invalid. Check the parameter validity.
 * @since 10
 * @version 1.0
 */
int32_t OH_Usb_SelectInterfaceSetting(uint64_t interfaceHandle, uint8_t settingIndex);

/**
 * @brief Obtains the activated alternate setting of a USB interface.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @param interfaceHandle Interface operation handle, representing the interface to operate. It must be obtained
 *     through {@link OH_Usb_ClaimInterface}.
 * @param settingIndex Output parameter used to receive the obtained alternate setting index, corresponding to the
 *     **bAlternateSetting** field in the USB protocol interface descriptor.
 * @return {@link USB_DDK_SUCCESS}: The operation is successful.
 *     <br>{@link USB_DDK_NO_PERM}: The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_OPERATION}: The USB DDK service connection fails. Call {@link OH_Usb_Init} to
 *     complete initialization first.
 *     <br>{@link USB_DDK_INVALID_PARAMETER}: The input **settingIndex** is a null pointer. Check the parameter
 *     validity.
 * @since 10
 * @version 1.0
 */
int32_t OH_Usb_GetCurrentInterfaceSetting(uint64_t interfaceHandle, uint8_t *settingIndex);

/**
 * @brief Sends a control read transfer request. This API works in a synchronous manner.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @param interfaceHandle Interface operation handle, representing the interface to operate. It must be obtained
 *     through {@link OH_Usb_ClaimInterface}.
 * @param setup Request-related parameters. For details, see {@link UsbControlRequestSetup}.
 * @param timeout Timeout period (in milliseconds), indicating the maximum time to wait when no response is received.
 *     Setting it to 0 indicates an unlimited wait.
 * @param data Data buffer to read, used to store the data read from the device.
 * @param dataLen Indicates the data length of **data**. The value must not be less than the data length specified by
 *     the **wLength** field in the setup packet. After the function returns, it indicates the length of
 *     the data actually read.
 * @return {@link USB_DDK_SUCCESS}: The operation is successful.
 *     <br>{@link USB_DDK_NO_PERM}: The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_OPERATION}: The USB DDK service connection fails. Call {@link OH_Usb_Init} to
 *     complete initialization first.
 *     <br>{@link USB_DDK_INVALID_PARAMETER}: The input **setup**, **data**, or **dataLen** is a null pointer, or
 *     **dataLen** is less than the length of the data read. Ensure that the pointer parameters are valid and
 *     **dataLen** is large enough.
 *     <br>{@link USB_DDK_MEMORY_ERROR}: The memory for copying the read data fails. Check the memory size
 *     and validity.
 *     <br>{@link USB_DDK_IO_FAILED}: A data I/O exception occurs. Check the parameters and device specifications.
 *     <br>{@link USB_DDK_TIMEOUT}: The API call times out. Check the transfer parameters and device status.
 * @since 10
 * @version 1.0
 */
int32_t OH_Usb_SendControlReadRequest(uint64_t interfaceHandle, const struct UsbControlRequestSetup *setup,
    uint32_t timeout, uint8_t *data, uint32_t *dataLen);

/**
 * @brief Sends a control write transfer request. This API works in a synchronous manner.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @param interfaceHandle Interface operation handle, representing the interface to operate. It must be obtained
 *     through {@link OH_Usb_ClaimInterface}.
 * @param setup Request-related parameters. For details, see {@link UsbControlRequestSetup}.
 * @param timeout Timeout period (in milliseconds), indicating the maximum time to wait when no response is received.
 *     Setting it to 0 indicates an unlimited wait.
 * @param data Data buffer to write, pointing to the data to be sent to the device.
 * @param dataLen Indicates the data length of **data**. The value must be consistent with the **wLength** field in the
 *     setup packet and must not exceed 1024.
 * @return {@link USB_DDK_SUCCESS}: The operation is successful.
 *     <br>{@link USB_DDK_NO_PERM}: The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_OPERATION}: The USB DDK service connection fails. Call {@link OH_Usb_Init} to
 *     complete initialization first.
 *     <br>{@link USB_DDK_INVALID_PARAMETER}: The input **setup** or **data** is a null pointer. Check the parameter
 *     validity.
 *     <br>{@link USB_DDK_MEMORY_ERROR}: The memory copy fails. Check the memory size and validity.
 *     <br>{@link USB_DDK_IO_FAILED}: A data I/O exception occurs. Check the parameters and device specifications.
 *     <br>{@link USB_DDK_TIMEOUT}: The API call times out. Check the transfer parameters and device status.
 * @since 10
 * @version 1.0
 */
int32_t OH_Usb_SendControlWriteRequest(uint64_t interfaceHandle, const struct UsbControlRequestSetup *setup,
    uint32_t timeout, const uint8_t *data, uint32_t dataLen);

/**
 * @brief Sends a pipe request. This API works in a synchronous manner. It applies to interrupt transfer and bulk
 * transfer.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @param pipe Pipe information of the data to be transferred.
 * @param devMmap Data buffer, which can be obtained through {@link OH_Usb_CreateDeviceMemMap}.
 * @return {@link USB_DDK_SUCCESS}: The operation is successful.
 *     <br>{@link USB_DDK_NO_PERM}: The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_OPERATION}: The USB DDK service connection fails. Call {@link OH_Usb_Init} to
 *     complete initialization first.
 *     <br>{@link USB_DDK_INVALID_PARAMETER}: The input **pipe**is a null pointer, **devMmap** is a null pointer,
 *     or the address of **devMmap** is null. Check the parameter validity.
 *     <br>{@link USB_DDK_MEMORY_ERROR}: The memory copy fails. Check the memory size and validity.
 *     <br>{@link USB_DDK_IO_FAILED}: A data I/O exception occurs. Check the transfer parameters and device status.
 *     <br>{@link USB_DDK_TIMEOUT}: The API times out. Check the transfer parameters and device status.
 * @since 10
 * @version 1.0
 */
int32_t OH_Usb_SendPipeRequest(const struct UsbRequestPipe *pipe, UsbDeviceMemMap *devMmap);

/**
 * @brief Sends a pipe request based on the shared memory. This API returns the result synchronously. It applies to
 * interrupt transfer and bulk transfer.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @param pipe Pipe information of the activation to be transferred.
 * @param ashmem Shared buffer, which can be obtained through {@link OH_DDK_CreateAshmem}.
 * @return {@link USB_DDK_SUCCESS}: The operation is successful.
 *     <br>{@link USB_DDK_NO_PERM}: The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_OPERATION}: The USB DDK service connection fails. Call {@link OH_Usb_Init} to
 *     complete initialization first.
 *     <br>{@link USB_DDK_INVALID_PARAMETER}: The input **pipe** is a null pointer, **ashmem** is a null pointer,
 *     or the address of **ashmem** is null. Check the parameter validity.
 *     <br>{@link USB_DDK_MEMORY_ERROR}: The buffer copy fails. Check the buffer size and validity.
 *     <br>{@link USB_DDK_IO_FAILED}: Data I/O exception. Check the transfer parameters and device status.
 *     <br>{@link USB_DDK_TIMEOUT}: The API times out. Check the transfer parameters and device status.
 * @since 12
 */
int32_t OH_Usb_SendPipeRequestWithAshmem(const struct UsbRequestPipe *pipe, DDK_Ashmem *ashmem);

/**
 * @brief Creates a buffer. To prevent memory leak, use {@link OH_Usb_DestroyDeviceMemMap} to destroy a buffer after
 * use.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @param deviceId Device ID, which can be obtained through {@link OH_Usb_GetDevices}. Represents the device for which
 *     the buffer is to be created.
 * @param size Size of the buffer, in bytes.
 * @param devMmap Output parameter. The pointer to the created buffer is returned to the caller through this parameter.
 * @return {@link USB_DDK_SUCCESS}: The operation is successful.
 *     <br>{@link USB_DDK_NO_PERM}: The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_PARAMETER}: The input **devMmap** is a null pointer, or ***devMmap** is a null
 *     pointer. Check the parameter validity.
 *     <br>{@link USB_DDK_MEMORY_ERROR}: The memory mapping fails, or the memory allocation of **devMmap** fails. Check
 *     the memory size and validity.
 * @release OH_Usb_DestroyDeviceMemMap {devMmap}
 * @since 10
 * @version 1.0
 */
int32_t OH_Usb_CreateDeviceMemMap(uint64_t deviceId, size_t size, UsbDeviceMemMap **devMmap);

/**
 * @brief Destroys a buffer. To prevent memory leak, use this API to destroy a buffer after use.
 *
 * @param devMmap Destroys the buffer created by {@link OH_Usb_CreateDeviceMemMap}.
 * @since 10
 * @version 1.0
 */
void OH_Usb_DestroyDeviceMemMap(UsbDeviceMemMap *devMmap);

/**
 * @brief Obtains the USB device ID list. Ensure that the pointer parameters passed in are valid. To avoid excessive
 * memory usage, the size of the requested device ID array is recommended not to exceed 128. After using the struct,
 * release the memory of its members; otherwise, resource leaks may occur. Besides, make sure that the obtained USB
 * device ID has been filtered by **vid** in the driver configuration information.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @param devices Already requested device buffer address, used to store the obtained device ID list and count.
 *     After use, release the member buffer. Otherwise, resource leaks occur.
 * @return {@link USB_DDK_SUCCESS}: The operation is successful.
 *     <br>{@link USB_DDK_NO_PERM}: The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_OPERATION}: The USB DDK service connection fails. Call {@link OH_Usb_Init} to
 *     complete initialization first.
 *     <br>{@link USB_DDK_INVALID_PARAMETER}: The input **devices** is a null pointer. Check the parameter validity.
 * @since 18
 */
int32_t OH_Usb_GetDevices(struct Usb_DeviceArray *devices);

/**
 * @brief Performs USB control transfer. This API returns the result synchronously.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @param deviceID Device ID, which can be obtained through {@link OH_Usb_GetDevices}. Represents the device to
 *     communicate with.
 * @param setupPacket Setup packet configuration parameters of the control transfer request, including the transfer
 *     direction, transfer data length, and other information.
 * @param data Requested buffer for storing input or output data. The buffer size must be the same as the value of the
 *     **wLength** field in the setup packet and cannot exceed 1,024 bytes. Otherwise, the data will be truncated.
 * @param timeout Timeout period, in milliseconds. It is the maximum time to wait when no response is received.
 *     Setting it to 0 indicates an unlimited wait.
 * @return The number of actually transferred bytes upon success (a non-negative number).
 *     <br>{@link USB_DDK_NO_PERM}: The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_OPERATION}: The USB DDK service connection fails. Call {@link OH_Usb_Init} to
 *     complete initialization first.
 *     <br>{@link USB_DDK_INVALID_PARAMETER}: **setupPacket** or **data** is a null pointer. Check the parameter
 *     validity.
 *     <br>{@link USB_DDK_TIMEOUT}: Control transfer times out. Check the transfer parameters and device status.
 *     <br>{@link USB_DDK_IO_FAILED}: Control transfer request I/O exception. Check the parameters and device
 *     specifications.
 * @since 26.0.0
 */
int32_t OH_Usb_ControlTransfer(uint64_t deviceID, const struct UsbControlRequestSetup *setupPacket, uint8_t *data,
    uint32_t timeout);

/**
 * @brief Queries and returns the non-root hub list. Ensure that the input pointer is valid. It is recommended that the
 * number of non-root hub IDs do not exceed 128 to prevent excessive memory usage. After using the struct, release the
 * memory of its members; otherwise, resource leaks may occur.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @param nonRootHub Already requested non-root hub buffer address, used to store the queried non-root hub ID list and
 *     count. After use, release the member buffer. Otherwise, resource leaks occur.
 * @return {@link USB_DDK_SUCCESS}: The query operation is successful.
 *     <br>{@link USB_DDK_NO_PERM}: The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_OPERATION}: The USB DDK service connection fails. Call {@link OH_Usb_Init} to
 *     complete initialization first.
 *     <br>{@link USB_DDK_INVALID_PARAMETER}: The input **nonRootHub** is a null pointer. Check the parameter validity.
 * @since 26.0.0
 */
int32_t OH_Usb_GetNonRootHubs(struct Usb_NonRootHubArray *nonRootHub);

/**
 * @brief Creates a device buffer. To prevent resource leaks, call {@link OH_Usb_DestroyDeviceMemBuffer} to destroy the
 * buffer after use is complete.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @param deviceId [in] ID of the peripheral device.
 * @param size [in] Buffer size, in bytes.
 * @param buffer [out] Activation buffer. The created buffer is returned to the caller through this parameter.
 * @return {@link USB_DDK_SUCCESS} The operation is successful.
 *     <br>{@link USB_DDK_NO_PERM} The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_OPERATION} The USB DDK service connection fails, or the device driver is invalid.
 *     Call {@link OH_Usb_Init} to complete initialization first, and check the device status
 *     corresponding to **deviceId**.
 *     <br>{@link USB_DDK_INVALID_PARAMETER} The input **buffer** is a null pointer. Check the parameter validity.
 *     <br>{@link USB_DDK_MEMORY_ERROR} Buffer allocation fails. Check the buffer size and validity.
 * @release OH_Usb_DestroyDeviceMemBuffer {buffer}
 * @since 26.1.0
 */
UsbDdkErrCode OH_Usb_CreateDeviceMemBuffer(uint64_t deviceId, uint32_t size, uint8_t **buffer);
 
/**
 * @brief Destroys a device buffer. To prevent resource leaks, destroy the buffer promptly after use.
 *
 * @param buffer [in,out] Destroys the buffer created by {@link OH_Usb_CreateDeviceMemBuffer}.
 * @return {@link USB_DDK_SUCCESS} The operation is successful.
 *     <br>{@link USB_DDK_INVALID_PARAMETER} The input **buffer** or ***buffer** is a null pointer, or ***buffer** is
 *     invalid. Check the parameter validity.
 *     <br>{@link USB_DDK_MEMORY_ERROR} The memory unmapping fails. Check the buffer and device status.
 * @since 26.1.0
 */
UsbDdkErrCode OH_Usb_DestroyDeviceMemBuffer(uint8_t **buffer);
 
/**
 * @brief Sends a pipe write request. This API works synchronously and is applicable to interrupt transfer and
 * bulk transfer.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @param pipe [in] Pipe used to transfer the activation.
 * @param buffer [in] Activation buffer, that is, the device memory-mapped buffer.
 * @param bufferSize [in] Buffer size, in bytes.
 * @param offset [in] Start position of the activation in the buffer, in bytes.
 * @param writeLength [in] Length of the buffer to be used, indicating the length of the activation written from the
 *     **offset** position, in bytes.
 * @param transferredLength [out] Output parameter, indicating the length of the activation actually transferred, in
 *     bytes. It is valid only when the function returns 0.
 * @return {@link USB_DDK_SUCCESS} The operation is successful.
 *     <br>{@link USB_DDK_NO_PERM} The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_OPERATION} The USB DDK service connection fails. Call {@link OH_Usb_Init} to
 *     complete initialization first.
 *     <br>{@link USB_DDK_INVALID_PARAMETER} Parameter verification fails. Check the parameter validity. Possible
 *     causes: 1. **pipe**, **buffer**, or **transferredLength** is a null pointer; 2. **offset** is greater than
 *     **bufferSize**, or the sum of **offset** and **writeLength** is greater than **bufferSize**;
 *     3. The endpoint direction in **pipe** is incorrect.
 *     <br>{@link USB_DDK_MEMORY_ERROR} The buffer for copying the written activation to storage fails.
 *     Check the buffer size and validity.
 *     <br>{@link USB_DDK_IO_FAILED} Data I/O exception. Check the parameters and device specifications.
 *     <br>{@link USB_DDK_TIMEOUT} Operation timeout. Check the transfer parameters and device status.
 * @since 26.1.0
 */
UsbDdkErrCode OH_Usb_WritePipe(const struct UsbRequestPipe *pipe, uint8_t *buffer, uint32_t bufferSize,
    uint32_t offset, uint32_t writeLength, uint32_t *transferredLength);
 
/**
 * @brief Sends a pipe read request. This API works synchronously and is applicable to interrupt transfer and bulk
 * transfer.
 *
 * @permission ohos.permission.ACCESS_DDK_USB
 * @param pipe [in] Pipe used to transfer the activation.
 * @param buffer [in] Activation buffer, that is, the device memory-mapped buffer.
 * @param bufferSize [in] Buffer size, in bytes.
 * @param offset [in] Start position of the activation in the buffer, in bytes.
 * @param readLength [in] Length of the buffer to be used, indicating the length of the activation read from the
 *     **offset** position, in bytes.
 * @param transferredLength [out] Output parameter, indicating the length of the activation actually transferred, in
 *     bytes. It is valid only when the function returns 0.
 * @return {@link USB_DDK_SUCCESS} The operation is successful.
 *     <br>{@link USB_DDK_NO_PERM} The permission check fails. Check whether the app has obtained the
 *     **ohos.permission.ACCESS_DDK_USB** permission.
 *     <br>{@link USB_DDK_INVALID_OPERATION} The USB DDK service connection fails. Call {@link OH_Usb_Init} to
 *     complete initialization first.
 *     <br>{@link USB_DDK_INVALID_PARAMETER} Parameter verification fails. Check the parameter validity. Possible
 *     causes: 1. **pipe**, **buffer**, or **transferredLength** is a null pointer;<br>2. **offset** is greater than
 *     **bufferSize**, or the sum of **offset** and **readLength** is greater than **bufferSize**;
 *     3. The endpoint direction in **pipe** is incorrect.
 *     <br>{@link USB_DDK_MEMORY_ERROR} The buffer for copying the read activation to storage fails. Check the
 *     buffer size and validity.
 *     <br>{@link USB_DDK_IO_FAILED} Data I/O exception. Check the parameters and device specifications.
 *     <br>{@link USB_DDK_TIMEOUT} Operation timeout. Check the transfer parameters and device status.
 * @since 26.1.0
 */
UsbDdkErrCode OH_Usb_ReadPipe(const struct UsbRequestPipe *pipe, uint8_t *buffer, uint32_t bufferSize,
    uint32_t offset, uint32_t readLength, uint32_t *transferredLength);
/** @} */
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif // USB_DDK_API_H
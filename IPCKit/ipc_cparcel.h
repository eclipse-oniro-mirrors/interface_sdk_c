/*
 * Copyright (C) 2024-2026 Huawei Device Co., Ltd.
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
 * @addtogroup OHIPCParcel
 * @{
 *
 * @brief Provides C APIs for data serialization and deserialization for IPC, which are used to encode and decode data
 * during communication.
 */
/**
 * @file ipc_cparcel.h
 *
 * @brief Provides C APIs for data serialization and deserialization for IPC, which are used to encode and decode data
 * during communication.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @include <IPCKit/ipc_cparcel.h>
 * @library libipc_capi.so
 * @kit IPCKit
 * @since 12
 */

#ifndef CAPI_INCLUDE_IPC_CPARCEL_H
#define CAPI_INCLUDE_IPC_CPARCEL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief IPC serialization object, used for serializing and deserializing data in cross-process communication. This
 * object must be created and destroyed through related functions. You must follow the lifecycle management
 * specifications of the object and properly manage memory resources.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @since 12
 */
struct OHIPCParcel;

/**
 * @brief IPC serialization object, used for serializing and deserializing data in cross-process communication. This
 * object must be created and destroyed through related functions. You must follow the lifecycle management
 * specifications of the object and properly manage memory resources.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @since 12
 */
typedef struct OHIPCParcel OHIPCParcel;

/**
 * @brief IPC remote proxy object, which is used on the client side to proxy the capabilities of a remote service to
 * implement cross-process communication. This object encapsulates a reference to the remote service and supports
 * sending requests to and receiving responses from the remote service. It is applicable to scenarios that require
 * cross-process service capability invocation, such as cross-process service calls, system service access, and
 * cross-application data sharing. Using this object simplifies the implementation of cross-process communication and
 * improves development efficiency.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @since 12
 */
struct OHIPCRemoteProxy;

/**
 * @brief IPC remote proxy object, which is used on the client side to proxy the capabilities of a remote service to
 * implement cross-process communication. This object encapsulates a reference to the remote service and supports
 * sending requests to and receiving responses from the remote service. It is applicable to scenarios that require
 * cross-process service capability invocation, such as cross-process service calls, system service access, and
 * cross-application data sharing. Using this object simplifies the implementation of cross-process communication and
 * improves development efficiency.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @since 12
 */
typedef struct OHIPCRemoteProxy OHIPCRemoteProxy;

/**
 * @brief Defines an IPC remote service object. This struct is used to represent a remote service on the server. As an
 * entity on the server in IPC, it processes requests from the client and implements cross-process
 * communication. **OHIPCRemoteStub** is a core struct provided by IPC Kit. It simplifies the IPC service development
 * process and provides a unified request processing mechanism,
 * helping you quickly implement cross-process communication capabilities.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @since 12
 */
struct OHIPCRemoteStub;

/**
 * @brief Defines an IPC remote service object. This struct is used to represent a remote service on the server. As an
 * entity on the server in IPC, it processes requests from the client and implements cross-process
 * communication. **OHIPCRemoteStub** is a core struct provided by IPC Kit. It simplifies the IPC service development
 * process and provides a unified request processing mechanism,
 * helping you quickly implement cross-process communication capabilities.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @since 12
 */
typedef struct OHIPCRemoteStub OHIPCRemoteStub;

/**
 * @brief Defines the type of a memory allocation function, which is used to customize the memory allocation policy for
 * IPC. This method is commonly used in scenarios that require special memory management, such as shared memory
 * transmission, memory pool management,
 * and limiting memory usage.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param len Length of the memory to allocate, in bytes. The value must be greater than 0.
 * @return <ul>
 *         <li>Returns the address of the memory allocated if the operation is successful; returns **NULL**
 *         otherwise. </li>
 *         </ul>
 * @since 12
 */
typedef void* (*OH_IPC_MemAllocator)(int32_t len);

/**
 * @brief Creates an {@link OHIPCParcel} object for data serialization in IPC.
 * <br>- An {@link OHIPCParcel} object is allocated and initialized in memory.
 * <br>- The object is initially empty, and its serializable size must not exceed 204,800 bytes.
 * <br>- Concurrent access to the same object from multiple threads is not supported.
 * <br>- Typical usage flow: **OH_IPCParcel_Create()** → Data read/write operations → {@link OH_IPCParcel_Destroy}
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @return <ul>
 *         <li>Returns the pointer to the **OHIPCParcel** object if the operation is successful; returns **NULL**
 *         otherwise.
 *         </li>
 *         </ul>
 * @release IPCKit/OH_IPCParcel_Destroy {return}
 * @since 12
 */
OHIPCParcel* OH_IPCParcel_Create(void);

/**
 * @brief Destroys an {@link OHIPCParcel} object.
 * <br>- The memory buffer occupied by the {@link OHIPCParcel} object is released.
 * <br>- All data in the object is cleared and the memory occupied by the object is released.
 * <br>- Before calling this function, ensure that no other thread is using the object to be destroyed.
 * <br>- After calling this function, you are advised to set the pointer to **NULL** to avoid dangling pointers.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_Create}.
 * <br>- Ensure that all required data has been read for the object before destroying the object.
 * <br>- Only objects created by calling {@link OH_IPCParcel_Create} can be destroyed. After an object is destroyed, it
 * cannot be accessed anymore. Do not call this function multiple times for the same object.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the **OHIPCParcel** object to be destroyed. It cannot be null.
 * @since 12
 */
void OH_IPCParcel_Destroy(OHIPCParcel *parcel);

/**
 * @brief Obtains the data size of an {@link OHIPCParcel} object. This function is commonly used in scenarios such as
 * monitoring data transmission progress, checking whether the size limit of serialized data for IPC has been exceeded,
 * and debugging data read/write
 * processes.
 * <br>- This function calculates the total number of bytes of data that has been written to the **Parcel** object.
 * <br>- After this function is called, the read/write position or the data content of the **Parcel** object is not
 * changed.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @return <ul>
 *         <li>Total size of data that has been written to the **Parcel** object, in bytes. If the parameter is invalid,
 *         **-1** is returned. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_GetDataSize(const OHIPCParcel *parcel);

/**
 * @brief Obtains the number of bytes that can be written to an {@link OHIPCParcel} object. This function is commonly
 * used in scenarios such as checking whether there is enough space to write more data, preventing write overflow,
 * and performing pre-checks before batch writes.
 * <br>- This function calculates the size of the remaining writable space in the **Parcel** object.
 * <br>- After this function is called, the read/write position or the data content of the **Parcel** object is not
 * changed.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @return <ul>
 *         <li>Size of data that can be written to the object, in bytes. If the parameter is invalid,
 *         **-1** is returned.
 *         </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_GetWritableBytes(const OHIPCParcel *parcel);

/**
 * @brief Obtains the number of remaining bytes that can be read from an {@link OHIPCParcel} object. This function is
 * commonly used in scenarios such as checking how much data is available to read, reading data cyclically, and
 * debugging the data reading process.
 * <br>- This function calculates the number of bytes of unread data in the **Parcel** object.
 * <br>- After this function is called, the read/write position or the data content of the **Parcel** object is not
 * changed.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @return <ul>
 *         <li>Size of data that can be read from the object, in bytes. If the parameter is invalid, **-1** is returned.
 *         </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_GetReadableBytes(const OHIPCParcel *parcel);

/**
 * @brief Obtains the position where data is read in an {@link OHIPCParcel} object. This function is commonly used in
 * scenarios such as recording the read position for later restoration, working with
 * {@link OH_IPCParcel_RewindReadPosition} to enable repeated reads, and debugging the data reading progress.
 * <br>- This function returns the current read position of the **Parcel** object.
 * <br>- After this function is called, the read/write position or the data content of the **Parcel** object is not
 * changed.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @return <ul>
 *         <li>Current read position, in bytes. If the parameter is invalid, **-1** is returned. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_GetReadPosition(const OHIPCParcel *parcel);

/**
 * @brief Obtains the position where data is written in an {@link OHIPCParcel} object. This function is commonly used in
 * scenarios such as recording the write position, working with {@link OH_IPCParcel_RewindWritePosition}
 * to correct write errors, and debugging the data write progress.
 * <br>- This function returns the current write position of the **Parcel** object.
 * <br>- After this function is called, the read/write position or the data content of the **Parcel** object is not
 * changed.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @return <ul>
 *         <li>Current write position, in bytes. If the parameter is invalid, **-1** is returned. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_GetWritePosition(const OHIPCParcel *parcel);

/**
 * @brief Resets the read position of the {@link OHIPCParcel} object to the specified position. This function is
 * commonly used in scenarios where data needs to be parsed repeatedly.
 * <br>- The read pointer is moved to the position specified by **newReadPos**. This position must be within the range
 * of [0, current data size].
 * <br>- The read data remains unchanged.
 * <br>- Subsequent read operations start from the new position.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param newReadPos New position to read data, in bytes. The value ranges from 0 to the current data size. If the
 *     value is out of range, the **OH_IPC_CHECK_PARAM_ERROR** error is returned.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_RewindReadPosition(OHIPCParcel *parcel, uint32_t newReadPos);

/**
 * @brief Resets the write position of the {@link OHIPCParcel} object to the specified position. This function is
 * usually used in scenarios where data errors need to be corrected after data is written, data needs to be rewritten by
 * segment,
 * or some write operations need to be canceled.
 * <br>- The write pointer is moved to the position specified by **newWritePos**. This position must be within the range
 * of [0, current data size].
 * <br>- Resetting the position may cause some data to be overwritten or invalidated. Use this function with caution.
 * <br>- Subsequent write operations start from the new position.
 * <br>- Resetting the write position does not affect the read position.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param newWritePos New position to write data, in bytes. The value ranges from 0 to the current data size. If the
 *     value is out of range, the **OH_IPC_CHECK_PARAM_ERROR** error is returned.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_RewindWritePosition(OHIPCParcel *parcel, uint32_t newWritePos);

/**
 * @brief Writes an int8_t value to an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_ReadInt8}.
 * <br>- Calling sequence: First call **OH_IPCParcel_WriteInt8()** to write data, and then call
 * {@link OH_IPCParcel_ReadInt8} to read data on the receiving device.
 * <br>- The size of data written cannot exceed the total size of serialized data for IPC(see
 * {@link OH_IPCParcel_Create}).
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value int8_t data value to be written, which is used for IPC data serialization.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_WRITE_ERROR} if the data write operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_WriteInt8(OHIPCParcel *parcel, int8_t value);

/**
 * @brief Reads an int8_t value from an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_WriteInt8}.
 * <br>- If they are not used in pairs in the sequence in which data is written to the parcel, the read operation will
 * fail or the data will be incorrect.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value Pointer to store the read int8_t data. It cannot be null.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_READ_ERROR} if the read operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_ReadInt8(const OHIPCParcel *parcel, int8_t *value);

/**
 * @brief Writes an int16_t value to an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_ReadInt16}.
 * <br>- Calling sequence: First call **OH_IPCParcel_WriteInt16()** to write data, and then call
 * {@link OH_IPCParcel_ReadInt16} to read data on the receiving device.
 * <br>- The size of data written cannot exceed the total size of serialized data for IPC(see
 * {@link OH_IPCParcel_Create}).
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value int16_t data value to be written, which is used for IPC data serialization.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_WRITE_ERROR} if the data write operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_WriteInt16(OHIPCParcel *parcel, int16_t value);

/**
 * @brief Reads an int16_t value from an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_WriteInt16}.
 * <br>- If they are not used in pairs in the sequence in which data is written to the parcel, the read operation will
 * fail or the data will be incorrect.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value Pointer to store the read int16_t data. It cannot be null.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_READ_ERROR} if the read operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_ReadInt16(const OHIPCParcel *parcel, int16_t *value);

/**
 * @brief Writes an int32_t value to an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_ReadInt32}.
 * <br>- Calling sequence: First call **OH_IPCParcel_WriteInt32()** to write data, and then call
 * {@link OH_IPCParcel_ReadInt32} to read data on the receiving device.
 * <br>- The size of data written cannot exceed the total size of serialized data for IPC(see
 * {@link OH_IPCParcel_Create}).
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value int32_t data value to be written, which is used for IPC data serialization.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_WRITE_ERROR} if the data write operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_WriteInt32(OHIPCParcel *parcel, int32_t value);

/**
 * @brief Reads an int32_t value from an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_WriteInt32}.
 * <br>- If they are not used in pairs in the sequence in which data is written to the parcel, the read operation will
 * fail or the data will be incorrect.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value Pointer to store the read int32_t data. It cannot be null.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_READ_ERROR} if the read operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_ReadInt32(const OHIPCParcel *parcel, int32_t *value);

/**
 * @brief Writes an int64_t value to an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_ReadInt64}.
 * <br>- Calling sequence: First call **OH_IPCParcel_WriteInt64()** to write data, and then call
 * {@link OH_IPCParcel_ReadInt64} to read data on the receiving device.
 * <br>- The size of data written cannot exceed the total size of serialized data for IPC(see
 * {@link OH_IPCParcel_Create}).
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value int64_t data value to be written, which is used for IPC data serialization.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_WRITE_ERROR} if the data write operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_WriteInt64(OHIPCParcel *parcel, int64_t value);

/**
 * @brief Reads an int64_t value from an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_WriteInt64}.
 * <br>- If they are not used in pairs in the sequence in which data is written to the parcel, the read operation will
 * fail or the data will be incorrect.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value Pointer to store the read int64_t data. It cannot be null.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_READ_ERROR} if the read operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_ReadInt64(const OHIPCParcel *parcel, int64_t *value);

/**
 * @brief Writes a uint8_t value to an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_ReadUint8}.
 * <br>- Calling sequence: First call **OH_IPCParcel_WriteUint8()** to write data, and then call
 * {@link OH_IPCParcel_ReadUint8} to read data on the receiving device.
 * <br>- The size of data written cannot exceed the total size of serialized data for IPC(see
 * {@link OH_IPCParcel_Create}).
 *
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value uint8_t data value to be written, which is used for IPC data serialization.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_WRITE_ERROR} if the data write operation fails. </li>
 *         </ul>
 * @since 26.0.0
 */
int OH_IPCParcel_WriteUint8(OHIPCParcel *parcel, uint8_t value);

/**
 * @brief Reads a uint8_t value from an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_WriteUint8}.
 * <br>- If they are not used in pairs in the sequence in which data is written to the parcel, the read operation will
 * fail or the data will be incorrect.
 *
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value Pointer to store the read uint8_t data. It cannot be null.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_READ_ERROR} if the read operation fails. </li>
 *         </ul>
 * @since 26.0.0
 */
int OH_IPCParcel_ReadUint8(const OHIPCParcel *parcel, uint8_t *value);

/**
 * @brief Writes a uint16_t value to an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_ReadUint16}.
 * <br>- Calling sequence: First call **OH_IPCParcel_WriteUint16()** to write data, and then call
 * {@link OH_IPCParcel_ReadUint16} to read data on the receiving device.
 * <br>- The size of data written cannot exceed the total size of serialized data for IPC(see
 * {@link OH_IPCParcel_Create}).
 *
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value uint16_t data value to be written, which is used for IPC data serialization.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_WRITE_ERROR} if the data write operation fails. </li>
 *         </ul>
 * @since 26.0.0
 */
int OH_IPCParcel_WriteUint16(OHIPCParcel *parcel, uint16_t value);

/**
 * @brief Reads a uint16_t value from an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_WriteUint16}.
 * <br>- If they are not used in pairs in the sequence in which data is written to the parcel, the read operation will
 * fail or the data will be incorrect.
 *
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value Pointer to store the read uint16_t data. It cannot be null.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_READ_ERROR} if the read operation fails. </li>
 *         </ul>
 * @since 26.0.0
 */
int OH_IPCParcel_ReadUint16(const OHIPCParcel *parcel, uint16_t *value);

/**
 * @brief Writes a uint32_t value to an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_ReadUint32}.
 * <br>- Calling sequence: First call **OH_IPCParcel_WriteUint32()** to write data, and then call
 * {@link OH_IPCParcel_ReadUint32} to read data on the receiving device.
 * <br>- The size of data written cannot exceed the total size of serialized data for IPC(see
 * {@link OH_IPCParcel_Create}).
 *
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value uint32_t data value to be written, which is used for IPC data serialization.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_WRITE_ERROR} if the data write operation fails. </li>
 *         </ul>
 * @since 26.0.0
 */
int OH_IPCParcel_WriteUint32(OHIPCParcel *parcel, uint32_t value);

/**
 * @brief Reads a uint32_t value from an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_WriteUint32}.
 * <br>- If they are not used in pairs in the sequence in which data is written to the parcel, the read operation will
 * fail or the data will be incorrect.
 *
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value Pointer to store the read uint32_t data. It cannot be null.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_READ_ERROR} if the read operation fails. </li>
 *         </ul>
 * @since 26.0.0
 */
int OH_IPCParcel_ReadUint32(const OHIPCParcel *parcel, uint32_t *value);

/**
 * @brief Writes a uint64_t value to an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_ReadUint64}.
 * <br>- Calling sequence: First call **OH_IPCParcel_WriteUint64()** to write data, and then call
 * {@link OH_IPCParcel_ReadUint64} to read data on the receiving device.
 * <br>- The size of data written cannot exceed the total size of serialized data for IPC(see
 * {@link OH_IPCParcel_Create}).
 *
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value uint64_t data value to be written, which is used for IPC data serialization.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_WRITE_ERROR} if the data write operation fails. </li>
 *         </ul>
 * @since 26.0.0
 */
int OH_IPCParcel_WriteUint64(OHIPCParcel *parcel, uint64_t value);

/**
 * @brief Reads a uint64_t value from an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_WriteUint64}.
 * <br>- If they are not used in pairs in the sequence in which data is written to the parcel, the read operation will
 * fail or the data will be incorrect.
 *
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value Pointer to store the read uint64_t data. It cannot be null.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_READ_ERROR} if the read operation fails. </li>
 *         </ul>
 * @since 26.0.0
 */
int OH_IPCParcel_ReadUint64(const OHIPCParcel *parcel, uint64_t *value);

/**
 * @brief Writes a float value to an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_ReadFloat}.
 * <br>- Calling sequence: First call **OH_IPCParcel_WriteFloat()** to write data, and then call
 * {@link OH_IPCParcel_ReadFloat} to read data on the receiving device.
 * <br>- The size of data written cannot exceed the total size of serialized data for IPC(see
 * {@link OH_IPCParcel_Create}).
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value float data value to be written, which is used for IPC data serialization.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_WRITE_ERROR} if the data write operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_WriteFloat(OHIPCParcel *parcel, float value);

/**
 * @brief Reads a float value from an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_WriteFloat}.
 * <br>- If they are not used in pairs in the sequence in which data is written to the parcel, the read operation will
 * fail or the data will be incorrect.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value Pointer to store the read float data. It cannot be null.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_READ_ERROR} if the read operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_ReadFloat(const OHIPCParcel *parcel, float *value);

/**
 * @brief Writes a double value to an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_ReadDouble}.
 * <br>- Calling sequence: First call **OH_IPCParcel_WriteDouble()** to write data, and then call
 * {@link OH_IPCParcel_ReadDouble} to read data on the receiving device.
 * <br>- The size of data written cannot exceed the total size of serialized data for IPC(see
 * {@link OH_IPCParcel_Create}).
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value double data value to be written, which is used for IPC data serialization.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_WRITE_ERROR} if the data write operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_WriteDouble(OHIPCParcel *parcel, double value);

/**
 * @brief Reads a double value from an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_WriteDouble}.
 * <br>- If they are not used in pairs in the sequence in which data is written to the parcel, the read operation will
 * fail or the data will be incorrect.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param value Pointer to store the read double data. It cannot be null.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_READ_ERROR} if the read operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_ReadDouble(const OHIPCParcel *parcel, double *value);

/**
 * @brief Writes a string including a string terminator to an {@link OHIPCParcel} object.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_ReadString}.
 * <br>- Calling sequence: First call **OH_IPCParcel_WriteString()** to write data, and then call
 * {@link OH_IPCParcel_ReadString} to read data on the receiving device.
 * <br>- The size of data written cannot exceed the total size of serialized data for IPC(see
 * {@link OH_IPCParcel_Create}).
 * <br>- The string data is serialized and stored in the **Parcel** object. No manual memory management is required by
 * the caller.
 * <br>- Note: The string must be encoded in valid UTF-8 or ASCII.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param str Pointer to the string to write, which is used for string data transmission in IPC communication. It
 *     cannot be null. The length range is [0, 204800], in bytes, excluding the null terminator.
 *     The length of the data that is actually written is 1 byte longer.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_WRITE_ERROR} if the data write operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_WriteString(OHIPCParcel *parcel, const char *str);

/**
 * @brief Reads a string from an {@link OHIPCParcel} object. You can obtain the length of the string from **strlen**.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_WriteString}.
 * <br>- If they are not used in pairs in the sequence in which data is written to the parcel, the read operation will
 * fail or the data will be incorrect.
 * <br>- The memory of the returned string is managed by the **Parcel** object, so the caller does not need to free it.
 * <br>- The validity of the string is bound to the **Parcel** object. Once the object is destroyed, the string becomes
 * invalid.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @return <ul>
 *         <li>Returns the address of the string read if the operation is successful; returns **NULL** if the operation
 *         fails or invalid parameters are found. </li>
 *         </ul>
 * @since 12
 */
const char* OH_IPCParcel_ReadString(const OHIPCParcel *parcel);

/**
 * @brief Writes data of the specified length from the memory to an {@link OHIPCParcel} object. This function is
 * commonly used in scenarios such as writing binary data, image data, custom structures, and shared memory
 * content.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_ReadBuffer}.
 * <br>- Calling sequence: First call **OH_IPCParcel_WriteBuffer()** to write data, and then call
 * {@link OH_IPCParcel_ReadBuffer} to read data on the receiving device.
 * <br>- The size of data written cannot exceed the total size of serialized data for IPC(see
 * {@link OH_IPCParcel_Create}).
 * <br>- The memory data is serialized and stored in the **Parcel** object.
 * <br>- The buffer must have sufficient memory space allocated in advance, and the memory must be valid. If this
 * parameter is null, a parameter error is returned.
 * <br>- After the write operation is completed, the buffer memory is managed by the caller, and the parcel stores a
 * data copy. The caller can release the buffer.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param buffer Start address of the data buffer to be written. It cannot be null. Sufficient memory space must be
 *     allocated for the buffer in advance.
 * @param len Length of the data to be written, in bytes. The value range is
 *     [1, available writable bytes of the parcel].
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_WRITE_ERROR} if the data write operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_WriteBuffer(OHIPCParcel *parcel, const uint8_t *buffer, int32_t len);

/**
 * @brief Reads memory information of the specified length from an {@link OHIPCParcel} object. This function is commonly
 * used in scenarios such as reading binary data, image data, custom structures, and shared memory content.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_WriteBuffer}.
 * <br>- If they are not used in pairs in the sequence in which data is written to the parcel, the read operation will
 * fail or the data will be incorrect.
 * <br>- This function returns a pointer to the internal data of the **Parcel** object.
 * <br>- The returned memory is managed by the **Parcel** object, so the caller does not need to free it.
 * <br>- Lifecycle: The data validity is bound to the **Parcel** object. After the object is destroyed, the data becomes
 * invalid.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param len Length of data to be read, in bytes. The value range is
 *     [0, the number of remaining readable bytes in the parcel].
 * @return <ul>
 *         <li>Returns the memory address read if the operation is successful; returns **NULL** if invalid parameters
 *         are found or **len** exceeds the readable length of **parcel**. </li>
 *         </ul>
 * @since 12
 */
const uint8_t* OH_IPCParcel_ReadBuffer(const OHIPCParcel *parcel, int32_t len);

/**
 * @brief Writes an {@link OHIPCRemoteStub} object to an {@link OHIPCParcel} object. This function is commonly used in
 * scenarios such as passing service objects across processes, implementing remote calls in an IPC server,
 * and sharing service objects.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_ReadRemoteStub}.
 * <br>- Calling sequence: First call **OH_IPCParcel_WriteRemoteStub()** to write the **Stub** object, and then call
 * {@link OH_IPCParcel_ReadRemoteStub} to read it on the receiving device.
 * <br>- The size of data written cannot exceed the total size of serialized data for IPC(see
 * {@link OH_IPCParcel_Create}).
 * <br>- The reference information of the {@link OHIPCRemoteStub} object is written into the {@link OHIPCParcel} object,
 * and the write position is automatically advanced.
 * <br>- The reference information of the **Stub** object is serialized and stored.
 * <br>- Object validity: **stub** must not be null and must be a valid pointer to an {@link OHIPCRemoteStub} object;
 * otherwise, a parameter error is returned.
 * <br>- Reference management: After the write operation, the reference count of the **Stub** object increases. Ensure
 * that the lifecycle of the **Stub** object is long enough.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param stub Pointer to the **OHIPCRemoteStub** object to write. It cannot be null.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_WRITE_ERROR} if the data write operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_WriteRemoteStub(OHIPCParcel *parcel, const OHIPCRemoteStub *stub);

/**
 * @brief Reads the {@link OHIPCRemoteStub} object from an {@link OHIPCParcel} object. This function is commonly used in
 * scenarios such as receiving service objects across processes, implementing remote calls in an IPC server,
 * and sharing service objects.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_WriteRemoteStub}.
 * <br>- If they are not used in pairs in the sequence in which data is written to the parcel, the receiving device will
 * fail to obtain the correct reference to the **Stub** object, affecting the establishment of IPC.
 * <br>- The reference information of the **Stub** object is read from the current read position. The read position is
 * automatically moved backward.
 * <br>- The pointer to the {@link OHIPCRemoteStub} object is returned.
 * <br>- The lifecycle of the pointer to the **Stub** object is managed by the IPC framework. The caller does not need
 * to manually destroy it. Ensure that the corresponding **Parcel** object is valid during use.
 * <br>- On the receiving device, use this method to obtain the **Stub** object passed by the server to establish IPC.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @return <ul>
 *         <li>Returns the pointer to the **OHIPCRemoteStub** object if the operation is successful; returns **NULL**
 *         otherwise. </li>
 *         </ul>
 * @since 12
 */
OHIPCRemoteStub* OH_IPCParcel_ReadRemoteStub(const OHIPCParcel *parcel);

/**
 * @brief Writes an {@link OHIPCRemoteProxy} object to an {@link OHIPCParcel} object. This function is commonly used in
 * scenarios such as passing proxy objects across processes, implementing remote calls in an IPC client,
 * and sharing proxy objects.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_ReadRemoteProxy}.
 * <br>- Calling sequence: First call **OH_IPCParcel_WriteRemoteProxy()** to write the **Proxy** object, and then call
 * {@link OH_IPCParcel_ReadRemoteProxy}
 * to read it on the receiving device.
 * <br>- The size of data written cannot exceed the total size of serialized data for IPC(see
 * {@link OH_IPCParcel_Create}).
 * <br>- This function writes the reference information of the {@link OHIPCRemoteProxy} object to the
 * {@link OHIPCParcel} object.
 * <br>- The reference information of the **Proxy** object is serialized and stored.
 * <br>- Object validity: **proxy** must not be null and must be a valid pointer to an {@link OHIPCRemoteProxy} object;
 * otherwise, a parameter error is returned.
 * <br>- Reference management: After the write operation, the reference count of the **Proxy** object increases. Ensure
 * that the lifecycle of the **Proxy** object is long enough.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param proxy Pointer to the **OHIPCRemoteProxy** object to write. It cannot be null.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_WRITE_ERROR} if the data write operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_WriteRemoteProxy(OHIPCParcel *parcel, const OHIPCRemoteProxy *proxy);

/**
 * @brief Reads the {@link OHIPCRemoteProxy} object from an {@link OHIPCParcel} object. This function is commonly used
 * in scenarios such as receiving proxy objects across processes, implementing remote calls in an IPC client,
 * and sharing proxy objects.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_WriteRemoteProxy}.
 * <br>- If the functions are not called in the correct sequence or the calls are not properly paired, the receiving
 * device may fail to correctly obtain the reference to the **Proxy** object, which will affect the establishment of
 * IPC.
 * <br>- The reference information of the **Proxy** object is read from the current read position.
 * <br>- The pointer to the {@link OHIPCRemoteProxy} object is returned.
 * <br>- The lifecycle of the pointer to the **Proxy** object is managed by the IPC framework. The caller does not need
 * to manually destroy it. Ensure that the corresponding **Parcel** object is valid during use.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @return <ul>
 *         <li>Returns the pointer to the **OHIPCRemoteProxy** object if the operation is successful; returns **NULL**
 *         otherwise. </li>
 *         </ul>
 * @since 12
 */
OHIPCRemoteProxy* OH_IPCParcel_ReadRemoteProxy(const OHIPCParcel *parcel);

/**
 * @brief Writes a file descriptor to an {@link OHIPCParcel} object. This function is commonly used in scenarios such as
 * passing file handles across processes, shared memory file descriptors, and pipe file descriptors.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_ReadFileDescriptor}.
 * <br>- Calling sequence: First call **OH_IPCParcel_WriteFileDescriptor()** to write the file descriptor,
 * and then call {@link OH_IPCParcel_ReadFileDescriptor} to read it on the receiving device.
 * <br>- The size of data written cannot exceed the total size of serialized data for IPC(see
 * {@link OH_IPCParcel_Create}).
 * <br>- This function writes a copy of the file descriptor to the {@link OHIPCParcel} object.
 * <br>- The file descriptor information is serialized and stored.
 * <br>- File descriptor validity: **fd** must be a valid non-negative integer.
 * <br>- Resource management: After the write operation is complete, the original file descriptor is still managed by
 * the caller and needs to be closed by the caller.
 * <br>- Permission transfer: The file descriptor obtained by the receiving device inherits the access permission of the
 * original file descriptor.
 * <br>- System restriction: File descriptor transfer is subject to system restriction, and some special file
 * descriptors may not be transferred.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param fd File descriptor to write. The value must be a valid file descriptor, which is a non-negative integer.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_WRITE_ERROR} if the data write operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_WriteFileDescriptor(OHIPCParcel *parcel, int32_t fd);

/**
 * @brief Reads a file descriptor from an {@link OHIPCParcel} object. This function is commonly used in scenarios such
 * as receiving file handles across processes, shared memory file descriptors, and pipe file descriptors.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_WriteFileDescriptor}.
 * <br>- If the functions are not called in sequence or the calls are not properly paired, the receiving device cannot
 * obtain the correct file descriptor, affecting cross-process file sharing and access.
 * <br>- A new valid file descriptor is returned.
 * <br>- The new file descriptor points to the same resource as the original file and inherits the access permissions of
 * the original file descriptor.
 * <br>- The read file descriptor must be managed by the receiver and closed after use.
 * <br>- The returned file descriptor should be checked for validity (non-negative value).
 * <br>- The lifecycle of the file descriptor is independent of the **Parcel** object.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param fd Pointer to the file descriptor to read. It cannot be NULL. Before reading the file descriptor, ensure
 *     that valid file descriptor data has been written to the parcel.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_READ_ERROR} if the read operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_ReadFileDescriptor(const OHIPCParcel *parcel, int32_t *fd);

/**
 * @brief Appends data to an {@link OHIPCParcel} object. This function is commonly used in scenarios such as merging
 * data from multiple parcels, packet assembly, and merging data written in segments.
 * <br>- The data from the source {@link OHIPCParcel} object(specified by **data**) is copied and appended to the
 * current write position of the target {@link OHIPCParcel} object(specified by **parcel**).
 * <br>- The read position and the content of the source {@link OHIPCParcel} object remain unchanged.
 * <br>- The size of appended data cannot exceed the total size of serialized data for IPC(see
 * {@link OH_IPCParcel_Create}).
 * <br>- The memory for the appended data is managed by the target {@link OHIPCParcel} object.
 * <br>- Neither the **parcel** nor the **data** parameter can be null. Otherwise, a parameter error is returned.
 * <br>- Both parameters must be valid objects created by {@link OH_IPCParcel_Create}.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param data Pointer to data source **OHIPCParcel** object. It cannot be null.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_WRITE_ERROR} if the operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_Append(OHIPCParcel *parcel, const OHIPCParcel *data);

/**
 * @brief Writes an interface token to an {@link OHIPCParcel} object for interface identity verification. This function
 * is commonly used in security verification scenarios in IPC, such as preventing malicious processes from sending
 * forged requests, ensuring that messages are sent to the correct service API, and distinguishing different API calls
 * in multi-API services.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_ReadInterfaceToken}.
 * <br>- Calling sequence: Call **OH_IPCParcel_WriteInterfaceToken()** to write the interface token, and then call
 * {@link OH_IPCParcel_ReadInterfaceToken} on the receiving device to read and verify it.
 * <br>- The size of data written cannot exceed the total size of serialized data for IPC(see
 * {@link OH_IPCParcel_Create}).
 * <br>- The interface token data is serialized and stored in the **Parcel** object.
 * <br>- You are advised to write the interface token before writing other request data.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param token Pointer to the interface token to write. It cannot be null. The interface token is usually the fully
 *     qualified name or a unique identifier string of an interface, and is used for interface identity verification.
 *     The string
 *     length is in the range of (0, remaining writable space of the parcel], in bytes.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_WRITE_ERROR} if the data write operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_WriteInterfaceToken(OHIPCParcel *parcel, const char *token);

/**
 * @brief Reads an interface token from an {@link OHIPCParcel} object for interface identity verification.
 * <br>- This function must be used in pairs with {@link OH_IPCParcel_WriteInterfaceToken}.
 * <br>- If the functions are not called in the correct sequence or are not used in pairs, the interface identity
 * verification will fail, and the request may be rejected or sent to the wrong interface.
 * <br>- You are advised to verify the interface token before processing requests.
 * <br>- The memory for **token** is allocated by the allocator provided by the user, which must be freed after use.
 * <br>- Even if the function call fails, you should still check whether **token** is not null and release it after use.
 * Otherwise, memory leaks may occur.
 * <br>- The address and length of the interface token are returned.
 *
 * @syscap SystemCapability.Communication.IPC.Core
 * @param parcel Pointer to the target **OHIPCParcel** object. It cannot be null.
 * @param token Pointer to the address of the memory for storing the interface token. The memory is allocated by the
 *     allocator provided by the user and needs to be released. This pointer cannot be null.
 * @param len Pointer to the length of the interface token read, including the terminator, in bytes. It cannot be null.
 * @param allocator Memory allocator specified by the user for allocating memory for **token**. It cannot be null.
 * @return <ul>
 *         <li>Returns {@link OH_IPC_SUCCESS} if the operation is successful.</li>
 *         <li>Returns {@link OH_IPC_CHECK_PARAM_ERROR} if invalid parameters are found.</li>
 *         <li>Returns {@link OH_IPC_PARCEL_READ_ERROR} if the read operation fails. </li>
 *         </ul>
 * @since 12
 */
int OH_IPCParcel_ReadInterfaceToken(const OHIPCParcel *parcel, char **token, int32_t *len,
    OH_IPC_MemAllocator allocator);

#ifdef __cplusplus
}
#endif

/** @} */
#endif
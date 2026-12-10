/*
 * Copyright (c) 2022-2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * @addtogroup HuksParamSetApi
 * @{
 *
 * @brief Declares the key management APIs supported by Universal Keystore Kit(HUKS) parameter sets. The APIs can be
 * used for lifecycle management such as initializing parameter sets, adding a parameter, constructing a parameter set,
 * and releasing a parameter set.
 * They can also be used to obtain parameters, copy parameter sets, and check parameter validity.
 *
 * @since 9
 */

/**
 * @file native_huks_param.h
 *
 * @brief Provides APIs for constructing, using, and destroying a parameter set.
 *
 * @syscap SystemCapability.Security.Huks.Core
 * @include <huks/native_huks_param.h>
 * @library libhuks_ndk.z.so
 * @kit UniversalKeystoreKit
 * @since 9
 */

#ifndef NATIVE_HUKS_PARAM_H
#define NATIVE_HUKS_PARAM_H

#include "native_huks_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initializes a parameter set and allocates the default available memory space. The initialized parameter set
 * needs to be released by using {@link OH_Huks_FreeParamSet}.
 * To add parameters to a parameter set, you need to use {@link OH_Huks_AddParams} to add parameters and use
 * {@link OH_Huks_BuildParamSet} to construct the parameter set.
 *
 * @param paramSet [out] Pointer to the parameter set to initialize. The value cannot be null.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: Initialization successful. </li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014: Insufficient memory. </li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401: Invalid **paramSet**. </li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_InitParamSet(struct OH_Huks_ParamSet **paramSet);

/**
 * @brief Adds parameters to a parameter set. After the parameters are added, use {@link OH_Huks_BuildParamSet} to
 * construct a parameter set.
 *
 * @param paramSet [in,out] Pointer to the parameter set to which parameters are to be added. The parameter set must
 *     be initialized using {@link OH_Huks_InitParamSet}. The value cannot be null.
 * @param params [in] Pointer to the array of parameters to add. The value cannot be null.
 * @param paramCnt [in] Number of parameters to add.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: Operation successful. </li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401: **params** is null or **paramSet** is invalid. </li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_AddParams(struct OH_Huks_ParamSet *paramSet,
    const struct OH_Huks_Param *params, uint32_t paramCnt);

/**
 * @brief Constructs a parameter set. After {@link OH_Huks_InitParamSet} is called to initialize the parameter set and
 * {@link OH_Huks_AddParams} is called to add parameters, serialize the parameter set
 * and copy the data of the BLOB type to the adjacent memory area at the end of the **paramSet** structure.
 *
 * @param paramSet [in,out] Double pointer to the parameter set to construct. The value cannot be null.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: Operation successful. </li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401: Invalid **paramSet**. </li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014: Insufficient memory. </li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_BuildParamSet(struct OH_Huks_ParamSet **paramSet);

/**
 * @brief Frees a parameter set. This function frees the memory allocated by {@link OH_Huks_InitParamSet}.
 *
 * @param paramSet [in,out] Pointer to the parameter set to free. If this parameter is null, no operation is performed.
 * @since 9
 */
void OH_Huks_FreeParamSet(struct OH_Huks_ParamSet **paramSet);

/**
 * @brief Copies a parameter set (deep copy).
 *
 * @param fromParamSet [in] Pointer to the parameter set to copy. The value cannot be null.
 * @param fromParamSetSize [in] Size of the memory occupied by the parameter set to copy, in bytes.
 * @param paramSet [out] Double pointer to the new parameter set generated. The value cannot be null.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: Operation successful. </li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401: **fromParamSet**, **fromParamSetSize**, or **paramSet** is invalid.
 *     </li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014: Insufficient memory. </li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_CopyParamSet(const struct OH_Huks_ParamSet *fromParamSet,
    uint32_t fromParamSetSize, struct OH_Huks_ParamSet **paramSet);

/**
 * @brief Obtains a parameter from a parameter set.
 *
 * @param paramSet [in] Pointer to the parameter set. The value cannot be null.
 * @param tag [in] Tag value of the parameter to be obtained.
 * @param param [out] Double pointer to the obtained parameter. The value cannot be null.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: Operation successful. </li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401: The **paramSet** or **param** parameter is invalid, or the **param**
 *     parameter is not in the **paramSet**. </li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_GetParam(const struct OH_Huks_ParamSet *paramSet, uint32_t tag,
    struct OH_Huks_Param **param);

/**
 * @brief Refreshes data of the {@link OH_Huks_Blob} type in a parameter set.
 *
 * @param paramSet [in,out] Pointer to the parameter set. The value cannot be null.
 * @param isCopy [in] If the value is **true**, the address of the {@link OH_Huks_Blob} data is refreshed and copied
 *     to the parameter set. If the value is **false**, only the address of the {@link OH_Huks_Blob} data is refreshed.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: Operation successful. </li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401: Invalid **paramSet**. </li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014: Insufficient memory. </li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_FreshParamSet(struct OH_Huks_ParamSet *paramSet, bool isCopy);

/**
 * @brief Checks whether the tags in a parameter set are valid and unique.
 *
 * @param paramSet [in] Pointer to the parameter set. The value cannot be null.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: All tags in **paramSet** are valid. </li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401: **paramSet** is invalid, or the parameter set contains invalid,
 *     duplicate, or incorrect tags. </li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_IsParamSetTagValid(const struct OH_Huks_ParamSet *paramSet);

/**
 * @brief Checks whether a parameter set is of the valid size.
 *
 * @param paramSet [in] Pointer to the parameter set. The value cannot be null.
 * @param size [in] Memory size occupied by the parameter set, in bytes.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: The size of the parameter set is valid. </li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401: Invalid **paramSet**. </li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_IsParamSetValid(const struct OH_Huks_ParamSet *paramSet, uint32_t size);

/**
 * @brief Checks whether two parameters are the same.
 *
 * @param baseParam [in] Pointer to the first parameter to compare. The value cannot be null.
 * @param param [in] Pointer to the second parameter to compare. The value cannot be null.
 * @return Possible error codes (**errorCode**): <ul>
 *     <li>OH_HUKS_SUCCESS 0: The two parameters to be compared are the same. </li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401: One of the parameters is invalid, the parameters do not match, or
 *     there is an invalid tag in the parameters. </li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_CheckParamMatch(const struct OH_Huks_Param *baseParam, const struct OH_Huks_Param *param);

/**
 * @brief Destroy a key alias set.
 *
 * @param keyAliasSet [in] Pointer to the key alias set to be destroyed. If this parameter is null, no operation is
 *     performed.
 * @since 20
 */
void OH_Huks_FreeKeyAliasSet(struct OH_Huks_KeyAliasSet *keyAliasSet);

#ifdef __cplusplus
}
#endif

/** @} */
#endif /* NATIVE_HUKS_PARAM_H */
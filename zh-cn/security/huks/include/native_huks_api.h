/*
 * Copyright (c) 2022-2025 Huawei Device Co., Ltd.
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
 * @addtogroup HuksKeyApi
 * @{
 *
 * @brief 描述OpenHarmony通用密钥库（Universal Keystore Kit，HUKS）提供的能力，包括面向应用的密钥管理和
 *    密码运算能力。HUKS管理的密钥可以由应用导入，也可以通过调用HUKS接口生成。
 *
 * @since 9
 */

/**
 * @file native_huks_api.h
 *
 * @brief 声明用于访问HUKS的API。
 *
 * @syscap SystemCapability.Security.Huks.Core
 *
 * @include <huks/native_huks_api.h>
 * @library libhuks_ndk.z.so
 * @kit UniversalKeystoreKit
 * @since 9
 */
#ifndef NATIVE_HUKS_API_H
#define NATIVE_HUKS_API_H
#include "native_huks_type.h"
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 获取当前HUKS SDK版本号。
 *
 * @param sdkVersion [out] 用于存放获取到的版本信息（字符串格式）。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401：sdkVersion或者sdkVersion->data是null，或者sdkVersion->size太小。</li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_GetSdkVersion(struct OH_Huks_Blob *sdkVersion);

/**
 * @brief 生成密钥。
 *
 * @param keyAlias [in] 要生成的密钥的别名，需要保证业务所在进程内唯一，否则会发生覆盖。不能为NULL。
 * @param paramSetIn [in] 生成密钥的属性信息的参数集。不能为NULL。
 * @param paramSetOut [out] 若生成的是临时密钥，此参数存放密钥数据，此时不能为NULL；若生成的是非临时密钥，
 *     此参数不使用，可以为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401：参数keyAlias、paramSetIn、paramSetOut存在无效参数。</li>
 *     <li>OH_HUKS_ERR_CODE_FEATURE_NOT_SUPPORTED 12000001：暂不支持该功能。</li>
 *     <li>OH_HUKS_ERR_CODE_MISSING_CRYPTO_ALG_ARGUMENT 12000002：获取密钥参数失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_CRYPTO_ALG_ARGUMENT 12000003：密钥参数无效。</li>
 *     <li>OH_HUKS_ERR_CODE_FILE_OPERATION_FAIL 12000004：删除或者写文件失败。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_CRYPTO_FAIL 12000006：加密引擎失败。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：密钥文件不存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_CALL_SERVICE_FAILED 12000015：连接用户IAM失败。</li>
 *     <li>OH_HUKS_ERR_CODE_DEVICE_PASSWORD_UNSET 12000016：需要设备密码但没有设置。</li>
 *     <li>OH_HUKS_ERR_CODE_KEY_ALREADY_EXIST 12000017：（API 20新增）同名密钥已存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：（API 23新增）通过访问群组标签指定的群组名无效。</li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_GenerateKeyItem(const struct OH_Huks_Blob *keyAlias,
    const struct OH_Huks_ParamSet *paramSetIn, struct OH_Huks_ParamSet *paramSetOut);

/**
 * @brief 导入明文密钥。
 *
 * @param keyAlias [in] 待导入密钥的别名，需要保证业务所在进程内唯一，否则会发生覆盖。不能为NULL。
 * @param paramSet [in] 待导入密钥的属性参数。不能为NULL。
 * @param key [in] 待导入密钥数据，需符合HUKS的格式要求。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401：参数keyAlias、paramSet、key存在无效参数。</li>
 *     <li>OH_HUKS_ERR_CODE_FEATURE_NOT_SUPPORTED 12000001：暂不支持该功能。</li>
 *     <li>OH_HUKS_ERR_CODE_MISSING_CRYPTO_ALG_ARGUMENT 12000002：获取密钥参数失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_CRYPTO_ALG_ARGUMENT 12000003：密钥参数无效。</li>
 *     <li>OH_HUKS_ERR_CODE_FILE_OPERATION_FAIL 12000004：删除或者写文件失败。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_CALL_SERVICE_FAILED 12000015：连接用户IAM失败。</li>
 *     <li>OH_HUKS_ERR_CODE_KEY_ALREADY_EXIST 12000017：（API 20新增）同名密钥已存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：（API 23新增）通过访问群组标签指定的群组名无效。</li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_ImportKeyItem(const struct OH_Huks_Blob *keyAlias,
    const struct OH_Huks_ParamSet *paramSet, const struct OH_Huks_Blob *key);

/**
 * @brief 导入密文密钥。
 *
 * @param keyAlias [in] 待导入密钥的别名，需要保证业务所在进程内唯一，否则会发生覆盖。不能为NULL。
 * @param wrappingKeyAlias [in] 密钥别名，该别名对应的密钥必须已存在，用于执行密钥协商或解密数字信封，协商或解密出的密钥进而用于解密待导入密钥。不能为NULL。
 * @param paramSet [in] 待导入加密密钥的属性参数。不能为NULL。
 * @param wrappedKeyData [in] 需要导入的加密的密钥数据，需要符合HUKS定义的格式，具体见{@link OH_Huks_AlgSuite}。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401：参数keyAlias、wrappingKeyAlias、paramSet、wrappedKeyData存在无效参数。</li>
 *     <li>OH_HUKS_ERR_CODE_FEATURE_NOT_SUPPORTED 12000001：暂不支持该功能。</li>
 *     <li>OH_HUKS_ERR_CODE_MISSING_CRYPTO_ALG_ARGUMENT 12000002：获取密钥参数失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_CRYPTO_ALG_ARGUMENT 12000003：密钥参数无效。</li>
 *     <li>OH_HUKS_ERR_CODE_FILE_OPERATION_FAIL 12000004：删除或者写文件失败。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_CRYPTO_FAIL 12000006：加密引擎失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_CALL_SERVICE_FAILED 12000015：连接用户IAM失败。</li>
 *     <li>OH_HUKS_ERR_CODE_KEY_ALREADY_EXIST 12000017：（API 20新增）同名密钥已存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：（API 23新增）通过访问群组标签指定的群组名无效。</li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_ImportWrappedKeyItem(const struct OH_Huks_Blob *keyAlias,
    const struct OH_Huks_Blob *wrappingKeyAlias, const struct OH_Huks_ParamSet *paramSet,
    const struct OH_Huks_Blob *wrappedKeyData);

/**
 * @brief 导出公钥。
 *
 * @param keyAlias [in] 待导出公钥的密钥别名，应与所用密钥生成时使用的别名相同。不能为NULL。
 * @param paramSet [in] 导出公钥需要的属性参数。若无需附加参数，可传入NULL。
 * @param key [out] 存放导出的公钥。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401：参数keyAlias、paramSet、key存在无效参数。</li>
 *     <li>OH_HUKS_ERR_CODE_FEATURE_NOT_SUPPORTED 12000001：暂不支持该功能。</li>
 *     <li>OH_HUKS_ERR_CODE_MISSING_CRYPTO_ALG_ARGUMENT 12000002：获取密钥参数失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_CRYPTO_ALG_ARGUMENT 12000003：密钥参数无效。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：密钥文件不存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：（API 23新增）通过访问群组标签指定的群组名无效。</li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_ExportPublicKeyItem(const struct OH_Huks_Blob *keyAlias,
    const struct OH_Huks_ParamSet *paramSet, struct OH_Huks_Blob *key);

/**
 * @brief 删除密钥。
 *
 * @param keyAlias [in] 待删除密钥的别名，应与密钥生成时使用的别名相同。不能为NULL。
 * @param paramSet [in] 删除密钥需要的属性参数。若无需附加参数，可传入NULL，此时默认要删除的密钥存储等级为{@link OH_HUKS_AUTH_STORAGE_LEVEL_CE}。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401：参数keyAlias、paramSet存在无效参数。</li>
 *     <li>OH_HUKS_ERR_CODE_MISSING_CRYPTO_ALG_ARGUMENT 12000002：获取密钥参数失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_CRYPTO_ALG_ARGUMENT 12000003：密钥参数无效。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：密钥文件不存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：（API 23新增）通过访问群组标签指定的群组名无效。</li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_DeleteKeyItem(const struct OH_Huks_Blob *keyAlias,
    const struct OH_Huks_ParamSet *paramSet);

/**
 * @brief 获取密钥的属性集。
 *
 * @param keyAlias [in] 要获取参数集的密钥别名。不能为NULL。
 * @param paramSetIn [in] 要获取参数集需要的属性TAG。若无需附加参数，可传入NULL。
 * @param paramSetOut [out] 获取到的输出参数集。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401：参数keyAlias、paramSetIn、paramSetOut存在无效参数。</li>
 *     <li>OH_HUKS_ERR_CODE_FEATURE_NOT_SUPPORTED 12000001：暂不支持该功能。</li>
 *     <li>OH_HUKS_ERR_CODE_MISSING_CRYPTO_ALG_ARGUMENT 12000002：获取密钥参数失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_CRYPTO_ALG_ARGUMENT 12000003：密钥参数无效。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：密钥文件不存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：（API 23新增）通过访问群组标签指定的群组名无效。</li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_GetKeyItemParamSet(const struct OH_Huks_Blob *keyAlias,
    const struct OH_Huks_ParamSet *paramSetIn, struct OH_Huks_ParamSet *paramSetOut);

/**
 * @brief 判断密钥是否存在。
 *
 * @param keyAlias [in] 要查找的密钥的别名。不能为NULL。
 * @param paramSet [in] 查询密钥需要的属性TAG。若无需附加参数，可传入NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401：参数keyAlias、paramSet存在无效参数。</li>
 *     <li>OH_HUKS_ERR_CODE_MISSING_CRYPTO_ALG_ARGUMENT 12000002：获取密钥参数失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_CRYPTO_ALG_ARGUMENT 12000003：密钥参数无效。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：密钥文件不存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：（API 23新增）通过访问群组标签指定的群组名无效。</li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_IsKeyItemExist(const struct OH_Huks_Blob *keyAlias,
    const struct OH_Huks_ParamSet *paramSet);

/**
 * @brief 获取密钥证书链。该API仅面向系统应用开放。
 *
 * @permission ohos.permission.ATTEST_KEY [since 11] or ohos.permission.ENTERPRISE_ATTEST_KEY [since 26.1.0]
 *
 * @param keyAlias [in] 要获取证书的密钥的别名。不能为NULL。
 * @param paramSet [in] 获取密钥证书需要的参数。不能为NULL。
 * @param certChain [out] 存放输出的密钥证书链。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_PERMISSION_FAIL 201：权限检查失败，请先申请所需权限。</li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401：参数keyAlias、paramSet、certChain存在无效参数。</li>
 *     <li>OH_HUKS_ERR_CODE_FEATURE_NOT_SUPPORTED 12000001：暂不支持该功能。</li>
 *     <li>OH_HUKS_ERR_CODE_MISSING_CRYPTO_ALG_ARGUMENT 12000002：获取密钥参数失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_CRYPTO_ALG_ARGUMENT 12000003：密钥参数无效。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_CRYPTO_FAIL 12000006：加密引擎失败。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：密钥文件不存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：（API 23新增）通过访问群组标签指定的群组名无效。</li>
 *     </ul>
 * @since 9
 */
struct OH_Huks_Result OH_Huks_AttestKeyItem(const struct OH_Huks_Blob *keyAlias,
    const struct OH_Huks_ParamSet *paramSet, struct OH_Huks_CertChain *certChain);

/**
 * @brief 获取密钥证书链。这是一个涉及网络的耗时接口，调用方可以通过异步线程获取证书链。
 *
 * @param keyAlias [in] 要获取证书的密钥的别名。不能为NULL。
 * @param paramSet [in] 获取密钥证书需要的参数。不能为NULL。
 * @param certChain [out] 存放输出的密钥证书链。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401：参数keyAlias、paramSet、certChain存在无效参数。</li>
 *     <li>OH_HUKS_ERR_CODE_FEATURE_NOT_SUPPORTED 12000001：暂不支持该功能。</li>
 *     <li>OH_HUKS_ERR_CODE_MISSING_CRYPTO_ALG_ARGUMENT 12000002：获取密钥参数失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_CRYPTO_ALG_ARGUMENT 12000003：密钥参数无效。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_CRYPTO_FAIL 12000006：加密引擎失败。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：密钥文件不存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：（API 23新增）通过访问群组标签指定的群组名无效。</li>
 *     </ul>
 * @since 11
 */
struct OH_Huks_Result OH_Huks_AnonAttestKeyItem(const struct OH_Huks_Blob *keyAlias,
    const struct OH_Huks_ParamSet *paramSet, struct OH_Huks_CertChain *certChain);

/**
 * @brief 离线获取匿名密钥证书。离线密钥证明依赖于网络，用户需要定期连接网络使用该接口更新离线证书。 离线匿名密钥证明要求本地时间准确。否则，可能导致对端验证证书过期无法正常工作。
 *
 * @param keyAlias [in] 指向密钥别名的指针。不能为NULL。
 * @param paramSet [in] 获取证书链参数指针。不能为NULL。
 * @param certChain [out] 获取到的证书链指针。不能为NULL。
 * @return 可能的错误代码(**errorCode**):<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_NOT_SUPPORTED_API 801：不支持的功能。可能原因：
 *     1.硬件不支持该能力。
 *     2.芯片不支持该能力。
 *     3.不支持依赖的服务特性。</li>
 *     <li>OH_HUKS_ERR_CODE_FEATURE_NOT_SUPPORTED 12000001：算法模式不支持。</li>
 *     <li>OH_HUKS_ERR_CODE_FILE_OPERATION_FAIL 12000004：文件操作失败。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_CRYPTO_FAIL 12000006：加密引擎故障。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：密钥文件不存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：参数错误。可能原因：
 *     1.必填参数为空。
 *     2.参数类型错误。
 *     3.参数校验失败。
 *     4.访问组标记指定的组ID无效。</li>
 *     <li>OH_HUKS_ERR_CODE_BUSY 12000024：密钥管理扩展服务提供方或UKey中的资源正在被使用。</li>
 *     <li>OH_HUKS_ERR_CODE_NETWORK_UNAVAILABLE 12000027：网络不可用，请检查网络连接。</li>
 *     </ul>
 * @since 26.1.0
 */
struct OH_Huks_Result OH_Huks_AnonAttestKeyItemOffline(const struct OH_Huks_Blob *keyAlias,
    const struct OH_Huks_ParamSet *paramSet, struct OH_Huks_CertChain *certChain);

/**
 * @brief 接收异步匿名证明结果的回调函数指针。
 *
 * @param outOwnedCtxData [in] 指向调用方持有的用户自定义上下文数据的指针。HUKS把注册回调时传入的同一指针原样传给回调。该数据在回调触发前必须保持有效。若注册时传入NULL，该值也为NULL。
 * @param result [in] 表示异步操作执行结果的状态码，取值与{@link OH_Huks_AsyncAnonAttestKeyItem}返回值的说明相同。
 * @param outBorrowedCertChain [in] 指向异步生成的证书链结构的指针。该结构由HUKS持有，仅在回调执行期间有效，回调不得持有、修改或释放其指向的内容。证明失败时该值可以为NULL。
 * @since 26.1.0
 */
typedef void (*OH_Huks_AsyncAnonAttestCallback)(
    void *outOwnedCtxData, int32_t result, const struct OH_Huks_CertChain *outBorrowedCertChain);

/**
 * @brief 获取密钥的证书链。本接口对指定密钥异步执行匿名证明。这是一个涉及网络的耗时接口。
 *
 * @param keyAlias [in] 指向目标密钥别名的指针，不能为NULL。
 * @param paramSet [in] 获取证书链参数的指针，不能为NULL。
 * @param callback [in] 异步操作完成时调用的回调函数指针，不能为NULL。
 * @param ctxData [in] 指向调用方持有的用户自定义上下文数据的指针，原样传递给回调函数。HUKS不解析、不修改、不释放该数据。该数据在回调触发前必须保持有效，可以为NULL。
 * @return 可能的错误码（**errorCode**）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_FEATURE_NOT_SUPPORTED 12000001：该特性暂不支持。</li>
 *     <li>OH_HUKS_ERR_CODE_FILE_OPERATION_FAIL 12000004：文件操作失败。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_CRYPTO_FAIL 12000006：加密引擎故障。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：密钥文件不存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：访问组标签指定的组名无效。（API版本23新增）</li>
 *     </ul>
 * @since 26.1.0
 */
struct OH_Huks_Result OH_Huks_AsyncAnonAttestKeyItem(const struct OH_Huks_Blob *keyAlias,
    const struct OH_Huks_ParamSet *paramSet,
    const OH_Huks_AsyncAnonAttestCallback callback, void *ctxData);

/**
 * @brief 初始化密钥会话接口，并获取一个句柄（必选）和挑战值（可选）。需配合{@link OH_Huks_UpdateSession}、
 * {@link OH_Huks_FinishSession}接口使用，如果操作失败则调用{@link OH_Huks_AbortSession}接口中止会话。
 *
 * @param keyAlias [in] 操作的密钥的别名。不能为NULL。
 * @param paramSet [in] 初始化操作的密钥参数集合。不能为NULL。
 * @param handle [out] 密钥会话的句柄，后续其他操作时传入该句柄，包括{@link OH_Huks_UpdateSession}，
 *     {@link OH_Huks_FinishSession}，{@link OH_Huks_AbortSession}。不能为NULL。
 * @param token [out] 存放安全访问控制时传回的token。可以为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401：参数keyAlias、paramSet、handle、token存在无效参数。</li>
 *     <li>OH_HUKS_ERR_CODE_FEATURE_NOT_SUPPORTED 12000001：暂不支持该功能。</li>
 *     <li>OH_HUKS_ERR_CODE_MISSING_CRYPTO_ALG_ARGUMENT 12000002：获取密钥参数失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_CRYPTO_ALG_ARGUMENT 12000003：密钥参数无效。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_CRYPTO_FAIL 12000006：加密引擎失败。</li>
 *     <li>OH_HUKS_ERR_CODE_SESSION_LIMIT 12000010：已达最大会话限制。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：密钥文件不存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：（API 22新增）指定的aead长度无效或者通过访问群组标签指定的群组名无效。</li>
 *     <li>OH_HUKS_ERR_CODE_EXTERNAL_MODULE 12000020：（API 22新增）提供者或UKey内部执行失败。</li>
 *     <li>OH_HUKS_ERR_CODE_PIN_LOCKED 12000021：（API 22新增）PIN码被锁定。</li>
 *     <li>OH_HUKS_ERR_CODE_PIN_NO_AUTH 12000023：（API 22新增）PIN码未认证通过。</li>
 *     <li>OH_HUKS_ERR_CODE_BUSY 12000024：（API 22新增）提供者或UKey中的资源正在被使用。</li>
 *     </ul>
 * @see OH_Huks_UpdateSession
 * @see OH_Huks_FinishSession
 * @see OH_Huks_AbortSession
 * @since 9
 */
struct OH_Huks_Result OH_Huks_InitSession(const struct OH_Huks_Blob *keyAlias,
    const struct OH_Huks_ParamSet *paramSet, struct OH_Huks_Blob *handle, struct OH_Huks_Blob *token);

/**
 * @brief 分段添加密钥操作的数据并进行相应的密钥操作，输出处理数据。需要使用{@link OH_Huks_InitSession}接口生成的句柄来标识会话，操作完成需要调用
 * {@link OH_Huks_FinishSession}接口结束会话，如果操作失败则调用{@link OH_Huks_AbortSession}接口中止会话。
 *
 * @param handle [in] 密钥会话句柄，通过{@link OH_Huks_InitSession}接口生成。不能为NULL。
 * @param paramSet [in] 密钥操作对应的输入参数集。不能为NULL。
 * @param inData [in] 要处理的输入数据，如果数据过大，可分片多次调用。不能为NULL。
 * @param outData [out] 经过对应的密钥操作后输出的数据。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401：参数handle、paramSet、inData、outData存在无效参数。</li>
 *     <li>OH_HUKS_ERR_CODE_FEATURE_NOT_SUPPORTED 12000001：暂不支持该功能。</li>
 *     <li>OH_HUKS_ERR_CODE_MISSING_CRYPTO_ALG_ARGUMENT 12000002：获取密钥参数失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_CRYPTO_ALG_ARGUMENT 12000003：密钥参数无效。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_CRYPTO_FAIL 12000006：加密引擎失败。</li>
 *     <li>OH_HUKS_ERR_CODE_KEY_AUTH_PERMANENTLY_INVALIDATED 12000007：认证令牌已失效。</li>
 *     <li>OH_HUKS_ERR_CODE_KEY_AUTH_VERIFY_FAILED 12000008：认证令牌校验失败。</li>
 *     <li>OH_HUKS_ERR_CODE_KEY_AUTH_TIME_OUT 12000009：认证令牌超时。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：密钥文件不存在，或handle不存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_CREDENTIAL_NOT_EXIST 12000013：认证凭据不存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_DEVICE_PASSWORD_UNSET 12000016：需要设备密码但没有设置。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：（API 23新增）通过访问群组标签指定的群组名无效。</li>
 *     <li>OH_HUKS_ERR_CODE_EXTERNAL_MODULE 12000020：（API 22新增）提供者或UKey内部执行失败。</li>
 *     <li>OH_HUKS_ERR_CODE_PIN_LOCKED 12000021：（API 22新增）PIN码被锁定。</li>
 *     <li>OH_HUKS_ERR_CODE_PIN_NO_AUTH 12000023：（API 22新增）PIN码未认证通过。</li>
 *     <li>OH_HUKS_ERR_CODE_BUSY 12000024：（API 22新增）提供者或UKey中的资源正在被使用。</li>
 *     </ul>
 * @see OH_Huks_InitSession
 * @see OH_Huks_FinishSession
 * @see OH_Huks_AbortSession
 * @since 9
 */
struct OH_Huks_Result OH_Huks_UpdateSession(const struct OH_Huks_Blob *handle,
    const struct OH_Huks_ParamSet *paramSet, const struct OH_Huks_Blob *inData, struct OH_Huks_Blob *outData);

/**
 * @brief 结束密钥会话并进行相应的密钥操作，输出处理数据。需要使用{@link OH_Huks_InitSession}接口生成的句柄来标识会话，如果操作失败则调用
 * {@link OH_Huks_AbortSession}接口中止会话。
 *
 * @param handle [in] 密钥会话句柄，通过{@link OH_Huks_InitSession}接口生成。不能为NULL。
 * @param paramSet [in] 密钥操作对应的输入参数集。不能为NULL。
 * @param inData [in] 要处理的输入数据。不能为NULL。
 * @param outData [out] 经过对应的密钥操作后输出的数据。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401：参数handle、paramSet、inData、outData存在无效参数。</li>
 *     <li>OH_HUKS_ERR_CODE_FEATURE_NOT_SUPPORTED 12000001：暂不支持该功能。</li>
 *     <li>OH_HUKS_ERR_CODE_MISSING_CRYPTO_ALG_ARGUMENT 12000002：获取密钥参数失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_CRYPTO_ALG_ARGUMENT 12000003：密钥参数无效。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_CRYPTO_FAIL 12000006：加密引擎失败。</li>
 *     <li>OH_HUKS_ERR_CODE_KEY_AUTH_PERMANENTLY_INVALIDATED 12000007：认证令牌已失效。</li>
 *     <li>OH_HUKS_ERR_CODE_KEY_AUTH_VERIFY_FAILED 12000008：认证令牌校验失败。</li>
 *     <li>OH_HUKS_ERR_CODE_KEY_AUTH_TIME_OUT 12000009：认证令牌超时。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：密钥文件不存在，或handle不存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_CREDENTIAL_NOT_EXIST 12000013：认证凭据不存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_DEVICE_PASSWORD_UNSET 12000016：需要设备密码但没有设置。</li>
 *     <li>OH_HUKS_ERR_CODE_KEY_ALREADY_EXIST 12000017：（API 20新增）同名密钥已存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：（API 23新增）通过访问群组标签指定的群组名无效。</li>
 *     <li>OH_HUKS_ERR_CODE_EXTERNAL_MODULE 12000020：（API 22新增）提供者或UKey内部执行失败。</li>
 *     <li>OH_HUKS_ERR_CODE_PIN_LOCKED 12000021：（API 22新增）PIN码被锁定。</li>
 *     <li>OH_HUKS_ERR_CODE_PIN_NO_AUTH 12000023：（API 22新增）PIN码未认证通过。</li>
 *     <li>OH_HUKS_ERR_CODE_BUSY 12000024：（API 22新增）提供者或UKey中的资源正在被使用。</li>
 *     </ul>
 * @see OH_Huks_InitSession
 * @see OH_Huks_UpdateSession
 * @see OH_Huks_AbortSession
 * @since 9
 */
struct OH_Huks_Result OH_Huks_FinishSession(const struct OH_Huks_Blob *handle,
    const struct OH_Huks_ParamSet *paramSet, const struct OH_Huks_Blob *inData, struct OH_Huks_Blob *outData);

/**
 * @brief 取消密钥会话。需要使用{@link OH_Huks_InitSession}接口生成的句柄来标识会话，当{@link OH_Huks_InitSession}、
 * {@link OH_Huks_UpdateSession}、{@link OH_Huks_FinishSession}接口操作失败时，需要调用该接口中止会话。
 *
 * @param handle [in] 密钥会话句柄，通过{@link OH_Huks_InitSession}接口生成。不能为NULL。
 * @param paramSet [in] 取消密钥会话需要的输入参数集。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401：参数handle、paramSet存在无效参数。</li>
 *     <li>OH_HUKS_ERR_CODE_MISSING_CRYPTO_ALG_ARGUMENT 12000002：获取密钥参数失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_CRYPTO_ALG_ARGUMENT 12000003：密钥参数无效。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：密钥文件不存在，或handle不存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_CREDENTIAL_NOT_EXIST 12000013：认证凭据不存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：（API 23新增）通过访问群组标签指定的群组名无效。</li>
 *     <li>OH_HUKS_ERR_CODE_EXTERNAL_MODULE 12000020：（API 22新增）提供者或UKey内部执行失败。</li>
 *     <li>OH_HUKS_ERR_CODE_BUSY 12000024：（API 22新增）提供者或UKey中的资源正在被使用。</li>
 *     </ul>
 * @see OH_Huks_InitSession
 * @see OH_Huks_UpdateSession
 * @see OH_Huks_FinishSession
 * @since 9
 */
struct OH_Huks_Result OH_Huks_AbortSession(const struct OH_Huks_Blob *handle,
    const struct OH_Huks_ParamSet *paramSet);

/**
 * @brief 获取密钥别名集。
 *
 * @param paramSet [in] 获取密钥别名集需要的输入参数集。不能为NULL。
 * @param outData [out] 获取的密钥别名集，使用之后需要使用{@link OH_Huks_FreeKeyAliasSet}释放系统分配的内存。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_ILLEGAL_ARGUMENT 401：参数paramSet、outData存在无效参数。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：（API 23新增）通过访问群组标签指定的群组名无效。</li>
 *     </ul>
 * @since 20
 */
struct OH_Huks_Result OH_Huks_ListAliases(const struct OH_Huks_ParamSet *paramSet,
    struct OH_Huks_KeyAliasSet **outData);

/**
 * @brief 导出由特定密钥加密的封装密钥。
 *
 * @param keyAlias [in] 表示要导出的密钥别名。不能为NULL。
 * @param paramSet [in] 表示加密导出密钥的参数集。不能为NULL。
 * @param wrappedKey [out] 表示要导出的封装好的密钥。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_NOT_SUPPORTED_API 801：接口不支持。</li>
 *     <li>OH_HUKS_ERR_CODE_FILE_OPERATION_FAIL 12000004：删除或者写文件失败。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_ITEM_NOT_EXIST 12000011：密钥文件不存在。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：密钥别名、参数集或者封装密钥不合法。</li>
 *     </ul>
 * @since 20
 */
struct OH_Huks_Result OH_Huks_WrapKey(const struct OH_Huks_Blob *keyAlias, const struct OH_Huks_ParamSet *paramSet,
    struct OH_Huks_Blob *wrappedKey);

/**
 * @brief 导入由特定密钥加密的封装密钥。
 *
 * @param keyAlias [in] 表示要导入的密钥别名。在服务进程中，别名必须唯一。否则，密钥将被覆盖。不能为NULL。
 * @param paramSet [in] 表示加密导入密钥的参数集。不能为NULL。
 * @param wrappedKey [in] 表示要导入的封装好的密钥。不能为NULL。
 * @return 可能的返回码（errorCode）：<ul>
 *     <li>OH_HUKS_SUCCESS 0：操作成功。</li>
 *     <li>OH_HUKS_ERR_CODE_NOT_SUPPORTED_API 801：接口不支持。</li>
 *     <li>OH_HUKS_ERR_CODE_FILE_OPERATION_FAIL 12000004：删除或者写文件失败。</li>
 *     <li>OH_HUKS_ERR_CODE_COMMUNICATION_FAIL 12000005：IPC通信失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INTERNAL_ERROR 12000012：设备环境或输入参数异常。</li>
 *     <li>OH_HUKS_ERR_CODE_INSUFFICIENT_MEMORY 12000014：内存不足。</li>
 *     <li>OH_HUKS_ERR_CODE_CALL_SERVICE_FAILED 12000015：连接用户IAM失败。</li>
 *     <li>OH_HUKS_ERR_CODE_INVALID_ARGUMENT 12000018：密钥别名、参数集或者封装密钥不合法。</li>
 *     </ul>
 * @since 20
 */
struct OH_Huks_Result OH_Huks_UnwrapKey(const struct OH_Huks_Blob *keyAlias, const struct OH_Huks_ParamSet *paramSet,
    struct OH_Huks_Blob *wrappedKey);
#ifdef __cplusplus
}
#endif

/** @} */
#endif /* NATIVE_HUKS_API_H */
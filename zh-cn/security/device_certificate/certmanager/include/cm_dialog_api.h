/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License"),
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
 * @addtogroup CertManager
 * @{
 *
 * @brief 提供证书管理能力，包括为应用程序提供证书和凭证的查询、导入等管理操作。
 *
 * @since 26.1.0
 */
/**
 * @file cm_dialog_api.h
 *
 * @brief 定义打开证书管理对话框相关的API接口。
 * 
 * @include <device_certificate/certmanager/cm_dialog_api.h>
 * @library libohcert_manager.z.so
 * @kit DeviceCertificateKit
 * @syscap SystemCapability.Security.CertificateManagerDialog
 * @since 26.1.0
 */

#ifndef CM_DIALOG_API_H
#define CM_DIALOG_API_H

#include "cm_dialog_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 打开USB Key的PIN码认证对话框。该接口仅限USB Key驱动应用调用。实现支付、证书更新等场景下的自定义对话框功能。
 * USB Key认证对话框需要USB Key驱动应用实现。该接口为异步调用，使用OH_CertManager_UkeyAuthDialogResultCallback()
 * 返回结果。
 *
 * @permission ohos.permission.CRYPTO_EXTENSION_REGISTER
 * @param dialogInfo [in] 需要打开的USB Key PIN码认证对话框信息。
 * @param ukeyAuthRequest [in] USB Key PIN码认证请求。
 * @param callback [in] 回调函数，返回异步调用结果。
 * @param callerContext [in] 调用方的上下文信息，会在回调函数中返回给调用方。
 * @return 证书管理的错误码，包含了函数返回值和callback回调的结果码定义。<ul>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_SUCCESS}：操作成功。</li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_HAS_NO_PERMISSION}：权限校验失败。</li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_CAPABILITY_NOT_SUPPORTED}：系统能力不支持当前设备。</li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_INNER_FAILURE}：内部错误，请重试。可能原因：
 *     <br>1.IPC通信失败。
 *     <br>2.内存操作错误。
 *     <br>3.文件操作错误。</li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_OPERATION_CANCELED}：用户在USB Key认证对话框中取消操作。
 *     </li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_OPERATION_FAILED}：USB Key PIN码认证失败。可能的原因：
 *     <br>1.指定的keyUri不存在。
 *     <br>2.USB Key状态异常，请提示用户检查USB Key的状态。</li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_NOT_COMPLY_SECURITY_POLICY}：该操作不符合设备的安全策略。
 *     只有PC/2in1设备才能拉起UkeyAuthExtensionAbility类型的的对话框。</li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_PARAMETER_VALIDATION_FAILED}：入参校验失败。可能原因：
 *     <br>1.参数格式错误。
 *     <br>2.参数范围无效。</li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_OPERATION_TIMEOUT}：用户在USB Key认证对话框的操作超时。
 *     </li>
 *     <li>{@link OH_CertManager_Dialog_ErrorCode#OH_CERTMANAGER_DIALOG_NOT_CONCURRENT_SUPPORT}：API不支持并发调用。</li>
 *     </ul>
 * @since 26.1.0
 */
int32_t OH_CertManager_OpenAuthDialogForUkeyProvider(const OH_CertManager_UkeyAuthDialogInfo *dialogInfo,
    const OH_CertManager_UkeyAuthRequest *ukeyAuthRequest, OH_CertManager_UkeyAuthDialogResultCallback callback,
    const void *callerContext);

#ifdef __cplusplus
}
#endif

/** @} */
#endif /* CM_DIALOG_API_H */
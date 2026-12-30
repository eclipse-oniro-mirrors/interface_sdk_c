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
 * @file cm_dialog_type.h
 *
 * @brief 定义证书管理对话框API所使用的宏、枚举值、数据结构和错误码。
 * 
 * @include <device_certificate/certmanager/cm_dialog_type.h>
 * @library libohcert_manager.z.so
 * @kit DeviceCertificateKit
 * @syscap SystemCapability.Security.CertificateManagerDialog
 * @since 26.1.0
 */

#ifndef CM_DIALOG_TYPE_H
#define CM_DIALOG_TYPE_H

#include <stdint.h>
#include "cm_native_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 证书管理对话框模块的错误码。
 * 
 * @since 26.1.0
 */
typedef enum {
    /**
     * @brief 操作成功。
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_SUCCESS = 0,

    /**
     * @brief 权限校验失败。
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_HAS_NO_PERMISSION = 201,

    /**
     * @brief 系统能力不支持当前设备。
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_CAPABILITY_NOT_SUPPORTED = 801,

    /** 
     * @brief 内部错误。可能原因：1. IPC通信失败；2. 内存操作错误；3. 文件操作错误。
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_INNER_FAILURE = 29700001,

    /** 
     * @brief 用户在证书管理对话框中取消操作。 
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_OPERATION_CANCELED = 29700002,

    /** 
     * @brief 用户在证书管理对话框中操作失败。例如安装证书失败。
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_OPERATION_FAILED = 29700003,

    /** 
     * @brief 设备不支持当前接口。例如该设备不允许拉起安装用户CA证书对话框。
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_DEVICE_NOT_SUPPORTED = 29700004,

    /** 
     * @brief 该操作不符合设备的安全策略。例如设备不允许用户管理GLOBAL_USER的CA证书。 
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_NOT_COMPLY_SECURITY_POLICY = 29700005,

    /**
     * @brief 参数校验失败，例如参数格式或参数范围无效。
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_PARAMETER_VALIDATION_FAILED = 29700006,

    /** 
     * @brief 没有可用证书。 
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_NO_AVAILABLE_CERTIFICATE = 29700007,

    /** 
     * @brief 密码不正确。 
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_PASSWORD_IS_INCORRECT = 29700008,

    /** 
     * @brief 证书管理对话框操作超时。
     * @since 26.1.0 
     */
    OH_CERTMANAGER_DIALOG_OPERATION_TIMEOUT = 29700009,

    /** 
     * @brief API不支持并发调用。 
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_NOT_CONCURRENT_SUPPORT = 29700010
} OH_CertManager_Dialog_ErrorCode;

/**
 * @brief Ability类型。
 *
 * @since 26.1.0
 */
typedef enum {
    /**
     * @brief UkeyAuthExtensionAbility类型的Ability。
     * @since 26.1.0
     */
    OH_CERTMANAGER_UKEY_AUTH_EXTENSION_ABILITY = 1
} OH_CertManager_AbilityType;

/**
 * @brief 需要打开的USB Key认证对话框信息。
 * 
 * @since 26.1.0
 */
typedef struct {
    /**
     * @brief USB Key认证对话框的Ability名称。最大长度为256字节，且不能为空。
     * @since 26.1.0
     */
    OH_CM_Blob abilityName;

    /**
     * @brief USB Key认证对话框的Ability类型。当前仅支持OH_CERTMANAGER_UKEY_AUTH_EXTENSION_ABILITY类型。
     * @since 26.1.0
     */
    OH_CertManager_AbilityType abilityType;
} OH_CertManager_UkeyAuthDialogInfo;

/**
 * @brief USB Key PIN码认证请求。
 * 
 * @since 26.1.0
 */
typedef struct {
    /**
     * @brief USB Key证书凭据的唯一标识符，长度大于0且小于256。
     * @since 26.1.0
     */
    OH_CM_Blob keyUri;

    /**
     * @brief USB Key PIN码认证对话框操作超时时间。
     * 单位：s。取值应为[180, 600]内的整数。如取值不在该范围内，则设置为默认值300秒。
     * @since 26.1.0
     */
    uint32_t timeoutDuration;

    /**
     * @brief 传入USB Key PIN码认证对话框的自定义数据。长度限制2048字节以内。
     * @since 26.1.0
     */
    OH_CM_Blob customData;
} OH_CertManager_UkeyAuthRequest;

/**
 * @brief 定义USB Key PIN码认证回调函数。
 * @param resultCode [in] 证书管理的错误码，请参考{@link OH_CertManager_OpenAuthDialogForUkeyProvider}函数的错误码定义。
 * @param callerContext [in] 调用方的上下文信息，通过{@link OH_CertManager_OpenAuthDialogForUkeyProvider}函数进行指定。
 * @since 26.1.0
 */
typedef void (*OH_CertManager_UkeyAuthDialogResultCallback)(int32_t resultCode, void *callerContext);

#ifdef __cplusplus
}
#endif

/** @} */
#endif /* CM_DIALOG_TYPE_H */
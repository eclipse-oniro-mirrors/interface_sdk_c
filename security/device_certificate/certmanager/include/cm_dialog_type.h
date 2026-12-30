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
 * @brief Provides certificate management capabilities, including querying and importing certificates and credentials
 * for applications.
 *
 * @since 26.1.0
 */
/**
 * @file cm_dialog_type.h
 *
 * @brief Defines the macros, enums, structs, and error codes used by the certificate management dialog box APIs.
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
 * @brief Enumerates the error codes of the certificate management dialog box module.
 * 
 * @since 26.1.0
 */
typedef enum {
    /**
     * @brief The operation is successful.
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_SUCCESS = 0,

    /**
     * @brief Permission verification failed.
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_HAS_NO_PERMISSION = 201,

    /**
     * @brief The system capability is not supported on the device.
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_CAPABILITY_NOT_SUPPORTED = 801,

    /** 
     * @brief Internal error. Possible causes: 1. IPC failed. 2. An error occurs during memory manipulation. 3. The file
     * operation is incorrect.
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_INNER_FAILURE = 29700001,

    /** 
     * @brief The user cancels the operation in the certificate management dialog box.
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_OPERATION_CANCELED = 29700002,

    /** 
     * @brief The user operation in the certificate management dialog box fails. For example, the certificate fails to
     * be installed.
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_OPERATION_FAILED = 29700003,

    /** 
     * @brief The device does not support the current API. For example, installation of the user CA certificate dialog
     * box is not allowed to be started on the device.
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_DEVICE_NOT_SUPPORTED = 29700004,

    /** 
     * @brief The operation does not comply with the device security policy. For example, the CA certificate of
     * **GLOBAL_USER** is not allowed on the device.
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_NOT_COMPLY_SECURITY_POLICY = 29700005,

    /**
     * @brief Parameter verification fails. For example, the parameter format or range is invalid.
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_PARAMETER_VALIDATION_FAILED = 29700006,

    /** 
     * @brief No certificate is available.
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_NO_AVAILABLE_CERTIFICATE = 29700007,

    /** 
     * @brief The password is incorrect.
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_PASSWORD_IS_INCORRECT = 29700008,

    /** 
     * @brief The operation in the certificate management dialog box times out.
     * @since 26.1.0 
     */
    OH_CERTMANAGER_DIALOG_OPERATION_TIMEOUT = 29700009,

    /** 
     * @brief The APIs cannot be called concurrently.
     * @since 26.1.0
     */
    OH_CERTMANAGER_DIALOG_NOT_CONCURRENT_SUPPORT = 29700010
} OH_CertManager_Dialog_ErrorCode;

/**
 * @brief Enumerates ability types.
 * 
 * @since 26.1.0
 */
typedef enum {
    /** 
     * @brief UkeyAuthExtensionAbility.
     * @since 26.1.0
     */
    OH_CERTMANAGER_UKEY_AUTH_EXTENSION_ABILITY = 1
} OH_CertManager_AbilityType;

/**
 * @brief Describes the information about the USB key authentication dialog box to be opened.
 * 
 * @since 26.1.0
 */
typedef struct {
    /**
     * @brief Ability name of the USB key authentication dialog box. The value can contain a maximum of 256 bytes and
     * cannot be empty.
     * @since 26.1.0
     */
    OH_CM_Blob abilityName;

    /**
     * @brief Ability type of the USB key authentication dialog box. Currently, this parameter can be set only to
     * **OH_CERTMANAGER_UKEY_AUTH_EXTENSION_ABILITY**.
     * @since 26.1.0
     */
    OH_CertManager_AbilityType abilityType;
} OH_CertManager_UkeyAuthDialogInfo;

/**
 * @brief Requests the USB key PIN authentication.
 * 
 * @since 26.1.0
 */
typedef struct {
    /**
     * @brief Unique identifier of the USB key certificate credential. The value contains 1 to 256 bytes.
     * @since 26.1.0
     */
    OH_CM_Blob keyUri;

    /**
     * @brief Timeout duration for operations in the USB key PIN authentication dialog box,
     * in seconds. The value must be an integer within the range of [180, 600]. If the value is not within this range,
     * the default value **300** is used.
     * @since 26.1.0
     */
    uint32_t timeoutDuration;

    /**
     * @brief Custom data passed to the USB key PIN authentication dialog box. The value contains a maximum of 2048
     * bytes.
     * @since 26.1.0
     */
    OH_CM_Blob customData;
} OH_CertManager_UkeyAuthRequest;

/**
 * @brief Callback for the USB key PIN authentication.
 * @param resultCode [in] Certificate management error code. For details about the the error codes, see
 *     {@link OH_CertManager_OpenAuthDialogForUkeyProvider}.
 * @param callerContext [in] Caller context, which is specified by
 *     {@link OH_CertManager_OpenAuthDialogForUkeyProvider}.
 * @since 26.1.0
 */
typedef void (*OH_CertManager_UkeyAuthDialogResultCallback)(int32_t resultCode, void *callerContext);

#ifdef __cplusplus
}
#endif

/** @} */
#endif /* CM_DIALOG_TYPE_H */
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

/**
 * @addtogroup Camera
 * @{
 *
 * @brief Provide the definition of the C interface for the camera module.
 *
 * @since 26.1.0
 */

/**
 * @file scene_detection.h
 *
 * @brief This document describes the APIs related to scene detection. After a scene is detected, the scene information
 * can be obtained through the listening API. The application can then enable the enhancement function for the detected
 * scene as required. For example, after detecting a low-light enhancement scene, the system returns the scene
 * information to the application. After the application enables the enhancement function, the camera will prolong the
 * exposure timeto improve the shooting effect in low light.
 *
 * @syscap SystemCapability.Multimedia.Camera.Core
 * @include <ohcamera/scene_detection.h>
 * @library libohcamera.so
 * @kit CameraKit
 * @since 26.1.0
 */

#ifndef NATIVE_INCLUDE_CAMERA_SCENE_DETECTION_H
#define NATIVE_INCLUDE_CAMERA_SCENE_DETECTION_H

#include <stdbool.h>
#include <stdint.h>
#include "camera.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Enumeration definition of the camera scene feature type.
 *
 * @since 26.1.0
 */
typedef enum OH_Camera_SceneFeatureType {
    /**
     * Dark light enhancement: dynamically adjusts the exposure duration based on the ambient brightness.
     * 
     * @since 26.1.0
     */
    OH_CAMERA_LOW_LIGHT_BOOST = 0
} OH_Camera_SceneFeatureType;

/**
 * @brief Indicates the detection result of the scenario feature. After registering the LI scenario detection interface,
 * you can call back {@link OH_Camera_SceneDetection_OnFeatureDetection} to obtain the pointer of the detection result.
 *
 * @since 26.1.0
 */
typedef struct OH_Camera_SceneFeatureDetectionResult OH_Camera_SceneFeatureDetectionResult;

/**
 * @brief Defines the scenario detection structure. You can call {@link OH_CaptureSession_GetSceneDetection} to
 * obtain the pointer of the scene detection object. The life cycle of the pointer is controlled by CaptureSession and
 * does not need to be released.
 *
 * @since 26.1.0
 */
typedef struct OH_Camera_SceneDetection OH_Camera_SceneDetection;

/**
 * @brief Defines the callback function of the scene detection feature (such as dark light enhancement).
 *
 * @param context [in] Context transferred by the user through
 *     {@link OH_Camera_SceneDetection_RegisterSceneFeatureDetectionResultCallback}.
 * @param detectionResult [in] Pointer to {@link OH_Camera_SceneFeatureDetectionResult} returned by the callback.
 *     This parameter is valid only during the callback.
 * @since 26.1.0
 */
typedef void (*OH_Camera_SceneDetection_OnFeatureDetection)(void *context,
    OH_Camera_SceneFeatureDetectionResult *detectionResult);

/**
 * @brief Obtains the feature type of the detection result.
 *
 * @param detectionResult [in] Pointer to the {@link OH_Camera_SceneFeatureDetectionResult} instance.
 * @param type [out] Pointer to {@link OH_Camera_SceneFeatureType}, which is used to receive the scenario feature type.
 * @return <ul>
 *     <li>{@link CAMERA_OK}: Operation succeeded. </li>
 *     <li>{@link CAMERA_INVALID_ARGUMENT}: The parameter is missing or the parameter type is incorrect. </li>
 *     </ul>
 * @since 26.1.0
 */
Camera_ErrorCode OH_Camera_SceneFeatureDetectionResult_GetFeatureType(
    const OH_Camera_SceneFeatureDetectionResult *detectionResult, OH_Camera_SceneFeatureType *type);

/**
 * @brief Queries whether a feature scene is detected by the camera.
 *
 * @param detectionResult [in] Pointer to the {@link OH_Camera_SceneFeatureDetectionResult} instance.
 * @param isDetected [out] Pointer to the result. If true is returned, the scenario is detected. If false is
 *     returned, the scenario is not detected.
 * @return <ul>
 *     <li>{@link CAMERA_OK}: Operation succeeded. </li>
 *     <li>{@link CAMERA_INVALID_ARGUMENT}: The parameter is missing or the parameter type is incorrect. </li>
 *     </ul>
 * @since 26.1.0
 */
Camera_ErrorCode OH_Camera_SceneFeatureDetectionResult_IsSceneDetected(
    const OH_Camera_SceneFeatureDetectionResult *detectionResult, bool *isDetected);

/**
 * @brief Queries whether a specified scenario supports detection.
 *
 * @param sceneDetection [in] Pointer to the {@link OH_Camera_SceneDetection} instance.
 * @param type [in] Type of the scenario feature to be queried {@link OH_Camera_SceneFeatureType}.
 * @return If true is returned, this scenario is supported. If false is returned, this scenario is not supported.
 * @since 26.1.0
 */
bool OH_Camera_SceneDetection_IsSceneFeatureSupported(const OH_Camera_SceneDetection *sceneDetection,
    OH_Camera_SceneFeatureType type);

/**
 * @brief Enables or disables the specified scene properties.
 *
 * @param sceneDetection [in] Pointer to the scene detection{@link OH_Camera_SceneDetection} instance.
 * @param type [in] Target scenario feature type {@link OH_Camera_SceneFeatureType}.
 * @param enable [in] true indicates that the scenario feature is enabled, and false indicates that the scenario
 *     feature is disabled.
 * @return <ul>
 *     <li>{@link CAMERA_OK}: Operation succeeded. </li>
 *     <li>{@link CAMERA_INVALID_ARGUMENT}: The parameter is missing or the parameter type is incorrect. </li>
 *     <li>{@link CAMERA_ERROR_CAPABILITY_NOT_SUPPORTED}: The feature is not supported. </li>
 *     <li>{@link CAMERA_SESSION_NOT_CONFIG}: The session is not configured. </li>
 *     <li>{@link CAMERA_ERROR_PARAM_OUT_OF_RANGE}: The enumerated parameter is out of the type range. </li>
 *     </ul>
 * @since 26.1.0
 */
Camera_ErrorCode OH_Camera_SceneDetection_SetSceneFeatureEnabled(
    const OH_Camera_SceneDetection *sceneDetection, OH_Camera_SceneFeatureType type, bool enable);

/**
 * @brief Registers the callback function of the scenario feature detection result. After this callback is registered,
 * it is called when the scene detection changes.
 *
 * @param sceneDetection [in] Pointer to the scene detection{@link OH_Camera_SceneDetection} instance.
 * @param context [in] Pointer to the user-defined context.
 * @param callback [in] Registered callback function {@link OH_Camera_SceneDetection_OnFeatureDetection}.
 * @return <ul>
 *     <li>{@link CAMERA_OK}: Operation succeeded. </li>
 *     <li>{@link CAMERA_INVALID_ARGUMENT}: The parameter is missing or the parameter type is incorrect. </li>
 *     </ul>
 * @since 26.1.0
 */
Camera_ErrorCode OH_Camera_SceneDetection_RegisterSceneFeatureDetectionResultCallback(
    OH_Camera_SceneDetection *sceneDetection, void *context,
    OH_Camera_SceneDetection_OnFeatureDetection callback);

/**
 * @brief Callback function for unregistering scenario feature detection results.
 *
 * @param sceneDetection [in] Pointer to the scene detection{@link OH_Camera_SceneDetection} instance.
 * @param context [in] Pointer to the user-defined context.
 * @param callback [in] Callback function {@link OH_Camera_SceneDetection_OnFeatureDetection} for deregistration.
 * @return <ul>
 *     <li>{@link CAMERA_OK}: Operation succeeded. </li>
 *     <li>{@link CAMERA_INVALID_ARGUMENT}: The parameter is missing or the parameter type is incorrect. </li>
 *     </ul>
 * @since 26.1.0
 */
Camera_ErrorCode OH_Camera_SceneDetection_UnregisterSceneFeatureDetectionCallback(
    OH_Camera_SceneDetection *sceneDetection, void *context,
    OH_Camera_SceneDetection_OnFeatureDetection callback);

#ifdef __cplusplus
}
#endif

#endif // NATIVE_INCLUDE_CAMERA_SCENE_DETECTION_H
/** @} */

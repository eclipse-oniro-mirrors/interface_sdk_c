/*
 * Copyright (c) 2024-2026 Huawei Device Co., Ltd.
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
 * @addtogroup OHAudio
 * @{
 *
 * @brief Defines C APIs for the audio module,
 * which can be used to implement audio playback and recording, as well as functions such as volume, device, and session
 * management.
 * It facilitates audio service development such as media playback, voice calls, and game audio.
 *
 * @since 12
 */

/**
 * @file native_audio_manager.h
 *
 * @brief The file declares the APIs for basic audio management.
 * These APIs can be used to query audio scene information and listen for audio scene changes.
 *
 * @library libohaudio.so
 * @syscap SystemCapability.Multimedia.Audio.Core
 * @kit AudioKit
 * @since 12
 */
#ifndef NATIVE_AUDIO_MANAGER_H
#define NATIVE_AUDIO_MANAGER_H

#include "native_audio_common.h"
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Declare the audio manager.
 * The handle of audio manager is used for audio management related functions.
 *
 * @since 12
 */
typedef struct OH_AudioManager OH_AudioManager;

/**
 * @brief Defines the prototype of the callback for audio scene changes, which is passed in
 * {@link OH_AudioManager_RegisterAudioSceneChangeCallback}.
 * 
 * @param userData [in] Pointer to the user data passed in {@link OH_AudioManager_RegisterAudioSceneChangeCallback}.
 * @param scene [in] Audio scene after the change.
 * @since 20
 */
typedef void (*OH_AudioManager_OnAudioSceneChangeCallback) (
    void *userData,
    OH_AudioScene scene
);

/**
 * @brief Obtains an audio manager instance, which is a singleton and is used to call audio manager APIs.
 *
 * @param audioManager [out] Pointer to the **OH_AudioManager** instance.
 * @return <ul>
 *     <li>{@link AUDIOCOMMON_RESULT_SUCCESS} if the function is executed successfully. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM} if **audioManager** is a null pointer. </li>
 *     </ul>
 * @since 12
 */
OH_AudioCommon_Result OH_GetAudioManager(OH_AudioManager **audioManager);

/**
 * @brief Obtains the audio scene.
 * The audio scene indicates the system status related to audio calls. The caller can check whether the system is in a
 * voice call or the call ringing state based on the audio scene.
 *
 * @param manager [in] Pointer to the audio manager instance obtained by calling {@link OH_GetAudioManager}.
 * @param scene [out] Pointer to the obtained audio scene.
 * @return <ul>
 *     <li>{@link AUDIOCOMMON_RESULT_SUCCESS} if the function is executed successfully. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM} 1. If **manager** is a null pointer; 2. If **scene** is a null
 *     pointer. </li>
 *     </ul>
 * @since 12
 */
OH_AudioCommon_Result OH_GetAudioScene(OH_AudioManager* manager, OH_AudioScene *scene);

/**
 * @brief Registers a callback for audio scene changes.
 * The audio scene indicates the system status related to audio calls. The caller can use this API to check whether the
 * system enters or exits the call state.
 * If you no longer need to listen for audio scene changes, you can call
 * {@link OH_AudioManager_UnregisterAudioSceneChangeCallback} to unregister the callback.
 *
 * @param manager [in] Pointer to the audio manager instance obtained by calling {@link OH_GetAudioManager}.
 * @param callback [in] Callback invoked when the audio scene changes.
 * @param userData [in] Pointer to user data, which is carried when the callback is invoked. If no data needs to be
 *     passed, you can pass a null pointer.
 * @return <ul>
 *     <li>{@link AUDIOCOMMON_RESULT_SUCCESS} if the function is executed successfully. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM} 1. If **manager** is a null pointer; 2. If **callback** is a
 *     null pointer. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_SYSTEM} if a system error, such as a system service exception, occurred.
 *     </li>
 *     </ul>
 * @concurrency unsafe
 * @since 20
 */
OH_AudioCommon_Result OH_AudioManager_RegisterAudioSceneChangeCallback(OH_AudioManager *manager,
    OH_AudioManager_OnAudioSceneChangeCallback callback, void *userData);

/**
 * @brief Unregisters the callback for audio scene changes.
 *
 * @param manager [in] Pointer to the audio manager instance obtained by calling {@link OH_GetAudioManager}.
 * @param callback [in] Pointer to the callback passed by {@link OH_AudioManager_RegisterAudioSceneChangeCallback},
 *     which is used to unregister the callback.
 * @return <ul>
 *     <li>{@link AUDIOCOMMON_RESULT_SUCCESS} if the function is executed successfully. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_INVALID_PARAM} 1. If **manager** is a null pointer; 2. If **callback** is a
 *     null pointer. </li>
 *     <li>{@link AUDIOCOMMON_RESULT_ERROR_SYSTEM} if a system error, such as a system service exception, occurred.
 *     </li>
 *     </ul>
 * @concurrency unsafe
 * @since 20
 */
OH_AudioCommon_Result OH_AudioManager_UnregisterAudioSceneChangeCallback(OH_AudioManager *manager,
    OH_AudioManager_OnAudioSceneChangeCallback callback);

#ifdef __cplusplus
}
#endif

#endif // NATIVE_AUDIO_MANAGER_H
/** @} */
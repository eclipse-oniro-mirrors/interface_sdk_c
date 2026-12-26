/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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
 * @addtogroup GameController
 * @{
 *
 * @brief 提供游戏控制器功能的API接口，支持游戏适配控制器外设，帮助实现游戏外设的上下线和按键及轴事件监听等功能。
 *
 * @since 21
 */

/**
 * @file game_pad.h
 * @brief 定义游戏手柄的接口。
 * @syscap SystemCapability.Game.GameController
 * @include <GameControllerKit/game_pad.h>
 * @library libohgame_controller.z.so
 * @kit GameControllerKit
 * @since 21
 */

#ifndef GAME_PAD_H
#define GAME_PAD_H

#include <stdint.h>
#include "game_pad_event.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 注册LeftShoulder按键事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_LeftShoulder_UnregisterButtonInputMonitor} 取消注册LeftShoulder按键事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_LeftShoulder_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册LeftShoulder按键事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_LeftShoulder_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册RightShoulder按键事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_RightShoulder_UnregisterButtonInputMonitor} 取消注册RightShoulder按键事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_RightShoulder_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册RightShoulder按键事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_RightShoulder_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册LeftTrigger按键事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_LeftTrigger_UnregisterButtonInputMonitor} 取消注册LeftTrigger按键事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_LeftTrigger_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册LeftTrigger按键事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_LeftTrigger_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册LeftTrigger轴事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_AxisInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>      <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_LeftTrigger_UnregisterAxisInputMonitor} 取消注册LeftTrigger轴事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_LeftTrigger_RegisterAxisInputMonitor(
    GamePad_AxisInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册LeftTrigger轴事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_LeftTrigger_UnregisterAxisInputMonitor(void);

/**
 * @brief 注册RightTrigger按键事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>      <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_RightTrigger_UnregisterButtonInputMonitor} 取消注册RightTrigger按键事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_RightTrigger_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册RightTrigger按键事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_RightTrigger_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册RightTrigger轴事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_AxisInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_RightTrigger_UnregisterAxisInputMonitor} 取消注册RightTrigger轴事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_RightTrigger_RegisterAxisInputMonitor(
    GamePad_AxisInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册RightTrigger轴事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_RightTrigger_UnregisterAxisInputMonitor(void);

/**
 * @brief 注册Menu按键事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_ButtonMenu_UnregisterButtonInputMonitor} 取消注册Menu按键事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_ButtonMenu_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册Menu按键事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_ButtonMenu_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册Home按键事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_ButtonHome_UnregisterButtonInputMonitor} 取消注册Home按键事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_ButtonHome_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册Home按键事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_ButtonHome_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册A按键事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_ButtonA_UnregisterButtonInputMonitor} 取消注册A按键事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_ButtonA_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册A按键事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_ButtonA_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册B按键事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_ButtonB_UnregisterButtonInputMonitor} 取消注册B按键事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_ButtonB_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册B按键事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_ButtonB_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册X按键事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_ButtonX_UnregisterButtonInputMonitor} 取消注册X按键事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_ButtonX_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册X按键事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_ButtonX_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册Y按键事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_ButtonY_UnregisterButtonInputMonitor} 取消注册Y按键事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_ButtonY_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册Y按键事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_ButtonY_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册C按键事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_ButtonC_UnregisterButtonInputMonitor} 取消注册C按键事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_ButtonC_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册C按键事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_ButtonC_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册非标准按键事件的回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 26.0.1
 * @see {@link OH_GamePad_ButtonNonstandard_UnregisterButtonInputMonitor} 取消注册非标准按键事件的回调。
 */
GameController_ErrorCode OH_GamePad_ButtonNonstandard_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册非标准按键事件的回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 26.0.1
 */
GameController_ErrorCode OH_GamePad_ButtonNonstandard_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册方向按键的向左按键事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_Dpad_LeftButton_UnregisterButtonInputMonitor} 取消注册方向按键的向左按键事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_Dpad_LeftButton_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册方向按键的向左按键事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_Dpad_LeftButton_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册方向按键的向右按键事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_Dpad_RightButton_UnregisterButtonInputMonitor} 取消注册方向按键的向右按键事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_Dpad_RightButton_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册方向按键的向右按键事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_Dpad_RightButton_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册方向按键的向上按键事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_Dpad_UpButton_UnregisterButtonInputMonitor} 取消注册方向按键的向上按键事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_Dpad_UpButton_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册方向按键的向上按键事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_Dpad_UpButton_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册方向按键的向下按键事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_Dpad_DownButton_UnregisterButtonInputMonitor} 取消注册方向按键的向下按键事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_Dpad_DownButton_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册方向按键的向下按键事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_Dpad_DownButton_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册方向按键轴事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_AxisInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_Dpad_UnregisterAxisInputMonitor} 取消注册方向按键轴事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_Dpad_RegisterAxisInputMonitor(
    GamePad_AxisInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册方向按键轴事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_Dpad_UnregisterAxisInputMonitor(void);

/**
 * @brief 注册LeftThumbstick按键事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_LeftThumbstick_UnregisterButtonInputMonitor} 取消注册LeftThumbstick按键事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_LeftThumbstick_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册LeftThumbstick按键事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_LeftThumbstick_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册LeftThumbstick轴事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_AxisInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_LeftThumbstick_UnregisterAxisInputMonitor} 取消注册LeftThumbstick轴事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_LeftThumbstick_RegisterAxisInputMonitor(
    GamePad_AxisInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册LeftThumbstick轴事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_LeftThumbstick_UnregisterAxisInputMonitor(void);

/**
 * @brief 注册RightThumbstick按键事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_ButtonInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_RightThumbstick_UnregisterButtonInputMonitor} 取消注册RightThumbstick按键事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_RightThumbstick_RegisterButtonInputMonitor(
    GamePad_ButtonInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册RightThumbstick按键事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_RightThumbstick_UnregisterButtonInputMonitor(void);

/**
 * @brief 注册RightThumbstick轴事件的监听回调。
 *
 * @param inputMonitorCallback 回调函数{@link GamePad_AxisInputMonitorCallback}，不能为空。
 * @return <ul><li>如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。</li>     <li>如果参数inputMonitorCallback为null，返回
 *     {@link GAME_CONTROLLER_PARAM_ERROR}。</li></ul>
 * @since 21
 * @see {@link OH_GamePad_RightThumbstick_UnregisterAxisInputMonitor} 取消注册RightThumbstick轴事件的监听回调。
 */
GameController_ErrorCode OH_GamePad_RightThumbstick_RegisterAxisInputMonitor(
    GamePad_AxisInputMonitorCallback inputMonitorCallback);

/**
 * @brief 取消注册RightThumbstick轴事件的监听回调。
 *
 * @return 如果执行成功，返回{@link GAME_CONTROLLER_SUCCESS}。
 * @since 21
 */
GameController_ErrorCode OH_GamePad_RightThumbstick_UnregisterAxisInputMonitor(void);

#ifdef __cplusplus
}
#endif

#endif //GAME_PAD_H
/** @} */
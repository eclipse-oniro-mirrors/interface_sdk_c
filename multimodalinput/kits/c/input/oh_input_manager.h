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
 * @addtogroup input
 * @{
 *
 * @brief Provides C APIs of the multimodal input module, supporting event processing for various input devices such as
 * touch, key, and mouse. It enables unified access to multiple devices, improving development efficiency and
 * application interaction experience.
 *
 * @since 12
 */

/**
 * @file oh_input_manager.h
 * @brief Provides functions such as input event injection, key state query, device hot swapping listener, event
 * interception, hotkey management, mouse cursor management, input device information query, and injection
 * permission management.
 *
 * @syscap SystemCapability.MultimodalInput.Input.Core
 * @include <multimodalinput/oh_input_manager.h>
 * @library libohinput.so
 * @kit InputKit
 * @since 12
 */

#ifndef OH_INPUT_MANAGER_H
#define OH_INPUT_MANAGER_H

#include <stdbool.h>
#include <stdint.h>

#include "oh_axis_type.h"
#include "oh_key_code.h"
#include "oh_pointer_style.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Defines the PixelMap, used to represent and manipulate pixel image data, supporting operations such as
 * image creation, reading, modification, and rendering.
 *
 * @since 22
 */
struct OH_PixelmapNative;

/**
 * @brief Provides the enum values of the key status.
 *
 * @since 12
 */
typedef enum Input_KeyStateAction {
    /**
     * @brief Default state.
     */
    KEY_DEFAULT = -1,

    /**
     * @brief Key press.
     */
    KEY_PRESSED = 0,

    /**
     * @brief Key release.
     */
    KEY_RELEASED = 1,

    /**
     * @brief Key switch enabled.
     */
    KEY_SWITCH_ON = 2,

    /**
     * @brief Key switch disabled.
     */
    KEY_SWITCH_OFF = 3
} Input_KeyStateAction;

/**
 * @brief Provides the enum values of the key event type.
 *
 * @since 12
 */
typedef enum Input_KeyEventAction {
    /**
     * @brief Key action canceled.
     * @since 12
     */
    KEY_ACTION_CANCEL = 0,

    /**
     * @brief Key press.
     * @since 12
     */
    KEY_ACTION_DOWN = 1,

    /**
     * @brief Key release.
     * @since 12
     */
    KEY_ACTION_UP = 2
} Input_KeyEventAction;

/**
 * @brief Provides the enum values of mouse actions.
 *
 * @since 12
 */
typedef enum Input_MouseEventAction {
    /**
     * @brief Cancellation of the mouse action.
     * @since 12
     */
    MOUSE_ACTION_CANCEL = 0,

    /**
     * @brief Moving of the mouse pointer.
     * @since 12
     */
    MOUSE_ACTION_MOVE = 1,

    /**
     * @brief Pressing of the mouse button.
     * @since 12
     */
    MOUSE_ACTION_BUTTON_DOWN = 2,

    /**
     * @brief Release of the mouse button.
     * @since 12
     */
    MOUSE_ACTION_BUTTON_UP = 3,

    /**
     * @brief Beginning of the mouse axis event.
     * @since 12
     */
    MOUSE_ACTION_AXIS_BEGIN = 4,

    /**
     * @brief Updating of the mouse axis event.
     * @since 12
     */
    MOUSE_ACTION_AXIS_UPDATE = 5,

    /**
     * @brief End of the mouse axis event.
     * @since 12
     */
    MOUSE_ACTION_AXIS_END = 6
} Input_MouseEventAction;

/**
 * @brief Provides the enum values of mouse axis event types.
 *
 * @since 12
 */
typedef enum InputEvent_MouseAxis {
    /**
     * @brief Vertical scroll axis.
     */
    MOUSE_AXIS_SCROLL_VERTICAL = 0,

    /**
     * @brief Horizontal scroll axis.
     */
    MOUSE_AXIS_SCROLL_HORIZONTAL = 1
} InputEvent_MouseAxis;

/**
 * @brief Provides the enum values of mouse buttons.
 *
 * @since 12
 */
typedef enum Input_MouseEventButton {
    /**
     * @brief Invalid button.
     */
    MOUSE_BUTTON_NONE = -1,

    /**
     * @brief Left button.
     */
    MOUSE_BUTTON_LEFT = 0,

    /**
     * @brief Middle button.
     */
    MOUSE_BUTTON_MIDDLE = 1,

    /**
     * @brief Right button.
     */
    MOUSE_BUTTON_RIGHT = 2,

    /**
     * @brief Forward button.
     */
    MOUSE_BUTTON_FORWARD = 3,

    /**
     * @brief Back button.
     */
    MOUSE_BUTTON_BACK = 4
} Input_MouseEventButton;

/**
 * @brief Provides the enum values of touch actions.
 *
 * @since 12
 */
typedef enum Input_TouchEventAction {
    /**
     * @brief Touch cancellation.
     */
    TOUCH_ACTION_CANCEL = 0,

    /**
     * @brief Touch press.
     */
    TOUCH_ACTION_DOWN = 1,

    /**
     * @brief Touch moving.
     */
    TOUCH_ACTION_MOVE = 2,

    /**
     * @brief Touch release.
     */
    TOUCH_ACTION_UP = 3
} Input_TouchEventAction;

/**
 * @brief Provides the enum values of keyboard types of the input device.
 *
 * @since 13
 */
typedef enum Input_KeyboardType {
    /**
     * @brief No keyboard.
     * @since 13
     */
    KEYBOARD_TYPE_NONE = 0,

    /**
     * @brief Unknown keyboard.
     * @since 13
     */
    KEYBOARD_TYPE_UNKNOWN = 1,

    /**
     * @brief Full keyboard.
     */
    KEYBOARD_TYPE_ALPHABETIC = 2,

    /**
     * @brief Numeric keypad.
     */
    KEYBOARD_TYPE_DIGITAL = 3,

    /**
     * @brief Stylus.
     */
    KEYBOARD_TYPE_STYLUS = 4,

    /**
     * @brief Remote control.
     */
    KEYBOARD_TYPE_REMOTE_CONTROL = 5
} Input_KeyboardType;

/**
 * @brief Provides the enum values of injection permission states.
 *
 * @since 20
 */
typedef enum Input_InjectionStatus {
    /**
     * @brief Permission not granted.
     * @since 20
     */
    UNAUTHORIZED = 0,

    /**
     * @brief Permission being granted.
     * @since 20
     */
    AUTHORIZING = 1,

    /**
     * @brief Permission granted.
     * @since 20
     */
    AUTHORIZED = 2
} Input_InjectionStatus;

/**
 * @brief Provides the enum values of event source types.
 *
 * @since 12
 */
typedef enum InputEvent_SourceType {
    /**
     * @brief Source that generates events similar to mouse pointer movement, button press and release, and wheel
     * scrolling.
     * @since 12
     */
    SOURCE_TYPE_MOUSE = 1,

    /**
     * @brief Source that generates a touchscreen multi-touch event.
     * @since 12
     */
    SOURCE_TYPE_TOUCHSCREEN = 2,

    /**
     * @brief Source that generates a touchpad multi-touch event.
     * @since 12
     */
    SOURCE_TYPE_TOUCHPAD = 3
} InputEvent_SourceType;

/**
 * @brief Defines key information used to identify key behavior. For example, the "Ctrl" key information includes the
 * key value and key state. It is applicable to scenarios such as hotkey processing, input event state management,
 * and key state detection.
 * @see {@link OH_Input_CreateKeyState} Creates a key state struct object. The struct object can be destroyed via
 *     {@link OH_Input_DestroyKeyState}.
 * @see {@link OH_Input_DestroyKeyState} Destroys a key state struct object.
 *
 * @since 12
 */
typedef struct Input_KeyState Input_KeyState;

/**
 * @brief Defines the key event object, used to represent input events generated by user key operations, including the
 * key code and key state. It can be used to process keyboard input and implement key response functions.
 * @see {@link OH_Input_CreateKeyEvent} Creates a key event object. You can call {@link OH_Input_DestroyKeyEvent}
 *     to destroy a key event object.
 * @see {@link OH_Input_DestroyKeyEvent} Destroys a key event object.
 *
 * @since 12
 */
typedef struct Input_KeyEvent Input_KeyEvent;
/**
 * @brief Defines the mouse event object, which is used to represent input events generated by user mouse operations,
 * including click information, coordinates, and click action events. It can be used to process mouse event input and
 * implement mouse event response.
 * @see {@link OH_Input_CreateMouseEvent} Creates a mouse event object. You can call {@link OH_Input_DestroyMouseEvent}
 *     to destroy a mouse event object.
 * @see {@link OH_Input_DestroyMouseEvent} Destroys a mouse event object.
 *
 * @since 12
 */
typedef struct Input_MouseEvent Input_MouseEvent;
/**
 * @brief Defines the touchscreen input event object, which is used to represent detailed information about touchscreen
 * input, including the touch point position, touch state, and timestamp.
 * @see {@link OH_Input_CreateTouchEvent} Creates a touch event object. You can call {@link OH_Input_DestroyTouchEvent}
 *     to destroy a touch event object.
 * @see {@link OH_Input_DestroyTouchEvent} Destroys a touch event object.
 *
 * @since 12
 */
typedef struct Input_TouchEvent Input_TouchEvent;
/**
 * @brief Defines an axis event object, which is used to represent axis event data from an input device, such as
 * joystick movement on a gamepad and mouse wheel scrolling. You can obtain axis value changes from the input device
 * through axis events to implement precise input control and enhance user interaction experience.
 * @see {@link OH_Input_CreateAxisEvent} Creates an axis event object. You can call {@link OH_Input_DestroyAxisEvent}
 *     to destroy an axis event object.
 * @see {@link OH_Input_DestroyAxisEvent} Destroys an axis event object.
 *
 * @since 12
 */
typedef struct Input_AxisEvent Input_AxisEvent;
/**
 * @brief Defines the hotkey struct, which describes the hotkey design logic such as the key combination, trigger
 * conditions, and callback handling. Applications can register and manage custom hotkeys.
 * @see {@link OH_Input_CreateHotkey} Creates a hotkey object. You can call {@link OH_Input_DestroyHotkey}
 *     to destroy a hotkey object.
 * @see {@link OH_Input_DestroyHotkey} Destroys a hotkey object.
 *
 * @since 14
 */
typedef struct Input_Hotkey Input_Hotkey;
/**
 * @brief Defines the mouse cursor information, which is used to describe the display behavior and appearance
 * attributes of the mouse cursor in the input system, including the cursor display state, cursor style, cursor size
 * level, and cursor color.
 * @see {@link OH_Input_CursorInfo_Create} Creates a mouse cursor information object. You can call
 *     {@link OH_Input_CursorInfo_Destroy} to destroy a mouse cursor information object.
 * @see {@link OH_Input_CursorInfo_Destroy} Destroys the mouse cursor information object.
 *
 * @since 22
 */
typedef struct Input_CursorInfo Input_CursorInfo;

/**
 * @brief Provides return value enumerations.
 *
 * @since 12
 */
typedef enum Input_Result {
    /**
     * @brief Operation succeeded.
     */
    INPUT_SUCCESS = 0,

    /**
     * @brief Permission verification failed. The application does not have the permission required to call the API.
     */
    INPUT_PERMISSION_DENIED = 201,

    /**
     * @brief Permission verification failed. A non-system application calls a system API.
     */
    INPUT_NOT_SYSTEM_APPLICATION = 202,

    /**
     * @brief Parameter check fails.
     */
    INPUT_PARAMETER_ERROR = 401,

    /**
     * @brief Capability not supported. Possible causes: 1. The hardware does not support the capability;
     * 2. The chip does not support the capability; 3. A dependent service feature is not supported.
     */
    INPUT_DEVICE_NOT_SUPPORTED = 801,

    /**
     * @brief Service error.
     */
    INPUT_SERVICE_EXCEPTION = 3800001,

    /**
     * @brief A handler already exists in this process.
     *
     * @since 26.1.0
     */
    INPUT_REPEAT_HANDLER = 3800002,

    /**
     * @brief Interceptor repeatedly created.
     */
    INPUT_REPEAT_INTERCEPTOR = 4200001,
    /**
     * @brief Occupied by a system app.
     * @since 14
     */
    INPUT_OCCUPIED_BY_SYSTEM = 4200002,
    /**
     * @brief Occupied by another app.
     * @since 14
     */
    INPUT_OCCUPIED_BY_OTHER = 4200003,
    /**
     * @brief No keyboard device is connected.
     * @since 15
     */
    INPUT_KEYBOARD_DEVICE_NOT_EXIST = 3900002,
    /**
     * @brief Authorization is in progress.
     * @since 20
     */
    INPUT_INJECTION_AUTHORIZING = 3900005,
    /**
     * @brief Repeated request.
     * @since 20
     */
    INPUT_INJECTION_OPERATION_FREQUENT = 3900006,
    /**
     * @brief The current app has been authorized.
     * @since 20
     */
    INPUT_INJECTION_AUTHORIZED = 3900007,
    /**
     * @brief Other apps have been authorized.
     * @since 20
     */
    INPUT_INJECTION_AUTHORIZED_OTHERS = 3900008,
    /**
     * @brief The current app is not the focused app.
     * @since 20
     */
    INPUT_APP_NOT_FOCUSED = 3900009,
    /**
     * @brief No mouse-type input peripheral is available.
     * @since 20
     */
    INPUT_DEVICE_NO_POINTER = 3900010,
    /**
     * @brief Invalid window ID.
     * @since 22
     */
    INPUT_INVALID_WINDOWID = 26500001
} Input_Result;

/**
 * @brief Enumerates touch tool types of an input device.
 *
 * @since 24
 */
typedef enum Input_TouchEventToolType {
    /**
     * @brief Finger.
     * @since 24
     */
    TOOL_TYPE_FINGER = 0,

    /**
     * @brief Stylus.
     * @since 24
     */
    TOOL_TYPE_PEN = 1,

    /**
     * @brief Eraser-type device.
     * @since 24
     */
    TOOL_TYPE_RUBBER = 2,

    /**
     * @brief Brush device.
     * @since 24
     */
    TOOL_TYPE_BRUSH = 3,

    /**
     * @brief Pencil device.
     * @since 24
     */
    TOOL_TYPE_PENCIL = 4,

    /**
     * @brief Airbrush device.
     * @since 24
     */
    TOOL_TYPE_AIRBRUSH = 5,

    /**
     * @brief Mouse device.
     * @since 24
     */
    TOOL_TYPE_MOUSE = 6,

    /**
     * @brief Lens device.
     * @since 24
     */
    TOOL_TYPE_LENS = 7
} Input_TouchEventToolType;

/**
 * @brief Defines the callback used to return hotkey events.
 *
 * @param hotkey [in] Hotkey object.
 * @since 14
 */
typedef void (*Input_HotkeyCallback)(Input_Hotkey* hotkey);

/**
 * @brief Defines input device information, which is used to describe the basic information and capability
 * characteristics of an input device, including attributes such as the device type and device ID. You can use this
 * struct to obtain and manage detailed information about input devices, facilitating device identification and
 * configuration management.
 * @see {@link OH_Input_CreateDeviceInfo} Creates a **deviceInfo** object. You can call
 *     {@link OH_Input_DestroyDeviceInfo} to destroy a **deviceInfo** object.
 * @see {@link OH_Input_DestroyDeviceInfo} Destroys a **deviceInfo** object.
 *
 * @since 13
 */
typedef struct Input_DeviceInfo Input_DeviceInfo;

/**
 * @brief Defines the pixel map resource of the custom mouse pointer object.
 * @see {@link OH_Input_CustomCursor_Create} Creates a custom mouse pointer object. You can call
 *     {@link OH_Input_CustomCursor_Destroy} to destroy a custom mouse pointer object.
 * @see {@link OH_Input_CustomCursor_Destroy} Destroys a custom mouse pointer object.
 *
 * @since 22
 */
typedef struct Input_CustomCursor Input_CustomCursor;
/**
 * @brief Defines custom mouse cursor configuration, which is used to define and manage the display style and
 * interaction behavior of the mouse cursor in an application. It supports different cursor styles (such as default,
 * hand, and text input), providing users with more intuitive operation feedback and enhancing user experience.
 * @see {@link OH_Input_CursorConfig_Create} Creates a custom mouse cursor configuration object. You can call
 *     {@link OH_Input_CursorConfig_Destroy} to destroy a custom mouse cursor configuration object.
 * @see {@link OH_Input_CursorConfig_Destroy} Destroys a custom mouse cursor configuration object.
 *
 * @since 22
 */
typedef struct Input_CursorConfig Input_CursorConfig;
/**
 * @brief Defines a lifecycle callback for **keyEvent**. If the callback is triggered, **keyEvent** will be
 * destroyed.
 *
 * @param keyEvent [in] **KeyEvent** object, which can be created through {@link OH_Input_CreateKeyEvent}.
 *     <br>If the key event object is no longer needed, destroy it by calling {@link OH_Input_DestroyKeyEvent}.
 * @since 12
 */
typedef void (*Input_KeyEventCallback)(const Input_KeyEvent* keyEvent);

/**
 * @brief Defines a lifecycle callback for **mouseEvent**. The lifecycle of the mouseEvent is limited to the callback
 * function.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @since 12
 */
typedef void (*Input_MouseEventCallback)(const Input_MouseEvent* mouseEvent);
/**
 * @brief Defines the lifecycle callback for **TouchEvent**. The lifecycle of the touchEvent is limited to the
 * callback function.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @since 12
 */
typedef void (*Input_TouchEventCallback)(const Input_TouchEvent* touchEvent);
/**
 * @brief Defines a lifecycle callback for **axisEvent**. The lifecycle of the axisEvent is limited to the callback
 * function.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @since 12
 */
typedef void (*Input_AxisEventCallback)(const Input_AxisEvent* axisEvent);
/**
 * @brief Callback used to receive input device hot-plug events.
 *
 * @param deviceId [in] Unique ID of the input device. If a physical device is repeatedly reinstalled or restarted, its
 *     ID may change.
 * @since 13
 */
typedef void (*Input_DeviceAddedCallback)(int32_t deviceId);
/**
 * @brief Callback used to receive input device hot-unplug events.
 *
 * @param deviceId [in] Unique ID of the input device. If a physical device is repeatedly reinstalled or restarted, its
 *     ID may change.
 * @since 13
 */
typedef void (*Input_DeviceRemovedCallback)(int32_t deviceId);
/**
 * @brief Defines a callback used to receive the injection permission authorization status.
 *
 * @param authorizedStatus [in] Injection permission authorization status.
 * @since 20
 */
typedef void (*Input_InjectAuthorizeCallback)(Input_InjectionStatus authorizedStatus);

/**
 * @brief Defines the interceptor callback event structure, which is used to define the callback types
 * required for input event interception. Mouse interception events, touch input events, and axis events
 * are supported.
 * @since 12
 */
typedef struct Input_InterceptorEventCallback {
    /**
     * @brief Callback for mouse events.
     * @since 12
     */
    Input_MouseEventCallback mouseCallback;
    /**
     * @brief Callback for touch input events.
     * @since 12
     */
    Input_TouchEventCallback touchCallback;
    /**
     * @brief Callback for axis events.
     * @since 12
     */
    Input_AxisEventCallback axisCallback;
} Input_InterceptorEventCallback;

/**
 * @brief Defines the struct for listening for device hot swapping. It is applicable to applications that need to
 * respond to input device connection and disconnection in real time, such as games and music players. By listening for
 * device hot swapping events, applications can update the input status in a timely manner, improving user experience
 * and avoiding exceptions caused by device disconnection.
 *
 * @since 13
 */
typedef struct Input_DeviceListener {
    /**
     * @brief Defines a callback used to receive device hot-plug events.
     */
    Input_DeviceAddedCallback deviceAddedCallback;

    /**
     * @brief Defines a callback used to receive device hot-unplug events.
     */
    Input_DeviceRemovedCallback deviceRemovedCallback;
} Input_DeviceListener;

/**
 * @brief Event interceptor options, which are used to configure parameters and rules for input event interception.
 * Interception control for key events, mouse events, touchscreen events, and axis events are supported.
 * @see {@link OH_Input_AddKeyEventInterceptor} Adds an interceptor for key events. If multiple interceptors are added,
 *     only the first one takes effect. Key events are intercepted only when the application gains focus.
 * @see {@link OH_Input_RemoveKeyEventInterceptor} Removes the interceptor for key events.
 * @see {@link OH_Input_AddInputEventInterceptor} Adds an interceptor for input events, including mouse, touch, and
 *     axis events. If multiple interceptors are added, only the first one takes effect. Input events are intercepted
 *     only when the application window is hit.
 * @see {@link OH_Input_RemoveInputEventInterceptor} Removes the interceptor for input events, including mouse, touch,
 *     and axis events.
 * @since 12
 */
typedef struct Input_InterceptorOptions Input_InterceptorOptions;

/**
 * @brief Queries the key state struct object.
 *
 * @param keyState [in,out] Key state struct object. For details, see {@link Input_KeyStateAction}.
 * @return If the operation is successful, {@link INPUT_SUCCESS} is returned; if parameter verification fails,
 *     {@link INPUT_PARAMETER_ERROR} is returned.
 * @since 12
 */
Input_Result OH_Input_GetKeyState(struct Input_KeyState* keyState);

/**
 * @brief Creates a key state struct object. You can call {@link OH_Input_DestroyKeyState} to destroy a key state
 * struct object.
 *
 * @return <ul>
 *         <li>If the operation is successful, {@link Input_KeyState} is returned.</li>
 *         <li>Otherwise, a null pointer is returned.</li>
 *         </ul>
 * @release OH_Input_DestroyKeyState {return}
 * @since 12
 */
struct Input_KeyState* OH_Input_CreateKeyState();

/**
 * @brief Destroys a key state struct object.
 *
 * @param keyState [in] Key state struct object. For details, see {@link Input_KeyStateAction}.
 * @since 12
 */
void OH_Input_DestroyKeyState(struct Input_KeyState** keyState);

/**
 * @brief Sets the key value of a key state object.
 *
 * @param keyState [in] Pointer to the key state struct object. For details, see {@link Input_KeyStateAction}.
 * @param keyCode [in] Key code. For details, see {@link oh_key_code.h#Input_KeyCode}.
 * @since 12
 */
void OH_Input_SetKeyCode(struct Input_KeyState* keyState, int32_t keyCode);

/**
 * @brief Obtains the key value of a key state object.
 *
 * @param keyState [in] Key state struct object. For details, see {@link Input_KeyStateAction}.
 * @return Key value of the key state object. For details, see {@link Input_KeyStateAction}.
 * @since 12
 */
int32_t OH_Input_GetKeyCode(const struct Input_KeyState* keyState);

/**
 * @brief Sets whether the key specific to a key state object is pressed.
 *
 * @param keyState [in] Key state struct object. For details, see {@link Input_KeyStateAction}.
 * @param keyAction [in] Whether a key is pressed. For details, see {@link Input_KeyEventAction}.
 * @since 12
 */
void OH_Input_SetKeyPressed(struct Input_KeyState* keyState, int32_t keyAction);

/**
 * @brief Checks whether the key specific to a key state object is pressed.
 *
 * @param keyState [in] Pointer to the key state struct object. For details, see {@link Input_KeyStateAction}.
 * @return Key pressing status of the key state object. For details, see {@link Input_KeyStateAction}.
 * @since 12
 */
int32_t OH_Input_GetKeyPressed(const struct Input_KeyState* keyState);

/**
 * @brief Sets the key switch of the key state object.
 *
 * @param keyState [in] Key state struct object. For details, see {@link Input_KeyStateAction}.
 * @param keySwitch [in] Key switch.
 * @since 12
 */
void OH_Input_SetKeySwitch(struct Input_KeyState* keyState, int32_t keySwitch);

/**
 * @brief Injects a key event.
 * <br>This API does not take effect if the user has not granted authorization and the caller does not have
 * ohos.permission.CONTROL_DEVICE or ohos.permission.ENTERPRISE_CONTROL_DEVICE permission.
 * Since API version 20, you are advised to use {@link OH_Input_RequestInjection} to request the required
 * permission before calling this API. If the status returned by {@link OH_Input_QueryAuthorizedStatus} is
 * {@link AUTHORIZED}, then you can call this API.
 * <br>Since API version 22, if the key press event (KEY_ACTION_DOWN) of a modifier key
 * (KEYCODE_META_LEFT, KEYCODE_META_RIGHT, KEYCODE_CTRL_LEFT, KEYCODE_CTRL_RIGHT,
 * KEYCODE_ALT_LEFT, KEYCODE_ALT_RIGHT, KEYCODE_SHIFT_LEFT, KEYCODE_SHIFT_RIGHT,
 * KEYCODE_CAPS_LOCK, KEYCODE_SCROLL_LOCK, or KEYCODE_NUM_LOCK) is injected, the release event
 * (KEY_ACTION_UP) of the key needs to be injected in a timely manner to avoid the key being pressed
 * for a long time.
 * <br>Since API version 26.0.0, callers that have the ohos.permission.CONTROL_DEVICE permission can use this API
 * directly.
 * <br>Since API version 26.1.0, callers that have ohos.permission.CONTROL_DEVICE or
 * ohos.permission.ENTERPRISE_CONTROL_DEVICE permission can use this API.
 * directly.
 *
 * @permission ohos.permission.CONTROL_DEVICE [since 26.0.0 - 26.0.1]
 * @permission ohos.permission.CONTROL_DEVICE or ohos.permission.ENTERPRISE_CONTROL_DEVICE [since 26.1.0]
 * @param keyEvent [in] KeyEvent object, which can be created through {@link OH_Input_CreateKeyEvent}. You can call
 * {@link OH_Input_SetKeyEventKeyCode} and {@link OH_Input_SetKeyEventAction} to set the key value and key
 * event type of the key event object.
 *     <br>If the key event object is no longer needed, destroy it by calling {@link OH_Input_DestroyKeyEvent}.
 * @return Return value of the OH_Input_InjectKeyEvent function.
 *     <ul>
 *     <li>Returns {@link INPUT_SUCCESS} if the injection is successful.</li>
 *     <li>Returns {@link INPUT_PERMISSION_DENIED} if the permission is missing.</li>
 *     <li>Returns {@link INPUT_PARAMETER_ERROR} if the parameter is invalid.</li>
 *     </ul>
 * @since 12
 */
int32_t OH_Input_InjectKeyEvent(const struct Input_KeyEvent* keyEvent);

/**
 * @brief Obtains the key switch of the key state object.
 *
 * @param keyState [in] Pointer to the key state struct object. For details, see {@link Input_KeyStateAction}.
 * @return Key switch of the key state object. For details, see {@link Input_KeyStateAction}.
 * @since 12
 */
int32_t OH_Input_GetKeySwitch(const struct Input_KeyState* keyState);

/**
 * @brief Creates a key event object. You can call {@link OH_Input_DestroyKeyEvent} to destroy a key event object.
 *
 * @return {@link Input_KeyEvent} pointer object if the operation is successful; a null pointer otherwise.
 * @since 12
 */
struct Input_KeyEvent* OH_Input_CreateKeyEvent();

/**
 * @brief Destroys a key event object.
 *
 * @param keyEvent [in] Key event object.
 * @since 12
 */
void OH_Input_DestroyKeyEvent(struct Input_KeyEvent** keyEvent);
/**
 * @brief Sets the key event type.
 *
 * @param keyEvent [in] **KeyEvent** object, which can be created through {@link OH_Input_CreateKeyEvent}.
 *     <br>If the key event object is no longer needed, destroy it by calling {@link OH_Input_DestroyKeyEvent}.
 * @param action [in] Key event type. For details, see {@link Input_KeyEventAction}.
 * @since 12
 */
void OH_Input_SetKeyEventAction(struct Input_KeyEvent* keyEvent, int32_t action);
/**
 * @brief Obtains the key event action.
 *
 * @param keyEvent [in] **KeyEvent** object, which can be created through {@link OH_Input_CreateKeyEvent}.
 *     <br>If the key event object is no longer needed, destroy it by calling {@link OH_Input_DestroyKeyEvent}.
 * @return Key event type. For details, see {@link Input_KeyEventAction}.
 * @since 12
 */
int32_t OH_Input_GetKeyEventAction(const struct Input_KeyEvent* keyEvent);
/**
 * @brief Sets the key code value for a key event.
 *
 * @param keyEvent [in] **KeyEvent** object, which can be created through {@link OH_Input_CreateKeyEvent}.
 *     <br>If the key event object is no longer needed, destroy it by calling {@link OH_Input_DestroyKeyEvent}.
 * @param keyCode [in] Key value. For details, see {@link oh_key_code.h#Input_KeyCode}.
 * @since 12
 */
void OH_Input_SetKeyEventKeyCode(struct Input_KeyEvent* keyEvent, int32_t keyCode);
/**
 * @brief Obtains the key code value of a key event.
 *
 * @param keyEvent [in] **KeyEvent** object, which can be created through {@link OH_Input_CreateKeyEvent}.
 *     <br>If the key event object is no longer needed, destroy it by calling {@link OH_Input_DestroyKeyEvent}.
 * @return Key code of a key event. For details, see {@link oh_key_code.h#Input_KeyCode}.
 * @since 12
 */
int32_t OH_Input_GetKeyEventKeyCode(const struct Input_KeyEvent* keyEvent);
/**
 * @brief Sets the time when a key event occurs.
 *
 * @param keyEvent [in] **KeyEvent** object, which can be created through {@link OH_Input_CreateKeyEvent}.
 *     <br>If the key event object is no longer needed, destroy it by calling {@link OH_Input_DestroyKeyEvent}.
 * @param actionTime [in] Time when the key event occurred, representing the number of microseconds elapsed since system
 *     startup, in microseconds (μs).
 * @since 12
 */
void OH_Input_SetKeyEventActionTime(struct Input_KeyEvent* keyEvent, int64_t actionTime);
/**
 * @brief Obtains the time when a key event occurs.
 *
 * @param keyEvent [in] **KeyEvent** object, which can be created through {@link OH_Input_CreateKeyEvent}.
 *     <br>If the key event object is no longer needed, destroy it by calling {@link OH_Input_DestroyKeyEvent}.
 * @return Returns the time when the key event occurred, representing the number of microseconds elapsed since system
 *     startup, in microseconds (μs).
 * @since 12
 */
int64_t OH_Input_GetKeyEventActionTime(const struct Input_KeyEvent* keyEvent);
/**
 * @brief Sets the window ID of a key event.
 *
 * @param keyEvent [in] **KeyEvent** object, which can be created through {@link OH_Input_CreateKeyEvent}.
 *     <br>If the key event object is no longer needed, destroy it by calling {@link OH_Input_DestroyKeyEvent}.
 * @param windowId [in] Window ID of the key event.
 * @since 15
 */
void OH_Input_SetKeyEventWindowId(struct Input_KeyEvent* keyEvent, int32_t windowId);
/**
 * @brief Obtains the window ID of a key event.
 *
 * @param keyEvent [in] **KeyEvent** object, which can be created through {@link OH_Input_CreateKeyEvent}.
 *     <br>If the key event object is no longer needed, destroy it by calling {@link OH_Input_DestroyKeyEvent}.
 * @return Window ID of the key event.
 * @since 15
 */
int32_t OH_Input_GetKeyEventWindowId(const struct Input_KeyEvent* keyEvent);
/**
 * @brief Sets the screen ID of a key event.
 *
 * @param keyEvent [in] **KeyEvent** object, which can be created through {@link OH_Input_CreateKeyEvent}.
 *     <br>If the key event object is no longer needed, destroy it by calling {@link OH_Input_DestroyKeyEvent}.
 * @param displayId [in] Screen ID of the key event.
 * @since 15
 */
void OH_Input_SetKeyEventDisplayId(struct Input_KeyEvent* keyEvent, int32_t displayId);
/**
 * @brief Obtains the screen ID of a key event.
 *
 * @param keyEvent [in] **KeyEvent** object, which can be created through {@link OH_Input_CreateKeyEvent}.
 *     <br>If the key event object is no longer needed, destroy it by calling {@link OH_Input_DestroyKeyEvent}.
 * @return Screen ID of the key event.
 * @since 15
 */
int32_t OH_Input_GetKeyEventDisplayId(const struct Input_KeyEvent* keyEvent);

/**
 * @brief Obtains the ID of a key event.
 *
 * @param keyEvent [in] Key event object. You can create a key event object by calling {@link OH_Input_CreateKeyEvent}.
 *     <br>After using it, destroy the key event object by calling {@link OH_Input_DestroyKeyEvent}.
 * @param eventId [out] ID of the key event.
 * @return Return value of the **OH_Input_GetKeyEventId** function.
 *     <br>{@link INPUT_SUCCESS} if the operation is successful;
 *     <br>{@link INPUT_PARAMETER_ERROR} if the parameter verification fails.
 * @since 21
 */
Input_Result OH_Input_GetKeyEventId(const struct Input_KeyEvent* keyEvent, int32_t* eventId);

/**
 * @brief Adds a hook function for key event interception.
 * <br>You can call {@link OH_Input_RemoveKeyEventHook} to remove a hook function that has been added. Multiple hook
 * functions can be set for an application, but only one hook function can be set for a process. The most recently
 * added hook function has a higher priority.
 * <!--RP1--><!--RP1End-->
 *
 * @permission ohos.permission.HOOK_KEY_EVENT
 * @param callback [in] Hook function, which is used to intercept all key events to be distributed.
 * @return Return value of the **OH_Input_AddKeyEventHook** function.
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} if the operation is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} if the parameter verification fails.</li>
 *     <li>{@link INPUT_DEVICE_NOT_SUPPORTED} if the function is not supported.</li>
 *     <li>{@link INPUT_PERMISSION_DENIED} if the permission verification fails.</li>
 *     <li>{@link INPUT_REPEAT_INTERCEPTOR} if the hook function is set repeatedly (only one hook function can be
 *     set for a process).</li>
 *     <li>{@link INPUT_SERVICE_EXCEPTION} if the service is abnormal.</li>
 *     </ul>
 * @since 21
 */
Input_Result OH_Input_AddKeyEventHook(Input_KeyEventCallback callback);

/**
 * @brief Removes the hook function for key event interception.
 * <br>This API is usually used together with {@link OH_Input_AddKeyEventHook}.
 *
 * @param callback [in] Hook function, which is used to intercept all key events to be distributed.
 * @return Return value of the OH_Input_RemoveKeyEventHook function:
 *     <ul>
 *     <li>Returns {@link INPUT_SUCCESS} if the operation is successful. If no corresponding hook was added before,
 *     success is also returned upon removal.</li>
 *     <li>Returns {@link INPUT_PARAMETER_ERROR} if the parameter check fails.</li>
 *     <li>Returns {@link INPUT_SERVICE_EXCEPTION} if a service exception occurs. Retry.</li>
 *     </ul>
 * @since 21
 */
Input_Result OH_Input_RemoveKeyEventHook(Input_KeyEventCallback callback);

/**
 * @brief Redispatches key events.
 * <br>Only key events intercepted by the hook function can be redispatched, and these events must maintain the
 * original priority sequence.
 * <br>After this API is called, key events will be redispatched within 3 seconds. If the redispatch is not completed
 * within 3 seconds, {@link INPUT_PARAMETER_ERROR} is reported.
 * <br>Successful redispatch requires correct mapping of events. If one or more {@link KEY_ACTION_DOWN} events are
 * redispatched, the {@link KEY_ACTION_UP} or {@link KEY_ACTION_CANCEL} event can be redispatched.
 * <br>If only the {@link KEY_ACTION_UP} or {@link KEY_ACTION_CANCEL} key events are redispatched, the API call is
 * successful, but the dispatch is not actually performed.
 * <br>If the redispatched event is not intercepted by the hook function, the API call is successful, but the dispatch
 * is not actually performed.
 *
 * @param eventId [in] ID of the key event, which can be obtained through {@link OH_Input_GetKeyEventId}.
 * @return Return value of OH_Input_DispatchToNextHandler:
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates a parameter check failure. You can use
 *     {@link OH_Input_GetKeyEventId} to check whether the passed eventId is accurate.</li>
 *     <li>{@link INPUT_SERVICE_EXCEPTION} indicates a service exception. Try again.</li>
 *     </ul>
 * @since 21
 */
Input_Result OH_Input_DispatchToNextHandler(int32_t eventId);

/**
 * @brief Injects a mouse event by using coordinates in the relative coordinate system with the upper-left corner of
 * the specified screen as the origin.
 * <br>This API does not take effect if the user has not granted authorization and the caller does not have
 * ohos.permission.CONTROL_DEVICE or ohos.permission.ENTERPRISE_CONTROL_DEVICE permission.
 * <br>Since API version 20, you are advised to use {@link OH_Input_RequestInjection} to request the required
 * permission before calling this API. If the status returned by {@link OH_Input_QueryAuthorizedStatus} is
 * {@link AUTHORIZED}, then you can call this API.
 * <br>Since API version 26.0.0, callers that have the ohos.permission.CONTROL_DEVICE permission can use this API
 * directly.
 * <br>Since API version 26.1.0, callers that have ohos.permission.CONTROL_DEVICE or
 * ohos.permission.ENTERPRISE_CONTROL_DEVICE permission can use this API.
 *
 * @permission ohos.permission.CONTROL_DEVICE [since 26.0.0 - 26.0.1]
 * @permission ohos.permission.CONTROL_DEVICE or ohos.permission.ENTERPRISE_CONTROL_DEVICE [since 26.1.0]
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @return Return value of OH_Input_InjectMouseEvent.
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates successful injection.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates a parameter error.</li>
 *     <li>{@link INPUT_PERMISSION_DENIED} indicates permission missing.</li>
 *     </ul>
 * @since 12
 */
int32_t OH_Input_InjectMouseEvent(const struct Input_MouseEvent* mouseEvent);

/**
 * @brief Injects a mouse event by using coordinates in the global coordinate system with the upper-left corner of the
 * primary screen as the origin.
 * <br>This API does not take effect if the user has not granted authorization and the caller does not have
 * ohos.permission.CONTROL_DEVICE or ohos.permission.ENTERPRISE_CONTROL_DEVICE permission.
 * <br>Since API version 20, you are advised to use {@link OH_Input_RequestInjection} to request the required
 * permission before calling this API. If the status returned by {@link OH_Input_QueryAuthorizedStatus} is
 * {@link AUTHORIZED}, then you can call this API.
 * <br>Since API version 26.0.0, callers that have the ohos.permission.CONTROL_DEVICE permission can use this API
 * directly.
 * <br>Since API version 26.1.0, callers that have ohos.permission.CONTROL_DEVICE or
 * ohos.permission.ENTERPRISE_CONTROL_DEVICE permission can use this API.
 *
 * @permission ohos.permission.CONTROL_DEVICE [since 26.0.0 - 26.0.1]
 * @permission ohos.permission.CONTROL_DEVICE or ohos.permission.ENTERPRISE_CONTROL_DEVICE [since 26.1.0]
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @return Return value of OH_Input_InjectMouseEventGlobal.
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates successful injection.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates a parameter error.</li>
 *     <li>{@link INPUT_PERMISSION_DENIED} indicates permission missing.</li>
 *     </ul>
 * @since 20
 */
int32_t OH_Input_InjectMouseEventGlobal(const struct Input_MouseEvent* mouseEvent);

/**
 * @brief Creates a mouse event object. You can call {@link OH_Input_DestroyMouseEvent} to destroy a mouse event
 * object.
 *
 * @return {@link Input_MouseEvent} pointer object if the operation is successful; a null pointer otherwise.
 * @since 12
 */
struct Input_MouseEvent* OH_Input_CreateMouseEvent();

/**
 * @brief Destroys a mouse event object.
 *
 * @param mouseEvent [in] Mouse event object.
 * @since 12
 */
void OH_Input_DestroyMouseEvent(struct Input_MouseEvent** mouseEvent);
/**
 * @brief Sets the action for a mouse event.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @param action [in] Mouse action. For details, see {@link Input_MouseEventAction}.
 * @since 12
 */
void OH_Input_SetMouseEventAction(struct Input_MouseEvent* mouseEvent, int32_t action);
/**
 * @brief Obtains the action of a mouse event.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @return Mouse action. For details, see {@link Input_MouseEventAction}.
 * @since 12
 */
int32_t OH_Input_GetMouseEventAction(const struct Input_MouseEvent* mouseEvent);

/**
 * @brief Sets the X coordinate of the mouse event in the relative coordinate system with the upper-left corner of the
 * specified screen as the origin.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @param displayX [in] X-coordinate in the relative coordinate system with the upper-left corner of the specified
 *     screen as the origin, in px.
 * @since 12
 */
void OH_Input_SetMouseEventDisplayX(struct Input_MouseEvent* mouseEvent, int32_t displayX);

/**
 * @brief Obtains the X coordinate of the mouse event in the relative coordinate system with the upper-left corner of
 * the specified screen as the origin.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @return The X coordinate of the mouse event in the relative coordinate system with the upper-left corner of the
 *     specified screen as the origin, in px.
 * @since 12
 */
int32_t OH_Input_GetMouseEventDisplayX(const struct Input_MouseEvent* mouseEvent);

/**
 * @brief Sets the Y coordinate of the mouse event in the relative coordinate system with the upper-left corner of the
 * specified screen as the origin.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @param displayY [in] Y coordinate of the mouse event in the relative coordinate system with the upper-left corner of
 *     the specified screen as the origin, in px.
 * @since 12
 */
void OH_Input_SetMouseEventDisplayY(struct Input_MouseEvent* mouseEvent, int32_t displayY);

/**
 * @brief Obtains the Y coordinate of the mouse event in the relative coordinate system with the upper-left corner of
 * the specified screen as the origin.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @return Y-coordinate of the mouse event in the relative coordinate system with the upper-left corner of the
 *     specified screen as the origin, in px.
 * @since 12
 */
int32_t OH_Input_GetMouseEventDisplayY(const struct Input_MouseEvent* mouseEvent);
/**
 * @brief Sets the button for a mouse event.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @param button [in] Mouse button. For details, see {@link Input_MouseEventButton}.
 * @since 12
 */
void OH_Input_SetMouseEventButton(struct Input_MouseEvent* mouseEvent, int32_t button);
/**
 * @brief Obtains the button of a mouse event.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @return Mouse button.
 *     <br>For details, see {@link Input_MouseEventButton}.
 * @since 12
 */
int32_t OH_Input_GetMouseEventButton(const struct Input_MouseEvent* mouseEvent);

/**
 * @brief Sets the axis type for a mouse event.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @param axisType [in] Mouse axis type, such as vertical axis and horizontal axis. For details, see
 *     {@link InputEvent_MouseAxis}.
 * @since 12
 */
void OH_Input_SetMouseEventAxisType(struct Input_MouseEvent* mouseEvent, int32_t axisType);
/**
 * @brief Obtains the axis type of a mouse event.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @return Enumerates mouse axis types.
 *     <br>For details, see {@link InputEvent_MouseAxis}.
 * @since 12
 */
int32_t OH_Input_GetMouseEventAxisType(const struct Input_MouseEvent* mouseEvent);
/**
 * @brief Sets the axis value for a mouse axis event.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @param axisValue [in] Value of the axis event. A positive value indicates scrolling forward (for example, 1.0
 *     indicates scrolling forward by one unit), a negative value indicates scrolling backward (for example, -1.0
 *     indicates scrolling backward by one unit), and zero indicates no scrolling.
 * @since 12
 */
void OH_Input_SetMouseEventAxisValue(struct Input_MouseEvent* mouseEvent, float axisValue);
/**
 * @brief Obtains the axis value of a mouse axis event.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @return Axis event value.
 * @since 12
 */
float OH_Input_GetMouseEventAxisValue(const struct Input_MouseEvent* mouseEvent);

/**
 * @brief Sets the time when a mouse event occurs.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @param actionTime [in] Time when the mouse event occurred, representing the number of microseconds elapsed since
 *     system startup, in microseconds (μs).
 * @since 12
 */
void OH_Input_SetMouseEventActionTime(struct Input_MouseEvent* mouseEvent, int64_t actionTime);

/**
 * @brief Obtains the time when a mouse event occurs.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @return Returns the time when the mouse event occurred, representing the number of microseconds elapsed since system
 *     startup, in microseconds (μs).
 * @since 12
 */
int64_t OH_Input_GetMouseEventActionTime(const struct Input_MouseEvent* mouseEvent);
/**
 * @brief Sets the window ID of a mouse event.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @param windowId [in] Window ID of the mouse event.
 * @since 15
 */
void OH_Input_SetMouseEventWindowId(struct Input_MouseEvent* mouseEvent, int32_t windowId);
/**
 * @brief Obtains the window ID of a mouse event.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @return Window ID of the mouse event.
 * @since 15
 */
int32_t OH_Input_GetMouseEventWindowId(const struct Input_MouseEvent* mouseEvent);
/**
 * @brief Sets the screen ID of a mouse event.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @param displayId [in] Screen ID of the mouse event.
 * @since 15
 */
void OH_Input_SetMouseEventDisplayId(struct Input_MouseEvent* mouseEvent, int32_t displayId);
/**
 * @brief Obtains the screen ID of a mouse event.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @return Screen ID if the operation is successful; **-1** if **mouseEvent** is null.
 * @since 15
 */
int32_t OH_Input_GetMouseEventDisplayId(const struct Input_MouseEvent* mouseEvent);

/**
 * @brief Sets the X coordinate of the mouse event in the global coordinate system with the upper-left corner of the
 * primary screen as the origin.
 *
 * @param mouseEvent [in] Mouse Event object, which can be created through the {@link OH_Input_CreateMouseEvent} API.
 *     <br>After use, the Mouse Event object must be destroyed through the {@link OH_Input_DestroyMouseEvent} API.
 * @param globalX [in] X coordinate of the Mouse Event in the global coordinate system with the origin at the upper left
 *     corner of the primary screen, in px.
 * @since 20
 */
void OH_Input_SetMouseEventGlobalX(struct Input_MouseEvent* mouseEvent, int32_t globalX);

/**
 * @brief Obtains the X coordinate of the mouse event in the global coordinate system with the upper-left corner of the
 * primary screen as the origin.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @return X-coordinate in the global coordinate system with the origin at the upper left corner of the primary screen,
 *     in px.
 * @since 20
 */
int32_t OH_Input_GetMouseEventGlobalX(const struct Input_MouseEvent* mouseEvent);

/**
 * @brief Sets the Y coordinate of the mouse event in the global coordinate system with the upper-left corner of the
 * primary screen as the origin.
 *
 * @param mouseEvent [in] Mouse Event object, which can be created through the {@link OH_Input_CreateMouseEvent} API.
 *     <br>After use, the Mouse Event object must be destroyed through the {@link OH_Input_DestroyMouseEvent} API.
 * @param globalY [in] Y-coordinate of the mouse event in the global coordinate system with the origin at the upper left
 *     corner of the primary screen, in px.
 * @since 20
 */
void OH_Input_SetMouseEventGlobalY(struct Input_MouseEvent* mouseEvent, int32_t globalY);

/**
 * @brief Obtains the Y coordinate of the mouse event in the global coordinate system with the upper-left corner of the
 * primary screen as the origin.
 *
 * @param mouseEvent [in] Mouse event object. You can call {@link OH_Input_CreateMouseEvent} to create a mouse event
 *     object.
 *     <br>If the mouse event object is no longer needed, destroy it by calling {@link OH_Input_DestroyMouseEvent}.
 * @return The Y coordinate of the mouse event in the global coordinate system with the origin at the upper left corner
 *     of the primary screen, in px.
 * @since 20
 */
int32_t OH_Input_GetMouseEventGlobalY(const struct Input_MouseEvent* mouseEvent);

/**
 * @brief Injects a touch event by using coordinates in the relative coordinate system with the upper-left corner of
 * the specified screen as the origin.
 * <br>This API does not take effect if the user has not granted authorization and the caller does not have
 * ohos.permission.CONTROL_DEVICE or ohos.permission.ENTERPRISE_CONTROL_DEVICE permission.
 * <br>Since API version 20, you are advised to use {@link OH_Input_RequestInjection} to request the required
 * permission before calling this API. If the status returned by {@link OH_Input_QueryAuthorizedStatus} is
 * {@link AUTHORIZED}, then you can call this API.
 * <br>Since API version 26.0.0, callers that have the ohos.permission.CONTROL_DEVICE permission can use this API
 * directly.
 * <br>Since API version 26.1.0, callers that have ohos.permission.CONTROL_DEVICE or
 * ohos.permission.ENTERPRISE_CONTROL_DEVICE permission can use this API.
 *
 * @permission ohos.permission.CONTROL_DEVICE [since 26.0.0 - 26.0.1]
 * @permission ohos.permission.CONTROL_DEVICE or ohos.permission.ENTERPRISE_CONTROL_DEVICE [since 26.1.0]
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @return Return value of the OH_Input_InjectTouchEvent function.
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the injection is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates a parameter error.</li>
 *     </ul>
 * @since 12
 */
int32_t OH_Input_InjectTouchEvent(const struct Input_TouchEvent* touchEvent);

/**
 * @brief Injects a touch event by using coordinates in the global coordinate system with the upper-left corner of the
 * primary screen as the origin.
 * <br>This API does not take effect if the event injection authorization is not granted and the caller does not have
 * ohos.permission.CONTROL_DEVICE or ohos.permission.ENTERPRISE_CONTROL_DEVICE permission.
 * <br>Since API version 20, you are advised to use {@link OH_Input_RequestInjection} to request the required
 * permission before calling this API. If the status returned by {@link OH_Input_QueryAuthorizedStatus} is
 * {@link AUTHORIZED}, then you can call this API.
 * <br>Since API version 26.0.0, callers that have the ohos.permission.CONTROL_DEVICE permission can use this API
 * directly.
 * <br>Since API version 26.1.0, callers that have ohos.permission.CONTROL_DEVICE or
 * ohos.permission.ENTERPRISE_CONTROL_DEVICE permission can use this API.
 *
 * @permission ohos.permission.CONTROL_DEVICE [since 26.0.0 - 26.0.1]
 * @permission ohos.permission.CONTROL_DEVICE or ohos.permission.ENTERPRISE_CONTROL_DEVICE [since 26.1.0]
 *
 * @param touchEvent [in] TouchEvent object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @return Result code of the OH_Input_InjectTouchEventGlobal function.
 *     <ul>
 *     <li>Returns {@link INPUT_SUCCESS} if the injection is successful.</li>
 *     <li>Returns {@link INPUT_PARAMETER_ERROR} if the parameter is invalid.</li>
 *     <li>Returns {@link INPUT_PERMISSION_DENIED} if the permission is missing.</li>
 *     </ul>
 * @since 20
 */
int32_t OH_Input_InjectTouchEventGlobal(const struct Input_TouchEvent* touchEvent);

/**
 * @brief Creates a **TouchEvent** object. You can call {@link OH_Input_DestroyTouchEvent} to destroy a touch event
 * object.
 *
 * @return {@link Input_TouchEvent} pointer object if the operation is successful; a null pointer otherwise.
 * @since 12
 */
struct Input_TouchEvent* OH_Input_CreateTouchEvent();

/**
 * @brief Destroys a **TouchEvent** object.
 *
 * @param touchEvent [in] **TouchEvent** object.
 * @since 12
 */
void OH_Input_DestroyTouchEvent(struct Input_TouchEvent** touchEvent);
/**
 * @brief Sets the action of a touch event.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @param action [in] Action of the touch event. For details, see {@link Input_TouchEventAction}.
 * @since 12
 */
void OH_Input_SetTouchEventAction(struct Input_TouchEvent* touchEvent, int32_t action);
/**
 * @brief Obtains the action of a touch event.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @return Action of the touch event. For details, see {@link Input_TouchEventAction}.
 * @since 12
 */
int32_t OH_Input_GetTouchEventAction(const struct Input_TouchEvent* touchEvent);
/**
 * @brief Sets the finger ID of a touch event.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @param id [in] Finger ID of a touch event. The ID of the first finger touching the screen is 0, the second is 1, and
 *     so on incrementally.
 * @since 12
 */
void OH_Input_SetTouchEventFingerId(struct Input_TouchEvent* touchEvent, int32_t id);
/**
 * @brief Obtains the finger ID of a touch event.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @return Finger ID of a touch event. The ID of the first finger touching the screen is 0, the second is 1, and so on
 *     incrementally.
 * @since 12
 */
int32_t OH_Input_GetTouchEventFingerId(const struct Input_TouchEvent* touchEvent);

/**
 * @brief Sets the X coordinate of the touch event in the relative coordinate system with the upper-left corner of the
 * specified screen as the origin.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @param displayX [in] X coordinate of the touch screen input event in the relative coordinate system with the
 *     upper-left corner of the specified screen as the origin, in px.
 * @since 12
 */
void OH_Input_SetTouchEventDisplayX(struct Input_TouchEvent* touchEvent, int32_t displayX);

/**
 * @brief Obtains the X coordinate of the touch event in the relative coordinate system with the upper-left corner of
 * the specified screen as the origin.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @return The X coordinate of the touch screen input event in the relative coordinate system with the upper-left
 *     corner of the specified screen as the origin, in px.
 * @since 12
 */
int32_t OH_Input_GetTouchEventDisplayX(const struct Input_TouchEvent* touchEvent);

/**
 * @brief Sets the Y coordinate of the touch event in the relative coordinate system with the upper-left corner of the
 * specified screen as the origin.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @param displayY [in] Y-coordinate of the touch screen input event in the relative coordinate system with the
 *     upper-left corner of the specified screen as the origin, in px.
 * @since 12
 */
void OH_Input_SetTouchEventDisplayY(struct Input_TouchEvent* touchEvent, int32_t displayY);

/**
 * @brief Obtains the Y coordinate of the touch event in the relative coordinate system with the upper-left corner of
 * the specified screen as the origin.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @return The Y coordinate of the touch screen input event in the relative coordinate system with the upper-left
 *     corner of the specified screen as the origin, in px.
 * @since 12
 */
int32_t OH_Input_GetTouchEventDisplayY(const struct Input_TouchEvent* touchEvent);
/**
 * @brief Sets the time when the touch event occurs.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @param actionTime [in] Time when the touch screen input event occurred, indicating the number of microseconds elapsed
 *     since system startup, in microseconds (μs).
 * @since 12
 */
void OH_Input_SetTouchEventActionTime(struct Input_TouchEvent* touchEvent, int64_t actionTime);
/**
 * @brief Obtains the time when the touch event occurs.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @return Time when the touchscreen input event occurs, indicating the number of microseconds elapsed since system
 *     startup, in microseconds (μs).
 * @since 12
 */
int64_t OH_Input_GetTouchEventActionTime(const struct Input_TouchEvent* touchEvent);
/**
 * @brief Sets the window ID of a touch event.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @param windowId [in] Window ID of a touch event.
 * @since 15
 */
void OH_Input_SetTouchEventWindowId(struct Input_TouchEvent* touchEvent, int32_t windowId);
/**
 * @brief Obtains the window ID of a touch event.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @return Window ID of a touch event.
 * @since 15
 */
int32_t OH_Input_GetTouchEventWindowId(const struct Input_TouchEvent* touchEvent);
/**
 * @brief Sets the screen ID of a touch event.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @param displayId [in] Screen ID of a touch event.
 * @since 15
 */
void OH_Input_SetTouchEventDisplayId(struct Input_TouchEvent* touchEvent, int32_t displayId);
/**
 * @brief Obtains the screen ID of a touch event.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @return Screen ID of a touch event.
 * @since 15
 */
int32_t OH_Input_GetTouchEventDisplayId(const struct Input_TouchEvent* touchEvent);

/**
 * @brief Sets the X coordinate of the touch event in the global coordinate system with the upper-left corner of the
 * primary screen as the origin.
 *
 * @param touchEvent [in] Touch screen input event object, which can be created through the
 *     {@link OH_Input_CreateTouchEvent} API.
 *     <br>After use, the touch screen input event object must be destroyed using the
 *     {@link OH_Input_DestroyTouchEvent} API.
 * @param globalX [in] X coordinate of the touch screen input event in the global coordinate system with the upper left
 *     corner of the primary screen as the origin, in px.
 * @since 20
 */
void OH_Input_SetTouchEventGlobalX(struct Input_TouchEvent* touchEvent, int32_t globalX);

/**
 * @brief Obtains the X coordinate of the touch event in the global coordinate system with the upper-left corner of the
 * primary screen as the origin.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @return The X coordinate in the global coordinate system with the upper left corner of the primary screen as the
 *     origin, in px.
 * @since 20
 */
int32_t OH_Input_GetTouchEventGlobalX(const struct Input_TouchEvent* touchEvent);

/**
 * @brief Sets the Y coordinate of the touch event in the global coordinate system with the upper-left corner of the
 * primary screen as the origin.
 *
 * @param touchEvent [in] Touch screen input event object, which can be created through the
 *     {@link OH_Input_CreateTouchEvent} API.
 *     <br>After use, the touch screen input event object must be destroyed using the
 *     {@link OH_Input_DestroyTouchEvent} API.
 * @param globalY [in] Y coordinate of the touch screen input event in the global coordinate system with the upper left
 *     corner of the primary screen as the origin, in px.
 * @since 20
 */
void OH_Input_SetTouchEventGlobalY(struct Input_TouchEvent* touchEvent, int32_t globalY);

/**
 * @brief Obtains the Y coordinate of the touch event in the global coordinate system with the upper-left corner of the
 * primary screen as the origin.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @return The Y coordinate in the global coordinate system with the upper left corner of the primary screen as the
 *     origin for the touch screen input event, in px.
 * @since 20
 */
int32_t OH_Input_GetTouchEventGlobalY(const struct Input_TouchEvent* touchEvent);

/**
 * @brief Sets the pressure of a touchscreen input event. If the pressure is not set, or the set value is not within
 * [0.0, 1.0], the default value is **0.0**.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @param pressure [in] Pressure value. The value range is [0.0, 1.0]. Currently, the minimum pressure that can be
 *     sensed by the touchscreen is 0.0, and the maximum pressure is 1.0. This value has no unit.
 * @return Return value of the OH_Input_SetTouchEventPressure function:
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates that the parameter check failed.</li>
 *     </ul>
 * @since 24
 */
Input_Result OH_Input_SetTouchEventPressure(struct Input_TouchEvent* touchEvent, double pressure);
/**
 * @brief Obtains the pressure of a touchscreen input event.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @return Pressure value, without a unit.
 * @since 24
 */
double OH_Input_GetTouchEventPressure(const struct Input_TouchEvent* touchEvent);

/**
 * @brief Sets the X coordinate of the touch event in the relative coordinate system with the upper-left corner of the
 * specified window as the origin. If the X coordinate is not set, the default value **0** is used.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @param windowX [in] X-coordinate in the relative coordinate system with the origin at the upper left corner of the
 *     specified window, in px.
 * @since 24
 */
void OH_Input_SetTouchEventWindowX(struct Input_TouchEvent* touchEvent, int32_t windowX);

/**
 * @brief Obtains the X coordinate of the touch event in the relative coordinate system with the upper-left corner of
 * the specified window as the origin.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @return X coordinate in the relative coordinate system with the upper left corner of the specified window as the
 *     origin, in px.
 * @since 24
 */
int32_t OH_Input_GetTouchEventWindowX(const struct Input_TouchEvent* touchEvent);

/**
 * @brief Sets the Y coordinate of the touch event in the relative coordinate system with the upper-left corner of the
 * specified window as the origin. If the Y coordinate is not set, the default value **0** is used.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @param windowY [in] Y-coordinate in the relative coordinate system with the origin at the upper left corner of the
 *     window, in px.
 * @since 24
 */
void OH_Input_SetTouchEventWindowY(struct Input_TouchEvent* touchEvent, int32_t windowY);

/**
 * @brief Obtains the Y coordinate of the touch event in the relative coordinate system with the upper-left corner of
 * the specified window as the origin.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @return Y-coordinate in the relative coordinate system with the origin at the upper left corner of the window, in
 *     px.
 * @since 24
 */
int32_t OH_Input_GetTouchEventWindowY(const struct Input_TouchEvent* touchEvent);

/**
 * @brief Sets the time when the most recent down event occurred for the finger or other touchscreen devices associated
 * with the current touchscreen event. If the time is not set, the default value **0** is used.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @param downTime [in] The time when the most recent press event of the finger or other touch screen peripheral
 *     corresponding to the current touch event occurred, representing the number of microseconds elapsed since
 *     system startup, in microseconds (μs).
 * @since 24
 */
void OH_Input_SetTouchEventDownTime(struct Input_TouchEvent* touchEvent, int64_t downTime);

/**
 * @brief Obtains the time when the most recent down event occurred for the finger or other touchscreen devices
 * associated with the current touchscreen event.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @return The time when the most recent press event of the finger or other touch peripherals corresponding to the
 *     current touch screen input occurred, representing the number of microseconds elapsed since system startup, in
 *     microseconds (μs).
 * @since 24
 */
int64_t OH_Input_GetTouchEventDownTime(const struct Input_TouchEvent* touchEvent);

/**
 * @brief Sets the tool type for a touchscreen input event. If **toolType** is not set, the default value
 * **Input_TouchEventToolType.TOOL_TYPE_FINGER** is used.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @param toolType [in] Tool type.
 * @return Return value of the OH_Input_SetTouchEventToolType function:
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates that the parameter check failed.</li>
 *     </ul>
 * @since 24
 */
Input_Result OH_Input_SetTouchEventToolType(struct Input_TouchEvent* touchEvent, Input_TouchEventToolType toolType);
/**
 * @brief Obtains the tool type of a touchscreen input event.
 *
 * @param touchEvent [in] **TouchEvent** object, which can be created through {@link OH_Input_CreateTouchEvent}.
 *     <br>If the **TouchEvent** object is no longer needed, destroy it by calling {@link OH_Input_DestroyTouchEvent}.
 * @return Tool type.
 * @since 24
 */
Input_TouchEventToolType OH_Input_GetTouchEventToolType(const struct Input_TouchEvent* touchEvent);

/**
 * @brief Requests the permission for {@link OH_Input_InjectKeyEvent}, {@link OH_Input_InjectTouchEvent}, and
 * {@link OH_Input_InjectMouseEvent}.
 * <br>Since API version 26.0.0, if the ohos.permission.CONTROL_DEVICE permission has been granted, you do not need to
 * request the injection permission. The behavior of this API is independent of the ohos.permission.CONTROL_DEVICE
 * permission.
 * <br>Since API version 26.1.0, if ohos.permission.CONTROL_DEVICE or ohos.permission.ENTERPRISE_CONTROL_DEVICE
 * permission has been granted, you do not need to request the injection permission. The behavior of this API is
 * independent of ohos.permission.CONTROL_DEVICE or ohos.permission.ENTERPRISE_CONTROL_DEVICE permission.
 *
 * @param callback [in] Callback used to return the permission authorization status. For details, see
 *     {@link Input_InjectAuthorizeCallback}.
 * @return Return value of the function. For details, see {@link Input_Result}.
 *     <br>INPUT_SUCCESS = 0: The authorization request succeeds, and the system waits for the user's authorization
 *     result and invokes the callback to return the authorization state.
 *     <br>INPUT_PARAMETER_ERROR = 401: The parameter is invalid, for example, the callback parameter is null.
 *     <br>INPUT_DEVICE_NOT_SUPPORTED = 801: Capability not supported. Possible causes: 1. The hardware does not
 *     support the capability; 2. The chip does not support the capability; 3. A dependent service feature is
 *     not supported.
 *     <br>INPUT_SERVICE_EXCEPTION = 3800001: The service is abnormal.
 *     <br>INPUT_INJECTION_AUTHORIZING = 3900005: Authorization is in progress.
 *     <br>INPUT_INJECTION_OPERATION_FREQUENT = 3900006: Duplicate request (the current application requests the
 *     authorization dialog box consecutively and successfully, with an interval of no longer than 3 seconds).
 *     <br>INPUT_INJECTION_AUTHORIZED = 3900007: The current application has been authorized.
 *     <br>INPUT_INJECTION_AUTHORIZED_OTHERS = 3900008: Another application has been authorized.
 * @since 20
 */
Input_Result OH_Input_RequestInjection(Input_InjectAuthorizeCallback callback);

/**
 * @brief Stops event injection and revokes authorization.
 *
 * @since 12
 */
void OH_Input_CancelInjection();

/**
 * @brief Queries the injection permission authorization status of the current application.
 * <br>Since API version 26.0.0, this API returns only the dialog authorization status. It does not indicate whether
 * the caller has injection capability due to holding the ohos.permission.CONTROL_DEVICE permission.
 * <br>Since API version 26.1.0, this API returns only the dialog authorization status. It does not indicate whether
 * the caller has injection capability due to holding the ohos.permission.CONTROL_DEVICE permission or
 * ohos.permission.ENTERPRISE_CONTROL_DEVICE.
 *
 * @param status [out] Injection permission authorization status of the current application. See
 *     {@link Input_InjectionStatus}.
 * @return Return value of the function. For details, see {@link Input_Result}.
 *     <br>INPUT_SUCCESS = 0: The query succeeds.
 *     <br>INPUT_PARAMETER_ERROR = 401: Parameter error. The status parameter is empty.
 *     <br>INPUT_SERVICE_EXCEPTION = 3800001: Service exception.
 * @since 20
 */
Input_Result OH_Input_QueryAuthorizedStatus(Input_InjectionStatus* status);

/**
 * @brief Creates an axis event object. You can call {@link OH_Input_DestroyAxisEvent} to destroy an axis event
 * object.
 *
 * @return {@link Input_AxisEvent} object if the operation is successful; **null** otherwise.
 * @since 12
 */
Input_AxisEvent* OH_Input_CreateAxisEvent(void);

/**
 * @brief Destroys an axis event object.
 *
 * @param axisEvent [in] Pointer to the axis event object.
 * @return <ul>
 *         <li>Returns {@link INPUT_SUCCESS} if the destruction is successful.</li>
 *         <li>Returns {@link INPUT_PARAMETER_ERROR} if axisEvent is NULL.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_DestroyAxisEvent(Input_AxisEvent** axisEvent);

/**
 * @brief Sets the action for an axis event.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param action [in] Axis event action. For details, see {@link oh_axis_type.h#InputEvent_AxisAction}.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if **axisEvent** is null.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_SetAxisEventAction(Input_AxisEvent* axisEvent, InputEvent_AxisAction action);

/**
 * @brief Obtains the action of an axis event.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param action [out] Output parameter, which returns the axis event action. For details, see
 *     {@link oh_axis_type.h#InputEvent_AxisAction}.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if **axisEvent** or **action** is null.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_GetAxisEventAction(const Input_AxisEvent* axisEvent, InputEvent_AxisAction *action);

/**
 * @brief Sets the X coordinate of the axis event in the relative coordinate system with the upper-left corner of the
 * specified screen as the origin.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param displayX [in] X coordinate in the relative coordinate system with the upper-left corner of the specified
 *     screen as the origin, in px.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if **axisEvent** is null.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_SetAxisEventDisplayX(Input_AxisEvent* axisEvent, float displayX);

/**
 * @brief Obtains the X coordinate of the axis event in the relative coordinate system with the upper-left corner of
 * the specified screen as the origin.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param displayX [out] Output parameter, returns the X coordinate of the axis event in the relative coordinate system
 *     with the upper-left corner of the specified screen as the origin, in px.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if **axisEvent** or **displayX** is null.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_GetAxisEventDisplayX(const Input_AxisEvent* axisEvent, float* displayX);

/**
 * @brief Sets the Y coordinate of the axis event in the relative coordinate system with the upper-left corner of the
 * specified screen as the origin.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param displayY [in] Y coordinate in the relative coordinate system with the upper-left corner of the specified
 *     screen as the origin, in px.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if **axisEvent** is null.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_SetAxisEventDisplayY(Input_AxisEvent* axisEvent, float displayY);

/**
 * @brief Obtains the Y coordinate of the axis event in the relative coordinate system with the upper-left corner of
 * the specified screen as the origin.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param displayY [out] Output parameter, returns the Y coordinate of the axis event in the relative coordinate system
 *     with the upper-left corner of the specified screen as the origin, in px.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if **axisEvent** or **displayY** is null.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_GetAxisEventDisplayY(const Input_AxisEvent* axisEvent, float* displayY);

/**
 * @brief Sets the axis value of the axis type specified by the axis event.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param axisType [in] Axis type. For details, see {@link oh_axis_type.h#InputEvent_AxisType}.
 * @param axisValue [in] Value of the axis event. A positive value indicates scrolling forward (for example, 1.0 means
 *     scrolling forward by one unit), a negative value indicates scrolling backward (for example, -1.0 means scrolling
 *     backward by one unit), and zero indicates no scrolling.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if **axisEvent** is null.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_SetAxisEventAxisValue(Input_AxisEvent* axisEvent,
                                            InputEvent_AxisType axisType, double axisValue);

/**
 * @brief Obtains the axis value for the specified axis type of the axis event.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param axisType [in] Axis type. For details, see {@link oh_axis_type.h#InputEvent_AxisType}.
 * @param axisValue [out] Output parameter, which returns the value of the axis event. A positive value indicates
 *     scrolling forward (for example, 1.0 indicates scrolling forward by one unit), a negative value indicates
 *     scrolling backward (for example, -1.0 indicates scrolling backward by one unit), and zero indicates no scrolling.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if **axisEvent** or **axisValue** is null.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_GetAxisEventAxisValue(const Input_AxisEvent* axisEvent,
                                            InputEvent_AxisType axisType, double* axisValue);

/**
 * @brief Sets the time when an axis event occurs.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param actionTime [in] Time when the axis event occurred, representing the number of microseconds elapsed since
 *     system startup, in microseconds (μs).
 * @return {@link INPUT_SUCCESS} if the operation is successful; {@link INPUT_PARAMETER_ERROR} if **axisEvent** is null.
 * @since 12
 */
Input_Result OH_Input_SetAxisEventActionTime(Input_AxisEvent* axisEvent, int64_t actionTime);

/**
 * @brief Obtains the time when an axis event occurs.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param actionTime [out] Output parameter, returns the time when the axis event occurred, representing the number of
 *     microseconds elapsed since system startup, in microseconds (μs).
 * @return {@link INPUT_SUCCESS} if the operation is successful; {@link INPUT_PARAMETER_ERROR} if **axisEvent** or
 *     **actionTime** is null.
 * @since 12
 */
Input_Result OH_Input_GetAxisEventActionTime(const Input_AxisEvent* axisEvent, int64_t* actionTime);

/**
 * @brief Sets the axis event type.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param axisEventType [in] Axis event type. For details, see {@link oh_axis_type.h#InputEvent_AxisEventType}.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if **axisEvent** is null.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_SetAxisEventType(Input_AxisEvent* axisEvent, InputEvent_AxisEventType axisEventType);

/**
 * @brief Obtains the axis event type.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param axisEventType [out] Axis event type. For details, see {@link oh_axis_type.h#InputEvent_AxisEventType}.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if **axisEvent** or **axisEventType** is null.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_GetAxisEventType(const Input_AxisEvent* axisEvent, InputEvent_AxisEventType* axisEventType);

/**
 * @brief Sets the axis event source type.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param sourceType [in] Axis event source type. For details, see {@link InputEvent_SourceType}.
 * @return {@link INPUT_SUCCESS} if the operation is successful; {@link INPUT_PARAMETER_ERROR} if **axisEvent** is null.
 * @since 12
 */
Input_Result OH_Input_SetAxisEventSourceType(Input_AxisEvent* axisEvent, InputEvent_SourceType sourceType);

/**
 * @brief Obtains the axis event source type.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param sourceType [out] Axis event source type. For details, see {@link InputEvent_SourceType}.
 * @return {@link INPUT_SUCCESS} if the operation is successful; {@link INPUT_PARAMETER_ERROR} if **axisEvent** or
 *     **sourceType** is null.
 * @since 12
 */
Input_Result OH_Input_GetAxisEventSourceType(const Input_AxisEvent* axisEvent, InputEvent_SourceType* sourceType);

/**
 * @brief Sets the window ID of an axis event.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param windowId [in] Window ID of an axis event.
 * @return {@link INPUT_SUCCESS} if the operation is successful; {@link INPUT_PARAMETER_ERROR} if **axisEvent** is null.
 * @since 15
 */
Input_Result OH_Input_SetAxisEventWindowId(Input_AxisEvent* axisEvent, int32_t windowId);

/**
 * @brief Obtains the window ID of an axis event.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param windowId [out] Window ID of the axis event. This is an output parameter.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if **axisEvent** or **windowId** is null.</li>
 *         </ul>
 * @since 15
 */
Input_Result OH_Input_GetAxisEventWindowId(const Input_AxisEvent* axisEvent, int32_t* windowId);

/**
 * @brief Sets the screen ID of an axis event.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param displayId [in] Screen ID of an axis event.
 * @return {@link INPUT_SUCCESS} if the operation is successful; {@link INPUT_PARAMETER_ERROR} if **axisEvent** is null.
 * @since 15
 */
Input_Result OH_Input_SetAxisEventDisplayId(Input_AxisEvent* axisEvent, int32_t displayId);

/**
 * @brief Obtains the screen ID of an axis event.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param displayId [out] Screen ID of the axis event.
 * @return {@link INPUT_SUCCESS} if the operation is successful; {@link INPUT_PARAMETER_ERROR} if **axisEvent** or
 *     **displayId** is null.
 * @since 15
 */
Input_Result OH_Input_GetAxisEventDisplayId(const Input_AxisEvent* axisEvent, int32_t* displayId);

/**
 * @brief Sets the X coordinate of the axis event in the global coordinate system with the upper-left corner of the
 * primary screen as the origin.
 *
 * @param axisEvent [in] Axis event object, which can be created through the {@link OH_Input_CreateAxisEvent} API.
 *     <br>After use, the axis event object must be destroyed through the {@link OH_Input_DestroyAxisEvent} API.
 * @param globalX [in] X coordinate of the axis event in the global coordinate system with the upper left corner of the
 *     primary screen as the origin, in px.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} indicates that axisEvent is a null pointer.</li>
 *         </ul>
 * @since 20
 */
Input_Result OH_Input_SetAxisEventGlobalX(struct Input_AxisEvent* axisEvent, int32_t globalX);

/**
 * @brief Obtains the X coordinate of the axis event in the global coordinate system with the upper-left corner of the
 * primary screen as the origin.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param globalX [out] X-coordinate of the axis event in the global coordinate system with the upper left corner of the
 *     primary screen as the origin, in px.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} indicates that axisEvent or globalX is a null pointer.</li>
 *         </ul>
 * @since 20
 */
Input_Result OH_Input_GetAxisEventGlobalX(const Input_AxisEvent* axisEvent, int32_t* globalX);

/**
 * @brief Sets the Y coordinate of the axis event in the global coordinate system with the upper-left corner of the
 * primary screen as the origin.
 *
 * @param axisEvent [in] Axis event object, which can be created using the {@link OH_Input_CreateAxisEvent} API.
 *     <br>After use, the axis event object must be destroyed using the {@link OH_Input_DestroyAxisEvent} API.
 * @param globalY [in] Y-coordinate of the axis event in the global coordinate system with the origin at the upper left
 *     corner of the primary screen, in px.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} indicates that axisEvent is a null pointer.</li>
 *         </ul>
 * @since 20
 */
Input_Result OH_Input_SetAxisEventGlobalY(struct Input_AxisEvent* axisEvent, int32_t globalY);

/**
 * @brief Obtains the Y coordinate of the axis event in the global coordinate system with the upper-left corner of the
 * primary screen as the origin.
 *
 * @param axisEvent [in] Axis event object. You can call {@link OH_Input_CreateAxisEvent} to create an axis
 *     event object.
 *     <br>If the axis event object is no longer needed, destroy it by calling {@link OH_Input_DestroyAxisEvent}.
 * @param globalY [out] Y-coordinate of the axis event in the global coordinate system with the upper left corner of the
 *     primary screen as the origin, in px.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} indicates that axisEvent or globalY is a null pointer.</li>
 *         </ul>
 * @since 20
 */
Input_Result OH_Input_GetAxisEventGlobalY(const Input_AxisEvent* axisEvent, int32_t* globalY);

/**
 * @brief Adds a listener for key events. Only the initial addition takes effect. Subsequent attempts will be ignored.
 *
 * @permission ohos.permission.INPUT_MONITORING [since 12 - 26.0.1]
 * @permission ohos.permission.INPUT_MONITORING or ohos.permission.INPUT_RECORDING [since 26.1.0]
 * @param callback [in] Callback used to receive key events.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the key event listener is added successfully.</li>
 *         <li>{@link INPUT_PERMISSION_DENIED} if permission verification fails.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if callback is null.</li>
 *         <li>{@link INPUT_SERVICE_EXCEPTION} if the service is abnormal.</li>
 *         </ul>
 * <!--RP2--><!--RP2End-->
 * @since 12
 */
Input_Result OH_Input_AddKeyEventMonitor(Input_KeyEventCallback callback);

/**
 * @brief Adds a listener for mouse events, including mouse click and movement events, but not scroll wheel events.
 * Scroll wheel events are axis events.
 * <br>This API can be called only when the application is in a screen recording scenario. Otherwise, the call does
 * not take effect.
 *
 * @permission ohos.permission.INPUT_MONITORING [since 12 - 26.0.1]
 * @permission ohos.permission.INPUT_MONITORING or ohos.permission.INPUT_RECORDING [since 26.1.0]
 * @param callback [in] Callback used to receive mouse events.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the mouse event listener is added successfully.</li>
 *         <li>{@link INPUT_PERMISSION_DENIED} if the permission verification fails.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if callback is null.</li>
 *         <li>{@link INPUT_SERVICE_EXCEPTION} if the service is abnormal.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_AddMouseEventMonitor(Input_MouseEventCallback callback);

/**
 * @brief Adds a listener for touch input events.
 *
 * @permission ohos.permission.INPUT_MONITORING [since 12 - 26.0.1]
 * @permission ohos.permission.INPUT_MONITORING or ohos.permission.INPUT_RECORDING [since 26.1.0]
 * @param callback [in] Callback used to receive touch events.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the touch event listener is added successfully.</li>
 *         <li>{@link INPUT_PERMISSION_DENIED} if the permission verification fails.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if callback is null.</li>
 *         <li>{@link INPUT_SERVICE_EXCEPTION} if the service is abnormal.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_AddTouchEventMonitor(Input_TouchEventCallback callback);

/**
 * @brief Adds a listener for all types of axis events, which are defined in
 * {@link oh_axis_type.h#InputEvent_AxisEventType}.
 *
 * @permission ohos.permission.INPUT_MONITORING [since 12 - 26.0.1]
 * @permission ohos.permission.INPUT_MONITORING or ohos.permission.INPUT_RECORDING [since 26.1.0]
 * @param callback [in] Callback used to receive axis events.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the axis event listener is added successfully.</li>
 *         <li>{@link INPUT_PERMISSION_DENIED} if permission verification fails.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if callback is null.</li>
 *         <li>{@link INPUT_SERVICE_EXCEPTION} if the service is abnormal.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_AddAxisEventMonitorForAll(Input_AxisEventCallback callback);

/**
 * @brief Adds a listener for the specified type of axis events, which are defined in
 * {@link oh_axis_type.h#InputEvent_AxisEventType}.
 *
 * @permission ohos.permission.INPUT_MONITORING [since 12 - 26.0.1]
 * @permission ohos.permission.INPUT_MONITORING or ohos.permission.INPUT_RECORDING [since 26.1.0]
 * @param axisEventType [in] Axis event type, which is defined in {@link oh_axis_type.h#InputEvent_AxisEventType}.
 * @param callback [in] Callback used to receive axis events of a specified type.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the axis event listener is added successfully.</li>
 *         <li>{@link INPUT_PERMISSION_DENIED} if the permission check fails.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if callback is null.</li>
 *         <li>{@link INPUT_SERVICE_EXCEPTION} if the service is abnormal.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_AddAxisEventMonitor(InputEvent_AxisEventType axisEventType, Input_AxisEventCallback callback);

/**
 * @brief Removes the listener for key events.
 *
 * @permission ohos.permission.INPUT_MONITORING [since 12 - 26.0.1]
 * @param callback [in] Callback for key events.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the key event listener is removed successfully.</li>
 *         <li>{@link INPUT_PERMISSION_DENIED} if permission verification fails.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if callback is null or no listener has been added.</li>
 *         <li>{@link INPUT_SERVICE_EXCEPTION} if the service is abnormal.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_RemoveKeyEventMonitor(Input_KeyEventCallback callback);

/**
 * @brief Removes the listener for mouse events.
 *
 * @permission ohos.permission.INPUT_MONITORING [since 12 - 26.0.1]
 * @param callback [in] Callback for mouse events.
 * @return <ul>
 *         <li>If the mouse event listener is removed successfully, {@link INPUT_SUCCESS} is returned.</li>
 *         <li>If the permission verification fails, {@link INPUT_PERMISSION_DENIED} is returned.</li>
 *         <li>If callback is null or no listener has been added, {@link INPUT_PARAMETER_ERROR} is returned.</li>
 *         <li>If the service is abnormal, {@link INPUT_SERVICE_EXCEPTION} is returned.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_RemoveMouseEventMonitor(Input_MouseEventCallback callback);

/**
 * @brief Removes the listener for touch events.
 *
 * @permission ohos.permission.INPUT_MONITORING [since 12 - 26.0.1]
 * @param callback [in] Callback for touch events.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the touch event listener is removed successfully.</li>
 *         <li>{@link INPUT_PERMISSION_DENIED} if permission verification fails.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if callback is null or no listener has been added.</li>
 *         <li>{@link INPUT_SERVICE_EXCEPTION} if the service is abnormal.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_RemoveTouchEventMonitor(Input_TouchEventCallback callback);

/**
 * @brief Removes the listener for all types of axis events.
 *
 * @permission ohos.permission.INPUT_MONITORING [since 12 - 26.0.1]
 * @param callback [in] Callback for the all types of axis events.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the axis event listener is removed successfully.</li>
 *         <li>{@link INPUT_PERMISSION_DENIED} if permission verification fails.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if callback is null or no listener has been added.</li>
 *         <li>{@link INPUT_SERVICE_EXCEPTION} if a service exception occurs.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_RemoveAxisEventMonitorForAll(Input_AxisEventCallback callback);

/**
 * @brief Removes the listener for the specified type of axis events, which are defined in
 * {@link oh_axis_type.h#InputEvent_AxisEventType}.
 *
 * @permission ohos.permission.INPUT_MONITORING [since 12 - 26.0.1]
 * @param axisEventType [in] Axis event type, which is defined in {@link oh_axis_type.h#InputEvent_AxisEventType}.
 * @param callback [in] Callback for the specified type of axis events.
 * @return <ul>
 *         <li>Returns {@link INPUT_SUCCESS} if the axis event listener is removed successfully.</li>
 *         <li>Returns {@link INPUT_PERMISSION_DENIED} if the permission verification fails.</li>
 *         <li>Returns {@link INPUT_PARAMETER_ERROR} if callback is null or no listener has been added.</li>
 *         <li>Returns {@link INPUT_SERVICE_EXCEPTION} if the service is abnormal.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_RemoveAxisEventMonitor(InputEvent_AxisEventType axisEventType, Input_AxisEventCallback callback);

/**
 * @brief Adds a key event interceptor. Only the first addition takes effect. Subsequent requests will return error
 * code {@link INPUT_REPEAT_INTERCEPTOR}. Key events are intercepted only when the application gains focus.
 *
 * @permission ohos.permission.INTERCEPT_INPUT_EVENT
 * @param callback [in] Callback used to receive key events.
 * @param option [in] Options for event interception. If **null** is passed, the default value is used.
 * @return <ul>
 *         <li>Returns {@link INPUT_SUCCESS} if the key event interception is added successfully.</li>
 *         <li>Returns {@link INPUT_PERMISSION_DENIED} if permission verification fails.</li>
 *         <li>Returns {@link INPUT_PARAMETER_ERROR} if callback is null.</li>
 *         <li>Returns {@link INPUT_REPEAT_INTERCEPTOR} if the interceptor is added repeatedly.</li>
 *         <li>Returns {@link INPUT_SERVICE_EXCEPTION} if a service exception occurs.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_AddKeyEventInterceptor(Input_KeyEventCallback callback, Input_InterceptorOptions *option);

/**
 * @brief Adds an interceptor for input events, including mouse, touch, and axis events. Only the first addition takes
 * effect. Subsequent requests will return error code {@link INPUT_REPEAT_INTERCEPTOR}. Input events are intercepted
 * only when the application window is hit.
 *
 * @permission ohos.permission.INTERCEPT_INPUT_EVENT
 * @param callback [in] Pointer to the structure of the interceptor event callback. For details, see
 *     {@link Input_InterceptorEventCallback}.
 * @param option [in] Options for event interception. If **null** is passed, the default value is used.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} if the input event interception is added successfully.</li>
 *         <li>{@link INPUT_PERMISSION_DENIED} if the permission check fails.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} if callback is null.</li>
 *         <li>{@link INPUT_REPEAT_INTERCEPTOR} if the interceptor is added repeatedly.</li>
 *         <li>{@link INPUT_SERVICE_EXCEPTION} if the service is abnormal.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_AddInputEventInterceptor(Input_InterceptorEventCallback *callback,
                                               Input_InterceptorOptions *option);

/**
 * @brief Removes the interceptor for key events.
 *
 * @permission ohos.permission.INTERCEPT_INPUT_EVENT
 * @return <ul>
 *         <li>Returns {@link INPUT_SUCCESS} if the key event interception is removed successfully.</li>
 *         <li>Returns {@link INPUT_PERMISSION_DENIED} if the permission verification fails.</li>
 *         <li>Returns {@link INPUT_SERVICE_EXCEPTION} if the service is abnormal.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_RemoveKeyEventInterceptor(void);

/**
 * @brief Removes the interceptor for input events, including mouse, touch, and axis events.
 *
 * @permission ohos.permission.INTERCEPT_INPUT_EVENT
 * @return <ul>
 *         <li>Returns {@link INPUT_SUCCESS} if the input event interception is removed successfully.</li>
 *         <li>Returns {@link INPUT_PERMISSION_DENIED} if the permission verification fails.</li>
 *         <li>Returns {@link INPUT_SERVICE_EXCEPTION} if the service is abnormal.</li>
 *         </ul>
 * @since 12
 */
Input_Result OH_Input_RemoveInputEventInterceptor(void);

/**
 * @brief Obtains the interval since the last system input event.
 *
 * @param timeInterval [out] Time interval, in microseconds (μs).
 * @return Return value of the **OH_Input_GetIntervalSinceLastInput** function.
 *     <br>{@link INPUT_SUCCESS} if the interval is obtained successfully;
 *     <br>{@link INPUT_SERVICE_EXCEPTION} if the service is abnormal;
 *     <br>{@link INPUT_PARAMETER_ERROR} if the parameter is incorrect.
 * @since 14
 */
Input_Result OH_Input_GetIntervalSinceLastInput(int64_t *timeInterval);

/**
 * @brief Creates a hotkey object. You can call {@link OH_Input_DestroyHotkey} to destroy a hotkey object.
 *
 * @return Pointer to the {@link Input_Hotkey} object if the operation is successful. Otherwise, a null pointer is
 *     returned, possibly because memory allocation fails.
 * @since 14
 */
Input_Hotkey *OH_Input_CreateHotkey(void);

/**
 * @brief Destroys a hotkey object.
 *
 * @param hotkey [in] Hotkey object.
 * @since 14
 */
void OH_Input_DestroyHotkey(Input_Hotkey **hotkey);

/**
 * @brief Sets the modifier keys.
 *
 * @param hotkey [in] Hotkey object.
 * @param preKeys [in] List of modifier keys.
 * @param size [in] Number of modifier keys. The value ranges from 1 to 4.
 * @since 14
 */
void OH_Input_SetPreKeys(Input_Hotkey *hotkey, int32_t *preKeys, int32_t size);

/**
 * @brief Obtains the modifier key.
 *
 * @param hotkey [in] Hotkey object.
 * @param preKeys [out] List of modifier keys.
 * @param preKeyCount [out] Number of modifier keys.
 * @return Return value of the OH_Input_GetPreKeys function.
 *     <ul>
 *     <li>If the operation is successful, {@link INPUT_SUCCESS} is returned.</li>
 *     <li>If the operation fails, {@link INPUT_PARAMETER_ERROR} is returned.</li>
 *     </ul>
 * @since 14
 */
Input_Result OH_Input_GetPreKeys(const Input_Hotkey *hotkey, int32_t **preKeys, int32_t *preKeyCount);

/**
 * @brief Sets the modified key.
 *
 * @param hotkey [in] Hotkey object.
 * @param finalKey [in] Modifier key value. Only one modifier key value is allowed.
 * @since 14
 */
void OH_Input_SetFinalKey(Input_Hotkey *hotkey, int32_t finalKey);

/**
 * @brief Obtains the modified key.
 *
 * @param hotkey [in] Hotkey object.
 * @param finalKeyCode [out] Modified key.
 * @return Return value of the OH_Input_GetFinalKey function.
 *     <ul>
 *     <li>If obtained successfully, returns {@link INPUT_SUCCESS}.</li>
 *     <li>If failed, returns {@link INPUT_PARAMETER_ERROR}.</li>
 *     </ul>
 * @since 14
 */
Input_Result OH_Input_GetFinalKey(const Input_Hotkey *hotkey, int32_t *finalKeyCode);

/**
 * @brief Creates an {@link Input_Hotkey} array. You can call {@link OH_Input_GetAllSystemHotkeys} to obtain a valid
 * **count** parameter. You can call {@link OH_Input_DestroyAllSystemHotkeys} to destroy the array of the
 * {@link Input_Hotkey} instance and reclaim the memory.
 *
 * @param count [in] Number of {@link Input_Hotkey} instances.
 * @return <ul>
 *         <li>Pointer to the array of {@link Input_Hotkey} instances if the operation is successful.</li>
 *         <li>If the operation fails, a null pointer is returned, possibly due to memory allocation failure.</li>
 *         </ul>
 * @release OH_Input_DestroyAllSystemHotkeys {return}
 * @since 14
 */
Input_Hotkey **OH_Input_CreateAllSystemHotkeys(int32_t count);

/**
 * @brief Destroys an {@link Input_Hotkey} array and reclaims the memory.
 *
 * @param hotkeys [in] Double pointer to the {@link Input_Hotkey} array.
 * @param count [in] Number of {@link Input_Hotkey} instances.
 * @since 14
 */
void OH_Input_DestroyAllSystemHotkeys(Input_Hotkey **hotkeys, int32_t count);

/**
 * @brief Obtains all configured hotkeys.
 *
 * @param hotkey [out] {@link Input_Hotkey} array. When calling this API for the first time, you can pass **NULL** to
 *     obtain the array length.
 * @param count [out] Number of supported hotkeys.
 * @return Return value of the OH_Input_GetAllSystemHotkeys function.
 *     <ul>
 *     <li>Returns {@link INPUT_SUCCESS} if obtained successfully.</li>
 *     <li>Returns {@link INPUT_PARAMETER_ERROR} if the obtaining fails.</li>
 *     </ul>
 * @since 14
 */
Input_Result OH_Input_GetAllSystemHotkeys(Input_Hotkey **hotkey, int32_t *count);

/**
 * @brief Specifies whether to report repeated key events.
 *
 * @param hotkey [in] Hotkey object.
 * @param isRepeat [in] Whether to report repeated key events. The value **true** means to report repeated key events,
 *     and the value **false** means the opposite.
 * @since 14
 */
void OH_Input_SetRepeat(Input_Hotkey* hotkey, bool isRepeat);

/**
 * @brief Checks whether to report repeated key events.
 *
 * @param hotkey [in] Hotkey object.
 * @param isRepeat [out] Whether the reported key event is repeated. The value **true** indicates that the key event is
 *     repeated, and the value **false** indicates that the key event is not repeated.
 * @return Return value of the OH_Input_GetRepeat function.
 *     <ul>
 *     <li>If obtained successfully, {@link INPUT_SUCCESS} is returned.</li>
 *     <li>If obtaining fails, {@link INPUT_PARAMETER_ERROR} is returned.</li>
 *     </ul>
 * @since 14
 */
Input_Result OH_Input_GetRepeat(const Input_Hotkey* hotkey, bool *isRepeat);

/**
 * @brief Subscribes to hotkey events.
 * <br> > **NOTE**
 * >
 * > When subscribing to hotkey events, pay attention to the following restrictions on **preKeys** and **finalKey**:
 * > 1. **preKeys**: Modifier key set (including Ctrl, Shift, and Alt) containing 1-4 keys. There is no requirement
 * on the key order. For example, in **Ctrl+Shift+Esc**, **Ctrl** and **Shift** are modifier keys.
 * > 2. **finalKey**: Modified key, which can be any key except the modifier keys and Meta key. For details about the
 * keys, see {@link oh_key_code.h#Input_KeyCode}. For example, in **Ctrl+Shift+Esc**, **Esc** is the modified key.
 *
 * @param hotkey [in] Hotkey object.
 * @param callback [in] Defines the callback used to return hotkey events.
 * @return Return value of the OH_Input_AddHotkeyMonitor function.
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the hotkey subscription is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates that the parameter check failed.</li>
 *     <li>{@link INPUT_OCCUPIED_BY_SYSTEM} indicates that the hotkey is occupied by the system. You can query all
 *     system hotkeys through the API {@link OH_Input_GetAllSystemHotkeys}.</li>
 *     <li>{@link INPUT_OCCUPIED_BY_OTHER} indicates that the subscription has been preempted.</li>
 *     <li>{@link INPUT_DEVICE_NOT_SUPPORTED} indicates that the feature is not supported.</li>
 *     </ul>
 * @since 14
 */
Input_Result OH_Input_AddHotkeyMonitor(const Input_Hotkey* hotkey, Input_HotkeyCallback callback);

/**
 * @brief Unsubscribes from hotkey events.
 *
 * @param hotkey [in] Hotkey object.
 * @param callback [in] Defines the callback used to return hotkey events.
 * @return Return value of the OH_Input_RemoveHotkeyMonitor function.
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the hotkey is unsubscribed successfully.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates a parameter check failure.</li>
 *     </ul>
 * @since 14
 */
Input_Result OH_Input_RemoveHotkeyMonitor(const Input_Hotkey* hotkey, Input_HotkeyCallback callback);

/**
 * @brief Obtains the IDs of all input devices.
 *
 * @param deviceIds [out] List of input device IDs.
 * @param inSize [in] Size of the input device ID list.
 * @param outSize [out] Length of the output device ID list. The value must be less than or equal to the value
 *     of **inSize**.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} indicates that deviceIds or outSize is a null pointer or inSize is less
 *             than 0.</li>
 *         </ul>
 * @since 13
 */
Input_Result OH_Input_GetDeviceIds(int32_t *deviceIds, int32_t inSize, int32_t *outSize);

/**
 * @brief Obtains information about the input device.
 *
 * @param deviceId [in] Unique identifier of the input device. The device ID may change when the same physical device is
 *     repeatedly plugged in and out or restarted. You can query the device IDs supported by the system through the
 *     {@link OH_Input_GetDeviceIds} API.
 * @param deviceInfo [out] Pointer to the {@link Input_DeviceInfo} object.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} indicates that deviceInfo is a null pointer or deviceId is invalid.</li>
 *         </ul>
 * @since 13
 */
Input_Result OH_Input_GetDevice(int32_t deviceId, Input_DeviceInfo **deviceInfo);
/**
 * @brief Creates a **deviceInfo** object. You can call {@link OH_Input_DestroyDeviceInfo} to destroy an input device
 * information object.
 *
 * @return Pointer to the {@link Input_DeviceInfo} object if the operation is successful; a null pointer otherwise (
 *     possibly because of a memory allocation failure).
 * @since 13
 */
Input_DeviceInfo* OH_Input_CreateDeviceInfo(void);

/**
 * @brief Destroys a **deviceInfo** object.
 *
 * @param deviceInfo [in] **deviceInfo** object.
 * @since 13
 */
void OH_Input_DestroyDeviceInfo(Input_DeviceInfo **deviceInfo);

/**
 * @brief Obtains the keyboard type of the input device.
 *
 * @param deviceId [in] Unique ID of the input device. If a physical device is repeatedly reinstalled or restarted, its
 *     ID may change.
 * @param keyboardType [out] Pointer to the keyboard type of the input device.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} The operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} The device ID is invalid or keyboardType is a null pointer.</li>
 *         </ul>
 * @since 13
 */
Input_Result OH_Input_GetKeyboardType(int32_t deviceId, int32_t *keyboardType);

/**
 * @brief Obtains the ID of an input device.
 *
 * @param deviceInfo [in] Input device information. For details, see {@link Input_DeviceInfo}.
 * @param id [out] Pointer to the input device ID.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} indicates that deviceInfo or ID is a null pointer.</li>
 *         </ul>
 * @since 13
 */
Input_Result OH_Input_GetDeviceId(Input_DeviceInfo *deviceInfo, int32_t *id);

/**
 * @brief Obtains the name of an input device.
 *
 * @param deviceInfo [in] Input device information. For details, see {@link Input_DeviceInfo}.
 * @param name [out] Pointer to the input device name.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} indicates that deviceInfo or name is a null pointer.</li>
 *         </ul>
 * @since 13
 */
Input_Result OH_Input_GetDeviceName(Input_DeviceInfo *deviceInfo, char **name);

/**
 * @brief Obtains the capabilities of an input device, for example, a touchscreen, touchpad, or keyboard.
 *
 * @param deviceInfo [in] Input device information. For details, see {@link Input_DeviceInfo}.
 * @param capabilities [out] Pointer to the capability information of the input device.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} indicates that deviceInfo or capabilities is a null pointer.</li>
 *         </ul>
 * @since 13
 */
Input_Result OH_Input_GetCapabilities(Input_DeviceInfo *deviceInfo, int32_t *capabilities);

/**
 * @brief Obtains the version information of an input device.
 *
 * @param deviceInfo [in] Input device information. For details, see {@link Input_DeviceInfo}.
 * @param version [out] Pointer to the version information of the input device.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} indicates that deviceInfo or version is a null pointer.</li>
 *         </ul>
 * @since 13
 */
Input_Result OH_Input_GetDeviceVersion(Input_DeviceInfo *deviceInfo, int32_t *version);

/**
 * @brief Obtains the product information of an input device.
 *
 * @param deviceInfo [in] Input device information. For details, see {@link Input_DeviceInfo}.
 * @param product [out] Pointer to the product information of the input device.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} indicates that deviceInfo or product is a null pointer.</li>
 *         </ul>
 * @since 13
 */
Input_Result OH_Input_GetDeviceProduct(Input_DeviceInfo *deviceInfo, int32_t *product);

/**
 * @brief Obtains the vendor information of an input device.
 *
 * @param deviceInfo [in] Input device information. For details, see {@link Input_DeviceInfo}.
 * @param vendor [out] Pointer to the vendor information of the input device.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} indicates that deviceInfo or vendor is a null pointer.</li>
 *         </ul>
 * @since 13
 */
Input_Result OH_Input_GetDeviceVendor(Input_DeviceInfo *deviceInfo, int32_t *vendor);

/**
 * @brief Obtains the physical address of an input device.
 *
 * @param deviceInfo [in] Input device information. For details, see {@link Input_DeviceInfo}.
 * @param address [out] Pointer to the physical address of the input device.
 * @return <ul>
 *         <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *         <li>{@link INPUT_PARAMETER_ERROR} indicates that deviceInfo or address is a null pointer.</li>
 *         </ul>
 * @since 13
 */
Input_Result OH_Input_GetDeviceAddress(Input_DeviceInfo *deviceInfo, char **address);

/**
 * @brief Registers a listener for device hot swap events.
 *
 * @param listener [in] Pointer to the {@link Input_DeviceListener} object.
 * @return Return value of OH_Input_RegisterDeviceListener.
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates successful registration.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates that listener is NULL.</li>
 *     </ul>
 * @since 13
 */
Input_Result OH_Input_RegisterDeviceListener(Input_DeviceListener* listener);

/**
 * @brief Unregisters the listener for device hot swap events.
 *
 * @param listener [in] Pointer to the {@link Input_DeviceListener} listener.
 * @return Return value of the OH_Input_UnregisterDeviceListener function.
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the unregistration is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates that listener is NULL or listener is not registered.</li>
 *     <li>{@link INPUT_SERVICE_EXCEPTION} indicates that the call fails due to a service exception.</li>
 *     </ul>
 * @since 13
 */
Input_Result OH_Input_UnregisterDeviceListener(Input_DeviceListener* listener);

/**
 * @brief Unregisters all listeners for device hot swap events.
 *
 * @return Return value of the OH_Input_UnregisterDeviceListeners function.
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the call is successful.</li>
 *     <li>{@link INPUT_SERVICE_EXCEPTION} indicates that the call fails due to a service exception.</li>
 *     </ul>
 * @since 13
 */
Input_Result OH_Input_UnregisterDeviceListeners();

/**
 * @brief Obtains the function key status.
 *
 * @param keyCode [in] Function key. Currently, only the **CapsLock** key is supported. The key value is **1**.
 * @param state [out] Function key status. The value **0** indicates that the function key is disabled, and the value
 *     **1** indicates that the function key is enabled.
 * @return Return value of the OH_Input_GetFunctionKeyState function.
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the state is obtained successfully.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates a parameter error.</li>
 *     <li>{@link INPUT_KEYBOARD_DEVICE_NOT_EXIST} indicates that the keyboard device does not exist.</li>
 *     </ul>
 * @since 15
 */
Input_Result OH_Input_GetFunctionKeyState(int32_t keyCode, int32_t *state);

/**
 * @brief Queries the maximum number of touch points supported by the device.
 *
 * @param count [out] Maximum number of touch points supported by the device. The value ranges from 0 to 10, and -1
 *     indicates unknown.
 * @return Return value of the **OH_Input_QueryMaxTouchPoints** function.
 *     <br>{@link INPUT_SUCCESS} if the operation is successful;
 *     <br>{@link INPUT_PARAMETER_ERROR} if the parameter verification fails.
 * @since 20
 */
Input_Result OH_Input_QueryMaxTouchPoints(int32_t *count);

/**
 * @brief Obtains the coordinates of the mouse pointer on the current screen.
 * <br>Since API version 26.0.0, non-focused applications that have the ohos.permission.INPUT_DEVICE_CONFIGURATOR
 * permission can call this API.
 * <br>Since API version 26.1.0, on PC devices, there are no longer focus or permission requirements for applications.
 *
 * @param displayId [out] Screen ID of the current screen.
 * @param displayX [out] X coordinate of the mouse on the current screen, in px.
 * @param displayY [out] Y coordinate of the mouse on the current screen, in px.
 * @return Return value of the OH_Input_GetPointerLocation function:
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the query is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates a parameter error.</li>
 *     <li>{@link INPUT_SERVICE_EXCEPTION} indicates a service exception.</li>
 *     <li>{@link INPUT_APP_NOT_FOCUSED} indicates that the current application is not the focused application.</li>
 *     <li>{@link INPUT_DEVICE_NO_POINTER} indicates that no mouse-type input peripheral is available.</li>
 *     </ul>
 * @since 20
 */
Input_Result OH_Input_GetPointerLocation(int32_t *displayId, double *displayX, double *displayY);

/**
 * @brief Creates a mouse pointer information object. You can call {@link OH_Input_CursorInfo_Destroy} to destroy a
 * mouse pointer information object.
 *
 * @return An {@link Input_CursorInfo} object if the operation is successful; a null pointer otherwise (possibly
 *     because of a memory allocation failure).
 * @since 22
 */
struct Input_CursorInfo* OH_Input_CursorInfo_Create();

/**
 * @brief Destroys the mouse pointer information object.
 *
 * @param cursorInfo [in] Mouse pointer information object.
 * @since 22
 */
void OH_Input_CursorInfo_Destroy(Input_CursorInfo** cursorInfo);

/**
 * @brief Obtains the pointer visible status of the specified mouse pointer information object.
 *
 * @param cursorInfo [in] Mouse pointer information object. You can call {@link OH_Input_GetMouseEventCursorInfo} to
 *     query the mouse pointer information of a specified mouse event, or call {@link OH_Input_GetCursorInfo} to query
 *     the current mouse pointer information.
 * @param visible [in] Visible status of the mouse pointer. The value **true** indicates that the mouse pointer is
 *     visible, and the value **false** indicates the opposite.
 * @return Return value of the OH_Input_CursorInfo_IsVisible function:
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates that the parameter check failed.</li>
 *     </ul>
 * @since 22
 */
Input_Result OH_Input_CursorInfo_IsVisible(Input_CursorInfo* cursorInfo, bool* visible);

/**
 * @brief Obtains the pointer style of the specified mouse pointer information object.
 *
 * @param cursorInfo [in] Mouse pointer information object. You can call {@link OH_Input_GetMouseEventCursorInfo} to
 *     query the mouse pointer information of a specified mouse event, or call {@link OH_Input_GetCursorInfo} to query
 *     the current mouse pointer information.
 * @param style [in] Cursor style enum of the mouse cursor information. For details, see
 *     {@link oh_pointer_style.h#Input_PointerStyle}.
 * @return Return value of the OH_Input_CursorInfo_GetStyle function:
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates a parameter check failure or that the cursor is invisible.</li>
 *     </ul>
 * @since 22
 */
Input_Result OH_Input_CursorInfo_GetStyle(Input_CursorInfo* cursorInfo, Input_PointerStyle* style);

/**
 * @brief Obtains the cursor size level of the specified mouse pointer information object.
 *
 * @param cursorInfo [in] Mouse pointer information object. You can call {@link OH_Input_GetMouseEventCursorInfo} to
 *     query the mouse pointer information of a specified mouse event, or call {@link OH_Input_GetCursorInfo} to query
 *     the current mouse pointer information.
 * @param sizeLevel [in] Cursor size level of the mouse cursor information. The value ranges from 1 to 7, and a larger
 *     value indicates a larger cursor. For an app custom cursor
 *     {@link oh_pointer_style.h#DEVELOPER_DEFINED_ICON}, the actual bitmap size prevails.
 * @return Return value of the OH_Input_CursorInfo_GetSizeLevel function:
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates that the parameter check fails or the cursor is invisible.</li>
 *     </ul>
 * @since 22
 */
Input_Result OH_Input_CursorInfo_GetSizeLevel(Input_CursorInfo* cursorInfo, int32_t* sizeLevel);

/**
 * @brief Obtains the cursor color corresponding to a specified mouse cursor info object, represented as a 32-bit ARGB
 * integer.
 *
 * @param cursorInfo [in] Mouse pointer information object. You can call {@link OH_Input_GetMouseEventCursorInfo} to
 *     query the mouse pointer information of a specified mouse event, or call {@link OH_Input_GetCursorInfo} to query
 *     the current mouse pointer information.
 * @param color [in] Cursor color of the mouse cursor info, represented by a 32-bit ARGB integer. For
 *     application-defined custom cursors {@link oh_pointer_style.h#DEVELOPER_DEFINED_ICON}, the actual bitmap color
 *     shall prevail.
 * @return Return value of the OH_Input_CursorInfo_GetColor function:
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates that the parameter check fails or the cursor is invisible.</li>
 *     </ul>
 * @since 22
 */
Input_Result OH_Input_CursorInfo_GetColor(Input_CursorInfo* cursorInfo, uint32_t* color);

/**
 * @brief Obtains the mouse cursor information of the mouse event, including the cursor visible status, cursor
 * style, cursor size level, and cursor color.
 *
 * @param mouseEvent [in] Pointer to the mouse event object. The mouse event object can be obtained from the callback
 *     function of the {@link OH_Input_AddMouseEventMonitor} or {@link OH_Input_AddInputEventInterceptor} API.
 * @param cursorInfo [out] Mouse pointer information object. You can call {@link OH_Input_CursorInfo_Create} to create a
 *     mouse pointer information object.
 * @return Return value of the OH_Input_GetMouseEventCursorInfo function:
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} : The operation is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} : Parameter check failed.</li>
 *     </ul>
 * @since 22
 */
Input_Result OH_Input_GetMouseEventCursorInfo(const struct Input_MouseEvent* mouseEvent, Input_CursorInfo* cursorInfo);

/**
 * @brief Obtains the mouse cursor information, including the cursor visible status, cursor style, cursor size
 * level, and cursor color. If the **pixelmap** parameter is not empty and the cursor style is
 * {@link oh_pointer_style.h#DEVELOPER_DEFINED_ICON}, the **PixelMap** object of the cursor is returned.
 *
 * @param cursorInfo [out] Mouse pointer information object. You can call {@link OH_Input_CursorInfo_Create} to create a
 *     mouse pointer information object.
 * @param pixelmap [out] **PixelMap** object. If this parameter is not empty and the pointer is a custom one, the
 *     **PixelMap** object of the pointer is returned. Otherwise, the **PixelMap** object is not returned. Firstly,
 *     create an **OH_PixelmapInitializationOptions** object through
 *     {@link pixelmap_native.h#OH_PixelmapInitializationOptions_Create}. Then, set the width to a value greater than
 *     **0** through {@link pixelmap_native.h#OH_PixelmapInitializationOptions_SetWidth}, set the height to a value
 *     greater than **0** through {@link pixelmap_native.h#OH_PixelmapInitializationOptions_SetHeight}. Finally, create
 *     a **PixelMap** object by calling {@link pixelmap_native.h#OH_PixelmapNative_CreateEmptyPixelmap} with the
 *     **OH_PixelmapInitializationOptions** object passed in.
 *     <br>When the **PixelMap** object is no longer needed, you need to call
 *     {@link pixelmap_native.h#OH_PixelmapNative_Release} to release the object and then call
 *     {@link pixelmap_native.h#OH_PixelmapNative_Destroy} to destroy it.
 * @return Return value of the OH_Input_GetCursorInfo function:
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} : The operation is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} : Parameter check failed.</li>
 *     <li>{@link INPUT_SERVICE_EXCEPTION} : Service exception. Try again.</li>
 *     </ul>
 * @since 22
 */
Input_Result OH_Input_GetCursorInfo(Input_CursorInfo* cursorInfo, OH_PixelmapNative** pixelmap);

/**
 * @brief Defines the PixelMap, used to represent and manipulate pixel image data, supporting operations such as image
 * creation, reading, modification, and rendering.
 *
 * @since 22
 */
typedef struct OH_PixelmapNative OH_PixelmapNative;

/**
 * @brief Sets the visible status of the mouse pointer in the current window.
 *
 * @param visible [in] Whether the mouse pointer is visible. The value **true** indicates that the mouse pointer is
 *     visible, and the value **false** indicates the opposite.
 * @return Return value of OH_Input_SetPointerVisible:
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *     <li>{@link INPUT_DEVICE_NOT_SUPPORTED} indicates that the device is not supported.</li>
 *     <li>{@link INPUT_SERVICE_EXCEPTION} indicates a service exception. Try again.</li>
 *     </ul>
 * @since 22
 */
Input_Result OH_Input_SetPointerVisible(bool visible);

/**
 * @brief Obtains the mouse cursor style of a specified window. This API only supports getting the mouse cursor style
 * of windows within the current application process.
 *
 * @param windowId [in] Window ID. The value is an integer greater than or equal to **-1**. The value **-1** indicates
 *     the global window.
 *     <br>Only the ID of the current window or global window can be specified. If any other ID is specified, the
 *     default pointer style of the global window is returned.
 * @param pointerStyle [out] Mouse cursor style, which is an enum value of
 *     {@link oh_pointer_style.h#Input_PointerStyle}.
 * @return Return value of the OH_Input_GetPointerStyle function:
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates a parameter check failure.</li>
 *     <li>{@link INPUT_SERVICE_EXCEPTION} indicates a service exception. Retry.</li>
 *     </ul>
 * @since 22
 */
Input_Result OH_Input_GetPointerStyle(int32_t windowId, int32_t *pointerStyle);

/**
 * @brief Sets the mouse cursor style for a specified window. This API only supports setting the mouse cursor style for
 * windows within the current application process.
 *
 * @param windowId [in] Window ID. The value is an integer greater than or equal to 0.
 *     <br>Only the ID of the current window can be specified. If any other ID is specified, the API call is
 *     successful, but the setting does not take effect.
 * @param pointerStyle [in] Mouse pointer style. The value is an enumerated value of
 *     {@link oh_pointer_style.h#Input_PointerStyle}.
 * @return Return value of the OH_Input_SetPointerStyle function:
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates that the parameter check failed.</li>
 *     <li>{@link INPUT_SERVICE_EXCEPTION} indicates a service exception. Try again.</li>
 *     </ul>
 * @since 22
 */
Input_Result OH_Input_SetPointerStyle(int32_t windowId, int32_t pointerStyle);

/**
 * @brief Creates a custom mouse pointer resource object. You can call {@link OH_Input_CustomCursor_Destroy} to destroy
 * a custom mouse pointer resource object.
 *
 * @param pixelMap [in] Pixel map of the custom mouse pointer object. For details, see
 *     {@link pixelmap_native.h#OH_PixelmapNative}. The minimum value is the minimum size of the resource image. The
 *     maximum value is 256 x 256 px.
 * @param anchorX [in] Horizontal coordinate of the custom mouse cursor focus. This coordinate is limited by the size of
 *     the custom mouse cursor. The minimum value is 0, and the maximum value is the maximum width of the resource
 *     image, in px.
 * @param anchorY [in] Vertical coordinate of the custom mouse cursor focus. This coordinate is limited by the size of
 *     the custom mouse cursor. The minimum value is 0, and the maximum value is the maximum height of the resource
 *     image, in px.
 * @return <ul>
 *         <li>{@link Input_CustomCursor} object. The pointer to the custom mouse pointer object is returned if the
 *         operation is successful,</li>
 *         <li>and a null pointer is returned if an exception occurs.</li>
 *         </ul>
 * @release OH_Input_CustomCursor_Destroy {return}
 * @since 22
 */
Input_CustomCursor* OH_Input_CustomCursor_Create(OH_PixelmapNative* pixelMap, int32_t anchorX, int32_t anchorY);

/**
 * @brief Destroys a custom mouse pointer resource object.
 *
 * @param customCursor [in] Custom mouse pointer object. For details, see {@link Input_CustomCursor}.
 * @since 22
 */
void OH_Input_CustomCursor_Destroy(Input_CustomCursor** customCursor);

/**
 * @brief Obtains the pixel map of a custom mouse pointer object.
 *
 * @param customCursor [in] Custom mouse pointer object. For details, see {@link Input_CustomCursor}.
 * @param pixelMap [in] Pixel map of the custom mouse pointer object. For details, see
 *     {@link pixelmap_native.h#OH_PixelmapNative}.
 * @return Return value of the OH_Input_CustomCursor_GetPixelMap function:
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates that the parameter check failed.</li>
 *     </ul>
 * @since 22
 */
Input_Result OH_Input_CustomCursor_GetPixelMap(Input_CustomCursor* customCursor, OH_PixelmapNative** pixelMap);

/**
 * @brief Obtains the focus coordinates of a custom mouse pointer object.
 *
 * @param customCursor [in] Custom mouse pointer object. For details, see {@link Input_CustomCursor}.
 * @param anchorX [in] Horizontal coordinate of the focus point of the custom mouse cursor resource, in px.
 * @param anchorY [in] Vertical coordinate of the focus point of the custom mouse cursor resource, in px.
 * @return Return value of the OH_Input_CustomCursor_GetAnchor function:
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates that the parameter check failed.</li>
 *     </ul>
 * @since 22
 */
Input_Result OH_Input_CustomCursor_GetAnchor(Input_CustomCursor* customCursor, int32_t* anchorX, int32_t* anchorY);
/**
 * @brief Creates a custom mouse pointer configuration object. You can call {@link OH_Input_CursorConfig_Destroy} to
 * destroy a custom mouse pointer configuration object.
 *
 * @param followSystem [in] Whether to adjust the mouse cursor size based on system settings. The value **false**
 *     indicates that the custom mouse cursor style size is used, and **true** indicates that the mouse cursor size is
 *     adjusted based on system settings. The adjustable range is [cursor resource image size, 256 × 256], in pixels.
 * @return Custom mouse pointer configuration object. For details, see {@link Input_CursorConfig}.
 * @release OH_Input_CursorConfig_Destroy {return}
 * @since 22
 */
Input_CursorConfig* OH_Input_CursorConfig_Create(bool followSystem);

/**
 * @brief Destroys a custom mouse pointer configuration object.
 *
 * @param cursorConfig [in] Custom mouse pointer configuration object. For details, see {@link Input_CursorConfig}.
 * @since 22
 */
void OH_Input_CursorConfig_Destroy(Input_CursorConfig** cursorConfig);

/**
 * @brief Queries whether the custom mouse pointer configuration follows the system setting to adjust the pointer size.
 *
 * @param cursorConfig [in] Custom mouse pointer configuration object. For details, see {@link Input_CursorConfig}.
 * @param followSystem [in] Whether to adjust the pointer size based on the system setting. The value **true** means to
 *     adjust the pointer size based on the system setting, and the value **false** means to use the size of custom
 *     mouse pointer.
 * @return Return value of the OH_Input_CursorConfig_IsFollowSystem function:
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates that the parameter check fails.</li>
 *     </ul>
 * @since 22
 */
Input_Result OH_Input_CursorConfig_IsFollowSystem(Input_CursorConfig *cursorConfig, bool *followSystem);

/**
 * @brief Sets the custom mouse pointer style.
 * <br>The cursor may revert to the system style in the following scenarios: application window layout changes, hotspot
 * switching, page navigation, the cursor leaving and re-entering the window, or the cursor moving between different
 * areas of the window. In these cases, the developer needs to set the cursor style again. This API only supports
 * setting the custom mouse cursor style for windows within the current application process.
 *
 * @param windowId [in] Window ID. The value must be an integer greater than or equal to **0**. Only the pointer style
 *     of the current window can be specified.
 * @param customCursor [in] Custom mouse pointer object. For details, see {@link Input_CustomCursor}.
 * @param cursorConfig [in] Custom mouse pointer configuration object. For details, see {@link Input_CursorConfig}.
 * @return Return value of the OH_Input_SetCustomCursor function.
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} if the operation is successful.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} if the parameter verification fails.</li>
 *     <li>{@link INPUT_INVALID_WINDOWID} if the window ID is invalid.</li>
 *     <li>{@link INPUT_DEVICE_NOT_SUPPORTED} if the device is not supported.</li>
 *     <li>{@link INPUT_SERVICE_EXCEPTION} if the service is abnormal.</li>
 *     </ul>
 * @since 22
 */
Input_Result OH_Input_SetCustomCursor(int32_t windowId, Input_CustomCursor* customCursor,
                                      Input_CursorConfig* cursorConfig);

/**
 * @brief Binds a specified input device to a specified screen.
 *
 * @permission ohos.permission.INPUT_DEVICE_CONFIGURATOR
 * @param inputDeviceId [in] ID of the input device.
 * @param displayId [in] ID of the screen.
 * @return Return value of OH_Input_BindInputDeviceToDisplay:
 *     <ul>
 *     <li>{@link INPUT_SUCCESS} indicates that the operation is successful.</li>
 *     <li>{@link INPUT_PERMISSION_DENIED} indicates that permission verification failed.</li>
 *     <li>{@link INPUT_PARAMETER_ERROR} indicates that parameter check failed (the input device does not exist, the
 *     display device does not exist, or the input device is not a stylus device).</li>
 *     <li>{@link INPUT_SERVICE_EXCEPTION} indicates a service exception. Try again.</li>
 *     </ul>
 * @since 26.0.0
 */
Input_Result OH_Input_BindInputDeviceToDisplay(int32_t inputDeviceId, int32_t displayId);

/**
 * @brief Defines the input event handler object.
 *
 * @since 26.1.0
 */
typedef struct OH_Input_EventHandler OH_Input_EventHandler;

/**
 * @brief Defines the unified input event object received by the handler.
 * The object is read-only in the current version.
 *
 * @since 26.1.0
 */
typedef struct OH_Input_Event OH_Input_Event;

/**
 * @brief the input event types received by the handler.
 *
 * @since 26.1.0
 */
typedef enum OH_Input_EventType {
    /**
     * @brief Key event.
     *
     * @since 26.1.0
     */
    OH_INPUT_EVENT_KEY = 0,
    /**
     * @brief Mouse event.
     *
     * @since 26.1.0
     */
    OH_INPUT_EVENT_MOUSE = 1,
    /**
     * @brief Touch event.
     *
     * @since 26.1.0
     */
    OH_INPUT_EVENT_TOUCH = 2,
    /**
     * @brief Axis events.
     *
     * @since 26.1.0
     */
    OH_INPUT_EVENT_AXIS = 3
} OH_Input_EventType;

/**
 * @brief Defines the bit mask that specifies the set of input event types to be observed by the handler.
 *
 * @since 26.1.0
 */
typedef uint64_t OH_Input_EventTypeMask;

/**
 * @brief Bit mask for key event.
 *
 * @since 26.1.0
 */
#define OH_INPUT_EVENT_TYPE_MASK_KEY   (1ULL << OH_INPUT_EVENT_KEY)
/**
 * @brief Bit mask for mouse events.
 *
 * @since 26.1.0
 */
#define OH_INPUT_EVENT_TYPE_MASK_MOUSE (1ULL << OH_INPUT_EVENT_MOUSE)
/**
 * @brief Bit mask for touch events.
 *
 * @since 26.1.0
 */
#define OH_INPUT_EVENT_TYPE_MASK_TOUCH (1ULL << OH_INPUT_EVENT_TOUCH)
/**
 * @brief Bit mask for axis events.
 *
 * @since 26.1.0
 */
#define OH_INPUT_EVENT_TYPE_MASK_AXIS  (1ULL << OH_INPUT_EVENT_AXIS)

/**
 * @brief Defines the function that the handler invokes when receiving an input event.
 *
 * @param handler [in] The handler object that receives the event.
 * @param event [in] The incoming event. Always non-NULL.
 * @return If this event is returned, it is passed to subsequent processing. If NULL is returned, it is intercepted.
 * @since 26.1.0
 */
typedef const OH_Input_Event *(*OH_Input_EventHandler_OnEventFunc)(OH_Input_EventHandler *handler,
    const OH_Input_Event *event);

/**
 * @brief Defines the function invoked when the handler is disabled. When this function is invoked,
 * the handler has already been disabled and input events are no longer intercepted.
 *
 * @param handler [in] The handler object that was disabled.
 * @since 26.1.0
 */
typedef void (*OH_Input_EventHandler_OnDisabledFunc)(OH_Input_EventHandler* handler);
/**
 * @brief Creates an input event handler.
 *
 * @permission ohos.permission.HOOK_INPUT_EVENT
 * @param mask [in] Bit mask that specifies the set of input event types to be observed.
 *     See {@link OH_Input_EventTypeMask}.
 * @param onEventFunc [in] Function invoked when an observed event is received.
 *     See {@link OH_Input_EventHandler_OnEventFunc}.
 * @param onDisabledFunc [in] Function invoked when the handler is disabled due to timeout.
 *     See {@link OH_Input_EventHandler_OnDisabledFunc}.
 * @param handler [out] Pointer to the {@link OH_Input_EventHandler} object. If the operation is successful, the
 *     handler points to the newly created handler.
 * @return Return value of the OH_Input_EventHandler_Create function.
 *     <br>{@link INPUT_SUCCESS}The handler is successfully created.
 *     <br>{@link INPUT_PERMISSION_DENIED}Permission verification failed.
 *     <br>{@link INPUT_PARAMETER_ERROR}Parameter check failed. Cause: The mask is 0.
 *     OnEventFunc is NULL, onDisabledFunc is NULL, and handler is NULL,
 *     or mask contains unsupported bits.
 *     The <br>{@link INPUT_DEVICE_NOT_SUPPORTED} function is not supported.
 *     <br>{@link INPUT_SERVICE_EXCEPTION}The input service is abnormal. Please try again.
 * @release OH_Input_EventHandler_Destroy {handler}
 * @since 26.1.0
 */
Input_Result OH_Input_EventHandler_Create(OH_Input_EventTypeMask mask,
    OH_Input_EventHandler_OnEventFunc onEventFunc,
    OH_Input_EventHandler_OnDisabledFunc onDisabledFunc,
    OH_Input_EventHandler** handler);

/**
 * @brief Destroys an input event handler and releases resources.
 *
 * @param handler [in] {@link OH_Input_EventHandler} object to be destroyed. No action is performed when NULL is
 *     passed in.
 * @since 26.1.0
 */
void OH_Input_EventHandler_Destroy(OH_Input_EventHandler* handler);

/**
 * @brief Enables or disables the input event handler. Only one handler can be enabled for each process.
 *
 * @permission ohos.permission.HOOK_INPUT_EVENT
 * @param handler [in] The {@link OH_Input_EventHandler} object.
 * @param enable [in] Whether to enable the handler. The value true means to enable the handler,
 *     and false means to disable it.
 * @return OH_Input_EventHandler_Enable function result code.
 *     <br>{@link INPUT_SUCCESS} Operation successful.
 *     <br>{@link INPUT_PARAMETER_ERROR} Parameter check failed. Reason: handler is NULL.
 *     <br>{@link INPUT_PERMISSION_DENIED} Permission verification failed.
 *     <br>{@link INPUT_SERVICE_EXCEPTION} Input service exception, please try again.
 *     <br>{@link INPUT_REPEAT_HANDLER} A handler already exists in this process.
 * @since 26.1.0
 */
Input_Result OH_Input_EventHandler_Enable(OH_Input_EventHandler* handler, bool enable);

/**
 * @brief Queries whether an input event handler is enabled.
 *
 * @param handler [in] The {@link OH_Input_EventHandler} object.
 * @param enabled [out] Pointer to the enabled state. true indicates that the handler is enabled, and false
 *     indicates that the handler is disabled.
 * @return OH_Input_EventHandler_IsEnabled function result code.
 *     <br>{@link INPUT_SUCCESS} Operation successful.
 *     <br>{@link INPUT_PARAMETER_ERROR} Parameter check failed. Reason: handler is NULL
 *     or enabled is NULL.
 *     <br>{@link INPUT_SERVICE_EXCEPTION} Input service exception, please try again.
 * @since 26.1.0
 */
Input_Result OH_Input_EventHandler_IsEnabled(const OH_Input_EventHandler* handler, bool* enabled);

/**
 * @brief Queries the event type mask of an input event handler.
 *
 * @param handler [in] The {@link OH_Input_EventHandler} object.
 * @param mask [out] Pointer to the event type mask. On success, Its value is the value passed to
 *     {@link OH_Input_EventHandler_Create}. See {@link OH_Input_EventTypeMask}.
 * @return OH_Input_EventHandler_GetMask function result code.
 *     <br>{@link INPUT_SUCCESS} Operation successful.
 *     <br>{@link INPUT_PARAMETER_ERROR} Parameter check failed. Reason: handler is NULL
 *     or mask is NULL.
 * @since 26.1.0
 */
Input_Result OH_Input_EventHandler_GetMask(const OH_Input_EventHandler* handler,
    OH_Input_EventTypeMask* mask);

/**
 * @brief Obtains the type of an input event.
 *
 * @param event [in] The {@link OH_Input_Event} object.
 * @param type [out] Pointer to the event type. See {@link OH_Input_EventType}.
 * @return OH_Input_Event_GetType function result code.
 *     <br>{@link INPUT_SUCCESS} Operation successful.
 *     <br>{@link INPUT_PARAMETER_ERROR} Parameter check failed. Reason: event is NULL
 *     or type is NULL.
 * @since 26.1.0
 */
Input_Result OH_Input_Event_GetType(const OH_Input_Event* event, OH_Input_EventType* type);

/**
 * @brief Gets the read-only {@link Input_KeyEvent} from the input event. This parameter is valid only when the event
 * type is {@link OH_INPUT_EVENT_KEY}. The returned pointer is a non-owned, read-only pointer whose lifetime is
 * dependent on the event. This parameter is valid only during the current call(that is, during the event validity
 * period). Do not use {@link OH_Input_DestroyKeyEvent} to release the pointer, and do not call Set* functions on it.
 * Use an existing Get* accessor(e.g. {@link OH_Input_GetKeyEventKeyCode}) to read the key event field.
 *
 * @param event [in] The {@link OH_Input_Event} object obtained in the handler function.
 * @param keyEvent [out] Pointer to the borrowed {@link Input_KeyEvent} view.
 * @return OH_Input_Event_AsKeyEvent function result code.
 *     <br>{@link INPUT_SUCCESS} Operation successful.
 *     <br>{@link INPUT_PARAMETER_ERROR} Parameter check failed. Reason: event is NULL,
 *     keyEvent is NULL, or the event type is not {@link OH_INPUT_EVENT_KEY}.
 * @since 26.1.0
 */
Input_Result OH_Input_Event_AsKeyEvent(const OH_Input_Event* event, const Input_KeyEvent** keyEvent);

/**
 * @brief Gets the read-only {@link Input_MouseEvent} from the input event. This parameter is valid only when the event
 * type is {@link OH_INPUT_EVENT_MOUSE}. The returned pointer is a non-owned, read-only pointer whose lifetime is
 * dependent on the event. This parameter is valid only during the current call(that is, during the event validity
 * period). Do not use {@link OH_Input_DestroyMouseEvent} to release the pointer, and do not call Set* functions on it.
 * Use an existing Get* accessor(for example, {@link OH_Input_GetMouseEventAction}) to read the mouse event field.
 *
 * @param event [in] The {@link OH_Input_Event} object obtained in the handler function.
 * @param mouseEvent [out] Pointer to the borrowed {@link Input_MouseEvent} view.
 * @return OH_Input_Event_AsMouseEvent function result code.
 *     <br>{@link INPUT_SUCCESS} Operation successful.
 *     <br>{@link INPUT_PARAMETER_ERROR} Parameter check failed. Reason: event is NULL,
 *     mouseEvent is NULL, or the event type is not {@link OH_INPUT_EVENT_MOUSE}.
 * @since 26.1.0
 */
Input_Result OH_Input_Event_AsMouseEvent(const OH_Input_Event* event, const Input_MouseEvent** mouseEvent);

/**
 * @brief Gets the read-only {@link Input_TouchEvent} from the input event. This parameter is valid only when the event
 * type is {@link OH_INPUT_EVENT_TOUCH}. The returned pointer is a non-owned, read-only pointer whose lifetime is
 * dependent on the event. This parameter is valid only during the current call(that is, during the event validity
 * period). Do not use {@link OH_Input_DestroyTouchEvent} to release the pointer, and do not call Set* functions on it.
 * Use an existing Get* accessor(e.g. {@link OH_Input_GetTouchEventAction}) to read the touch event field.
 *
 * @param event [in] The {@link OH_Input_Event} object obtained in the handler function.
 * @param touchEvent [out] Pointer to the borrowed {@link Input_TouchEvent} view.
 * @return OH_Input_Event_AsTouchEvent function result code.
 *     <br>{@link INPUT_SUCCESS} Operation successful.
 *     <br>{@link INPUT_PARAMETER_ERROR} Parameter check failed. Reason: event is NULL,
 *     touchEvent is NULL, or the event type is not {@link OH_INPUT_EVENT_TOUCH}.
 * @since 26.1.0
 */
Input_Result OH_Input_Event_AsTouchEvent(const OH_Input_Event* event, const Input_TouchEvent** touchEvent);

/**
 * @brief Gets the read-only {@link Input_AxisEvent} from the input event. This parameter is valid only when the event
 * type is {@link OH_INPUT_EVENT_AXIS}. The returned pointer is a non-owned, read-only pointer whose lifetime is
 * dependent on the event. This parameter is valid only during the current call(that is, during the event validity
 * period). Do not use {@link OH_Input_DestroyAxisEvent} to release the pointer, and do not call Set* functions on it.
 * Use an existing Get* accessor(for example, {@link OH_Input_GetAxisEventAction}) to read the axis event field.
 *
 * @param event [in] The {@link OH_Input_Event} object obtained in the handler function.
 * @param axisEvent [out] Pointer to the borrowed {@link Input_AxisEvent} view.
 * @return OH_Input_Event_AsAxisEvent function result code.
 *     <br>{@link INPUT_SUCCESS} Operation successful.
 *     <br>{@link INPUT_PARAMETER_ERROR} Parameter check failed. Reason: event is NULL,
 *     axisEvent is NULL, or the event type is not {@link OH_INPUT_EVENT_AXIS}.
 * @since 26.1.0
 */
Input_Result OH_Input_Event_AsAxisEvent(const OH_Input_Event* event, const Input_AxisEvent** axisEvent);
#ifdef __cplusplus
}
#endif

#endif /* OH_INPUT_MANAGER_H */
/** @} */
/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "Sdl3EventHandler.hpp"

#include <iostream>
#include <SDL3/SDL_init.h>

using namespace std;
using namespace Kros::XrUi::detail;

Sdl3EventHandler* Sdl3EventHandler::GetInstance()
{
	static Sdl3EventHandler sInstance;

	return &sInstance;
}

Sdl3EventHandler::Sdl3EventHandler()
{
	SDL_InitSubSystem(SDL_INIT_EVENTS);
}

Sdl3EventHandler::~Sdl3EventHandler()
{
	SDL_QuitSubSystem(SDL_INIT_EVENTS);
}

void Sdl3EventHandler::Update()
{
	SDL_Event event;

	while (SDL_PollEvent(&event))
	{
		if (SDL_EVENT_DISPLAY_FIRST <= event.type && event.type <= SDL_EVENT_DISPLAY_LAST)
		{
			// TODO: Pass along to Sdl3Window.
		}
		else if (SDL_EVENT_WINDOW_FIRST <= event.type && event.type <= SDL_EVENT_WINDOW_LAST)
			mWindowEventOccurred(event.window);
		else if (SDL_EVENT_USER <= event.type && event.type <= SDL_EVENT_LAST)
		{
			// TODO: Do we actually need to have user-defined events?
		}
		else
		{
			switch (SDL_EventType(event.type))
			{
				// App
				case SDL_EVENT_QUIT:
					mQuitEventOccurred(event.quit);
					break;
				case SDL_EVENT_TERMINATING:
				case SDL_EVENT_LOW_MEMORY:
				case SDL_EVENT_WILL_ENTER_BACKGROUND:
				case SDL_EVENT_DID_ENTER_BACKGROUND:
				case SDL_EVENT_WILL_ENTER_FOREGROUND:
				case SDL_EVENT_DID_ENTER_FOREGROUND:
					// TODO:
					break;
				
				// System Settings
				case SDL_EVENT_LOCALE_CHANGED:
				case SDL_EVENT_SYSTEM_THEME_CHANGED:
					break;

				// Keyboard
				case SDL_EVENT_KEY_DOWN:
				case SDL_EVENT_KEY_UP:
					mKeyboardEventOccurred(event.key);
					break;
				
				// Keyboard Device
				case SDL_EVENT_KEYBOARD_ADDED:
				case SDL_EVENT_KEYBOARD_REMOVED:
					mKeyboardDeviceEventOccurred(event.kdevice);
					break;

				// Keyboard Misc
				case SDL_EVENT_KEYMAP_CHANGED:
					// TODO: Sdl3KeyboardProvider?
					break;

				// Text Editing
				case SDL_EVENT_TEXT_EDITING:
				case SDL_EVENT_TEXT_INPUT:
				case SDL_EVENT_TEXT_EDITING_CANDIDATES:
					// TODO: Sdl3ControllerProvider and Input Method stuff
					break;
				
				// Mouse Motion
				case SDL_EVENT_MOUSE_MOTION:
					mMouseMotionEventOccurred(event.motion);
					break;

				// Mouse Button
				case SDL_EVENT_MOUSE_BUTTON_DOWN:
				case SDL_EVENT_MOUSE_BUTTON_UP:
					mMouseButtonEventOccurred(event.button);
					break;

				// Mouse Wheel
				case SDL_EVENT_MOUSE_WHEEL:
					mMouseWheelEventOccurred(event.wheel);
					break;
				
				// Mouse Device
				case SDL_EVENT_MOUSE_ADDED:
				case SDL_EVENT_MOUSE_REMOVED:
					mMouseDeviceEventOccurred(event.mdevice);
					break;
				
				// Joystick, Gamepad
				case SDL_EVENT_JOYSTICK_AXIS_MOTION:
				case SDL_EVENT_JOYSTICK_BALL_MOTION:
				case SDL_EVENT_JOYSTICK_HAT_MOTION:
				case SDL_EVENT_JOYSTICK_BUTTON_DOWN:
				case SDL_EVENT_JOYSTICK_BUTTON_UP:
				case SDL_EVENT_JOYSTICK_ADDED:
				case SDL_EVENT_JOYSTICK_REMOVED:
				case SDL_EVENT_JOYSTICK_BATTERY_UPDATED:
				case SDL_EVENT_JOYSTICK_UPDATE_COMPLETE:
				case SDL_EVENT_GAMEPAD_AXIS_MOTION:
				case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
				case SDL_EVENT_GAMEPAD_BUTTON_UP:
				case SDL_EVENT_GAMEPAD_ADDED:
				case SDL_EVENT_GAMEPAD_REMOVED:
				case SDL_EVENT_GAMEPAD_REMAPPED:
				case SDL_EVENT_GAMEPAD_TOUCHPAD_DOWN:
				case SDL_EVENT_GAMEPAD_TOUCHPAD_MOTION:
				case SDL_EVENT_GAMEPAD_TOUCHPAD_UP:
				case SDL_EVENT_GAMEPAD_SENSOR_UPDATE:
				case SDL_EVENT_GAMEPAD_UPDATE_COMPLETE:
				case SDL_EVENT_GAMEPAD_STEAM_HANDLE_UPDATED:
					// TODO: Sdl3ControllerProvider
					break;

				// Touch
				case SDL_EVENT_FINGER_DOWN:
				case SDL_EVENT_FINGER_UP:
				case SDL_EVENT_FINGER_MOTION:
				case SDL_EVENT_FINGER_CANCELED:
					// TODO: Sdl3ControllerProvider
					break;
				
				// Pen
				case SDL_EVENT_PEN_PROXIMITY_IN:
				case SDL_EVENT_PEN_PROXIMITY_OUT:
				case SDL_EVENT_PEN_DOWN:
				case SDL_EVENT_PEN_UP:
				case SDL_EVENT_PEN_BUTTON_DOWN:
				case SDL_EVENT_PEN_BUTTON_UP:
				case SDL_EVENT_PEN_MOTION:
				case SDL_EVENT_PEN_AXIS:
					// TODO: Sdl3ControllerProvider
					break;

				case SDL_EVENT_CLIPBOARD_UPDATE:
					// TODO: Clipboard
					break;
				
				// Drag Drop
				case SDL_EVENT_DROP_FILE:
				case SDL_EVENT_DROP_TEXT:
				case SDL_EVENT_DROP_BEGIN:
				case SDL_EVENT_DROP_COMPLETE:
				case SDL_EVENT_DROP_POSITION:
					// TODO: Do we actually need to do anything with this?
					break;

				// Media Devices
				case SDL_EVENT_AUDIO_DEVICE_ADDED:
				case SDL_EVENT_AUDIO_DEVICE_REMOVED:
				case SDL_EVENT_AUDIO_DEVICE_FORMAT_CHANGED:
				case SDL_EVENT_CAMERA_DEVICE_ADDED:
				case SDL_EVENT_CAMERA_DEVICE_REMOVED:
				case SDL_EVENT_CAMERA_DEVICE_APPROVED:
				case SDL_EVENT_CAMERA_DEVICE_DENIED:
					// TODO: Sdl3MediaDeviceProvider.
					break;
				
				// Render Events
				case SDL_EVENT_RENDER_TARGETS_RESET:
				case SDL_EVENT_RENDER_DEVICE_RESET:
				case SDL_EVENT_RENDER_DEVICE_LOST:
					// TODO: Do we actually need to do anything with this?
					break;
				
				// Private
				case SDL_EVENT_PRIVATE0:
				case SDL_EVENT_PRIVATE1:
				case SDL_EVENT_PRIVATE2:
				case SDL_EVENT_PRIVATE3:
					// TODO: Do we actually need to do anything with this?
					break;
				
				default:
					// TODO: Should we throw an exception for unrecognized events?
					cout << "Unrecognized event type returned by SDL_PollEvent()." << endl;
					break;
			}
		}
	}
}

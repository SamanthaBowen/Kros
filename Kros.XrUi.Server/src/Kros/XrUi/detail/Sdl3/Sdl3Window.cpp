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

#include "Sdl3Window.hpp"

#include <charconv>
#include <boost/qvm/vec_access.hpp>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_video.h>
#include <OgreRoot.h>

#include "Sdl3EventHandler.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace boost::signals2;
using namespace Kros::XrUi::detail;

Sdl3Window::Sdl3Window(const string& title, int width, int height) :
	Sdl3Window(title, vec<int, 2> { width, height })
{
}

Sdl3Window::Sdl3Window(const string& title, vec<int, 2> size)
{
	SDL_InitSubSystem(SDL_INIT_VIDEO);
	mWindow = SDL_CreateWindow(title.c_str(), X(size), Y(size), 0);

	if (!mWindow)
		throw std::logic_error("Failed to create SDL3 window.");

	mWindowId = SDL_GetWindowID(mWindow);
	mWindowEventOccurredConnection = Sdl3EventHandler::GetInstance()->ConnectWindowEventOccuredHandler(bind(&Sdl3Window::HandleEvent, this, _1));
}

Sdl3Window::~Sdl3Window()
{
	SDL_DestroyWindow(mWindow);
	SDL_QuitSubSystem(SDL_INIT_VIDEO);
}

SDL_Window* Sdl3Window::GetSdlWindow()
{
	return mWindow;
}

Ogre::RenderWindow* Sdl3Window::CreateOgreWindow(Ogre::Root* ogreRoot)
{
	map<string, string> miscParams = { { "gamma", "true" } };

	string_view sdlVideoDriver = SDL_GetCurrentVideoDriver();

	if (sdlVideoDriver == "wayland")
	{
		auto waylandDisplay = SDL_GetPointerProperty(SDL_GetWindowProperties(mWindow), SDL_PROP_WINDOW_WAYLAND_DISPLAY_POINTER, nullptr);
		auto waylandSurface = SDL_GetPointerProperty(SDL_GetWindowProperties(mWindow), SDL_PROP_WINDOW_WAYLAND_SURFACE_POINTER, nullptr);
		miscParams.emplace("externalWlDisplay", to_string(uintptr_t(waylandDisplay)));
		miscParams.emplace("externalWlSurface", to_string(uintptr_t(waylandSurface)));
	}
	else if (sdlVideoDriver == "x11")
	{
		auto x11Window = SDL_GetNumberProperty(SDL_GetWindowProperties(mWindow), SDL_PROP_WINDOW_X11_WINDOW_NUMBER, 0);
		miscParams.emplace("externalWindowHandle", to_string(x11Window));
	}
	else if (sdlVideoDriver == "windows")
	{
		auto win32Hwnd = SDL_GetPointerProperty(SDL_GetWindowProperties(mWindow), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
		miscParams.emplace("externalWindowHandle", to_string(uintptr_t(win32Hwnd)));
	}
	else
		throw logic_error("SDL video driver \"" + string(sdlVideoDriver) + "\" not supported.");

	int width, height;
	if (!SDL_GetWindowSize(mWindow, &width, &height))
		throw logic_error("Failed to get SDL window size.");

	return ogreRoot->createRenderWindow(SDL_GetWindowTitle(mWindow), width, height, false, &miscParams);
}

vec<int, 2> Sdl3Window::GetSizeInPixels() const
{
	int width, height;
	if (!SDL_GetWindowSize(mWindow, &width, &height))
		throw logic_error("Failed to get SDL window size.");

	return { width, height };
}

bool Sdl3Window::GetGrabsMouse() const
{
	return SDL_GetWindowMouseGrab(mWindow);
}

void Sdl3Window::SetGrabsMouse(bool grabsMouse)
{
	if (!SDL_SetWindowMouseGrab(mWindow, grabsMouse))
		throw logic_error("Failed to set SDL window mouse grab mode.");
}

bool Sdl3Window::GetIsRelativeMouseModeEnabled() const
{
	return SDL_GetWindowRelativeMouseMode(mWindow);
}

void Sdl3Window::SetIsRelativeMouseModeEnabled(bool enabled)
{
	if (!SDL_SetWindowRelativeMouseMode(mWindow, enabled))
		throw logic_error("Failed to set SDL window relative mouse mode.");
}

void Sdl3Window::HandleEvent(const SDL_WindowEvent& event)
{
	if (event.windowID != mWindowId)
		return;

	switch (event.type)
	{
		case SDL_EVENT_WINDOW_SHOWN:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_HIDDEN:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_EXPOSED:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_MOVED:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_RESIZED:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
		{
			auto widthInPixels = event.data1;
			auto heightInPixels = event.data2;
			mSizeInPixelsChanged({widthInPixels, heightInPixels});
		}
			break;
		case SDL_EVENT_WINDOW_METAL_VIEW_RESIZED:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_MINIMIZED:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_MAXIMIZED:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_RESTORED:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_MOUSE_ENTER:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_MOUSE_LEAVE:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_FOCUS_GAINED:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_FOCUS_LOST:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_HIT_TEST:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_ICCPROF_CHANGED:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_DISPLAY_CHANGED:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_SAFE_AREA_CHANGED:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_OCCLUDED:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_ENTER_FULLSCREEN:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_LEAVE_FULLSCREEN:
			// TODO:
			break;
		case SDL_EVENT_WINDOW_DESTROYED:
			mDestroyedChanged();
			break;
		case SDL_EVENT_WINDOW_HDR_STATE_CHANGED:
			// TODO:
			break;
		default:
			// TODO: Throw exception?
			break;
	}
}

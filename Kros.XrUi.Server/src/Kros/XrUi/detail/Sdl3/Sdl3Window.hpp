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

#ifndef Kros_XrUi_detail_Sdl3Window_hpp
#define Kros_XrUi_detail_Sdl3Window_hpp

#include <boost/qvm/vec.hpp>
#include <boost/signals2/connection.hpp>
#include <boost/signals2/signal.hpp>
#include <string>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_video.h>
#include <OgreRenderWindow.h>

namespace Ogre
{
	class Root;
}

namespace Kros::XrUi::detail
{
	class Sdl3Window
	{
		public:
			Sdl3Window(const std::string& title, boost::qvm::vec<int, 2> size);
			Sdl3Window(const std::string& title, int width, int height);
			~Sdl3Window();

			SDL_Window* GetSdlWindow();

			Ogre::RenderWindow* CreateOgreWindow(Ogre::Root* ogreRoot);

			boost::qvm::vec<int, 2> GetSizeInPixels() const;
			bool GetGrabsMouse() const;
			void SetGrabsMouse(bool grabsMouse);
			bool GetIsRelativeMouseModeEnabled() const;
			void SetIsRelativeMouseModeEnabled(bool enabled);

			template <typename Handler>
			boost::signals2::connection ConnectSizeInPixelsChangedHandler(Handler&& handler);

			template <typename Handler>
			boost::signals2::connection ConnectDestroyedHandler(Handler&& handler);
		private:
			SDL_WindowID mWindowId;
			SDL_Window* mWindow;
			boost::signals2::scoped_connection mWindowEventOccurredConnection;
			boost::signals2::signal<void (boost::qvm::vec<int, 2> sizeInPixels)> mSizeInPixelsChanged;
			boost::signals2::signal<void ()> mDestroyedChanged;

			void HandleEvent(const SDL_WindowEvent& event);
	};

	template <typename Handler>
	boost::signals2::connection Sdl3Window::ConnectSizeInPixelsChangedHandler(Handler&& handler)
	{
		return mSizeInPixelsChanged.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	boost::signals2::connection Sdl3Window::ConnectDestroyedHandler(Handler&& handler)
	{
		return mDestroyedChanged.connect(std::forward<Handler>(handler));
	}
}

#endif

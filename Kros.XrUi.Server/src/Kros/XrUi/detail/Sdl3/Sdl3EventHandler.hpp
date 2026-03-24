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

#ifndef Kros_XrUi_detail_Sdl3EventHandler_hpp
#define Kros_XrUi_detail_Sdl3EventHandler_hpp

#include <boost/signals2/signal.hpp>
#include <SDL3/SDL_events.h>

namespace Kros::XrUi::detail
{
	class Sdl3EventHandler
	{
		public:
			static Sdl3EventHandler* GetInstance();

			void Update();

			template <typename Handler> boost::signals2::connection ConnectQuitEventOccuredHandler(Handler&& handler);
			template <typename Handler> boost::signals2::connection ConnectWindowEventOccuredHandler(Handler&& handler);

			template <typename Handler> boost::signals2::connection ConnectKeyboardDeviceEventOccuredHandler(Handler&& handler);
			template <typename Handler> boost::signals2::connection ConnectKeyboardEventOccuredHandler(Handler&& handler);

			template <typename Handler> boost::signals2::connection ConnectMouseDeviceEventOccuredHandler(Handler&& handler);
			template <typename Handler> boost::signals2::connection ConnectMouseMotionEventOccuredHandler(Handler&& handler);
			template <typename Handler> boost::signals2::connection ConnectMouseButtonEventOccuredHandler(Handler&& handler);
			template <typename Handler> boost::signals2::connection ConnectMouseWheelEventOccuredHandler(Handler&& handler);
		private:
			boost::signals2::signal<void (const SDL_QuitEvent& quitEvent)> mQuitEventOccurred;
			boost::signals2::signal<void (const SDL_WindowEvent& windowEvent)> mWindowEventOccurred;

			boost::signals2::signal<void (const SDL_KeyboardDeviceEvent& keyboardDeviceEvent)> mKeyboardDeviceEventOccurred;
			boost::signals2::signal<void (const SDL_KeyboardEvent& keyboardEvent)> mKeyboardEventOccurred;

			boost::signals2::signal<void (const SDL_MouseDeviceEvent& mouseDeviceEvent)> mMouseDeviceEventOccurred;
			boost::signals2::signal<void (const SDL_MouseMotionEvent& mouseDeviceEvent)> mMouseMotionEventOccurred;
			boost::signals2::signal<void (const SDL_MouseButtonEvent& mouseButtonEvent)> mMouseButtonEventOccurred;
			boost::signals2::signal<void (const SDL_MouseWheelEvent& mouseWheelEvent)> mMouseWheelEventOccurred;

			Sdl3EventHandler();
			~Sdl3EventHandler();
	};

	template <typename Handler>
	boost::signals2::connection Sdl3EventHandler::ConnectQuitEventOccuredHandler(Handler&& handler)
	{
		return mQuitEventOccurred.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	boost::signals2::connection Sdl3EventHandler::ConnectWindowEventOccuredHandler(Handler&& handler)
	{
		return mWindowEventOccurred.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	boost::signals2::connection Sdl3EventHandler::ConnectKeyboardDeviceEventOccuredHandler(Handler&& handler)
	{
		return mKeyboardDeviceEventOccurred.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	boost::signals2::connection Sdl3EventHandler::ConnectKeyboardEventOccuredHandler(Handler&& handler)
	{
		return mKeyboardEventOccurred.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	boost::signals2::connection Sdl3EventHandler::ConnectMouseDeviceEventOccuredHandler(Handler&& handler)
	{
		return mMouseDeviceEventOccurred.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	boost::signals2::connection Sdl3EventHandler::ConnectMouseMotionEventOccuredHandler(Handler&& handler)
	{
		return mMouseMotionEventOccurred.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	boost::signals2::connection Sdl3EventHandler::ConnectMouseButtonEventOccuredHandler(Handler&& handler)
	{
		return mMouseButtonEventOccurred.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	boost::signals2::connection Sdl3EventHandler::ConnectMouseWheelEventOccuredHandler(Handler&& handler)
	{
		return mMouseWheelEventOccurred.connect(std::forward<Handler>(handler));
	}
}

#endif

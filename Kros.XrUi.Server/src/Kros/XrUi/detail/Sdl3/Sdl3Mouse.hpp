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

#ifndef Kros_XrUi_detail_Sdl3Mouse_hpp
#define Kros_XrUi_detail_Sdl3Mouse_hpp

#include <memory>
#include <boost/qvm/vec.hpp>

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_mouse.h>

#include <Kros/Aux/Input/Controller.hpp>

namespace Kros::XrUi::detail
{
	class Sdl3Window;
	class Sdl3MouseProvider;

	class Sdl3Mouse :
		public Aux::Input::Controller
	{
		friend Sdl3MouseProvider;

		public:
			static bool GetCursorIsVisible();
			static void SetCursorIsVisible(bool cursorIsVisible);
			static void SetCursorPositionInWindow(Sdl3Window* window, boost::qvm::vec<float, 2> position);

			Sdl3Mouse(SDL_MouseID id);
			~Sdl3Mouse();

			template <typename H>
			boost::signals2::connection AddButtonClickChangedHandler(H&& handler);
		private:
			struct Impl;

			SDL_MouseID mId;
			std::unique_ptr<Impl> mImpl;
			boost::signals2::signal<void (Aux::Input::Component<void> key, bool oldValue, bool newValue)> mButtonClickChanged;

			void HandleEvent(const SDL_MouseButtonEvent& event);
			void HandleEvent(const SDL_MouseMotionEvent& event);
			void HandleEvent(const SDL_MouseWheelEvent& event);
	};

	template <typename H>
	boost::signals2::connection Sdl3Mouse::AddButtonClickChangedHandler(H &&handler)
	{
		return mButtonClickChanged.connect(std::forward<H>(handler));
	}
}

#endif

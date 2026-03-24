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

#ifndef Kros_XrUi_detail_Sdl3Keyboard_hpp
#define Kros_XrUi_detail_Sdl3Keyboard_hpp

#include <memory>

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_keyboard.h>

#include "Kros/XrUi/Input/SimpleKeyboard.hpp"

namespace Kros::XrUi::detail
{
	class Sdl3KeyboardProvider;

	class Sdl3Keyboard :
		public Input::SimpleKeyboard
	{
		friend Sdl3KeyboardProvider;

		public:
			Sdl3Keyboard(SDL_KeyboardID id);
			~Sdl3Keyboard();

			template <typename H>
			boost::signals2::connection AddKeyClickChangedHandler(H&& handler);

			template <typename H>
			boost::signals2::connection AddKeyRepeatedHandler(H&& handler);
		private:
			struct Impl;

			static Aux::Input::Controller::ControllerBuilder CreateKeyboardBuilder();

			SDL_KeyboardID mId;
			std::unique_ptr<Impl> mImpl;
			boost::signals2::signal<void (Aux::Input::Component<void> key, bool oldValue, bool newValue)> mKeyClickChanged;
			boost::signals2::signal<void (Aux::Input::Component<void> key)> mKeyRepeated;

			void HandleEvent(const SDL_KeyboardEvent& event);
	};

	template <typename H>
	boost::signals2::connection Sdl3Keyboard::AddKeyClickChangedHandler(H &&handler)
	{
		return mKeyClickChanged.connect(std::forward<H>(handler));
	}

	template <typename H>
	boost::signals2::connection Sdl3Keyboard::AddKeyRepeatedHandler(H &&handler)
	{
		return mKeyRepeated.connect(std::forward<H>(handler));
	}
}

#endif

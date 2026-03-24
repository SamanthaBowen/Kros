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

#ifndef Kros_XrUi_detail_Sdl3KeyboardProvider_hpp
#define Kros_XrUi_detail_Sdl3KeyboardProvider_hpp

#include <memory>
#include <SDL3/SDL_events.h>
#include <Kros/Aux/Input/ControllerProvider.hpp>

#include "Sdl3Keyboard.hpp"

namespace Kros::XrUi::detail
{
	class Sdl3KeyboardProvider :
		public Aux::Input::ControllerProvider
	{
		public:
			static Sdl3KeyboardProvider* GetInstance();

			std::vector<std::shared_ptr<Sdl3Keyboard>> GetControllers() const;
		private:
			struct Impl;

			Sdl3KeyboardProvider();
			~Sdl3KeyboardProvider();

			std::unique_ptr<Impl> mImpl;

			void HandleDeviceEvent(const SDL_KeyboardDeviceEvent& event);
			void HandleEvent(const SDL_KeyboardEvent& event);
	};
}

#endif

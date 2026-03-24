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

#ifndef Kros_XrUi_detail_Sdl3MouseProvider_hpp
#define Kros_XrUi_detail_Sdl3MouseProvider_hpp

#include <memory>
#include <SDL3/SDL_events.h>

#include "Sdl3Mouse.hpp"

namespace Kros::XrUi::detail
{
	class Sdl3MouseProvider
	{
		public:
			static Sdl3MouseProvider* GetInstance();

			std::vector<std::shared_ptr<Sdl3Mouse>> GetControllers() const;
		private:
			struct Impl;

			Sdl3MouseProvider();
			~Sdl3MouseProvider();

			std::unique_ptr<Impl> mImpl;

			void HandleDeviceEvent(const SDL_MouseDeviceEvent& event);
			void HandleButtonEvent(const SDL_MouseButtonEvent& event);
			void HandleMotionEvent(const SDL_MouseMotionEvent& event);
			void HandleWheelEvent(const SDL_MouseWheelEvent& event);
	};
}

#endif

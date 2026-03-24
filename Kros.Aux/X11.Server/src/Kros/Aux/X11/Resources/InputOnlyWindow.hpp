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

#ifndef Kros_Aux_X11_InputOnlyWindow_hpp
#define Kros_Aux_X11_InputOnlyWindow_hpp

#include "Window.hpp"

namespace Kros::Aux::X11
{
	namespace detail
	{
		class ResourceManager;
	}

	class InputOnlyWindow :
		public Window
	{
			friend detail::ResourceManager;

		private:
			InputOnlyWindow
			(
				Server *server,
				uint32_t id,
				Window *parent,
				Visual *visual,
				Point point,
				Size size,
				const WindowOptions &options
			);
	};
}

#endif

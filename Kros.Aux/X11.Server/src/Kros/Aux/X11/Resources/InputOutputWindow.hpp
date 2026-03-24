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

#ifndef Kros_Aux_X11_InputOutputWindow_hpp
#define Kros_Aux_X11_InputOutputWindow_hpp

#include "Window.hpp"

namespace Kros::Aux::X11
{
	namespace detail
	{
		class ResourceManager;
	}

	class InputOutputWindow :
		public Window
	{
		friend detail::ResourceManager;

		private:
			// TODO: Consider spliting off a RootWindow class that inherits InputOutputWindow
			InputOutputWindow
			(
				Server *server,
				uint32_t id,
				Screen *rootScreen,
				Visual *visual,
				Point point,
				Size size,
				uint16_t borderThickness,
				uint8_t depth,
				const WindowOptions &options
			);

			InputOutputWindow
			(
				Server *server,
				uint32_t id,
				InputOutputWindow *parent,
				Visual *visual,
				Point point,
				Size size,
				uint16_t borderThickness,
				uint8_t depth,
				const WindowOptions &options
			);
	};
}

#endif

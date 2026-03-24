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

#ifndef Kros_Aux_X11_Colormap_hpp
#define Kros_Aux_X11_Colormap_hpp

#include "Kros/Aux/X11/Visuals/Visual.hpp"

#include "Resource.hpp"

namespace Kros::Aux::X11
{
	class Screen;
	class Server;

	namespace detail
	{
		class ResourceManager;
	}

	enum class ColormapAllocationMode :
		uint8_t
	{
		None	= 0,
		All		= 1,
	};

	class Colormap :
		public Resource
	{
		friend class detail::ResourceManager;

		private:
			Screen *mScreen;
			Visual *mVisual;

			Colormap(uint32_t id, Screen *screen, Visual *visual);
			Colormap(uint32_t id, const Colormap &copyFrom);
	};
}

#include "Kros/Aux/X11/Screen.hpp"

#endif

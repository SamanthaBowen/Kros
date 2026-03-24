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

#ifndef Kros_Aux_X11_Visuals_detail_VisualManager_hpp
#define Kros_Aux_X11_Visuals_detail_VisualManager_hpp

#include "Kros/Aux/X11/detail/ObjectManager.hpp"
#include "Kros/Aux/X11/LowProtocol/Blob.hpp"

#include "../Visual.hpp"

namespace Kros::Aux::X11
{
	class Server;

	namespace detail
	{
		class VisualManager :
			ObjectManager<Visual>
		{
			friend class X11::Server;

			public:
				VisualManager();

				Visual *GetVisual(uint32_t id);
			private:
				Visual *CreateVisual
				(
					uint32_t id,
					VisualClass class_,
					uint8_t bitsPerPixel,
					uint8_t bitsPerRgbComponent,
					uint16_t colormapSize,
					detail::PixelMask redMask,
					detail::PixelMask greenMask,
					detail::PixelMask blueMask,
					LowProtocol::Blob<4> &&unused
				);
		};
	}
}

#endif

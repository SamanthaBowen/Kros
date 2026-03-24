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

#include "VisualManager.hpp"

#include "../Visual.hpp"
#include "../RgbVisual.hpp"

using namespace std;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::detail;
using namespace Kros::Aux::X11::LowProtocol;

VisualManager::VisualManager() :
	ObjectManager(0)
{
}

Visual *VisualManager::CreateVisual
(
	uint32_t id,
	VisualClass class_,
	uint8_t bitsPerPixel,
	uint8_t bitsPerRgbComponent,
	uint16_t colormapSize,
	PixelMask redMask,
	PixelMask greenMask,
	PixelMask blueMask,
	Blob<4> &&unused
)
{
	Visual *visual;

	switch (class_)
	{
		case VisualClass::PseudoColor:
		case VisualClass::GrayScale:
		case VisualClass::StaticColor:
		case VisualClass::StaticGray:
			visual =
				new Visual
				(
					id, class_, bitsPerPixel, bitsPerRgbComponent, colormapSize,
					redMask, greenMask, blueMask,
					move(unused)
				);
			break;
		case VisualClass::DirectColor:
		case VisualClass::TrueColor:
			visual =
				new RgbVisual
				(
					id, class_, bitsPerPixel, bitsPerRgbComponent, colormapSize,
					redMask, greenMask, blueMask,
					move(unused)
				);
			break;
		default:
			throw logic_error("Invalid Visual Type");
	}

	AddObject(visual);
	return visual;
}

Visual *VisualManager::GetVisual(uint32_t id)
{
	Visual *out;

	if (TryGetObject(id, out))
		return out;
	else
		throw invalid_argument("Invalid Visual ID");
}

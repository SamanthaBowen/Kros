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

#include "Visual.hpp"

#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::detail;
using namespace Kros::Aux::X11::LowProtocol;

Visual::Visual
(
	uint32_t id,
	VisualClass class_,
	uint8_t depth,
	uint8_t bitsPerRgbComponent,
	uint16_t colormapSize,
	PixelMask redMask,
	PixelMask greenMask,
	PixelMask blueMask,
	Blob<4> &&unused
) :
	IdentifiedObject(id),
	mClass(class_),
	mDepth(depth),
	mBitsPerRgbComponent(bitsPerRgbComponent),
	mColormapSize(colormapSize),
	mRedMask(redMask),
	mGreenMask(greenMask),
	mBlueMask(blueMask),
	mUnused(move(unused))
{
}

/*
	X11 Format:
		Visual* Id
		VisualClass(uint8) VisualClass
		uint8 BitsPerRgbComponent
		uint16 ColormapSize
		PixelMask RedMask
		PixelMask GreenMask
		PixelMask BlueMask
		byte[4] unused
*/
void Visual::Write(BlobWriter &writer)
{
	writer.Write(GetId());
	writer.Write(uint8_t(mClass));
	writer.Write(mBitsPerRgbComponent);
	writer.Write(mColormapSize);
	writer.Write(mRedMask);
	writer.Write(mGreenMask);
	writer.Write(mBlueMask);
	writer.Write(mUnused);
}

void Visual::SetGlxInfo(const VisualGlxInfo &glxInfo)
{
	mGlxInfo = make_unique<VisualGlxInfo>(glxInfo);
}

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

#include "PixmapFormat.hpp"

#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::detail;

/*
	X11 Format:
		uint8 Depth
		uint8 BitsPerPixel
		uint8 ScanlinePad;
		byte[5] pad
*/

void PixmapFormat::Read(LowProtocol::BlobReader &reader, PixmapFormat &in)
{
	reader.Read(in.Depth);
	reader.Read(in.BitsPerPixel);
	reader.Read(in.ScanlinePad);
	reader.Read(in.mPad);
}

void PixmapFormat::Write(LowProtocol::BlobWriter &writer, const PixmapFormat &out)
{
	writer.Write(out.Depth);
	writer.Write(out.BitsPerPixel);
	writer.Write(out.ScanlinePad);
	writer.Write(out.mPad);
}

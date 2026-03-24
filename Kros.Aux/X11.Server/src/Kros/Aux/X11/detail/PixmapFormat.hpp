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

#ifndef Kros_Aux_X11_detail_PixmapFormat_hpp
#define Kros_Aux_X11_detail_PixmapFormat_hpp

#include <cstdint>

#include "Kros/Aux/X11/LowProtocol/Blob.hpp"

namespace Kros::Aux::X11
{
	namespace LowProtocol
	{
		class BlobReader;
		class BlobWriter;
	}

	namespace detail
	{
		struct PixmapFormat
		{
			static void Read(LowProtocol::BlobReader &reader, PixmapFormat &in);
			static void Write(LowProtocol::BlobWriter &writer, const PixmapFormat &out);

			uint8_t Depth;
			uint8_t BitsPerPixel;
			uint8_t ScanlinePad;

			private:
				LowProtocol::Blob<5> mPad;
		};
	}
}

#endif

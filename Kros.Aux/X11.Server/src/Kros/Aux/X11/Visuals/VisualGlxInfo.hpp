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

#ifndef Kros_Aux_X11_VisualGlxInfo_hpp
#define Kros_Aux_X11_VisualGlxInfo_hpp

#include <vector>

#include "VisualClass.hpp"

namespace Kros::Aux::X11
{
	namespace LowProtocol
	{
		class BlobReader;
		class BlobWriter;
	}

	struct VisualGlxInfo
	{
		// TODO: Change to TryRead
		static void Read(LowProtocol::BlobReader &reader, uint32_t attributeCount, VisualGlxInfo &in);

		// TODO: Confirm if this is XVisualClass or GLXVisualClass, since the values are different.
		VisualClass Class;
		bool IsRgba;
		uint32_t RedBitCount;
		uint32_t GreenBitCount;
		uint32_t BlueBitCount;
		uint32_t AlphaBitCount;
		uint32_t AccumulatorRedBitCount;
		uint32_t AccumulatorGreenBitCount;
		uint32_t AccumulatorBlueBitCount;
		uint32_t AccumulatorAlphaBitCount;
		bool HasDoubleBuffer;
		bool HasStereo;
		uint32_t ColorBitCount;
		uint32_t DepthBitCount;
		uint32_t StencilBitCount;
		uint32_t AuxiliaryBufferCount;
		int32_t Level;
		std::vector<uint32_t> UnknownAttributes;

		void Write(LowProtocol::BlobWriter &writer, uint32_t attributeCount) const;
	};
}

#endif

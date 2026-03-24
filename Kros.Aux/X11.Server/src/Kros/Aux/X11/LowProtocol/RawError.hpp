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

#ifndef Kros_Aux_X11_LowProtocol_RawError_hpp
#define Kros_Aux_X11_LowProtocol_RawError_hpp

#include "Blob.hpp"
#include "../ErrorCode.hpp"
#include "../Protocol/MajorOpcode.hpp"

namespace Kros::Aux::X11::LowProtocol
{
	/*
		Error X11 Format:
			Header
				ResponseType Type
				uint8 ErrorCode
				uint16 SequencePart
			Body
				uint32 ResourceId
				uint16 MinorOpcode
				uint8 MajorOpcode
				uint8[21] Pad
	*/
	struct RawError
	{
		Protocol::ResponseType Type;
		ErrorCode ErrorCode;
		uint16_t SequenceNumberPart;
		uint32_t ResourceId;
		Protocol::MajorOpcode MajorOpcode;
		uint16_t MinorOpcode;
		LowProtocol::Blob<1> Pad0;
		LowProtocol::Blob<20> Pad1;
	};
}

#endif

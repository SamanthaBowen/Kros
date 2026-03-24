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

#ifndef Kros_Aux_X11_LowProtocol_RawEvent_hpp
#define Kros_Aux_X11_LowProtocol_RawEvent_hpp

#include "Blob.hpp"

namespace Kros::Aux::X11::LowProtocol
{
	/*
		Reply X11 Format:
			Header
				ResponseType Type
				uint8 Data0
				uint16 SequencePart (usually)
			Body
				uint8[28] Data
	*/
	struct RawEvent
	{
		Protocol::ResponseType Type;
		Blob<1> Data0;
		Blob<2> SequenceNumberPartBlob;
		LowProtocol::Blob<28> Data1;
	};
}

#endif

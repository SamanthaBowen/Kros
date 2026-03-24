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

#ifndef Kros_Aux_X11_LowProtocol_RawRequest_hpp
#define Kros_Aux_X11_LowProtocol_RawRequest_hpp

#include "../Protocol/MajorOpcode.hpp"
#include "Blob.hpp"

namespace Kros::Aux::X11::LowProtocol
{
	/*
		Request X11 Format:
			MajorOpcode MajorOpcode
			uint8 Data0
			uint16 WordCount
			? Additional
	*/
	struct RawRequest
	{
		uint64_t SequenceNumber;
		Protocol::MajorOpcode MajorOpcode;
		Blob<1> Data0;
		Blob<LowProtocol::ArbitrarySize> Data1;
	};
}

#endif

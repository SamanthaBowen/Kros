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

#ifndef Kros_Aux_X11_Protocol_SetupRequest_hpp
#define Kros_Aux_X11_Protocol_SetupRequest_hpp

#include <string>
#include <boost/endian/conversion.hpp>
#include "Kros/Aux/X11/Version.hpp"
#include "Kros/Aux/X11/LowProtocol/Blob.hpp"

namespace Kros
{
namespace Aux
{
namespace X11
{
	class Client;
	class TrueServer;

	namespace Protocol
	{
		/*!
			X11 Format:
				uint8 ByteOrder
				uint8 Pad0
				uint16 Version.Major
				uint16 Version.Minor
				string8 (len: uint16) AuthenticationProtocol
				string8 (len: uint16) AuthenticationData
				uint8[2] Pad1
		*/
		class SetupRequest
		{
			friend class X11::Client;
			friend class X11::TrueServer;

			public:
				SetupRequest() = default;
				SetupRequest(SetupRequest &&obj) = default;

				~SetupRequest();
			private:
				struct Data
				{
					boost::endian::order ByteOrder;
					uint8_t Pad0;
					Version2s Version;
					std::string AuthenticationProtocol;
					std::string AuthenticationData;
					uint8_t Pad1[2];
					LowProtocol::Blob<LowProtocol::ArbitrarySize> Extra;
				} mData;
		};
	}
}
}
}

#endif

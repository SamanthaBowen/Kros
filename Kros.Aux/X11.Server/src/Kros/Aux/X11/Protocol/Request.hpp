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

#ifndef Kros_Aux_X11_Protocol_Request_hpp
#define Kros_Aux_X11_Protocol_Request_hpp

#include "MajorOpcode.hpp"
#include "Kros/Aux/X11/LowProtocol/RawRequest.hpp"

namespace Kros::Aux::X11
{
	class Client;

	namespace LowProtocol
	{
		struct RawRequest;
	}

	namespace Protocol
	{
		class Request
		{
			public:
				virtual ~Request() = default;

				uint64_t GetSequenceNumber() const;
				MajorOpcode GetMajorOpcode() const;
				virtual uint8_t GetMinorOpcodeByte() const;

				virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const = 0;
			protected:
				Request(const Client &client, const LowProtocol::RawRequest &request);
			private:
				uint64_t mSequenceNumber;
				MajorOpcode mMajorOpcode;
		};

		inline uint64_t Request::GetSequenceNumber() const
		{
			return mSequenceNumber;
		}

		inline MajorOpcode Request::GetMajorOpcode() const
		{
			return mMajorOpcode;
		}
	}
}

#endif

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

#ifndef Kros_Aux_X11_Protocol_Response_hpp
#define Kros_Aux_X11_Protocol_Response_hpp

#include "ResponseType.hpp"
#include "Kros/Aux/X11/LowProtocol/RawResponse.hpp"

namespace Kros::Aux::X11
{
	class Client;

	namespace Protocol
	{
		class Response
		{
			public:
				virtual ~Response() = default;

				ResponseType GetType() const;
				uint64_t GetSequenceNumber() const;

				virtual LowProtocol::RawResponsePtr Serialize(const Client &client) const = 0;
			protected:
				Response(const Client &client, const LowProtocol::RawError &error);
				Response(const Client &client, const LowProtocol::RawReply &reply);
				Response(const Client &client, const LowProtocol::RawEvent &event, uint64_t sequenceNumber);
			private:
				ResponseType mType;
				uint64_t mSequenceNumber;
		};

		inline ResponseType Response::GetType() const
		{
			return mType;
		}

		inline uint64_t Response::GetSequenceNumber() const
		{
			return mSequenceNumber;
		}
	}
}

#endif

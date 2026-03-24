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

#ifndef Kros_Aux_X11_Protocol_Reply_hpp
#define Kros_Aux_X11_Protocol_Reply_hpp

#include "Response.hpp"

namespace Kros::Aux::X11::Protocol
{
	class Reply :
		public Response
	{
		public:
			virtual ~Reply() = default;

			virtual LowProtocol::RawResponsePtr Serialize(const Client &client) const override final;
		protected:
			Reply(const Client &client, const LowProtocol::RawReply &reply);

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const = 0;
	};
}

#endif

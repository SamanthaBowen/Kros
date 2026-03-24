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

#ifndef Kros_Aux_X11_Protocol_Glx_Request_hpp
#define Kros_Aux_X11_Protocol_Glx_Request_hpp

#include "Kros/Aux/X11/Protocol/Request.hpp"
#include "Kros/Aux/X11/Protocol/Reply.hpp"

#include "MinorOpcode.hpp"

namespace Kros::Aux::X11::Protocol::Glx
{
	class Request :
		public Protocol::Request
	{
		public:
			static MinorOpcode GetMinorOpcode(const LowProtocol::RawRequest &request);

			Request(const Client &client, const LowProtocol::RawRequest &request);

			MinorOpcode GetMinorOpcode() const;
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override final;
			virtual LowProtocol::Blob<LowProtocol::ArbitrarySize> SerializeGlx(const Client &client) const = 0;
		private:
			MinorOpcode mMinorOpcode;

			virtual uint8_t GetMinorOpcodeByte() const override final;
	};

	inline MinorOpcode Request::GetMinorOpcode() const
	{
		return mMinorOpcode;
	}
}

#endif

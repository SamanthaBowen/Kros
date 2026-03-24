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

#ifndef Kros_Aux_X11_Protocol_Glx_Requests_019_QueryServerString_hpp
#define Kros_Aux_X11_Protocol_Glx_Requests_019_QueryServerString_hpp

#include "Kros/Aux/X11/Screen.hpp"
#include "Kros/Aux/X11/Protocol/Reply.hpp"
#include "Kros/Aux/X11/Protocol/Glx/Request.hpp"

namespace Kros::Aux::X11::Protocol::Glx
{
	enum class ServerStringId :
		uint32_t
	{
	};

	class QueryServerString final :
		public Glx::Request
	{
		public:
			class Reply;

			QueryServerString(Client &client, const LowProtocol::RawRequest &request);

			Screen *GetScreen() const;
			ServerStringId GetStringId() const;
		protected:
			virtual LowProtocol::Blob<LowProtocol::ArbitrarySize> SerializeGlx(const Client &client) const override;
		private:
			Screen *mScreen;
			ServerStringId mStringId;
	};

	class QueryServerString::Reply final :
		public Protocol::Reply
	{
		public:
			Reply(Client &client, const LowProtocol::RawReply &reply);
			virtual ~Reply() = default;

			const std::string &GetString() const;
		private:
			uint8_t mPad0;
			std::array<uint8_t, 4> mPad1;
			std::array<uint8_t, 16> mPad2;

			// TODO: Determine encoding.
			std::string mString;

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
	};

	inline Screen *QueryServerString::GetScreen() const
	{
		return mScreen;
	}

	inline ServerStringId QueryServerString::GetStringId() const
	{
		return mStringId;
	}

	inline const std::string &QueryServerString::Reply::GetString() const
	{
		return mString;
	}
}

#endif

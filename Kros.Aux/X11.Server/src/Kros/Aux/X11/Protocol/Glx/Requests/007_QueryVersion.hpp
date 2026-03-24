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

#ifndef Kros_Aux_X11_Protocol_Glx_Requests_007_QueryVersion_hpp
#define Kros_Aux_X11_Protocol_Glx_Requests_007_QueryVersion_hpp

#include "Kros/Aux/X11/Version.hpp"
#include "Kros/Aux/X11/Protocol/Reply.hpp"
#include "Kros/Aux/X11/Protocol/Glx/Request.hpp"

namespace Kros::Aux::X11::Protocol::Glx
{
	class QueryVersion final :
		public Glx::Request
	{
		public:
			class Reply;

			QueryVersion(const Client &client, const LowProtocol::RawRequest &request);

			Version2i GetVersion() const;
		protected:
			virtual LowProtocol::Blob<LowProtocol::ArbitrarySize> SerializeGlx(const Client &client) const override;
		private:
			Version2i mVersion;
	};

	class QueryVersion::Reply final :
		public Protocol::Reply
	{
		public:
			Reply(const Client &client, const LowProtocol::RawReply &reply);
			virtual ~Reply() = default;

			Version2i GetVersion() const;
		private:
			uint8_t mPad0;
			Version2i mVersion;
			std::array<uint8_t, 16> mPad1;

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
	};

	inline Version2i QueryVersion::GetVersion() const
	{
		return mVersion;
	}

	inline Version2i QueryVersion::Reply::GetVersion() const
	{
		return mVersion;
	}
}

#endif

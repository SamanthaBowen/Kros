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

#ifndef Kros_Aux_X11_Protocol_Xkb_Requests_000_UseExtension_hpp
#define Kros_Aux_X11_Protocol_Xkb_Requests_000_UseExtension_hpp

#include "Kros/Aux/X11/Version.hpp"
#include "Kros/Aux/X11/Protocol/Reply.hpp"
#include "Kros/Aux/X11/Protocol/Xkb/Request.hpp"

namespace Kros::Aux::X11::Protocol::Xkb
{
	class UseExtension final :
		public Xkb::Request
	{
		public:
			class Reply;

			UseExtension(const Client &client, const LowProtocol::RawRequest &request);
		protected:
			virtual LowProtocol::Blob<LowProtocol::ArbitrarySize> SerializeXkb(const Client &client) const override;
		private:
			Version2s mWantedExtensionVersion;
	};

	class UseExtension::Reply final :
		public Protocol::Reply
	{
		public:
			Reply(Client &client, const LowProtocol::RawReply &reply);
			virtual ~Reply() = default;
		private:
			bool mSupported;
			Version2s mServerExtensionVersion;

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
	};
}

#endif

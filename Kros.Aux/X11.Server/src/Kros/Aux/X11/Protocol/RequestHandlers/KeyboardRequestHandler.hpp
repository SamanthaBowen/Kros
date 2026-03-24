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

#ifndef Kros_Aux_X11_Protocol_RequestHandlers_KeyboardRequestHandler_hpp
#define Kros_Aux_X11_Protocol_RequestHandlers_KeyboardRequestHandler_hpp

#include "../RequestHandler.hpp"

#include "Kros/Aux/X11/Protocol/Xkb/Requests/000_UseExtension.hpp"
#include "Kros/Aux/X11/Protocol/Xkb/Requests/UnknownRequest.hpp"

namespace Kros::Aux::X11::Protocol
{
	class KeyboardRequestHandler :
		public RequestHandler
	{
		public:
			virtual void Handle(Client &client, const Protocol::Request &request) override;
		private:
			void HandleXkbUseExtension(Client &client, const Protocol::Xkb::UseExtension &request);
			void HandleXkbUnknownRequest(Client &client, const Protocol::Xkb::Request &request);
	};
}

#endif

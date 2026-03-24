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

#ifndef Kros_Aux_X11_Protocol_RequestHandlers_GlxRequestHandler_hpp
#define Kros_Aux_X11_Protocol_RequestHandlers_GlxRequestHandler_hpp

#include "../RequestHandler.hpp"

#include "Kros/Aux/X11/Protocol/Glx/Requests/007_QueryVersion.hpp"
#include "Kros/Aux/X11/Protocol/Glx/Requests/014_GetVisualConfigs.hpp"
#include "Kros/Aux/X11/Protocol/Glx/Requests/019_QueryServerString.hpp"
#include "Kros/Aux/X11/Protocol/Glx/Requests/021_GetFBConfigs.hpp"
#include "Kros/Aux/X11/Protocol/Glx/Requests/035_SetClientInfo2ARB.hpp"
#include "Kros/Aux/X11/Protocol/Glx/Requests/UnknownRequest.hpp"

namespace Kros::Aux::X11::Protocol
{
	class GlxRequestHandler :
		public RequestHandler
	{
		public:
			virtual void Handle(Client &client, const Protocol::Request &request) override;
		private:
			void HandleQueryVersion(Client &client, const Protocol::Glx::QueryVersion &request);
			void HandleGetVisualConfigs(Client &client, const Protocol::Glx::GetVisualConfigs &request);
			void HandleQueryServerString(Client &client, const Protocol::Glx::QueryServerString &request);
			void HandleGetFBConfigs(Client &client, const Protocol::Glx::GetFBConfigs &request);
			void HandleSetClientInfo2ARB(Client &client, const Protocol::Glx::SetClientInfo2ARB &request);
			void HandleUnknownRequest(Client &client, const Protocol::Glx::Request &request);
	};
}

#endif

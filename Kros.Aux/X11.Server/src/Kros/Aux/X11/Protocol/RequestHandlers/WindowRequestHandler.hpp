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

#ifndef Kros_Aux_X11_Protocol_RequestHandlers_WindowRequestHandler_hpp
#define Kros_Aux_X11_Protocol_RequestHandlers_WindowRequestHandler_hpp

#include "../RequestHandler.hpp"

#include "../Requests/01_CreateWindow.hpp"
#include "../Requests/08_MapWindow.hpp"
#include "../Requests/12_ConfigureWindow.hpp"
#include "../Requests/18_ChangeProperty.hpp"
#include "../Requests/20_GetProperty.hpp"

namespace Kros::Aux::X11::Protocol
{
	class WindowRequestHandler :
		public RequestHandler
	{
		public:
			virtual void Handle(Client &client, const Protocol::Request &request) override;
		private:
			void HandleCreateWindow(Client &client, const Protocol::CreateWindow &request);
			void HandleMapWindow(Client &client, const Protocol::MapWindow &request);
			void HandleConfigureWindow(Client &client, const Protocol::ConfigureWindow &request);
			void HandleChangeProperty(Client &client, const Protocol::ChangeProperty &request);
			void HandleGetProperty(Client &client, const Protocol::GetProperty &request);
	};
}

#endif

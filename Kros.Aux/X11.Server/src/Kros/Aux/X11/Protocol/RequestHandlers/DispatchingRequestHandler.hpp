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

#ifndef Kros_Aux_X11_Protocol_RequestHandlers_DispatchingRequestHandler_hpp
#define Kros_Aux_X11_Protocol_RequestHandlers_DispatchingRequestHandler_hpp

#include <list>
#include <memory>
#include <unordered_map>
#include "../RequestHandler.hpp"

namespace Kros::Aux::X11
{
	class Extension;
	class Server;

	namespace Protocol
	{
		class DispatchingRequestHandler :
			public RequestHandler
		{
			public:
				DispatchingRequestHandler(Server &server);

				virtual void Handle(Client &client, const Protocol::Request &request) override;
				void AddHandler(MajorOpcode majorOpcode, std::shared_ptr<RequestHandler> subhandler);
				void AddHandler(Extension *extension, std::shared_ptr<RequestHandler> subhandler);
			private:
				std::unordered_map<MajorOpcode, std::shared_ptr<RequestHandler>> mSubhandlers;
				std::list<std::pair<Extension*, std::shared_ptr<RequestHandler>>> mUnregisteredExtensionSubhandlers;

				void UpdateUnregisteredExtensions();
		};
	}
}

#endif

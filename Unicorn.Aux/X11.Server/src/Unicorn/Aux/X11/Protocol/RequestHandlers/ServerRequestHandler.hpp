#ifndef Unicorn_Aux_X11_Protocol_RequestHandlers_ServerRequestHandler_hpp
#define Unicorn_Aux_X11_Protocol_RequestHandlers_ServerRequestHandler_hpp

#include "../RequestHandler.hpp"

#include "../Requests/43_GetInputFocus.hpp"

namespace Unicorn::Aux::X11::Protocol
{
	class ServerRequestHandler :
		public RequestHandler
	{
		public:
			virtual void Handle(Client &client, const Protocol::Request &request) override;
		private:
			void HandleGetInputFocus(Client &client, const Protocol::GetInputFocus &request);
	};
}

#endif

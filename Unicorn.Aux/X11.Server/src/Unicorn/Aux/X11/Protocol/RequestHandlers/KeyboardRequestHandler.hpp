#ifndef Unicorn_Aux_X11_Protocol_RequestHandlers_KeyboardRequestHandler_hpp
#define Unicorn_Aux_X11_Protocol_RequestHandlers_KeyboardRequestHandler_hpp

#include "../RequestHandler.hpp"

#include "../Xkb/Requests/Request.hpp"

namespace Unicorn::Aux::X11::Protocol
{
	class KeyboardRequestHandler :
		public RequestHandler
	{
		public:
			virtual void Handle(Client &client, const Protocol::Request &request) override;
		private:
			void HandleXkbRequest(Client &client, const Protocol::Xkb::Request &request);
	};
}

#endif

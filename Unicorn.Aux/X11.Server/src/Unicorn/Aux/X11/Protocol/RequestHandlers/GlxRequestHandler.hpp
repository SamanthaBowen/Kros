#ifndef Unicorn_Aux_X11_Protocol_RequestHandlers_GlxRequestHandler_hpp
#define Unicorn_Aux_X11_Protocol_RequestHandlers_GlxRequestHandler_hpp

#include "../RequestHandler.hpp"

#include "../Glx/Request.hpp"

namespace Unicorn::Aux::X11::Protocol
{
	class GlxRequestHandler :
		public RequestHandler
	{
		public:
			virtual void Handle(Client &client, const Protocol::Request &request) override;
		private:
			void HandleGlxRequest(Client &client, const Protocol::Glx::Request &request);
	};
}

#endif

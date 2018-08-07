#ifndef Unicorn_Aux_X11_Protocol_RequestHandlers_ColormapRequestHandler_hpp
#define Unicorn_Aux_X11_Protocol_RequestHandlers_ColormapRequestHandler_hpp

#include "../RequestHandler.hpp"

#include "../Requests/78_CreateColormap.hpp"

namespace Unicorn::Aux::X11::Protocol
{
	class ColormapRequestHandler :
		public RequestHandler
	{
		public:
			virtual void Handle(Client &client, const Protocol::Request &request) override;
		private:
			void HandleCreateColormap(Client &client, const Protocol::CreateColormap &request);
	};
}

#endif

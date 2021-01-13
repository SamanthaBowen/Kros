#ifndef Kros_Aux_X11_Protocol_RequestHandlers_GcRequestHandler_hpp
#define Kros_Aux_X11_Protocol_RequestHandlers_GcRequestHandler_hpp

#include "../RequestHandler.hpp"

#include "../Requests/55_CreateGc.hpp"

namespace Kros::Aux::X11::Protocol
{
	class GcRequestHandler :
		public RequestHandler
	{
		public:
			virtual void Handle(Client &client, const Protocol::Request &request) override;
		private:
			void HandleCreateGc(Client &client, const Protocol::CreateGc &request);
	};
}

#endif

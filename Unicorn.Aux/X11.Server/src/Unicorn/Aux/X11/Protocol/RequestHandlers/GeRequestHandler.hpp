#ifndef Unicorn_Aux_X11_Protocol_RequestHandlers_GeRequestHandler_hpp
#define Unicorn_Aux_X11_Protocol_RequestHandlers_GeRequestHandler_hpp

#include "../RequestHandler.hpp"

#include "../Requests/GenericEvents/GeQueryVersion.hpp"

namespace Unicorn::Aux::X11::Protocol
{
	class GeRequestHandler :
		public RequestHandler
	{
		public:
			virtual void Handle(Client &client, const Protocol::Request &request) override;
		private:
			void HandleGeQueryVersion(Client &client, const Protocol::GeQueryVersion &request);
	};
}

#endif

#ifndef Kros_Aux_X11_Protocol_RequestHandlers_BigRequestsRequestHandler_hpp
#define Kros_Aux_X11_Protocol_RequestHandlers_BigRequestsRequestHandler_hpp

#include "../RequestHandler.hpp"

#include "../Requests/BigRequests/BigReqEnable.hpp"

namespace Kros::Aux::X11::Protocol
{
	class BigRequestsRequestHandler :
		public RequestHandler
	{
		public:
			virtual void Handle(Client &client, const Protocol::Request &request) override;
		private:
			void HandleBigReqEnable(Client &client, const Protocol::BigReqEnable &request);
	};
}

#endif

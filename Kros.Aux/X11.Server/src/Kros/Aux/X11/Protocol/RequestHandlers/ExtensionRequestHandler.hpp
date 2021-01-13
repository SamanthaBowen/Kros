#ifndef Kros_Aux_X11_Protocol_RequestHandlers_ExtensionRequestHandler_hpp
#define Kros_Aux_X11_Protocol_RequestHandlers_ExtensionRequestHandler_hpp

#include "../RequestHandler.hpp"

#include "../Requests/98_QueryExtension.hpp"

namespace Kros::Aux::X11::Protocol
{
	class ExtensionRequestHandler :
		public RequestHandler
	{
		public:
			virtual void Handle(Client &client, const Protocol::Request &request) override;
		private:
			void HandleQueryExtension(Client &client, const Protocol::QueryExtension &request);

			//Protocol::Response GenerateQueryExtensionResponse(Client &client, const Protocol::Request &request);
	};
}

#endif

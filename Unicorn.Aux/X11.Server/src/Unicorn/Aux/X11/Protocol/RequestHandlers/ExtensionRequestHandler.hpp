#ifndef Unicorn_Aux_X11_Protocol_RequestHandlers_ExtensionRequestHandler_hpp
#define Unicorn_Aux_X11_Protocol_RequestHandlers_ExtensionRequestHandler_hpp

#include "../RequestHandler.hpp"

#include "../Requests/98_QueryExtension.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Protocol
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
}
}
}

#endif

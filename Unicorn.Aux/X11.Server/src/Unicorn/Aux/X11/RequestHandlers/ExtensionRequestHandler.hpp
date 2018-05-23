#ifndef Unicorn_Aux_X11_RequestHandlers_ExtensionRequestHandler_hpp
#define Unicorn_Aux_X11_RequestHandlers_ExtensionRequestHandler_hpp

#include "../RequestHandler.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class ExtensionRequestHandler :
		public RequestHandler
	{
		public:
			virtual void Handle(Client &client, const Protocol::Request &request) override;
		private:
			void HandleQueryExtension(Client &client, const Protocol::Request &request);

			//Protocol::Response GenerateQueryExtensionResponse(Client &client, const Protocol::Request &request);
	};
}
}
}

#endif

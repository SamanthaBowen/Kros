#ifndef Unicorn_Aux_X11_RequestHandlers_QueryExtensionHandler_hpp
#define Unicorn_Aux_X11_RequestHandlers_QueryExtensionHandler_hpp

#include "../RequestHandler.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class QueryExtensionHandler :
		public RequestHandler
	{
		public:
			virtual void Handle(Client &client, const Request &request) override;
	};
}
}
}

#endif

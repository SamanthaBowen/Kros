#ifndef Unicorn_Aux_X11_RequestHandlers_GetPropertyHandler_hpp
#define Unicorn_Aux_X11_RequestHandlers_GetPropertyHandler_hpp

#include "../RequestHandler.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	// TODO: Rename to PropertyRequestHandler
	class GetPropertyHandler :
		public RequestHandler
	{
		public:
			virtual void Handle(Client &client, const Protocol::Request &request) override;
	};
}
}
}

#endif

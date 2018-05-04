#ifndef Unicorn_Aux_X11_RequestHandler_hpp
#define Unicorn_Aux_X11_RequestHandler_hpp

#include <memory>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Protocol/Request.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class Client;

	class RequestHandler
	{
		public:
			virtual ~RequestHandler() = default;

			virtual void Handle(Client &client, const Protocol::Request &request) = 0;
	};
}
}
}

#endif

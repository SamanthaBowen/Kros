#ifndef Unicorn_Aux_X11_RequestHandler_hpp
#define Unicorn_Aux_X11_RequestHandler_hpp

#include <memory>
#include <Unicorn/Utils/Text/utf.hpp>

#include "MajorOpcode.hpp"
#include "Protocol/Message.hpp"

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
			void Handle(Client &client, MajorOpcode majorOpcode, Protocol::Message message);
	};
}
}
}

#endif

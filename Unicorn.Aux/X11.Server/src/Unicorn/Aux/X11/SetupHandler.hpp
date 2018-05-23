#ifndef Unicorn_Aux_X11_SetupHandler_hpp
#define Unicorn_Aux_X11_SetupHandler_hpp

#include <memory>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Version.hpp"
#include "Protocol/Channel.hpp"
#include "Protocol/SetupRequest.hpp"
#include "Protocol/SetupResponse.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class Client;

	namespace Protocol
	{
		class Channel;
	}

	class SetupHandler
	{
		public:
			std::unique_ptr<Protocol::SetupResponse> Handle(Client &client, const Protocol::SetupRequest &request);
	};
}
}
}

#endif

#ifndef Kros_Aux_X11_SetupHandler_hpp
#define Kros_Aux_X11_SetupHandler_hpp

#include <memory>
#include <Kros/Utils/Text/utf.hpp>

#include "Version.hpp"
#include "Protocol/SetupRequest.hpp"
#include "Protocol/SetupResponse.hpp"

namespace Kros
{
namespace Aux
{
namespace X11
{
	class Client;

	class SetupHandler
	{
		public:
			std::unique_ptr<Protocol::SetupResponse> Handle(Client &client, const Protocol::SetupRequest &request);
	};
}
}
}

#endif

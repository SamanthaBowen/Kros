#include "SetupHandler.hpp"

#include "Client.hpp"

using namespace std;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::Protocol;

namespace
{
	struct Header
	{
		SetupResult Result;
		uint8_t ReasonLength;
		Version2s Version;
		uint16_t AdditionalWordCount;
	};
}

unique_ptr<SetupResponse> SetupHandler::Handle(Client &client, const SetupRequest &request)
{
	return client.GetTrueServer().Setup(request);
}

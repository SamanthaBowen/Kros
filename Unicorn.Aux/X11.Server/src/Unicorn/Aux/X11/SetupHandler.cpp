#include "SetupHandler.hpp"

#include "Client.hpp"
#include "Protocol/BlobReader.hpp"
#include "Protocol/BlobWriter.hpp"

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

namespace
{
	struct Header
	{
		SetupResult Result;
		uint8_t ReasonLength;
		Version Version;
		uint16_t AdditionalWordCount;
	};
}

unique_ptr<SetupResponse> SetupHandler::Handle(Client &client, const SetupRequest &request)
{
	return client.GetTrueServer().Setup(request);
}

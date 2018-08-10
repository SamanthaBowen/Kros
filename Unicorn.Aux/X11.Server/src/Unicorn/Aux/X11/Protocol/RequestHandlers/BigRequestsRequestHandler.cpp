#include "BigRequestsRequestHandler.hpp"

#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Aux/X11/latin1.hpp"
#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Server.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

void BigRequestsRequestHandler::Handle(Client &client, const Request &request)
{
	Extension *bigRequests = client.GetServer().GetExtensionManager().BigRequests;

	if (bigRequests->GetOwns(request.GetMajorOpcode()))
		HandleBigReqEnable(client, static_cast<const BigReqEnable&>(request));
	else
		throw logic_error("Internal Unicorn Error: Handler screwed up.");
}

void BigRequestsRequestHandler::HandleBigReqEnable(Client &client, const BigReqEnable &request)
{
	//cout << "BigReqEnable()" << endl;

	// TODO: Handle, don't forward.
	auto responseF = client.GetTrueServer().SendExpectingReply(request);
	unique_ptr<Response> response;

	response = responseF.get();

	client.SendResponse(*response);
}

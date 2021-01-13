#include "BigRequestsRequestHandler.hpp"

#include <Kros/Utils/Text/utf.hpp>

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::Protocol;

void BigRequestsRequestHandler::Handle(Client &client, const Request &request)
{
	Extension *bigRequests = client.GetServer().GetExtensionManager().BigRequests;

	if (bigRequests->GetOwns(request.GetMajorOpcode()))
		HandleBigReqEnable(client, static_cast<const BigReqEnable&>(request));
	else
		throw logic_error("Internal Kros Error: Handler screwed up.");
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

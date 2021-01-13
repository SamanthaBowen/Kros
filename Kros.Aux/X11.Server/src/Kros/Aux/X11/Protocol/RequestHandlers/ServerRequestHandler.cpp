#include "ServerRequestHandler.hpp"

#include <Kros/Utils/Text/utf.hpp>

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::Protocol;

void ServerRequestHandler::Handle(Client &client, const Request &request)
{
	switch (request.GetMajorOpcode())
	{
		case MajorOpcode::GetInputFocus:
			HandleGetInputFocus(client, static_cast<const GetInputFocus&>(request));
			break;
		default:
			throw logic_error("Internal Kros Error: Handler screwed up.");
			break;
	}
}

void ServerRequestHandler::HandleGetInputFocus(Client &client, const GetInputFocus &request)
{
	//cout << "GetInputFocus() -> ";

	// TODO: Handle, don't forward.
	auto responseF = client.GetTrueServer().SendExpectingReply(request);
	unique_ptr<Response> response = responseF.get();

	//client.GetTrueServer().SendWithoutExpectingReply(request);

	if (const GetInputFocus::Reply *reply = dynamic_cast<const GetInputFocus::Reply *>(response.get()))
	{
		client.GetServer().SetInputFocus(reply->GetInputFocus());
		client.GetServer().SetInputFocusFallback(reply->GetFallback());

		// TODO: to_string(InputFoucsFallback)
		//if (reply->GetInputFocus().has_regular_value())
		//	cout << "Window";
		//else
		//	cout << "alt(" << int(reply->GetInputFocus().alt_value()) << ")";

		//cout << "/" << int(reply->GetFallback());
	}
	//else
		//cout << "Error?";

	//cout << endl;

	client.SendResponse(*response);
}

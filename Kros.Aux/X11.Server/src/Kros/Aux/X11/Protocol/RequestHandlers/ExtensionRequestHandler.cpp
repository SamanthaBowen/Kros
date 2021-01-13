#include "ExtensionRequestHandler.hpp"

#include <Kros/Utils/Text/utf.hpp>

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/Extension.hpp"
#include "Kros/Aux/X11/Protocol/Request.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::Protocol;

void ExtensionRequestHandler::Handle(Client &client, const Request &request)
{
	switch (request.GetMajorOpcode())
	{
		case MajorOpcode::QueryExtension:
			HandleQueryExtension(client, static_cast<const QueryExtension&>(request));
			break;
		default:
			throw logic_error("Internal Kros Error: Handler screwed up.");
			break;
	}
}

void ExtensionRequestHandler::HandleQueryExtension(Client &client, const QueryExtension &request)
{
	cout <<
		"QueryExtension" <<
		"(\"" << utf8(request.GetName()) << "\") -> ";

	Extension *extension;

	if (client.GetServer().TryGetExtension(request.GetName(), extension))
	{
		// TODO: Handle, don't forward.
		auto response = client.GetTrueServer().SendExpectingReply(request).get();

		if (extension->GetIsRegistered())
			cout << "extension\"" << utf8(extension->GetName()) << "\"";
		else
		{
			if (auto reply = dynamic_cast<QueryExtension::Reply*>(response.get()))
			{
				if (reply->GetIsPresent())
				{
					extension->Register
					(
						reply->GetMajorOpcode(),
						reply->GetEventCodesBase(),
						reply->GetErrorCodesBase()
					);

					cout << "REGISTERED extension\"" << utf8(extension->GetName()) << "\"";

					cout
						<< "("
						<< "MajrOp: " << int(reply->GetMajorOpcode()) << ", "
						<< "Events: " << int(reply->GetEventCodesBase()) << ", "
						<< "Errors: " << int(reply->GetErrorCodesBase())
						<< ")";
				}
				else
					cout << "Not Present" << endl;
			}
			else
				cout << "ERROR";
		}

		client.SendResponse(*response);
	}
	else
	{
		cout << "UNLISTED";

		client.SendResponse(*(client.GetTrueServer().SendExpectingReply(request).get()));
	}

	cout << endl;
}

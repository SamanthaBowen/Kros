#include "DispatchingRequestHandler.hpp"

#include <Unicorn/Utils/Math/Functions.hpp>

#include "Unicorn/Aux/X11/Client.hpp"

#include "AtomRequestHandler.hpp"
#include "GetPropertyHandler.hpp"
#include "ExtensionRequestHandler.hpp"

using namespace std;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

DispatchingRequestHandler::DispatchingRequestHandler()
{
	// TODO: Add Handlers.
	//AddHandler(MajorOpcode::InternAtom, make_unique<AtomRequestHandler>());
	//AddHandler(MajorOpcode::GetAtomName, make_unique<AtomRequestHandler>());
	//AddHandler(MajorOpcode::GetProperty, make_unique<GetPropertyHandler>());
	//AddHandler(MajorOpcode::QueryExtension, make_unique<ExtensionRequestHandler>());
}

void DispatchingRequestHandler::Handle(Client &client, const Request &request)
{
	auto majorOpcode = request.GetMajorOpcode();

	if (mSubhandlers.count(majorOpcode))
		mSubhandlers.at(majorOpcode)->Handle(client, request);
	else
	{
		cout << "Unsupported Major Opcode: " << to_string(majorOpcode) << endl;

		client.GetTrueServer().SendWithoutExpectingResponse(request);
	}
}

void DispatchingRequestHandler::AddHandler(MajorOpcode majorOpcode, unique_ptr<RequestHandler> subhandler)
{
	mSubhandlers.emplace(majorOpcode, move(subhandler));
}

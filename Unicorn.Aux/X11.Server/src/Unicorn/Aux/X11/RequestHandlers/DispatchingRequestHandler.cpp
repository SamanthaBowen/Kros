#include "DispatchingRequestHandler.hpp"

#include <Unicorn/Utils/Math.hpp>

#include "../Client.hpp"
#include "../Protocol/BlobWriter.hpp"

#include "AtomRequestHandler.hpp"
#include "GetPropertyHandler.hpp"
#include "QueryExtensionHandler.hpp"

using namespace std;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

DispatchingRequestHandler::DispatchingRequestHandler()
{
	AddHandler(MajorOpcode::InternAtom, make_unique<AtomRequestHandler>());
	AddHandler(MajorOpcode::GetAtomName, make_unique<AtomRequestHandler>());
	AddHandler(MajorOpcode::GetProperty, make_unique<GetPropertyHandler>());
	AddHandler(MajorOpcode::QueryExtension, make_unique<QueryExtensionHandler>());
}

void DispatchingRequestHandler::Handle(Client &client, const Request &request)
{
	auto majorOpcode = request.MajorOpcode;

	if (mSubhandlers.count(majorOpcode))
		mSubhandlers.at(majorOpcode)->Handle(client, request);
	else
		cout << "Unsupported Major Opcode: " << to_string(majorOpcode) << endl;

	auto &serverChannel = client.GetServerChannel();
	BlobWriter writer(serverChannel.GetEndian());

	writer.Write(uint8_t(request.MajorOpcode));
	writer.Write(request.Data);
	writer.Write(uint16_t(divide_round_away(4 + request.Additional.size(), 4)));
	writer.Write(request.Additional);

	serverChannel.Send(writer.Build());
}

void DispatchingRequestHandler::AddHandler(MajorOpcode majorOpcode, unique_ptr<RequestHandler> subhandler)
{
	mSubhandlers.emplace(majorOpcode, move(subhandler));
}

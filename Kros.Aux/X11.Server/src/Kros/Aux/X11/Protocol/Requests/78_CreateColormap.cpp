#include "78_CreateColormap.hpp"

#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Server.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;

CreateColormap::CreateColormap(Client &client, const RawRequest &request) :
	Request(client, request)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(request.Data0, endian);
	reader0.Read((uint8_t&)(mAllocationMode));

	uint32_t windowId;
	uint32_t visualId;

	BlobReader reader1(request.Data1, endian);
	reader1.Read(mId);
	reader1.Read(windowId);
	reader1.Read(visualId);

	mWindow = client.GetServer().GetWindow(windowId);
	mVisual = client.GetServer().GetVisual(visualId);
}

unique_ptr<RawRequest> CreateColormap::Serialize(const Client &client) const
{
	auto rawRequest = Request::Serialize(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(uint8_t(mAllocationMode));

	BlobWriter writer1(endian);
	writer1.Write(mId);
	writer1.Write(mWindow ? mWindow->GetId() : 0);
	writer1.Write(mVisual ? mVisual->GetId() : 0);

	rawRequest->Data0 = writer0.Build();
	rawRequest->Data1 = writer1.Build();

	return rawRequest;
}

#include "55_CreateGc.hpp"

#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Server.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;

CreateGc::CreateGc(Client &client, const RawRequest &request) :
	Request(client, request)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(request.Data0, endian);
	reader0.ReadPad(1);

	uint32_t drawableId;

	BlobReader reader1(request.Data1, endian);
	reader1.Read(mId);
	reader1.Read(drawableId);
	GraphicsContextOptions::Read(client.GetServer(), reader1, mOptions);

	mDrawable = client.GetServer().GetDrawable(drawableId);
}

unique_ptr<RawRequest> CreateGc::Serialize(const Client &client) const
{
	auto rawRequest = Request::Serialize(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.WritePad(1);

	BlobWriter writer1(endian);
	writer1.Write(mId);
	writer1.Write(mDrawable->GetId());
	mOptions.Write(writer1);

	rawRequest->Data0 = writer0.Build();
	rawRequest->Data1 = writer1.Build();

	return rawRequest;
}

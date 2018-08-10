#include "019_QueryServerString.hpp"

#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Server.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;
using namespace Unicorn::Aux::X11::Protocol::Glx;

QueryServerString::QueryServerString(Client &client, const RawRequest &request) :
	Glx::Request(client, request)
{
	uint32_t screenId;

	BlobReader reader(request.Data1, client.GetEndian());

	reader.Read(screenId);
	reader.Read((uint32_t&)(mStringId));

	mScreen = client.GetServer().GetScreen(screenId);
}

Blob<ArbitrarySize> QueryServerString::SerializeGlx(const Client &client) const
{
	BlobWriter writer(client.GetEndian());

	writer.Write(mScreen->GetId());
	writer.Write(uint32_t(mStringId));

	return writer.Build();
}

QueryServerString::Reply::Reply(Client &client, const RawReply &reply) :
	Protocol::Reply(client, reply)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(reply.Data0, endian);
	reader0.Read(mPad0);

	uint32_t stringLength;

	BlobReader reader1(reply.Data1, endian);
	reader1.Read(mPad1);
	reader1.Read(stringLength);
	reader1.Read(mPad2);

	mString.resize(stringLength);
	reader1.Read(mString.data(), mString.size());
}

unique_ptr<RawReply> QueryServerString::Reply::SerializeReply(const Client &client) const
{
	auto rawReply = Protocol::Reply::SerializeReply(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(mPad0);

	BlobWriter writer1(endian);
	writer1.Write(mPad1);
	writer1.Write(uint32_t(mString.size()));
	writer1.Write(mPad2);

	writer1.Write(mString.data(), mString.size());
	writer1.Align(4);

	rawReply->Data0 = writer0.Build();
	rawReply->Data1 = writer1.Build();

	return rawReply;
}

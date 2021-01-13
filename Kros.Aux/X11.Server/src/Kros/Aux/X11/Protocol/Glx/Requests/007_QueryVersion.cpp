#include "007_QueryVersion.hpp"

#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Server.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;
using namespace Unicorn::Aux::X11::Protocol::Glx;

QueryVersion::QueryVersion(const Client &client, const RawRequest &request) :
	Glx::Request(client, request)
{
	BlobReader reader(request.Data1, client.GetEndian());

	reader.Read(mVersion);
}

Blob<ArbitrarySize> QueryVersion::SerializeGlx(const Client &client) const
{
	BlobWriter writer(client.GetEndian());

	writer.Write(mVersion);

	return writer.Build();
}

QueryVersion::Reply::Reply(const Client &client, const RawReply &reply) :
	Protocol::Reply(client, reply)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(reply.Data0, endian);
	reader0.Read(mPad0);

	BlobReader reader1(reply.Data1, endian);
	reader1.Read(mVersion);
	reader1.Read(mPad1);
}

unique_ptr<RawReply> QueryVersion::Reply::SerializeReply(const Client &client) const
{
	auto rawReply = Protocol::Reply::SerializeReply(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(mPad0);

	BlobWriter writer1(endian);
	writer1.Write(mVersion);
	writer1.Write(mPad1);

	rawReply->Data0 = writer0.Build();
	rawReply->Data1 = writer1.Build();

	return rawReply;
}

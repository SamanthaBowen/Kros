#include "000_UseExtension.hpp"

#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Server.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;
using namespace Unicorn::Aux::X11::Protocol::Xkb;

UseExtension::UseExtension(const Client &client, const RawRequest &request) :
	Xkb::Request(client, request)
{
	BlobReader reader(request.Data1, client.GetEndian());

	reader.Read(mWantedExtensionVersion);
}

Blob<ArbitrarySize> UseExtension::SerializeXkb(const Client &client) const
{
	BlobWriter writer(client.GetEndian());

	writer.Write(mWantedExtensionVersion);
	return writer.Build();
}

UseExtension::Reply::Reply(Client &client, const RawReply &reply) :
	Protocol::Reply(client, reply)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(reply.Data0, endian);
	reader0.Read(mSupported);

	BlobReader reader1(reply.Data1, endian);
	reader1.Read(mServerExtensionVersion);
}

unique_ptr<RawReply> UseExtension::Reply::SerializeReply(const Client &client) const
{
	auto rawReply = Protocol::Reply::SerializeReply(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(mSupported);

	BlobWriter writer1(endian);
	writer1.Write(mServerExtensionVersion);

	rawReply->Data0 = writer0.Build();
	rawReply->Data1 = writer1.Build();

	return rawReply;
}

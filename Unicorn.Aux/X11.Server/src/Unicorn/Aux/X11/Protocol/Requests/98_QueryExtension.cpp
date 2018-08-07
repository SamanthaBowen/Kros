#include "98_QueryExtension.hpp"

#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Server.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;

using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;

QueryExtension::QueryExtension(const Client &client, const RawRequest &request) :
	Request(client, request)
{
	const auto endian = client.GetEndian();

	uint16_t nameSize;

	BlobReader reader0(request.Data0, endian);
	reader0.Read(mPad0);

	BlobReader reader1(request.Data1, endian);
	reader1.Read(nameSize);
	reader1.Read(mPad1);

	mName.resize(nameSize);
	reader1.Read(mName.data(), mName.size());
}

unique_ptr<RawRequest> QueryExtension::Serialize(const Client &client) const
{
	auto rawRequest = Request::Serialize(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(mPad0);

	BlobWriter writer1(endian);
	writer1.Write(int16_t(mName.length()));
	writer1.Write(mPad1);
	writer1.Write(mName.data(), mName.length());
	writer1.Align(4);

	rawRequest->Data0 = writer0.Build();
	rawRequest->Data1 = writer1.Build();

	return rawRequest;
}

QueryExtension::Reply::Reply(Client &client, const RawReply &reply) :
	Protocol::Reply(client, reply)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(reply.Data0, endian);
	reader0.Read(mPad0);

	BlobReader reader1(reply.Data1, endian);
	reader1.Read(mIsPresent);
	reader1.Read(mMajorOpcode);
	reader1.Read(mEventCodesBase);
	reader1.Read(mErrorCodesBase);
	reader1.Read(mPad1);
}

unique_ptr<RawReply> QueryExtension::Reply::SerializeReply(const Client &client) const
{
	auto rawReply = Protocol::Reply::SerializeReply(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(mPad0);

	BlobWriter writer1(endian);
	writer1.Write(mIsPresent);
	writer1.Write(mMajorOpcode);
	writer1.Write(mEventCodesBase);
	writer1.Write(mErrorCodesBase);
	writer1.Write(mPad1);

	rawReply->Data0 = writer0.Build();
	rawReply->Data1 = writer1.Build();

	return rawReply;
}

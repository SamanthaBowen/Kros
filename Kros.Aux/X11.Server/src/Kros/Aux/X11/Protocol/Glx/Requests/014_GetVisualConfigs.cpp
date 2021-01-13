#include "014_GetVisualConfigs.hpp"

#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Server.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;
using namespace Unicorn::Aux::X11::Protocol::Glx;

GetVisualConfigs::GetVisualConfigs(Client &client, const RawRequest &request) :
	Glx::Request(client, request)
{
	BlobReader reader(request.Data1, client.GetEndian());

	uint32_t screenId;

	reader.Read(screenId);

	mScreen = client.GetServer().GetScreen(screenId);
}

Blob<ArbitrarySize> GetVisualConfigs::SerializeGlx(const Client &client) const
{
	BlobWriter writer(client.GetEndian());

	writer.Write(mScreen->GetId());

	return writer.Build();
}

GetVisualConfigs::Reply::Reply(Client &client, const RawReply &reply) :
	Protocol::Reply(client, reply)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(reply.Data0, endian);
	reader0.Read(mPad0);

	uint32_t visualsCount;

	BlobReader reader1(reply.Data1, endian);
	reader1.Read(visualsCount);
	reader1.Read(mAttributeCountPerVisual);
	reader1.Read(mPad1);

	mVisualGlxInfoPairs.resize(visualsCount);

	for (auto &pair : mVisualGlxInfoPairs)
	{
		uint32_t visualId;

		reader1.Read(visualId);
		pair.first = client.GetServer().GetVisual(visualId);
		VisualGlxInfo::Read(reader1, mAttributeCountPerVisual - 1, pair.second);
	}
}

unique_ptr<RawReply> GetVisualConfigs::Reply::SerializeReply(const Client &client) const
{
	auto rawReply = Protocol::Reply::SerializeReply(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(mPad0);

	BlobWriter writer1(endian);
	writer1.Write(uint32_t(mVisualGlxInfoPairs.size()));
	writer1.Write(mAttributeCountPerVisual);
	writer1.Write(mPad1);

	for (const auto &pair : mVisualGlxInfoPairs)
	{
		writer1.Write(pair.first->GetId());
		pair.second.Write(writer1, mAttributeCountPerVisual - 1);
	}

	rawReply->Data0 = writer0.Build();
	rawReply->Data1 = writer1.Build();

	return rawReply;
}

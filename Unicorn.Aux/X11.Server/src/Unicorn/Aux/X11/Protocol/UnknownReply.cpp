#include "UnknownReply.hpp"

using namespace std;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;

UnknownReply::UnknownReply(const Client &client, const RawReply &reply) :
	Reply(client, reply),
	mData0(reply.Data0),
	mData1(reply.Data1),
	mDataAdditional(reply.DataAdditional)
{
}

unique_ptr<RawReply> UnknownReply::SerializeReply(const Client &client) const
{
	auto raw = Reply::SerializeReply(client);

	raw->Data0 = mData0;
	raw->Data1 = mData1;
	raw->DataAdditional = mDataAdditional;

	return raw;
}

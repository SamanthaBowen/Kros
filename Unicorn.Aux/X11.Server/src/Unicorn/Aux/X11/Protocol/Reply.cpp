#include "Reply.hpp"

using namespace std;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;

Reply::Reply(const Client &client, const RawReply &reply) :
	Response(client, reply)
{
}

RawResponsePtr Reply::Serialize(const Client &client) const
{
	return SerializeReply(client);
}

unique_ptr<RawReply> Reply::SerializeReply(const Client &client) const
{
	auto raw = make_unique<RawReply>();

	raw->Type = GetType();
	raw->SequenceNumberPart = uint16_t(GetSequenceNumber());

	return raw;
}

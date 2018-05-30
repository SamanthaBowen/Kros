#include "Response.hpp"

#include "Unicorn/Aux/X11/Client.hpp"

using namespace std;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;

Response::Response(const Client &client, const RawError &error) :
	mType(error.Type),
	mSequenceNumber(client.GetFullSequenceNumber(error.SequenceNumberPart))
{
}

Response::Response(const Client &client, const RawReply &reply) :
	mType(reply.Type),
	mSequenceNumber(client.GetFullSequenceNumber(reply.SequenceNumberPart))
{
}

Response::Response(const Client &client, const RawEvent &event, uint64_t sequenceNumber) :
	 mType(event.Type),
	 mSequenceNumber(sequenceNumber)
{
}

#include "Response.hpp"

using namespace std;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;

Response::Response(const Client &client, const RawReply &reply) :
	Type(reply.Type),
	// TODO: SequenceNumberPart(client.GetSequenceNumber(reply.SequenceNumberPart))
{
}

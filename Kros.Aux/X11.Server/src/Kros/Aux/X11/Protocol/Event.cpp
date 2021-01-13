#include "Event.hpp"

#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;

Event::Event(const Client &client, const RawEvent &event, uint64_t sequenceNumber) :
	Response(client, event, sequenceNumber)
{
}

RawResponsePtr Event::Serialize(const Client &client) const
{
	return SerializeEvent(client);
}

unique_ptr<RawEvent> Event::SerializeEvent(const Client &client) const
{
	auto raw = make_unique<RawEvent>();

	raw->Type = GetType();

	BlobWriter writer(client.GetEndian());
	writer.Write(uint16_t(GetSequenceNumber()));

	raw->SequenceNumberPartBlob = writer.Build<2>();

	return raw;
}

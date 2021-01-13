#include "UnknownEvent.hpp"

#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;

using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;

namespace
{
	uint64_t GuessFullSequenceNumber(const Client &client, const RawEvent &event)
	{
		if (event.Type != ResponseType::KeymapNotify)
		{
			uint16_t part;
			BlobReader reader(event.SequenceNumberPartBlob, client.GetEndian());

			reader.Read(part);

			return client.GetFullSequenceNumber(part);
		}
		else
			return client.GuessFullSequenceNumber();
	}
}

UnknownEvent::UnknownEvent(const Client &client, const RawEvent &event) :
	Event(client, event, GuessFullSequenceNumber(client, event)),
	mData0(event.Data0),
	mSequenceNumberPartBlob(event.SequenceNumberPartBlob),
	mData1(event.Data1)
{
}

unique_ptr<RawEvent> UnknownEvent::SerializeEvent(const Client &client) const
{
	auto rawEvent = Event::SerializeEvent(client);

	rawEvent->Data0 = mData0;
	rawEvent->SequenceNumberPartBlob = mSequenceNumberPartBlob;
	rawEvent->Data1 = mData1;

	return rawEvent;
}

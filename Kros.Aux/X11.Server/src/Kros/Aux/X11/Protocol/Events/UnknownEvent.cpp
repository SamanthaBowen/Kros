/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "UnknownEvent.hpp"

#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;

using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;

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

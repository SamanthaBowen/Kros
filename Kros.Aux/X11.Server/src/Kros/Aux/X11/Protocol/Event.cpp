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

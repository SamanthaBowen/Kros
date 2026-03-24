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

#include "Reply.hpp"

using namespace std;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;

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

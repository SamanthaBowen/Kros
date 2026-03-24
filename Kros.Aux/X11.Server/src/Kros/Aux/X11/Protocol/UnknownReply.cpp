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

#include "UnknownReply.hpp"

using namespace std;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;

UnknownReply::UnknownReply(const Client &client, const RawReply &reply) :
	Reply(client, reply),
	mData0(reply.Data0),
	mData1(reply.Data1)
{
}

unique_ptr<RawReply> UnknownReply::SerializeReply(const Client &client) const
{
	auto raw = Reply::SerializeReply(client);

	raw->Data0 = mData0;
	raw->Data1 = mData1;

	return raw;
}

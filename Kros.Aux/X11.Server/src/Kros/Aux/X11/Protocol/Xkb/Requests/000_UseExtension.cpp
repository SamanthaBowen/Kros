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

#include "000_UseExtension.hpp"

#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;
using namespace Kros::Aux::X11::Protocol::Xkb;

UseExtension::UseExtension(const Client &client, const RawRequest &request) :
	Xkb::Request(client, request)
{
	BlobReader reader(request.Data1, client.GetEndian());

	reader.Read(mWantedExtensionVersion);
}

Blob<ArbitrarySize> UseExtension::SerializeXkb(const Client &client) const
{
	BlobWriter writer(client.GetEndian());

	writer.Write(mWantedExtensionVersion);
	return writer.Build();
}

UseExtension::Reply::Reply(Client &client, const RawReply &reply) :
	Protocol::Reply(client, reply)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(reply.Data0, endian);
	reader0.Read(mSupported);

	BlobReader reader1(reply.Data1, endian);
	reader1.Read(mServerExtensionVersion);
}

unique_ptr<RawReply> UseExtension::Reply::SerializeReply(const Client &client) const
{
	auto rawReply = Protocol::Reply::SerializeReply(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(mSupported);

	BlobWriter writer1(endian);
	writer1.Write(mServerExtensionVersion);

	rawReply->Data0 = writer0.Build();
	rawReply->Data1 = writer1.Build();

	return rawReply;
}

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

#include "GeQueryVersion.hpp"

#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;

GeQueryVersion::GeQueryVersion(const Client &client, const RawRequest &request) :
	Request(client, request)
{
	const auto endian = client.GetEndian();

	BlobReader reader1(request.Data1, endian);
	reader1.Read(mClientVersion);
}

unique_ptr<RawRequest> GeQueryVersion::Serialize(const Client &client) const
{
	auto rawRequest = Request::Serialize(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.WritePad(1);

	BlobWriter writer1(endian);
	writer1.Write(mClientVersion);

	rawRequest->Data0 = writer0.Build();
	rawRequest->Data1 = writer1.Build();

	return rawRequest;
}

GeQueryVersion::Reply::Reply(Client &client, const RawReply &reply) :
	Protocol::Reply(client, reply)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(reply.Data0, endian);
	reader0.Read(mPad0);

	BlobReader reader1(reply.Data1, endian);
	reader1.Read(mVersion);
	reader1.Read(mPad1);
}

unique_ptr<RawReply> GeQueryVersion::Reply::SerializeReply(const Client &client) const
{
	auto rawReply = Protocol::Reply::SerializeReply(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(mPad0);

	BlobWriter writer1(endian);
	writer1.Write(mVersion);
	writer1.Write(mPad1);

	rawReply->Data0 = writer0.Build();
	rawReply->Data1 = writer1.Build();

	return rawReply;
}

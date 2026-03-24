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

#include "16_InternAtom.hpp"

#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;

InternAtom::InternAtom(const Client &client, const RawRequest &request) :
	Request(client, request)
{
	const auto endian = client.GetEndian();

	uint16_t nameSize;

	BlobReader reader0(request.Data0, endian);
	reader0.Read(mOnlyIfExists);

	BlobReader reader1(request.Data1, endian);
	reader1.Read(nameSize);
	reader1.Read(mPad);

	mName.resize(nameSize);
	reader1.Read(mName.data(), mName.size());
}

unique_ptr<RawRequest> InternAtom::Serialize(const Client &client) const
{
	auto rawRequest = Request::Serialize(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(mOnlyIfExists);

	BlobWriter writer1(endian);
	writer1.Write(uint16_t(mName.length()));
	writer1.Write(mPad);
	writer1.Write(mName.data(), mName.length());
	writer1.Align(4);

	rawRequest->Data0 = writer0.Build();
	rawRequest->Data1 = writer1.Build();

	return rawRequest;
}

InternAtom::Reply::Reply(Client &client, const RawReply &reply) :
	Protocol::Reply(client, reply)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(reply.Data0, endian);
	reader0.Read(mPad0);

	BlobReader reader1(reply.Data1, endian);
	reader1.Read(mAtomId);
	reader1.Read(mPad1);
}

unique_ptr<RawReply> InternAtom::Reply::SerializeReply(const Client &client) const
{
	auto rawReply = Protocol::Reply::SerializeReply(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(mPad0);

	BlobWriter writer1(endian);
	writer1.Write(mAtomId);
	writer1.Write(mPad1);

	rawReply->Data0 = writer0.Build();
	rawReply->Data1 = writer1.Build();

	return rawReply;
}

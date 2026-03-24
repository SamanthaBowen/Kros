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

#include "43_GetInputFocus.hpp"

#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;

GetInputFocus::GetInputFocus(const Client &client, const RawRequest &request) :
	Request(client, request)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(request.Data0, endian);
	reader0.Read(mPad);

	//BlobReader reader1(request.Data1, endian);
}

unique_ptr<RawRequest> GetInputFocus::Serialize(const Client &client) const
{
	auto rawRequest = Request::Serialize(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(mPad);

	BlobWriter writer1(endian);

	rawRequest->Data0 = writer0.Build();
	rawRequest->Data1 = writer1.Build();

	return rawRequest;
}

GetInputFocus::Reply::Reply(Client &client, const RawReply &reply) :
	Protocol::Reply(client, reply)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(reply.Data0, endian);
	reader0.Read((uint8_t&)(mFallback));

	uint32_t windowId;

	BlobReader reader1(reply.Data1, endian);
	reader1.Read(windowId);

	switch (windowId)
	{
		case uint32_t(InputFocusFallback::None):
		case uint32_t(InputFocusFallback::PointerRoot):
		case uint32_t(InputFocusFallback::Parent):
		case uint32_t(InputFocusFallback::FollowKeyboard):
			mInputFocus = InputFocusFallback(windowId);
			break;
		default:
			mInputFocus = client.GetServer().GetWindow(windowId);
			break;
	}

	reader1.Read(mPad);
}

unique_ptr<RawReply> GetInputFocus::Reply::SerializeReply(const Client &client) const
{
	auto rawReply = Protocol::Reply::SerializeReply(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(uint8_t(mFallback));

	BlobWriter writer1(endian);

	if (mInputFocus.has_regular_value())
		writer1.Write(uint32_t(mInputFocus.regular_value() ? mInputFocus.regular_value()->GetId() : 0));
	else
		writer1.Write(uint32_t(mInputFocus.alt_value()));

	writer1.Write(mPad);

	rawReply->Data0 = writer0.Build();
	rawReply->Data1 = writer1.Build();

	return rawReply;
}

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

#include "18_ChangeProperty.hpp"

#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::detail;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;

ChangeProperty::ChangeProperty(Client &client, const RawRequest &request) :
	Request(client, request)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(request.Data0, endian);
	reader0.Read((uint8_t&)(mMode));

	uint32_t windowId;
	uint32_t propertyId;
	uint32_t typeId;
	uint8_t dataElementBitSize;
	uint32_t dataElementCount;

	BlobReader reader1(request.Data1, endian);
	reader1.Read(windowId);
	reader1.Read(propertyId);
	reader1.Read(typeId);
	reader1.Read(dataElementBitSize);
	reader1.Read(mPad);
	reader1.Read(dataElementCount);

	detail::AnyData data;

	switch (dataElementBitSize)
	{
		case 0:
			data = AnyData(monostate(), dataElementCount);
			break;
		case 8:
		{
			vector<uint8_t> dataV;
			dataV.resize(dataElementCount);
			reader1.Read(dataV.data(), dataV.size());
			data = move(dataV);
		}
			break;
		case 16:
		{
			vector<uint16_t> dataV;
			dataV.resize(dataElementCount);
			reader1.Read(dataV.data(), dataV.size());
			data = move(dataV);
		}
			break;
		case 32:
		{
			vector<uint32_t> dataV;
			dataV.resize(dataElementCount);
			reader1.Read(dataV.data(), dataV.size());
			data = move(dataV);
		}
			break;
		default:
			// TODO: Return X11 Error Result
			throw logic_error("Invalid format.");
			break;
	}

	mValue.assign
	(
		move(data),
		client.GetServer().GetAtom(typeId)
	);

	mWindow = client.GetServer().GetWindow(windowId);
	mProperty = client.GetServer().GetAtom(propertyId);
}

unique_ptr<RawRequest> ChangeProperty::Serialize(const Client &client) const
{
	auto rawRequest = Request::Serialize(client);
	const auto endian = client.GetEndian();

	const auto &data = mValue.GetData();
	const auto type = mValue.GetType();

	BlobWriter writer0(endian);
	writer0.Write(uint8_t(mMode));

	BlobWriter writer1(endian);
	writer1.Write(mWindow ? mWindow->GetId() : 0);
	writer1.Write(mProperty ? mProperty->GetId() : 0);
	writer1.Write(type ? type->GetId() : 0);
	writer1.Write(uint8_t(data.element_bit_size()));
	writer1.Write(mPad);
	writer1.Write(uint32_t(data.size()));

	switch (data.element_bit_size())
	{
		case 0:
			break;
		case 8:
			writer1.Write((const uint8_t*)(data.data()), data.size());
			break;
		case 16:
			writer1.Write((const uint16_t*)(data.data()), data.size());
			break;
		case 32:
			writer1.Write((const uint32_t*)(data.data()), data.size());
			break;
	}

	writer1.Align(4);

	rawRequest->Data0 = writer0.Build();
	rawRequest->Data1 = writer1.Build();

	return rawRequest;
}

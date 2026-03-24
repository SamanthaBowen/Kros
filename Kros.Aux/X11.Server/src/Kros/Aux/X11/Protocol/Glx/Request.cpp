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

#include "Request.hpp"

#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace boost::endian;

using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;
using namespace Kros::Aux::X11::Protocol::Glx;

MinorOpcode Glx::Request::GetMinorOpcode(const RawRequest &request)
{
	MinorOpcode minorOpcode;

	// We can use any endian since its just one byte.
	BlobReader reader0(request.Data0, order::native);
	reader0.Read(minorOpcode);
	return minorOpcode;
}

Glx::Request::Request(const Client &client, const RawRequest &request) :
	Protocol::Request(client, request)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(request.Data0, endian);
	reader0.Read(mMinorOpcode);
}

unique_ptr<RawRequest> Glx::Request::Serialize(const Client &client) const
{
	auto rawRequest = Protocol::Request::Serialize(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(mMinorOpcode);

	rawRequest->Data0 = writer0.Build();
	rawRequest->Data1 = SerializeGlx(client);

	return rawRequest;
}

uint8_t Glx::Request::GetMinorOpcodeByte() const
{
	return uint8_t(GetMinorOpcode());
}

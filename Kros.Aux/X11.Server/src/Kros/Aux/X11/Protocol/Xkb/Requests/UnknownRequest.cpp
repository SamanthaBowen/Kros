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

#include "UnknownRequest.hpp"

#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;
using namespace Kros::Aux::X11::Protocol::Xkb;

Xkb::UnknownRequest::UnknownRequest(const Client &client, const RawRequest &request) :
	Xkb::Request(client, request)
{
	mData1 = request.Data1;
}

Blob<ArbitrarySize> Xkb::UnknownRequest::SerializeXkb(const Client &client) const
{
	return mData1;
}

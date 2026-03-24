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

using namespace std;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;

UnknownRequest::UnknownRequest(const Client &client, const RawRequest &request) :
	Request(client, request),
	mData0(request.Data0),
	mData1(request.Data1)
{
}

unique_ptr<RawRequest> UnknownRequest::Serialize(const Client &client) const
{
	auto rawRequest = Request::Serialize(client);

	rawRequest->Data0 = mData0;
	rawRequest->Data1 = mData1;

	return rawRequest;
}

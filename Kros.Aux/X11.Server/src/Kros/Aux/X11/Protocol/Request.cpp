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

using namespace std;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;

Request::Request(const Client &client, const RawRequest &request) :
	mSequenceNumber(request.SequenceNumber),
	mMajorOpcode(request.MajorOpcode)
{
}

unique_ptr<RawRequest> Request::Serialize(const Client &client) const
{
	auto rawRequest = make_unique<RawRequest>();

	rawRequest->SequenceNumber = mSequenceNumber;
	rawRequest->MajorOpcode = mMajorOpcode;

	return rawRequest;
}

uint8_t Request::GetMinorOpcodeByte() const
{
	return 0;
}

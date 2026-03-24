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

#include "Error.hpp"

using namespace std;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;

Error::Error(const Client &client, const RawError &error) :
	Response(client, error),
	mErrorCode(error.ErrorCode),
	mResourceId(error.ResourceId),
	mMajorOpcode(error.MajorOpcode),
	mMinorOpcode(error.MinorOpcode)
{
}

RawResponsePtr Error::Serialize(const Client &client) const
{
	return SerializeError(client);
}

unique_ptr<RawError> Error::SerializeError(const Client &client) const
{
	auto raw = make_unique<RawError>();

	raw->Type = GetType();
	raw->SequenceNumberPart = uint16_t(GetSequenceNumber());
	raw->ErrorCode = mErrorCode;
	raw->ResourceId = mResourceId;
	raw->MajorOpcode = mMajorOpcode;
	raw->MinorOpcode = mMinorOpcode;

	return raw;
}

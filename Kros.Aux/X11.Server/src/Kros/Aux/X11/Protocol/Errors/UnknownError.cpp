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

#include "UnknownError.hpp"

using namespace std;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;

UnknownError::UnknownError(const Client &client, const RawError &error) :
	Error(client, error),
	mPad0(error.Pad0),
	mPad1(error.Pad1)
{
}

unique_ptr<RawError> UnknownError::SerializeError(const Client &client) const
{
	auto rawError = Error::SerializeError(client);

	rawError->Pad0 = mPad0;
	rawError->Pad1 = mPad1;

	return rawError;
}

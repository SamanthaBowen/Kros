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

#include "Extension.hpp"

using namespace std;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::Protocol;

Extension::Extension(latin1 name) :
	mName(name),
	mIsRegistered(false),
	mMajorOpcode(MajorOpcode(0)),
	mEventCodesBase(ResponseType(0)),
	mErrorCodesBase(ErrorCode(0))
{
}

Extension::Extension
(
	latin1 name,
	MajorOpcode majorOpcode,
	ResponseType eventCodesBase,
	ErrorCode errorCodesBase
) :
	mName(move(name)),
	mIsRegistered(true),
	mMajorOpcode(majorOpcode),
	mEventCodesBase(eventCodesBase),
	mErrorCodesBase(errorCodesBase)
{
}

bool Extension::GetOwns(MajorOpcode majorOpcode) const
{
	if (mIsRegistered && (mMajorOpcode != MajorOpcode(0)))
		return mMajorOpcode == majorOpcode;
	else
		return false;
}

MajorOpcode Extension::GetMajorOpcode() const
{
	if (!mIsRegistered)
		throw logic_error("Not registered!");

	return mMajorOpcode;
}

void Extension::Register
(
	Protocol::MajorOpcode majorOpcode,
	Protocol::ResponseType eventCodesBase,
	ErrorCode errorCodesBase
)
{
	if (mIsRegistered)
		throw logic_error("Internal Kros Error: Extension already registered.");

	mIsRegistered = true;
	mMajorOpcode = majorOpcode;
	mEventCodesBase = eventCodesBase;
	mErrorCodesBase = errorCodesBase;
}

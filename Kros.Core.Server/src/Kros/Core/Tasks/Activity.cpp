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

#include "Activity.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

Symbol Activity::symbol()
{
	return symbols::Activity::symbol();
}

OpaqueClass Activity::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<Activity>();

	return gSymbolicType;
}

Activity::Activity(ActivityIntent intent) :
	Opaque(symbolic_type()),
	mIntent(move(intent))
{
}

Intent Activity::GetIntentImpl() const
{
	return mIntent;
}

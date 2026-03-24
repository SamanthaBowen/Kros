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

#include "Service.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

Symbol Service::symbol()
{
	return symbols::Service::symbol();
}

OpaqueClass Service::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<Service>();

	return gSymbolicType;
}

Service::Service(ServiceIntent intent) :
	Opaque(symbolic_type()),
	mIntent(move(intent))
{
}

ServiceIntent Service::GetIntent() const
{
	return mIntent;
}

Intent Service::GetIntentImpl() const
{
	return mIntent;
}

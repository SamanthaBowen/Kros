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

#include "OpaqueAccess.hpp"

#include <Kros/Core/Symbolic/Opaques/detail/OpaqueAccessImpl.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp>

#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueAccess::OpaqueAccess(Opaque* other) :
	OpaqueAccess(other->GetAccess())
{
}

OpaqueAccess::~OpaqueAccess()
{
}

string OpaqueAccess::to_string() const
{
	// TODO: implement
	return "opaque {...}";
}

OpaqueStub OpaqueAccess::GetStub() const
{
	return mImpl->GetStub();
}

OpaqueId OpaqueAccess::GetId() const
{
	return mImpl->GetId();
}

const OpaqueClass& OpaqueAccess::GetClass() const
{
	return mImpl->GetClass();
}

shared_ptr<Opaque> OpaqueAccess::GetOpaqueImpl() const
{
	return mImpl;
}

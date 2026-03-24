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

#include "OpaqueConstructorFunc.hpp"

#include <Kros/Core/Symbolic/Opaques/OpaqueAccess.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueConstructorFuncImpl.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueConstructorFunc::OpaqueConstructorFunc(shared_ptr<Opaque> other) :
	mImpl(checked_dynamic_pointer_cast<OpaqueConstructorFuncImpl>(move(other)))
{
}

string OpaqueConstructorFunc::to_string() const
{
	return OpaqueAccess(mImpl).to_string();
}

OpaqueConstructor OpaqueConstructorFunc::Apply(Object arg) const
{
	return OpaqueConstructor { *this, std::move(arg) };
}

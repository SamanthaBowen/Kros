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

#include "OpaqueProcFuncImpl.hpp"

#include <Kros/Core/detail/ThisRuntime.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueProc.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp>
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueClassManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	auto gOpaqueClassRegistration = OpaqueClassManager::Register<OpaqueProcFuncImpl>();
}

OpaqueClass OpaqueProcFuncImpl::symbolic_type()
{
	return OpaqueProcFunc::symbolic_type();
}

OpaqueProcFuncImpl::OpaqueProcFuncImpl(OpaqueAccess access) :
	Opaque(move(access))
{
}

OpaqueProcFuncImpl::OpaqueProcFuncImpl(std::function<Object(const Object&)> implementation) :
	Opaque(ThisRuntime::detail::CreateRuntimeOpaqueProcFunc()),
	mImplementation(move(implementation))
{
}

bool OpaqueProcFuncImpl::GetIsThisRuntimeProvided() const
{
	return bool(mImplementation);
}

Object OpaqueProcFuncImpl::ApplyAndInvoke(const Object& argument)
{
	if (mImplementation)
		return mImplementation(argument);
	else
		return ThisRuntime::detail::Invoke(((OpaqueAccess)this).GetId(), argument);
}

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

#include "OpaqueConstructorFuncImpl.hpp"

#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFunc.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueConcreteConstructor.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp>
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueClassManager.hpp"
#include <Kros/Core/Symbolic/Standard/Standard.hpp>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

namespace
{
	auto gOpaqueClassRegistration = OpaqueClassManager::Register<OpaqueConstructorFuncImpl>();
}

OpaqueClass OpaqueConstructorFuncImpl::symbolic_type()
{
	return OpaqueConstructorFunc::symbolic_type();
}

OpaqueConstructorFuncImpl::OpaqueConstructorFuncImpl(OpaqueAccess access) :
	Opaque(move(access))
{
}

OpaqueClass OpaqueConstructorFuncImpl::GetConstructedClass() const
{
	// TODO: Thread-safety
	if (!mConstructedClassCached)
	{
		mConstructedClassCached = object_cast<OpaqueClass>(ThisContext::Evaluate(Access { (Expression)Literal { (Object)(const_cast<OpaqueConstructorFuncImpl*>(this)) }, Standard::Constructor::ConstructedClass::symbol() }));
	}

	return *mConstructedClassCached;
}

ConstructorInfo OpaqueConstructorFuncImpl::GetInfo() const
{
	// TODO: Thread-safety
	if (!mInfoCached)
	{
		mInfoCached = object_cast<ConstructorInfo>(ThisContext::Evaluate(Access { (Expression)Literal { (Object)(const_cast<OpaqueConstructorFuncImpl*>(this)) }, Standard::Constructor::Info::symbol() }));
	}

	return *mInfoCached;
}

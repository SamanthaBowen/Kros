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

#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFunc.hpp>

#include <Kros/Core/Symbolic/Standard/Standard.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Opaques.hpp>

#include "detail/OpaqueConstructorFuncImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueClass OpaqueConstructorFunc::symbolic_type()
{
	static OpaqueClass sInstance = Standard::OpaqueConstructorFunc::value();

	return sInstance;
}

OpaqueConstructorFunc::OpaqueConstructorFunc(shared_ptr<detail::OpaqueConstructorFuncImpl> impl) :
	mImpl(move(impl))
{
}

OpaqueConstructorFunc::~OpaqueConstructorFunc()
{
}

OpaqueConstructorFunc::operator shared_ptr<Opaque>() const
{
	return mImpl;
}

OpaqueClass OpaqueConstructorFunc::GetConstructedClass() const
{
	return mImpl->GetConstructedClass();
}

ConstructorInfo OpaqueConstructorFunc::GetInfo() const
{
	return mImpl->GetInfo();
}

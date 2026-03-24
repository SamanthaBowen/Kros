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

#include <Kros/Core/Symbolic/Opaques/OpaqueClassPrivate.hpp>

#include <Kros/Utils/Casts.hpp>

#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFuncData.hpp>
#include "detail/OpaqueClassPrivateImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueClass OpaqueClassPrivate<void>::symbolic_type()
{
	return OpaqueClassPrivateImpl::symbolic_type();
}

OpaqueClassPrivate<void>::OpaqueClassPrivate(shared_ptr<OpaqueClassPrivateImpl> impl) :
	mImpl(move(impl))
{
}

OpaqueClassPrivate<void>::OpaqueClassPrivate(shared_ptr<Opaque> other) :
	mImpl(checked_dynamic_pointer_cast<OpaqueClassPrivateImpl>(move(other)))
{
}

OpaqueClassPrivate<void>::~OpaqueClassPrivate()
{
}

OpaqueClassPrivate<void>::operator shared_ptr<OpaqueClassPrivateImpl>() const
{
	return mImpl;
}

OpaqueClassPrivate<void>::operator shared_ptr<Opaque>() const
{
	return mImpl;
}

OpaqueClassPrivate<void>::operator Object() const
{
	return shared_ptr<Opaque>(*this);
}

OpaqueConstructorFunc OpaqueClassPrivate<void>::CreateOpaqueConstructorFunc(OpaqueConstructorFuncData data)
{
	return mImpl->CreateOpaqueConstructorFunc(move(data));
}

OpaqueConstructorFunc OpaqueClassPrivate<void>::CreateOpaqueConstructorFunc(ConstructorInfo info, Function implementation)
{
	return CreateOpaqueConstructorFunc(OpaqueConstructorFuncData { move(info), move(implementation) });
}

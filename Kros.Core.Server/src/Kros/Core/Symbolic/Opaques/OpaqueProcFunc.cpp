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

#include <Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp>

#include "detail/OpaqueProcFuncImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueClass OpaqueProcFunc::symbolic_type()
{
	return OpaqueProcFuncImpl::symbolic_type();
}

OpaqueProcFunc::OpaqueProcFunc(shared_ptr<detail::OpaqueProcFuncImpl> impl) :
	mImpl(move(impl))
{
}

OpaqueProcFunc::OpaqueProcFunc(function<Object(const Object&)> implementation) :
	mImpl(make_shared<OpaqueProcFuncImpl>(move(implementation)))
{
}

OpaqueProcFunc::OpaqueProcFunc(SelfReferentialTag_t tag, function<Object(OpaqueProc)> selfReferentialImplementation) :
	mImpl(make_shared<OpaqueProcFuncImpl>(OpaqueProcFuncImpl::SelfReferentialTag, move(selfReferentialImplementation)))
{
}

OpaqueProcFunc::~OpaqueProcFunc()
{
}

OpaqueProcFunc::operator shared_ptr<Opaque>() const
{
	return mImpl;
}

Object OpaqueProcFunc::ApplyAndInvoke(const Object& argument) const
{
	return mImpl->ApplyAndInvoke(argument);
}

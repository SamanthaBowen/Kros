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

#include "OpaqueStubImpl.hpp"

#include <utility>

#include "Kros/Core/detail/ThisRuntime.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueStubImpl::OpaqueStubImpl(OpaqueStubImpl&& other) :
	mId(exchange(other.mId, 0)),
	mClass(move(other.mClass))
{
}

OpaqueStubImpl::OpaqueStubImpl(OpaqueId id) :
	mId(id),
	mClass(ThisRuntime::detail::GetOpaqueClass(id))
{
}

OpaqueStubImpl::OpaqueStubImpl(OpaqueId id, uninitialized_class_t class_) :
	mId(id),
	mClass(nullptr)
{
}

OpaqueStubImpl::~OpaqueStubImpl()
{
	if (mId)
		OpaqueManager::ReleaseStub(mId);
}

OpaqueId OpaqueStubImpl::GetId() const
{
	return mId;
}

const OpaqueClass& OpaqueStubImpl::GetClass() const
{
	return mClass;
}

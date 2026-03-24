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

#include <Kros/Core/Symbolic/Standard/AccessLevels.hpp>
#include "detail/OpaqueClassPrivateImpl.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueClass OpaqueClassPrivate<void>::symbolic_type()
{
	static OpaqueClass sInstance = object_cast<OpaqueClass>(Standard::PrivateAccess::value().Apply(OpaqueClass::symbolic_type()));

	return sInstance;
}

OpaqueClassPrivate<void>::OpaqueClassPrivate(shared_ptr<OpaqueClassPrivateImpl> impl) :
	mImpl(move(impl))
{
}

OpaqueClassPrivate<void>::~OpaqueClassPrivate()
{
}

OpaqueClassPrivate<void>::operator shared_ptr<Opaque>() const
{
	return mImpl;
}

OpaqueClassPrivate<void>::operator Object() const
{
	return shared_ptr<Opaque>(*this);
}

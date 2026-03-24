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

#include "Component.hpp"

#include "detail/ComponentImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Aux::Input;

Component<void>::Component(const detail::ComponentImpl* impl) :
	mImpl(impl)
{
}

const Id& Component<void>::GetId() const
{
	return mImpl->Id;
}

type_index Component<void>::GetType() const
{
	return mImpl->Type;
}

const ComponentInfo& Component<void>::GetInfo() const
{
	return mImpl->Info;
}

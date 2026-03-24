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

#include "Action.hpp"

#include "detail/ActionImpl.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Input;

Action<void>::Action(const detail::ActionImpl *impl) :
	mImpl(impl)
{
}

ActionSet Action<void>::GetActionSet() const
{
	return mImpl->ActionSet;
}

const utf8 &Action<void>::GetId() const
{
	return mImpl->Id;
}

type_index Action<void>::GetType() const
{
	return mImpl->Type;
}

const ActionInfo &Action<void>::GetInfo() const
{
	return mImpl->Info;
}

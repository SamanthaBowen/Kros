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

#include "ActionSet.hpp"

#include "detail/ActionSetImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Core;
using namespace Kros::Aux::Input;

ActionSet::const_iterator::const_iterator(internal_iterator obj) :
	mInternal(std::move(obj))
{
}

Action<void> ActionSet::const_iterator::operator *() const
{
	return mInternal->second.get();
}

ActionSet::const_iterator &ActionSet::const_iterator::operator ++()
{
	++mInternal;
	return *this;
}

ActionSet::ActionSet(detail::ActionSetImpl *impl) :
	mImpl(impl)
{
}

ActionSet::const_iterator ActionSet::begin() const
{
	return mImpl->mActions.cbegin();
}

ActionSet::const_iterator ActionSet::end() const
{
	return mImpl->mActions.cend();
}

const Id &ActionSet::GetId() const
{
	return mImpl->Id;
}

const ActionSetInfo &ActionSet::GetInfo() const
{
	return mImpl->Info;
}

Action<void> ActionSet::GetActionImpl(utf8_view id) const
{
	return mImpl->GetActionImpl(id);
}

Action<void> ActionSet::ExportActionImpl(utf8 id, type_index type, ActionInfo &&info) const
{
	return mImpl->ExportActionImpl(move(id), type, move(info));
}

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

#include "TopologyHandle.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::XrUi::Scenes;

TopologyHandle::TopologyHandle(shared_ptr<void> impl) :
	mImpl(move(impl))
{
}

TopologyHandle::operator bool() const
{
	return bool(mImpl);
}

void TopologyHandle::assign(std::nullptr_t rhs)
{
	mImpl = rhs;
}

size_t TopologyHandle::hash_code() const
{
	return hash<shared_ptr<void>>()(mImpl);
}

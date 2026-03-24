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

#include "MeshHandle.hpp"

#include <OgreMesh.h>

using namespace std;
using namespace Kros::XrUi::Scenes;

MeshHandle::MeshHandle(shared_ptr<MeshImpl> impl) :
	mImpl(move(impl))
{
}

namespace
{
	shared_ptr<MeshImpl>&& CheckedForDynamicUsage(shared_ptr<MeshImpl>&& impl)
	{
		if (impl->GetIsDynamic())
			return move(impl);
		else
			throw invalid_argument("Dyanmic Mesh Handle can't hold a non-dynamic mesh.");
	}
}

DynamicMeshHandle::DynamicMeshHandle(shared_ptr<MeshImpl> impl) :
	MeshHandle(move(impl))
{
}

MeshHandle::operator bool() const
{
	return bool(mImpl);
}

void MeshHandle::assign(std::nullptr_t rhs)
{
	mImpl = rhs;
}

size_t MeshHandle::hash_code() const
{
	return std::hash<const MeshImpl *>()(mImpl.get());
}

void DynamicMeshHandle::Set(Mesh value)
{
	mImpl->Set(move(value));
}

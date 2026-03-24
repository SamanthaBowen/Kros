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

#include "BufferPool.hpp"

#include "detail/BufferPoolImpl.hpp"

using namespace std;
using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::detail;

BufferPool::BufferPool() :
	mImpl(make_shared<BufferPoolImpl>())
{
}

Buffer BufferPool::Allocate(size_t size)
{
	auto data = mImpl->Allocate(size);
	const auto capacity = mImpl->GetBufferCapacity();

	return Buffer(mImpl, move(data), capacity, size);
}

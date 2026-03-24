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

#include "Buffer.hpp"

#include "detail/BufferPoolImpl.hpp"

using namespace std;
using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::detail;

namespace
{
	unique_ptr<byte[]> AllocateData(size_t size)
	{
		if (size > 0)
			return make_unique<byte[]>(size);
		else
			return nullptr;
	}
}

Buffer::Buffer(size_t size) :
	mPool(nullptr),
	mData(AllocateData(size)),
	mCapacity(size),
	mSize(size)
{
}

Buffer::Buffer(const shared_ptr<BufferPoolImpl> &pool, unique_ptr<byte[]> data, size_t capacity, size_t size) :
	mPool(move(pool)),
	mData(move(data)),
	mCapacity(capacity),
	mSize(size)
{
}

Buffer::Buffer(shared_ptr<BufferPoolImpl> &&pool, unique_ptr<byte[]> data, size_t capacity, size_t size) :
	mPool(move(pool)),
	mData(move(data)),
	mCapacity(capacity),
	mSize(size)
{
}

Buffer::~Buffer()
{
	if (mPool)
		mPool->Free(move(mData), mCapacity);
}

Buffer& Buffer::operator =(const Buffer& other)
{
	reset();
	mData = make_unique<byte[]>(other.mSize);
	mCapacity = other.mSize;
	mSize = other.mSize;
	copy(other.data(), other.data() + other.size(), data());

	return *this;
}

void Buffer::reset(size_t size)
{
	if (mPool)
		mPool->Free(move(mData), mCapacity);

	mPool = nullptr;
	mData = (size > 0) ? make_unique<byte[]>(size) : nullptr;
	mCapacity = size;
	mSize = size;
}

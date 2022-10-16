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

#include "BufferPoolImpl.hpp"

#include <mutex>

using namespace std;
using namespace Kros::Aux::Media::detail;

BufferPoolImpl::BufferPoolImpl() :
	mBuffers(1),
	mBufferCapacity(0),
	mBuffersCount(0)
{
}

BufferPoolImpl::~BufferPoolImpl()
{
	mBuffers.consume_all
	(
		[](byte *buffer)
		{
			delete [] buffer;
		}
	);
}

size_t BufferPoolImpl::GetBufferCapacity() const
{
	return mBufferCapacity;
}

void BufferPoolImpl::SetBufferCapacity(size_t bufferCapacity)
{
	{
		auto lock = unique_lock(mCapacityMutex);
		mBufferCapacity = bufferCapacity;
	}

	mBuffers.consume_all([](byte *buffer) {});
	mBuffersCount = 0;
}

void BufferPoolImpl::Create()
{
	if (!mBuffers.push(new byte[mBufferCapacity]))
		throw logic_error("Unabled to Enqueue New Buffer");

	++mBuffersCount;
}

unique_ptr<byte[]> BufferPoolImpl::Allocate(size_t size)
{
	if (mBufferCapacity < size)
		SetBufferCapacity(size);

	if (mBuffers.empty())
		Create();

	byte *buffer;

	if (!mBuffers.pop(buffer))
		throw logic_error("Unabled to Dequeue New Buffer");

	return unique_ptr<byte[]>(buffer);
}

void BufferPoolImpl::Free(unique_ptr<byte[]> buffer, size_t capacity)
{
	auto lock = shared_lock(mCapacityMutex);

	if (mBufferCapacity == capacity)
		mBuffers.push(buffer.release());
}

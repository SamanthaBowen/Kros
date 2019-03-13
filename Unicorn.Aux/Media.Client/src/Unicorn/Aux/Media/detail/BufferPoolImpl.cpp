#include "BufferPoolImpl.hpp"

using namespace std;
using namespace Unicorn::Aux::Media::detail;

size_t BufferPoolImpl::GetBufferCapacity() const
{
	return mBufferCapacity;
}

unique_ptr<byte[]> BufferPoolImpl::Allocate(size_t size)
{
	if (mBufferCapacity <= size)
	{
		mBuffers.clear();
		mBufferCapacity = size;
	}

	if (mBuffers.empty())
		mBuffers.push_back(make_unique<byte[]>(mBufferCapacity));

	unique_ptr<byte[]> buffer = move(mBuffers.front());
	mBuffers.pop_front();

	return buffer;
}

void BufferPoolImpl::Free(unique_ptr<byte[]> buffer, size_t capacity)
{
	if (mBufferCapacity <= capacity)
		mBuffers.push_back(move(buffer));
}

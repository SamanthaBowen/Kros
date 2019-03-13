#include "BufferPool.hpp"

#include "detail/BufferPoolImpl.hpp"

using namespace std;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::detail;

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

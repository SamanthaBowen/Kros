#include "MessageReadHandle.hpp"

#include "detail/Pipe.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;

MessageReadHandle::MessageReadHandle(MessageReadHandle &&other) :
	mPipe(exchange(other.mPipe, nullptr)),
	mPool(exchange(other.mPool, nullptr)),
	mBufferIndex(other.mBufferIndex),
	mMessage(exchange(other.mMessage, nullptr))
{
}

MessageReadHandle &MessageReadHandle::operator=(MessageReadHandle &&rhs)
{
	swap(mPipe, rhs.mPipe);
	swap(mPool, rhs.mPool);
	swap(mBufferIndex, rhs.mBufferIndex);
	swap(mMessage, rhs.mMessage);

	return *this;
}

MessageReadHandle::MessageReadHandle(detail::Pipe *pipe, PoolBase *pool, size_t bufferIndex) :
	mPipe(pipe),
	mPool(pool),
	mBufferIndex(bufferIndex),
	mMessage( pool ? &(pool->GetBuffer(bufferIndex)) : nullptr )
{
}

MessageReadHandle::~MessageReadHandle()
{
	if (mPipe)
		mPipe->Release(mPool, mBufferIndex);
}

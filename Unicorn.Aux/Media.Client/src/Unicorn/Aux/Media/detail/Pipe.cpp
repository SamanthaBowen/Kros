#include "Pipe.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::detail;

const PoolBase &Pipe::GetPool(const poly_flyweight<MessageFormat> &format) const
{
	return *mPools[mPoolIndexesByFormat.at(format)];
}

size_t Pipe::GetBuffersCount(const poly_flyweight<MessageFormat> &format) const
{
	return GetPool(format).GetBuffersCount();
}

bool Pipe::TryReadAny(const function<void (const Message &message)> &consumer)
{
	size_t poolIndex;

	if (mReadQueue.pop(poolIndex))
	{
		PoolBase &pool = *mPools[poolIndex];
		size_t bufferIndex;

		if (pool.Consume(bufferIndex))
		{
			consumer(pool.GetBuffer(bufferIndex));
			pool.Release(bufferIndex);
			return true;
		}
	}

	return false;
}

bool Pipe::Consume(const poly_flyweight<MessageFormat> &format, size_t &index)
{
	return mPools[mPoolIndexesByFormat.at(format)]->Consume(index);
}

void Pipe::Release(const poly_flyweight<MessageFormat> &format, size_t index)
{
	mPools[mPoolIndexesByFormat.at(format)]->Release(index);
}

bool Pipe::Allocate(const poly_flyweight<MessageFormat> &format, size_t &index)
{
	return mPools[mPoolIndexesByFormat.at(format)]->Allocate(index);
}

void Pipe::Produce(const poly_flyweight<MessageFormat> &format, size_t index)
{
	size_t poolIndex = mPoolIndexesByFormat.at(format);
	PoolBase &pool = *mPools[poolIndex];

	pool.Produce(index);
	mReadQueue.push(poolIndex);
}

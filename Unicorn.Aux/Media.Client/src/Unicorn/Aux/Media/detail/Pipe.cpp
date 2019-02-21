#include "Pipe.hpp"

#include "../EndOfStream.hpp"
#include "../InitialStreamFormat.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::detail;

Pipe::Pipe(unique_ptr<PoolStrategy> &&poolStrategy) :
	mPoolStrategy(move(poolStrategy)),
	mCurrentFormat(InitialStreamFormat()),
	mReadQueue(4)
{
	AddPool(FormatChange::Format());
	AddPool(EndOfStream::Format());
}

void Pipe::SetCurrentFormat(const poly_flyweight<StreamFormat> &format)
{
	mCurrentFormat = format;
	const auto &messageFormats = mCurrentFormat.get().GetMessageFormats();

	for (const auto &messageFormat : messageFormats)
		AddPool(messageFormat);
}

void Pipe::AddPool(const poly_flyweight<MessageFormat> &messageFormat)
{
	auto pool = mPoolStrategy->Allocate(messageFormat);
	const auto poolRawPtr = pool.get();

	mPools.emplace(poolRawPtr, std::move(pool));
	mPoolsByFormat.emplace(messageFormat, poolRawPtr);
}

const PoolBase &Pipe::GetPool(const poly_flyweight<MessageFormat> &format) const
{
	return *mPoolsByFormat.at(format);
}

size_t Pipe::GetBuffersCount(const poly_flyweight<MessageFormat> &format) const
{
	return GetPool(format).GetBuffersCount();
}

bool Pipe::TryReadAny(const function<void (const Message &message)> &consumer)
{
	PoolBase *pool;

	if (mReadQueue.pop(pool))
	{
		size_t bufferIndex;

		if (pool->Consume(bufferIndex))
		{
			const auto &buffer = pool->GetBuffer(bufferIndex);

			consumer(buffer);
			pool->Release(bufferIndex);
			return true;
		}

		if
		(
			!pool->HasConsumables() and
			!mCurrentFormat.get().GetMessageFormats().count(pool->GetFormat())
		)
		{
			mPoolsByFormat.erase(pool->GetFormat());
			mPools.erase(pool);
		}
	}

	return false;
}

// TODO: These functions are currently broken because they will bypass the Format Change check.
/*
bool Pipe::Consume(const poly_flyweight<MessageFormat> &format, size_t &index)
{
	return mPoolsByFormat.at(format)->Consume(index);
}

void Pipe::Release(const poly_flyweight<MessageFormat> &format, size_t index)
{
	mPoolsByFormat.at(format)->Release(index);
}
*/

bool Pipe::Allocate(const poly_flyweight<MessageFormat> &format, size_t &index)
{
	return mPoolsByFormat.at(format)->Allocate(index);
}

void Pipe::Produce(const poly_flyweight<MessageFormat> &format, size_t index)
{
	PoolBase *pool = mPoolsByFormat.at(format);
	const Message &buffer = pool->GetBuffer(index);

	if (const auto formatChange = dynamic_cast<const FormatChange *>(&buffer))
		SetCurrentFormat(formatChange->GetStreamFormat());

	pool->Produce(index);
	mReadQueue.push(pool);
}

#include "Pipe.hpp"

#include "../Source.hpp"
#include "../Sink.hpp"
#include "../EndOfStream.hpp"
#include "../InitialStreamFormat.hpp"

using namespace std;
using namespace std::chrono;

using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::detail;

Pipe::Pipe(Source *source, Sink *sink, unique_ptr<PoolStrategy> &&poolStrategy) :
	mPoolStrategy(move(poolStrategy)),
	mCurrentFormat(InitialStreamFormat()),
	mReadQueue(4)
{
	// If a node is not tracked by shared pointers, this will simply store a null pointer with no problems.
	mKeepAliveSource = source ? dynamic_pointer_cast<Source>(source->weak_from_this().lock()) : nullptr;
	mKeepAliveSink = sink ? dynamic_pointer_cast<Sink>(sink->weak_from_this().lock()) : nullptr;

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

optional<MessageReadHandle> Pipe::TryReadAny()
{
	PoolBase *pool;

	if (mReadQueue.pop(pool))
	{
		size_t bufferIndex;

		if (pool->Consume(bufferIndex))
		{
			pool->GetBuffer(bufferIndex).SetOutputTimestamp(steady_clock::now());
			return MessageReadHandle(this, pool, bufferIndex);
		}
	}

	return nullopt;
}

// TODO: This function is currently broken because they will bypass the Format Change check?
/*
bool Pipe::Consume(const poly_flyweight<MessageFormat> &format, size_t &index)
{
	return mPoolsByFormat.at(format)->Consume(index);
}
*/

void Pipe::Release(PoolBase *pool, size_t bufferIndex)
{
	pool->Release(bufferIndex);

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

void Pipe::Write(const Message &message)
{
	PoolBase *pool = mPoolsByFormat[message.GetFormatImpl()];
	size_t bufferIndex;

	while (!pool->Allocate(bufferIndex))
	{
		// TODO: Implement DropEarliest
		//bool foundAlternativeBuffer = false;

		switch (pool->GetExhaustionBehavior())
		{
			case PoolExhaustionBehavior::ThrowException:
				throw std::runtime_error("Pool Exhausted");
			case PoolExhaustionBehavior::DropNew:
				return;
		}

		//if (foundAlternativeBuffer)
		//	break;
	}

	auto &buffer = pool->GetBuffer(bufferIndex);

	buffer.AssignUnchecked(message);
	//buffer.SetOutputTimestamp(steady_clock::now());

	if (const auto formatChange = dynamic_cast<const FormatChange *>(&buffer))
		SetCurrentFormat(formatChange->GetStreamFormat());

	pool->Produce(bufferIndex);
	mReadQueue.push(pool);
}

void Pipe::Write(Message &&message)
{
	PoolBase *pool = mPoolsByFormat[message.GetFormatImpl()];
	size_t bufferIndex;

	while (!pool->Allocate(bufferIndex))
	{
		// TODO: Implement DropEarliest
		//bool foundAlternativeBuffer = false;

		switch (pool->GetExhaustionBehavior())
		{
			case PoolExhaustionBehavior::ThrowException:
				throw std::runtime_error("Pool Exhausted");
			case PoolExhaustionBehavior::DropNew:
				return;
		}

		//if (foundAlternativeBuffer)
		//	break;
	}

	auto &buffer = pool->GetBuffer(bufferIndex);

	buffer.AssignUnchecked(move(message));
	//buffer.SetOutputTimestamp(steady_clock::now());

	if (const auto formatChange = dynamic_cast<const FormatChange *>(&buffer))
		SetCurrentFormat(formatChange->GetStreamFormat());

	pool->Produce(bufferIndex);
	mReadQueue.push(pool);
}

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

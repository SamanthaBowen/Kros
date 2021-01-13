#include "Pipe.hpp"

using namespace std;
using namespace std::chrono;
using namespace Kros::Utils;
using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::detail;

poly_any<Message> Pipe::Read()
{
	auto lock = unique_lock(mMutex);

	mReadMonitor.wait(lock, [this]() { return mMessage.has_value(); });
	poly_any<Message> message = move(*exchange(mMessage, nullopt));
	lock.unlock();

	mWriteMonitor.notify_one();

	message->SetOutputTimestamp(steady_clock::now());
	return message;
}

void Pipe::Write(poly_any<Message> message)
{
	{
		auto lock = unique_lock(mMutex);

		if (mConsumerForAll)
		{
			ConsumeFromWrite(move(message));
			return;
		}
		else
			mMessage = move(message);
	}

	mReadMonitor.notify_one();

	{
		auto lock = unique_lock(mMutex);
		mWriteMonitor.wait(lock, [this]() { return !mMessage.has_value() or mConsumerForAll; });

		if (mMessage.has_value())
		{
			if (mConsumerForAll)
				ConsumeFromWrite(*exchange(mMessage, nullopt));
			else
				throw logic_error("Internal Kros Error: Bad Media Pipe Logic");
		}
	}
}

void Pipe::ConsumeFromWrite(poly_any<Message> &&message)
{
	message->SetOutputTimestamp(steady_clock::now());
	mConsumerForAll(move(message));
}

void Pipe::SetConsumerForAll(move_only_function<void (poly_any<Message>)> &&consumerForAll)
{
	{
		auto lock = unique_lock(mMutex);

		mConsumerForAll = move(consumerForAll);
	}

	mWriteMonitor.notify_one();
}

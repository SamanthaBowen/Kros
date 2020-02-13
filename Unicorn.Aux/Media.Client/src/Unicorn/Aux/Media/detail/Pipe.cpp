#include "Pipe.hpp"

using namespace std;
using namespace std::chrono;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::detail;

poly_any<Message> Pipe::Read()
{
	auto lock = unique_lock(mMutex);

	mReadMonitor.wait(lock, [this]() { return mObject.has_value(); });
	poly_any<Message> obj = move(*exchange(mObject, nullopt));
	lock.unlock();

	mWriteMonitor.notify_one();

	obj->SetOutputTimestamp(steady_clock::now());
	return obj;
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
			mObject = move(message);
	}

	mReadMonitor.notify_one();

	{
		auto lock = unique_lock(mMutex);
		mWriteMonitor.wait(lock, [this]() { return !mObject.has_value() or mConsumerForAll; });

		if (mObject.has_value())
		{
			if (mConsumerForAll)
				ConsumeFromWrite(*exchange(mObject, nullopt));
			else
				throw logic_error("Internal Unicorn Error: Bad Media Pipe Logic");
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

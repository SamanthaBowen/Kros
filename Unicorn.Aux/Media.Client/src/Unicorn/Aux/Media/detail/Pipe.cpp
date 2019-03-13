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
		mObject = move(message);
	}

	mReadMonitor.notify_one();

	{
		auto lock = unique_lock(mMutex);
		mWriteMonitor.wait(lock, [this]() { return !mObject.has_value(); });
	}
}

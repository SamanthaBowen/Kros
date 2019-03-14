#include "Queue.hpp"

#include "Unicorn/Aux/Media/Control/EndOfStream.hpp"

using namespace std;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Control;
using namespace Unicorn::Aux::Media::Filters;

Queue::Queue(size_t slotCount, QueueFilledBehavior filledBehavior) :
	mSlots(slotCount),
	mSlotIndexInQueue(slotCount),
	mSlotIndexOutQueue(slotCount),
	mFilledBehavior(filledBehavior),
	mContinueStreaming(false)
{
	for (size_t slotIndex = 0; slotIndex < slotCount; ++slotIndex)
		mSlotIndexInQueue.push(slotIndex);
}

Queue::~Queue()
{
	mContinueStreaming = false;

	if (mProducerThread.joinable())
		mProducerThread.join();

	if (mConsumerThread.joinable())
		mConsumerThread.join();
}

void Queue::HandleOpen(unique_ptr<InStream> input, unique_ptr<OutStream> output)
{
	mContinueStreaming = true;

	mProducerThread = thread(&Queue::HandleProducerThread, this, move(input));
	mConsumerThread = thread(&Queue::HandleConsumerThread, this, move(output));
}

void Queue::HandleProducerThread(unique_ptr<InStream> stream)
{
	while (mContinueStreaming)
	{
		auto newMessage = stream->Read();
		size_t slotIndex;
		bool hasSlot = false;

		// TODO: Important Control Messages in general should probably have special priority anyway.
		if (auto eos = dynamic_cast<EndOfStream*>(&*newMessage))
		{
			// Ensure that we get a slot to put End of Stream in.

			while (!(hasSlot = mSlotIndexInQueue.pop(slotIndex)))
				;
		}
		else if (!(hasSlot = mSlotIndexInQueue.pop(slotIndex)))
		{
			switch (mFilledBehavior)
			{
				case QueueFilledBehavior::ThrowException:
					throw runtime_error("Media Queue Exhausted");
					break;
				case QueueFilledBehavior::DropNewest:
					// Doing nothing will drop the newest message.
					break;
				case QueueFilledBehavior::DropOldest:
				{
					// TODO: This could end up dropping an important control message.
					// Steal directly from the end of the out queue if possible.
					hasSlot = mSlotIndexOutQueue.pop(slotIndex);

					// Otherwise, that means there is nothing in the out queue and the newest is also the oldest, so drop newest.
					// Doing nothing will drop the newest message (which is also the oldest).
				}
					break;
			}
		}

		if (hasSlot)
		{
			mSlots[slotIndex] = move(newMessage);
			mSlotIndexOutQueue.push(slotIndex);
		}
	}
}

void Queue::HandleConsumerThread(unique_ptr<OutStream> stream)
{
	// TODO: Handle EOS

	while (mContinueStreaming)
	{
		size_t slotIndex;

		if (mSlotIndexOutQueue.pop(slotIndex))
		{
			stream->Write(*move(mSlots[slotIndex]));
			mSlotIndexInQueue.push(slotIndex);
		}
	}
}

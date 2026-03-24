/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#define BOOST_BIND_NO_PLACEHOLDERS

#include <mutex>

#include "Queue.hpp"

#include "Kros/Aux/Media/Control/EndOfStream.hpp"
#include "Kros/Aux/Media/Control/FormatChange.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Kros::Utils;

using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Control;
using namespace Kros::Aux::Media::Filters;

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

	mConditionVariable.notify_one();

	if (mConsumerThread.joinable())
		mConsumerThread.join();
}

void Queue::HandleOpen(unique_ptr<InStream> input, unique_ptr<OutStream> output)
{
	mContinueStreaming = true;

	input->SetConsumerForAll(bind(&Queue::Produce, this, _1));
	//mProducerThread = thread(&Queue::HandleProducerThread, this, move(input));
	mConsumerThread = thread(&Queue::HandleConsumerThread, this, move(output));
}

void Queue::HandleProducerThread(unique_ptr<InStream> stream)
{
	while (mContinueStreaming)
		Produce(stream->Read());
}

namespace
{
	// HACK: This feels like a gross way to ensure important Control messages don't get dropped.
	bool GetIsImportantControlMessage(const poly_any<Message> &newMessage)
	{
		if (newMessage.has_value())
		{
			if (dynamic_cast<const EndOfStream*>(&*newMessage))
				return true;
			else if (dynamic_cast<const FormatChange*>(&*newMessage))
				return true;
		}

		return false;
	}
}

void Queue::Produce(poly_any<Message> newMessage)
{
	size_t slotIndex;
	bool hasSlot = false;

	if (!(hasSlot = mSlotIndexInQueue.pop(slotIndex)))
	{
		switch (mFilledBehavior)
		{
			case QueueFilledBehavior::ThrowException:
				throw runtime_error("Media Queue Exhausted");
				break;
			case QueueFilledBehavior::DropNewest:
				// Doing nothing will drop the newest message.

				if (GetIsImportantControlMessage(newMessage))
				{
					while (!(hasSlot = mSlotIndexInQueue.pop(slotIndex)))
						;
				}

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
		if (mSlots[slotIndex])
		{
			if (GetIsImportantControlMessage(*mSlots[slotIndex]))
				throw logic_error("Internal Kros Error: Important Control Message dropped.");
		}

		mSlots[slotIndex] = move(newMessage);
		mSlotIndexOutQueue.push(slotIndex);
		mConditionVariable.notify_one();
	}
}

void Queue::HandleConsumerThread(unique_ptr<OutStream> stream)
{
	mutex m;
	unique_lock lock(m);

	// TODO: Handle EOS

	while (mContinueStreaming)
	{
		size_t slotIndex;

		if (mSlotIndexOutQueue.pop(slotIndex))
		{
			stream->Write(*move(mSlots[slotIndex]));
			mSlotIndexInQueue.push(slotIndex);
		}

		mConditionVariable.wait(lock);
	}
}

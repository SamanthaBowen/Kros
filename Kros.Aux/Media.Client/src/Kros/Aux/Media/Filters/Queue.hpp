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

#ifndef Kros_Aux_Media_Filters_Queue_hpp
#define Kros_Aux_Media_Filters_Queue_hpp

#include <condition_variable>
#include <optional>
#include <thread>
#include <vector>

#include <boost/lockfree/spsc_queue.hpp>
#include <Kros/Utils/Poly/poly_any.hpp>

#include "Kros/Aux/Media/Filter.hpp"
#include "Kros/Aux/Media/Message.hpp"

namespace Kros::Aux::Media::Filters
{
	/*!
		\brief How a queue should behave when it is about to be overfilled.

		Seems to be very similar to GStreamer's Queue's "Leaky" property.
	*/
	enum class QueueFilledBehavior
	{
		ThrowException,
		DropNewest,
		DropOldest,
		// TODO: Pause
	};

	//! \brief A intermediate Node that uses threading and queues to isolate the source and sink.
	class Queue :
		public Filter
	{
		public:
			Queue(size_t slotCount, QueueFilledBehavior filledBehavior = QueueFilledBehavior::DropOldest);
			~Queue();
		private:
			std::vector<std::optional<Utils::poly_any<Message>>> mSlots;
			boost::lockfree::spsc_queue<size_t, boost::lockfree::fixed_sized<true>> mSlotIndexInQueue;
			boost::lockfree::spsc_queue<size_t, boost::lockfree::fixed_sized<true>> mSlotIndexOutQueue;
			QueueFilledBehavior mFilledBehavior;

			std::thread mProducerThread;
			std::thread mConsumerThread;
			std::atomic_bool mContinueStreaming;

			std::condition_variable mConditionVariable;

			virtual void HandleOpen(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output) override;

			void HandleProducerThread(std::unique_ptr<InStream> stream);
			void HandleConsumerThread(std::unique_ptr<OutStream> stream);

			void Produce(Utils::poly_any<Message> newMessage);
	};
}

#endif

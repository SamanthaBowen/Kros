#ifndef Unicorn_Aux_Media_Filters_Queue_hpp
#define Unicorn_Aux_Media_Filters_Queue_hpp

#include <optional>
#include <thread>
#include <vector>

#include <boost/lockfree/queue.hpp>
#include <Unicorn/Utils/Poly/poly_any.hpp>

#include "Unicorn/Aux/Media/Filter.hpp"
#include "Unicorn/Aux/Media/Message.hpp"

namespace Unicorn::Aux::Media::Filters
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
			boost::lockfree::queue<size_t, boost::lockfree::fixed_sized<true>> mSlotIndexInQueue;
			boost::lockfree::queue<size_t, boost::lockfree::fixed_sized<true>> mSlotIndexOutQueue;
			QueueFilledBehavior mFilledBehavior;

			std::thread mProducerThread;
			std::thread mConsumerThread;
			std::atomic_bool mContinueStreaming;

			virtual void HandleOpen(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output) override;

			void HandleProducerThread(std::unique_ptr<InStream> stream);
			void HandleConsumerThread(std::unique_ptr<OutStream> stream);

			void Produce(Utils::poly_any<Message> newMessage);
	};
}

#endif

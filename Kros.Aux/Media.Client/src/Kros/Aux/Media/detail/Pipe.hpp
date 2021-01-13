#ifndef Kros_Aux_Media_detail_Pipe_hpp
#define Kros_Aux_Media_detail_Pipe_hpp

#include <optional>
#include <condition_variable>
#include <mutex>
#include <Kros/Utils/move_only_function.hpp>

#include "../Message.hpp"

namespace Kros::Aux::Media
{
	class Node;
	class SinkPin;
	class SourcePin;
}

namespace Kros::Aux::Media::detail
{
	class Pipe
	{
		friend SinkPin;
		friend SourcePin;

		public:
			Pipe() = default;

			Utils::poly_any<Message> Read();
			void SetConsumerForAll(Utils::move_only_function<void (Utils::poly_any<Message>)> &&consumerForAll);

			void Write(Utils::poly_any<Message> message);
		private:
			std::shared_ptr<Node> mOwnedSource;
			std::shared_ptr<Node> mOwnedSink;

			std::mutex mMutex;
			std::condition_variable mReadMonitor;
			std::condition_variable mWriteMonitor;
			std::optional<Utils::poly_any<Message>> mMessage;

			Utils::move_only_function<void (Utils::poly_any<Message>)> mConsumerForAll;

			void ConsumeFromWrite(Utils::poly_any<Message> &&message);
	};
}

#endif

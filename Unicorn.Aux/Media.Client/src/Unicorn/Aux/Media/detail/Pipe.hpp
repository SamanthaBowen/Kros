#ifndef Unicorn_Aux_Media_detail_Pipe_hpp
#define Unicorn_Aux_Media_detail_Pipe_hpp

#include <optional>
#include <condition_variable>
#include <mutex>

#include "../Message.hpp"

namespace Unicorn::Aux::Media::detail
{
	class Pipe
	{
		public:
			Pipe() = default;

			Utils::poly_any<Message> Read();
			void SetConsumerForAll(std::function<void (Utils::poly_any<Message>)> &&consumerForAll);

			void Write(Utils::poly_any<Message> message);
		private:
			std::mutex mMutex;
			std::condition_variable mReadMonitor;
			std::condition_variable mWriteMonitor;
			std::optional<Utils::poly_any<Message>> mObject;

			std::function<void (Utils::poly_any<Message>)> mConsumerForAll;

			void ConsumeFromWrite(Utils::poly_any<Message> &&message);
	};
}

#endif

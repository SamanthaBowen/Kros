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

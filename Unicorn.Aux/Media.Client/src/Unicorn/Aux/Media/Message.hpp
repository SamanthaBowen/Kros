#ifndef Unicorn_Aux_Media_Message_hpp
#define Unicorn_Aux_Media_Message_hpp

#include <chrono>

#include "MessageFormat.hpp"

namespace Unicorn::Aux::Media
{
	namespace detail
	{
		class Pipe;
	}

	class Message
	{
		friend detail::Pipe;

		public:
			virtual ~Message() = default;

			// TODO: MediaClock?

			/*!
				\brief Get the timestamp of the completed relative to the start of the portion of media that can be streamed.

				For recorded media, this is the same as the media timestamp.

				For streaming media, this is only the same as the media timestamp if it is available.
				Otherwise, it is the timestamp relative to the start of the stream.

				\return The stream timestamp.
			*/
			std::chrono::steady_clock::duration GetStreamTimestamp() const;
			void SetStreamTimestamp(std::chrono::steady_clock::duration timestamp);

			// TODO: Media Timestamp
			// TODO: Real Timestamp (i.e. UTC/TAI)
			// TODO: Output Timestamp
			// TODO: Frame Exposure Timing Information
		private:
			std::chrono::steady_clock::duration mStreamTimestamp;

			virtual Utils::poly_flyweight<MessageFormat> GetFormatImpl() const = 0;
			virtual void AssignUnchecked(const Message &rhs) = 0;
			virtual void AssignUnchecked(Message &&rhs) = 0;
	};

	inline std::chrono::steady_clock::duration Message::GetStreamTimestamp() const
	{
		return mStreamTimestamp;
	}

	inline void Message::SetStreamTimestamp(std::chrono::steady_clock::duration timestamp)
	{
		mStreamTimestamp = timestamp;
	}
}

#endif

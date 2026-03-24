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

#ifndef Kros_Aux_Media_Message_hpp
#define Kros_Aux_Media_Message_hpp

#include <chrono>
#include <Kros/Utils/cloneable.hpp>
#include <Kros/Utils/Poly/poly_flyweight.hpp>

#include "MediaTimestampInfo.hpp"
#include "MessageFormat.hpp"

namespace Kros::Aux::Media
{
	namespace detail
	{
		class Pipe;
	}

	//! \brief Base class of all units of communication within a media stream.
	class Message :
		public Utils::cloneable<Message>
	{
		friend detail::Pipe;

		public:
			virtual ~Message() = default;

			/*!
				\brief Get the timestamp information of the completed message relative to the start of the observable portion of the media.

				\return The timestamp information of the completed message relative to the start of the observable portion of the media.
			*/
			MediaTimestampInfo GetMediaTimestampInfo() const;

			void SetMediaTimestampInfo(MediaTimestampInfo timestampInfo);
			void SetMediaTimestampInfo(bool isAbsolute, std::chrono::steady_clock::duration timestamp);

			/*!
				\brief Get the timestamp at which the complete effects of the message should be output.

				The target output timestamp is when a perfect zero-latency pipeline would output the complete effects of the message.

				If playback is always forward at 100% speed, this will increase at the same rate as the media timestamp.
				This timestamp should only be altered if an intentional delay (e.g. a broadcast delay) is being inserted.

				\return The timestamp at which the complete effects of the message should be output.
			*/
			std::chrono::steady_clock::time_point GetTargetOutputTimestamp() const;
			void SetTargetOutputTimestamp(std::chrono::steady_clock::time_point timestamp);

			/*!
				\brief Get the timestamp at which this message was last read from a stream.

				\return The timestamp at which this message was last read from a stream.
			*/
			std::chrono::steady_clock::time_point GetOutputTimestamp() const;

			/*!
				\brief Get the difference between the output timestamp and the target output timestamp.

				\return The difference between the output timestamp and the target output timestamp.
			*/
			std::chrono::steady_clock::duration GetLatency() const;

			// TODO: Real Timestamp (i.e. UTC/TAI)
			// TODO: Frame Exposure Timing Information
		protected:
			Message() = default;
			Message(const Message &other) = default;
			Message(Message &&other) = default;

			Message &operator =(const Message &message) = default;
			Message &operator =(Message &&message) = default;
		private:
			MediaTimestampInfo mMediaTimestampInfo;
			std::chrono::steady_clock::time_point mTargetOutputTimestamp;
			std::chrono::steady_clock::time_point mOutputTimestamp;

			virtual Utils::poly_flyweight<MessageFormat> GetFormatImpl() const = 0;

			void SetOutputTimestamp(std::chrono::steady_clock::time_point timestamp);
	};

	inline MediaTimestampInfo Message::GetMediaTimestampInfo() const
	{
		return mMediaTimestampInfo;
	}

	inline void Message::SetMediaTimestampInfo(MediaTimestampInfo timestampInfo)
	{
		mMediaTimestampInfo = timestampInfo;
	}

	inline void Message::SetMediaTimestampInfo(bool isAbsolute, std::chrono::steady_clock::duration timestamp)
	{
		SetMediaTimestampInfo(MediaTimestampInfo(isAbsolute, timestamp));
	}

	inline std::chrono::steady_clock::time_point Message::GetTargetOutputTimestamp() const
	{
		return mTargetOutputTimestamp;
	}

	inline void Message::SetTargetOutputTimestamp(std::chrono::steady_clock::time_point timestamp)
	{
		mTargetOutputTimestamp = timestamp;
	}

	inline std::chrono::steady_clock::time_point Message::GetOutputTimestamp() const
	{
		return mOutputTimestamp;
	}

	inline void Message::SetOutputTimestamp(std::chrono::steady_clock::time_point timestamp)
	{
		mOutputTimestamp = timestamp;
	}

	inline std::chrono::steady_clock::duration Message::GetLatency() const
	{
		return mOutputTimestamp - mTargetOutputTimestamp;
	}
}

#endif

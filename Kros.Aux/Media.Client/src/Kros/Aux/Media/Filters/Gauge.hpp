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

#ifndef Kros_Aux_Media_Filters_Gauge_hpp
#define Kros_Aux_Media_Filters_Gauge_hpp

#include <atomic>
#include <thread>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/frequency.hpp>
#include <boost/units/systems/si/time.hpp>

#include "Kros/Aux/Media/Filter.hpp"
#include "Kros/Aux/Media/StreamFormat.hpp"

namespace Kros::Aux::Media::Filters
{
	//! \brief A passthrough Node that measures frame rate and latency.
	class Gauge :
		public Filter
	{
		public:
			using Duration = boost::units::quantity<boost::units::si::time>;
			using Frequency = boost::units::quantity<boost::units::si::frequency>;

			Gauge();

			bool GetIsFormatSupported(const StreamFormat &format) const;
			Frequency GetVideoFrameRate() const;
			Duration GetVideoLatency() const;
		private:
			//std::atomic_bool mContinueStreaming;
			//std::thread mThread;

			std::atomic<double> mVideoFrameRateInHz;
			std::atomic<double> mVideoLatencyInS;

			std::chrono::steady_clock::time_point mLastVideoFrameTargetTimestamp;

			virtual void HandleOpen(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output) override final;
			//void HandleThread(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output);
			void Consume(Utils::poly_any<Message> message, OutStream &output);
	};

	inline Gauge::Frequency Gauge::GetVideoFrameRate() const
	{
		return double(mVideoFrameRateInHz)*boost::units::si::hertz;
	}

	inline Gauge::Duration Gauge::GetVideoLatency() const
	{
		return double(mVideoLatencyInS)*boost::units::si::seconds;
	}
}

#endif

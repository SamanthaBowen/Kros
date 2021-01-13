#ifndef Unicorn_Aux_Media_Filters_Gauge_hpp
#define Unicorn_Aux_Media_Filters_Gauge_hpp

#include <atomic>
#include <thread>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/frequency.hpp>
#include <boost/units/systems/si/time.hpp>

#include "Unicorn/Aux/Media/Filter.hpp"
#include "Unicorn/Aux/Media/StreamFormat.hpp"

namespace Unicorn::Aux::Media::Filters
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

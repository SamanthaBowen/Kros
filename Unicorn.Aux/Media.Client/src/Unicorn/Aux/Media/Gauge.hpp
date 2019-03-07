#ifndef Unicorn_Aux_Media_Gauge_hpp
#define Unicorn_Aux_Media_Gauge_hpp

#include <atomic>
#include <thread>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/frequency.hpp>
#include <boost/units/systems/si/time.hpp>

#include "Filter.hpp"
#include "StreamFormat.hpp"

namespace Unicorn::Aux::Media
{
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
			std::atomic_bool mContinueStreaming;
			std::thread mThread;

			std::atomic<double> mVideoFrameRateInHz;
			std::atomic<double> mVideoLatencyInS;

			virtual void HandleOpen(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output) override final;
			void HandleThread(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output);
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

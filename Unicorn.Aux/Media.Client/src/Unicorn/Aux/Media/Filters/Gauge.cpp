#include "Gauge.hpp"

#include "Unicorn/Aux/Media/Control/EndOfStream.hpp"
#include "Unicorn/Aux/Media/Control/FormatChange.hpp"
#include "Unicorn/Aux/Media/Video/Frame.hpp"
#include "Unicorn/Aux/Media/Video/IntraframeFormat.hpp"

using namespace std;
using namespace std::chrono;
using namespace boost::units;

using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Control;
using namespace Unicorn::Aux::Media::Filters;

Gauge::Gauge() :
	mVideoFrameRateInHz(0),
	mVideoLatencyInS(0)
{
}

bool Gauge::GetIsFormatSupported(const StreamFormat &format) const
{
	const bool supportsVideoFormat =
		dynamic_cast<const Video::IntraframeFormat *>(&(const StreamFormat &)(format.GetElementFormat(Element::Video)));

	return supportsVideoFormat;
}

void Gauge::HandleOpen(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output)
{
	mContinueStreaming = true;
	mThread = thread(&Gauge::HandleThread, this, move(input), move(output));
}

void Gauge::HandleThread(std::unique_ptr<InStream> input, std::unique_ptr<OutStream> output)
{
	steady_clock::time_point lastVideoFrameTargetTimestamp = steady_clock::now();

	while (mContinueStreaming)
	{
		auto message = input->Read();

		if (const auto frame = dynamic_cast<const Video::Frame *>(&*message))
		{
			const auto targetTimestamp = frame->GetTargetOutputTimestamp();
			const auto interval = targetTimestamp - exchange(lastVideoFrameTargetTimestamp, targetTimestamp);

			mVideoFrameRateInHz =
				(1.0/duration_cast<duration<double>>(interval).count());
			mVideoLatencyInS = duration_cast<duration<double>>(frame->GetOutputTimestamp() - targetTimestamp).count();
		}
		else if (const auto formatChange = dynamic_cast<const FormatChange *>(&*message))
		{
			if (!GetIsFormatSupported(formatChange->GetStreamFormat()))
				throw logic_error("Gauge does not support the new stream format.");
		}
		else if (const auto eos = dynamic_cast<const EndOfStream *>(&*message))
			mContinueStreaming = false;

		output->Write(move(message));
	}
}

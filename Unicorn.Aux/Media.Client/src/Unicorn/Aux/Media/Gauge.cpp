#include "Gauge.hpp"

#include "EndOfStream.hpp"
#include "FormatChange.hpp"
#include "Video/Frame.hpp"
#include "Video/IntraframeFormat.hpp"

using namespace std;
using namespace std::chrono;
using namespace boost::units;
using namespace Unicorn::Aux::Media;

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
		input->TryReadAny
		(
			[this, &output, &lastVideoFrameTargetTimestamp](const Message &in)
			{
				if (const auto inFrame = dynamic_cast<const Video::Frame *>(&in))
				{
					const auto targetTimestamp = inFrame->GetTargetOutputTimestamp();
					const auto interval = targetTimestamp - exchange(lastVideoFrameTargetTimestamp, targetTimestamp);

					mVideoFrameRateInHz =
						(1.0/duration_cast<duration<double>>(interval).count());
					mVideoLatencyInS = duration_cast<duration<double>>(inFrame->GetOutputTimestamp() - targetTimestamp).count();
				}
				else if (const auto inF = dynamic_cast<const FormatChange *>(&in))
				{
					if (!GetIsFormatSupported(inF->GetStreamFormat()))
						throw logic_error("Gauge does not support the new stream format.");
				}
				else if (const auto eos = dynamic_cast<const EndOfStream *>(&in))
					mContinueStreaming = false;

				output->Write(in);
			}
		);
	}
}

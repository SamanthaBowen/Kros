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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "Gauge.hpp"

#include "Kros/Aux/Media/Control/EndOfStream.hpp"
#include "Kros/Aux/Media/Control/FormatChange.hpp"
#include "Kros/Aux/Media/Video/Frame.hpp"
#include "Kros/Aux/Media/Video/IntraframeFormat.hpp"

using namespace std;
using namespace std::chrono;
using namespace std::placeholders;

using namespace boost::units;
using namespace Kros::Utils;

using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Control;
using namespace Kros::Aux::Media::Filters;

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

void Gauge::HandleOpen(std::unique_ptr<InStream> input, unique_ptr<OutStream> output)
{
	//mContinueStreaming = true;

	mLastVideoFrameTargetTimestamp = steady_clock::now();

	input->SetConsumerForAll
	(
		[this, output { move(output) }](auto message)
		{
			Consume(move(message), *output);
		}
	);

	//mThread = thread(&Gauge::HandleThread, this, move(input), move(output));
}

/*
void Gauge::HandleThread(std::unique_ptr<InStream> input, unique_ptr<OutStream> output)
{
	while (mContinueStreaming)
		Consume(input->Read(), *output);
}
*/

void Gauge::Consume(poly_any<Message> message, OutStream &output)
{
	if (const auto frame = dynamic_cast<const Video::Frame *>(&*message))
	{
		const auto targetTimestamp = frame->GetTargetOutputTimestamp();
		const auto interval = targetTimestamp - exchange(mLastVideoFrameTargetTimestamp, targetTimestamp);

		mVideoFrameRateInHz =
			(1.0/duration_cast<duration<double>>(interval).count());
		mVideoLatencyInS = duration_cast<duration<double>>(frame->GetOutputTimestamp() - targetTimestamp).count();
	}
	else if (const auto formatChange = dynamic_cast<const FormatChange *>(&*message))
	{
		if (!GetIsFormatSupported(formatChange->GetStreamFormat()))
			throw logic_error("Gauge does not support the new stream format.");
	}
	//else if (const auto eos = dynamic_cast<const EndOfStream *>(&*message))
	//	mContinueStreaming = false;

	output.Write(move(message));
}

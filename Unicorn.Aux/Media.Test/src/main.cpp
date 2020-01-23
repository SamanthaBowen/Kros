#include <algorithm>
#include <fstream>
#include <iostream>

#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>

#include "Unicorn/Aux/Media/Filters/Gauge.hpp"
#include "Unicorn/Aux/Media/Filters/Queue.hpp"
#include "Unicorn/Aux/Media/Sources/V4lSource.hpp"
#include "Unicorn/Aux/Media/Control/EndOfStream.hpp"
#include "Unicorn/Aux/Media/Video/IntraframeFormat.hpp"
#include "Unicorn/Aux/Media/Video/Frame.hpp"
#include "Unicorn/Aux/Media/Video/FrameFormat.hpp"
#include "Unicorn/Aux/Media/Video/Codecs/OpencvCodec.hpp"

using namespace std;
using namespace std::chrono;
using namespace boost::units;
using namespace cv;
using namespace Unicorn::Aux::Graphics::Colors;

using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Control;
using namespace Unicorn::Aux::Media::Filters;
using namespace Unicorn::Aux::Media::Sources;

namespace
{
	bool TrySetFormats(V4lSource &source)
	{
		return false;
	}

	template <typename T0, typename... TR>
	bool TrySetFormats(V4lSource &source, const T0& format0, const TR&... formatsR)
	{
		if (source.TrySetFormat(format0))
			return true;
		else
			return TrySetFormats(source, formatsR...);
	}

	constexpr Video::IntraframeFormat::Frequency Fps(int32_t fps)
	{
		return Video::IntraframeFormat::Frequency::from_value(fps);
	}
}

int main()
{
	const string windowName = "Unicorn Aux Media Test";

	V4lSource source("/dev/video0");
	Video::Codecs::OpencvCodec codec;
	Gauge gauage;

	if
	(
		!TrySetFormats
		(
			source,
			Video::IntraframeFormat(Video::FrameFormat::GetMjpegFormat({ 1280, 720 }, IccProfile::GetSrgbProfile()), Fps(60)),
			Video::IntraframeFormat(Video::FrameFormat::GetMjpegFormat({ 1280, 720 }, IccProfile::GetSrgbProfile()), Fps(30)),
			Video::IntraframeFormat(Video::FrameFormat::GetMjpegFormat({ 1280, 720 }, IccProfile::GetSrgbProfile()))
		)
	)
		throw invalid_argument("Frame Format not supported.");

	const auto sourceStreamFormat = dynamic_cast<const Video::IntraframeFormat &>(source.GetFormat().get());
	const auto sourceFrameFormat = sourceStreamFormat.GetFrameFormat();
	const auto sourceFramerate = sourceStreamFormat.GetNominalFramerate();
	const auto opencvFrameFormat = codec.GetConvertedFormat(sourceFrameFormat);

	if (sourceFramerate)
	{
		if (sourceFramerate->value().denominator() == 1)
			cout << sourceFramerate->value().numerator()  << " FPS" << endl;
		else
			cout << sourceFramerate->value().numerator() << "/" << sourceFramerate->value().denominator() << " FPS" << endl;
	}
	else
		cout << "No Nominal Framerate" << endl;

	namedWindow(windowName);
	startWindowThread();

	const auto stream = make_shared<Queue>(4)->Open(gauage.Connect(codec.Connect(make_shared<Queue>(4)->Connect(source))));

	size_t frameCount = 0;

	bool streaming = true;
	do
	{
		const auto message = stream->Read();

		if (const auto eos = dynamic_cast<const EndOfStream *>(&*message))
		{
			streaming = false;
		}
		else if (const auto frame = dynamic_cast<const Video::Frame *>(&*message))
		{
			const auto resolution = frame->GetFormat().get().GetImageFormat().GetResolution();
			const auto &plane = frame->GetMonoCenterImage().GetPlane(0);
			Mat mat(Y(resolution), X(resolution), CV_8UC3);

			const auto planeData = (const uint8_t *)(plane.Buffer.data());
			copy(planeData, planeData + plane.Buffer.size(), mat.data);

			imshow(windowName, mat);
			waitKey(1);

			++frameCount;

			if ((frameCount % 30) == 0)
			{
				cout << "Framerate: " << gauage.GetVideoFrameRate()/si::hertz << " fps" << endl;
				cout << "Latency:   " << duration_cast<duration<double>>(frame->GetLatency()).count() << " s" << endl;
			}
		}
	}
	while (streaming);
}

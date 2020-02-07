#include <algorithm>
#include <fstream>
#include <iostream>

#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>

#include "Unicorn/Aux/Media/Filters/Gauge.hpp"
#include "Unicorn/Aux/Media/Filters/Queue.hpp"
#include "Unicorn/Aux/Media/Sinks/NullSink.hpp"
#include "Unicorn/Aux/Media/Sources/V4lSource.hpp"
#include "Unicorn/Aux/Media/Control/EndOfStream.hpp"
#include "Unicorn/Aux/Media/Video/IntraframeFormat.hpp"
#include "Unicorn/Aux/Media/Video/Frame.hpp"
#include "Unicorn/Aux/Media/Video/FrameFormat.hpp"
#include "Unicorn/Aux/Media/Video/Codecs/OpencvCodec.hpp"
#include "Unicorn/Aux/Media/Video/Codecs/StereoCodec.hpp"
#include "Unicorn/Aux/Media/Video/Codecs/UnicornCodec.hpp"
#include "Unicorn/Aux/Media/Video/Filters/StereoLabeler.hpp"
#include "Unicorn/Aux/Media/Video/Nodes/StereoSplitter.hpp"

using namespace std;
using namespace std::chrono;
using namespace boost::units;
using namespace cv;
using namespace Unicorn::Aux::Graphics::Colors;

using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Control;
using namespace Unicorn::Aux::Media::Filters;
using namespace Unicorn::Aux::Media::Sinks;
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
	const auto queue0 = make_shared<Queue>(4);
	Video::Filters::StereoLabeler stereoLabler(Video::ImageStereoEncoding::SideBySideLeftRight);
	Video::Codecs::OpencvCodec ocvCodec;
	Video::Codecs::StereoCodec stereoCodec
	(
		Video::StereoEncoding { Video::ImageStereoEncoding::WholeLeft, Video::ImageStereoEncoding::WholeRight }
	);
	Gauge gauage;
	const auto queue1 = make_shared<Queue>(4);
	Video::Nodes::StereoSplitter splitter(Video::StereoChannelSet::Stereo);
	NullSink nullSink;

	if
	(
		!TrySetFormats
		(
			source,
			Video::IntraframeFormat(Video::FrameFormat::GetFormat(Video::ImageEncoding::YUYV, { 2560, 720 }, IccProfile::GetSrgbProfile()), Fps(60)),
			Video::IntraframeFormat(Video::FrameFormat::GetFormat(Video::ImageEncoding::YUYV, { 1280, 720 }, IccProfile::GetSrgbProfile()), Fps(60)),
			Video::IntraframeFormat(Video::FrameFormat::GetFormat(Video::ImageEncoding::YUYV, { 1280, 720 }, IccProfile::GetSrgbProfile()), Fps(30)),
			Video::IntraframeFormat(Video::FrameFormat::GetFormat(Video::ImageEncoding::YUYV, { 1280, 720 }, IccProfile::GetSrgbProfile()))
		)
	)
		throw invalid_argument("Frame Format not supported.");

	const auto sourceStreamFormat = dynamic_cast<const Video::IntraframeFormat &>(source.GetFormat().get());
	const auto sourceFrameFormat = sourceStreamFormat.GetFrameFormat();
	const auto sourceFramerate = sourceStreamFormat.GetNominalFramerate();
	const auto opencvFrameFormat = ocvCodec.GetConvertedFormat(sourceFrameFormat);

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

	auto stereoSourcePin =
		queue1->Connect
		(
			gauage.Connect
			(
				stereoCodec.Connect(ocvCodec.Connect(stereoLabler.Connect(queue0->Connect(source))))
			)
		);
	const auto &splitSources = splitter.Connect(stereoSourcePin);

	const auto stream = splitSources.at(Video::StereoChannel::Left)->Open();
	nullSink.Connect(*splitSources.at(Video::StereoChannel::Right));
	/*
	nullSink.Connect(*splitSources.at(Video::StereoChannel::Left));
	const auto stream = splitSources.at(Video::StereoChannel::Right)->Open();
	*/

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
			const auto &plane = frame->GetImage(0).GetPlane(0);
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

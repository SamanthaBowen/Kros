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

#include <algorithm>
#include <fstream>
#include <iostream>

#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>

#include "Kros/Aux/Media/Filters/Gauge.hpp"
#include "Kros/Aux/Media/Filters/Queue.hpp"
#include "Kros/Aux/Media/Sinks/NullSink.hpp"
#include "Kros/Aux/Media/Sources/V4lSource.hpp"
#include "Kros/Aux/Media/Control/EndOfStream.hpp"
#include "Kros/Aux/Media/Video/IntraframeFormat.hpp"
#include "Kros/Aux/Media/Video/Frame.hpp"
#include "Kros/Aux/Media/Video/FrameFormat.hpp"
#include "Kros/Aux/Media/Video/Codecs/OpencvCodec.hpp"
#include "Kros/Aux/Media/Video/Codecs/StereoCodec.hpp"
#include "Kros/Aux/Media/Video/Codecs/KrosCodec.hpp"
#include "Kros/Aux/Media/Video/Filters/OpticsCorrector.hpp"
#include "Kros/Aux/Media/Video/Filters/StereoLabeler.hpp"
#include "Kros/Aux/Media/Video/Nodes/StereoSplitter.hpp"

using namespace std;
using namespace std::chrono;
using namespace boost::units;
using namespace cv;
using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Control;
using namespace Kros::Aux::Media::Filters;
using namespace Kros::Aux::Media::Sinks;
using namespace Kros::Aux::Media::Sources;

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

	bool TrySetSupportedFormats(V4lSource &source, uint32_t width, uint32_t height, optional<Video::IntraframeFormat::Frequency> framerate)
	{
		if (framerate)
		{
			return
				TrySetFormats
				(
					source,
					Video::IntraframeFormat(Video::FrameFormat::GetYuyvFormat({ width, height }, IccProfile::GetSrgbProfile()), *framerate),
					Video::IntraframeFormat(Video::FrameFormat::GetUyvyFormat({ width, height }, IccProfile::GetSrgbProfile()), *framerate),
					Video::IntraframeFormat(Video::FrameFormat::GetMjpegFormat({ width, height }, IccProfile::GetSrgbProfile()), *framerate)
				);
		}
		else
		{
			return
				TrySetFormats
				(
					source,
					Video::IntraframeFormat(Video::FrameFormat::GetYuyvFormat({ width, height }, IccProfile::GetSrgbProfile())),
					Video::IntraframeFormat(Video::FrameFormat::GetUyvyFormat({ width, height }, IccProfile::GetSrgbProfile())),
					Video::IntraframeFormat(Video::FrameFormat::GetMjpegFormat({ width, height }, IccProfile::GetSrgbProfile()))
				);
		}
	}

	bool TrySetSupportedFormats(V4lSource &source, optional<Video::IntraframeFormat::Frequency> framerate)
	{
		return
			TrySetSupportedFormats(source, 2560, 720, *framerate) or
			TrySetSupportedFormats(source, 1920, 1080, *framerate) or
			TrySetSupportedFormats(source, 1280, 720, *framerate) or
			TrySetSupportedFormats(source, 612, 460, *framerate);
	}

	bool TrySetSupportedFormats(V4lSource &source)
	{
		return
			TrySetSupportedFormats(source, Fps(60)) or
			TrySetSupportedFormats(source, Fps(30)) or
			TrySetSupportedFormats(source, nullopt);
	}

	void SetSupportedFormat(V4lSource &source)
	{
		if (!TrySetSupportedFormats(source))
			throw invalid_argument("Frame Format not supported.");
	}

	bool ProcessMessage(string windowName, const unique_ptr<InStream> &stream)
	{
		const auto message = stream->Read();

		if (const auto eos = dynamic_cast<const EndOfStream *>(&*message))
			return false;
		else if (const auto frame = dynamic_cast<const Video::Frame *>(&*message))
		{
			const auto resolution = frame->GetFormat()->GetImageFormat().get().GetResolution();
			const auto& plane = frame->GetImage(0).GetPlane(0);
			Mat mat(Y(resolution), X(resolution), CV_8UC3);

			const auto planeData = (const uint8_t *)(plane.Buffer.data());
			copy(planeData, planeData + plane.Buffer.size(), mat.data);

			imshow(windowName, mat);
			waitKey(1);

			//++frameCount;

			/*
			if ((frameCount % 30) == 0)
			{
				cout << "Framerate: " << gauage.GetVideoFrameRate()/si::hertz << " fps" << endl;
				cout << "Latency:   " << duration_cast<duration<double>>(frame->GetLatency()).count() << " s" << endl;
			}
			*/
		}

		return true;
	}

	Video::Optics::FrameOpticalState GetTestOpticalState()
	{
		return Video::Optics::FrameOpticalState::FromStereolabsConfigFile("RlCamera-Stereolabs.conf");
	}
}

int main()
{
	const auto source = make_shared<V4lSource>("/dev/video2");
	const auto queue0 = make_shared<Queue>(4);
	const auto stereoLabler = make_shared<Video::Filters::StereoLabeler>(Video::ImageStereoEncoding::SideBySideLeftRight);
	const auto ocvCodec = make_shared<Video::Codecs::OpencvCodec>();
	const auto stereoCodec =
		make_shared<Video::Codecs::StereoCodec>
		(
			Video::StereoEncoding { Video::ImageStereoEncoding::WholeLeft, Video::ImageStereoEncoding::WholeRight }
		);
	const auto opticsCorrector = make_shared<Video::Filters::OpticsCorrector>(GetTestOpticalState(), false);
	const auto gauage = make_shared<Gauge>();
	const auto queue1 = make_shared<Queue>(4);
	const auto splitter = make_shared<Video::Nodes::StereoSplitter>(Video::StereoChannelSet::Stereo);
	//NullSink nullSink;

	SetSupportedFormat(*source);

	const auto sourceStreamFormat = dynamic_cast<const Video::IntraframeFormat &>(source->GetFormat().get());
	const auto sourceFrameFormat = sourceStreamFormat.GetFrameFormat();
	const auto sourceFramerate = sourceStreamFormat.GetNominalFramerate();
	const auto opencvFrameFormat = ocvCodec->GetConvertedFormat(sourceFrameFormat);

	if (sourceFramerate)
	{
		if (sourceFramerate->value().denominator() == 1)
			cout << sourceFramerate->value().numerator()  << " FPS" << endl;
		else
			cout << sourceFramerate->value().numerator() << "/" << sourceFramerate->value().denominator() << " FPS" << endl;
	}
	else
		cout << "No Nominal Framerate" << endl;

	auto stereoSourcePin =
		queue1->Connect
		(
			gauage->Connect
			(
				//stereoCodec->Connect(ocvCodec->Connect(stereoLabler->Connect(queue0->Connect(source))))
				//stereoCodec->Connect(opticsCorrector->Connect(ocvCodec->Connect(stereoLabler->Connect(source))))
				opticsCorrector->Connect(stereoCodec->Connect(ocvCodec->Connect(stereoLabler->Connect(queue0->Connect(source)))))
			)
		);
	const auto &splitSources = splitter->Connect(stereoSourcePin);

	//auto centerStream = splitSources.at(Video::StereoChannel::Center)->Open();
	auto leftStream = splitSources.at(Video::StereoChannel::Left)->Open();
	auto rightStream = splitSources.at(Video::StereoChannel::Right)->Open();
	//nullSink.Connect(splitSources.at(Video::StereoChannel::Left));
	//nullSink.Connect(splitSources.at(Video::StereoChannel::Right));

	constexpr auto centerWindowName = "Kros Aux Media Test: Center";
	constexpr auto leftWindowName = "Kros Aux Media Test: Left";
	constexpr auto rightWindowName = "Kros Aux Media Test: Right";
	//namedWindow(centerWindowName);
	namedWindow(leftWindowName);
	namedWindow(rightWindowName);
	startWindowThread();

	//size_t frameCount = 0;
	bool streaming = true;

	while (streaming)
	{
		//streaming &= ProcessMessage(centerWindowName, centerStream);
		streaming &= ProcessMessage(leftWindowName, leftStream);
		streaming &= ProcessMessage(rightWindowName, rightStream);
	}
}

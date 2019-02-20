#include <fstream>
#include <iostream>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>

#include "Unicorn/Aux/Media/EndOfStream.hpp"
#include "Unicorn/Aux/Media/Pool.hpp"
#include "Unicorn/Aux/Media/V4lSource.hpp"
#include "Unicorn/Aux/Media/Video/IntraframeFormat.hpp"
#include "Unicorn/Aux/Media/Video/Frame.hpp"
#include "Unicorn/Aux/Media/Video/FrameFormat.hpp"

using namespace std;
using namespace cv;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Aux::Media;

int main()
{
	const string windowName = "Unicorn Aux Media Test";

	V4lSource source("/dev/video0");

	const auto frameFormat = Video::FrameFormat::GetMjpegFormat({ 1280, 720 }, IccProfile::GetSrgbProfile());

	// TODO: DV Timing?

	if (!source.TrySetFormat(Video::IntraframeFormat(frameFormat)))
		throw invalid_argument("Frame Format not supported.");

	namedWindow(windowName);
	startWindowThread();

	const auto stream = source.OpenRead(Pool<Video::Frame>(frameFormat, 4), Pool<EndOfStream>(EndOfStream::Format(), 1));
	size_t frameCount = 0;

	bool streaming = true;
	do
	{
		stream->TryReadAny
		(
			[windowName, &streaming, &frameCount]
			(const Message &message)
			{
				if (const auto eos = dynamic_cast<const EndOfStream *>(&message))
				{
					streaming = false;
				}
				else if (const auto frame = dynamic_cast<const Video::Frame *>(&message))
				{
					const auto &plane = frame->GetBuffer().GetPlane(0);
					imshow(windowName, imdecode(_InputArray((const char *)(plane.GetData()), plane.GetDataSize()), ImreadModes::IMREAD_COLOR));
					//imshow(windowName, _InputArray((const char *)(plane.GetData()), plane.GetDataSize()));
					waitKey(1);

					++frameCount;
				}
			}
		);
	}
	while (streaming);
}

#include <algorithm>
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
#include "Unicorn/Aux/Media/OpencvCodec.hpp"

using namespace std;
using namespace cv;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Aux::Media;

int main()
{
	try
	{
		const string windowName = "Unicorn Aux Media Test";

		V4lSource source("/dev/video0");
		OpencvCodec codec;

		const auto sourceFrameFormat = Video::FrameFormat::GetMjpegFormat({ 1280, 720 }, IccProfile::GetSrgbProfile());
		const auto opencvFrameFormat = codec.GetConvertedFormat(sourceFrameFormat);

		// TODO: DV Timing?

		if (!source.TrySetFormat(Video::IntraframeFormat(sourceFrameFormat)))
			throw invalid_argument("Frame Format not supported.");

		namedWindow(windowName);
		startWindowThread();

		const auto stream = codec.OpenRead(source.OpenRead());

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
						const auto resolution = frame->GetFormat().get().GetBufferFormat().GetResolution();
						const auto &plane = frame->GetBuffer().GetPlane(0);
						Mat mat(Y(resolution), X(resolution), CV_8UC3);

						const auto planeData = (const uint8_t *)(plane.GetData());
						copy(planeData, planeData + plane.GetDataSize(), mat.data);

						imshow(windowName, mat);
						waitKey(1);

						++frameCount;
					}
				}
			);
		}
		while (streaming);
	}
	catch (const exception &ex)
	{
		cerr << "Exception: " << ex.what() << endl;
		throw;
	}
}

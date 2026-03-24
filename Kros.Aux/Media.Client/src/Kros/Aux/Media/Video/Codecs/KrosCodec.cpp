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

#include "KrosCodec.hpp"

#include <algorithm>

#include "Kros/Aux/Media/Video/IntraframeFormat.hpp"

using namespace std;

using namespace Kros::Utils;

using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Video;
using namespace Kros::Aux::Media::Video::Codecs;

poly_flyweight<StreamFormat> KrosCodec::GetConvertedFormat(const poly_flyweight<StreamFormat> &inputFormat) const
{
	if (const auto inputFormatIf = dynamic_cast<const Video::IntraframeFormat *>(&(inputFormat.get())))
		return Video::IntraframeFormat(GetConvertedFormat(inputFormatIf->GetFrameFormat()));
	else
		throw invalid_argument("Input stream format not supported by this codec.");
}

poly_flyweight<Frame::Format> KrosCodec::GetConvertedFormat(const poly_flyweight<Frame::Format> &inputFormat) const
{
	const Frame::Format& inputFrameFormat = inputFormat;
	const ImageFormat& inputImageFormat = inputFrameFormat.GetImageFormat();
	const auto inputImageEncoding = inputImageFormat.GetEncoding();

	if
	(
		(
			inputImageEncoding == Video::ImageEncoding::UYVY or
			inputImageEncoding == Video::ImageEncoding::YUYV
		) and
		(inputImageFormat.GetPlanes().size() == 1)
	)
	{
		return
			Video::Frame::Format
			(
				inputFrameFormat.GetStereoFormat(),
				Video::ImageFormat::GetFormat
				(
					ImageEncoding::B8G8R8,
					inputImageFormat.GetResolution(),
					inputImageFormat.GetColorspace(),
					inputImageFormat.GetAlphaBlending()
				)
			);
	}
	else
		throw invalid_argument("Input frame format not supported by this codec.");
}

void KrosCodec::Convert(Frame &&in, Frame &out)
{
	const auto imageCount = in.GetImages().size();

	for (size_t imageIndex = 0; imageIndex < imageCount; ++imageIndex)
	{
		auto &inImage = in.GetImage(imageIndex);
		auto &outImage = out.GetImage(imageIndex);
		const auto inImageEncoding = inImage.GetFormat().get().GetEncoding();
		
		switch (inImageEncoding)
		{
			case ImageEncoding::UYVY:
			case ImageEncoding::YUYV:
				ConvertYuv422(move(inImage), outImage, MacropixelImageEncoding(inImageEncoding));
				break;
			default:
				throw invalid_argument("Input image encoding not supported by this codec.");
		}
	}
}

namespace
{
	Bgr<uint8_t> ToBgr(uint8_t y, int8_t u, int8_t v)
	{
		// TODO: Do actual calculations.
		return Bgr<uint8_t>(y, y, y);
	}
}

void KrosCodec::ConvertYuv422(Image&& in, Image& out, MacropixelImageEncoding inEncoding)
{
	// NOTE: This only converts correctly to encodings with 3 bytes per pixel.

	const auto &inPlane = in.GetPlane(0);
	const auto inResolution = in.GetFormat().get().GetResolution();
	const auto outResolution = out.GetFormat().get().GetResolution();
	const size_t outDataSize = 3 * X(outResolution)*Y(outResolution);

	const auto &inPlaneBuffer = inPlane.Buffer;

	auto &outPlaneBuffer = out.GetPlane(0).Buffer;
	outPlaneBuffer = mBufferPool.Allocate(outDataSize);

	size_t y0Offset;
	size_t y1Offset;
	size_t uOffset;
	size_t vOffset;

	switch (inEncoding)
	{
		case MacropixelImageEncoding::UYVY:
			uOffset = 0;
			y0Offset = 1;
			vOffset = 2;
			y0Offset = 3;
			break;
		case MacropixelImageEncoding::YUYV:
		default:
			y0Offset = 0;
			uOffset = 1;
			y1Offset = 2;
			vOffset = 3;
			break;
	}

	for (size_t macropixelIndex = 0; macropixelIndex < X(outResolution)*Y(outResolution)/2; ++macropixelIndex)
	{
		uint8_t y0 = uint8_t(inPlaneBuffer[(macropixelIndex * 4) + y0Offset]);
		uint8_t y1 = uint8_t(inPlaneBuffer[(macropixelIndex * 4) + y1Offset]);
		int8_t u = int8_t(inPlaneBuffer[(macropixelIndex * 4) + uOffset]);
		int8_t v = int8_t(inPlaneBuffer[(macropixelIndex * 4) + vOffset]);

		*(Bgr<uint8_t> *)(&outPlaneBuffer[(macropixelIndex * 6) + 0]) = ToBgr(y0, u, v);
		*(Bgr<uint8_t> *)(&outPlaneBuffer[(macropixelIndex * 6) + 3]) = ToBgr(y1, u, v);
	}
}

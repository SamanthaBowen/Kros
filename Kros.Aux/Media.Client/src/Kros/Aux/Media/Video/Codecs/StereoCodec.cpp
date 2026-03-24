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

#include "StereoCodec.hpp"

#include "Kros/Aux/Media/Video/IntraframeFormat.hpp"
#include "Kros/Aux/Media/Video/PixelImageEncoding.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::Utils;

using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Video;
using namespace Kros::Aux::Media::Video::Codecs;

StereoCodec::StereoCodec(StereoEncoding encoding) :
	mEncoding(encoding)
{
}

poly_flyweight<StreamFormat> StereoCodec::GetConvertedFormat(const poly_flyweight<StreamFormat>& inputFormat) const
{
	if (const auto inputFormatIf = dynamic_cast<const Video::IntraframeFormat *>(&(inputFormat.get())))
		return Video::IntraframeFormat(GetConvertedFormat(inputFormatIf->GetFrameFormat()));
	else
		throw invalid_argument("Input stream format not supported by this codec.");
}

poly_flyweight<Frame::Format> StereoCodec::GetConvertedFormat(const poly_flyweight<Frame::Format>& inputFormat) const
{
	const Frame::Format& inputFrameFormat = inputFormat;
	const auto& inputStereoFormat = inputFrameFormat.GetStereoFormat();
	const ImageFormat& inputImageFormat = inputFrameFormat.GetImageFormat();
	const auto& inputImageEncoding = inputImageFormat.GetEncoding();

	vec<size_t, 2> outputImageResolution = { 0, 0 };

	if (const auto inputImageEncodingInfo = PixelImageEncodingInfo::TryGet(inputImageEncoding))
	{
		std::vector<ImageStereoFormat> imageFormats;
		imageFormats.reserve(mEncoding.GetImageCount());

		for (size_t i = 0; i < mEncoding.GetImageCount(); ++i)
		{
			const auto& imageEncoding = mEncoding.GetImageEncoding(i);

			switch (imageEncoding)
			{
				case ImageStereoEncoding::WholeCenter:
				{
					const auto resolution = inputStereoFormat.GetResolution(StereoChannel::Center);

					X(outputImageResolution) = max(X(outputImageResolution), X(resolution));
					Y(outputImageResolution) = max(Y(outputImageResolution), Y(resolution));

					imageFormats.emplace_back(resolution, imageEncoding);
				}
					break;
				case ImageStereoEncoding::WholeLeft:
				{
					const auto resolution = inputStereoFormat.GetResolution(StereoChannel::Left);

					X(outputImageResolution) = max(X(outputImageResolution), X(resolution));
					Y(outputImageResolution) = max(Y(outputImageResolution), Y(resolution));

					imageFormats.emplace_back(resolution, imageEncoding);
				}
					break;
				case ImageStereoEncoding::WholeRight:
				{
					const auto resolution = inputStereoFormat.GetResolution(StereoChannel::Right);

					X(outputImageResolution) = max(X(outputImageResolution), X(resolution));
					Y(outputImageResolution) = max(Y(outputImageResolution), Y(resolution));

					imageFormats.emplace_back(resolution, imageEncoding);
				}
					break;
				case ImageStereoEncoding::SideBySideLeftRight:
				{
					const auto leftResolution = inputStereoFormat.GetResolution(StereoChannel::Left);

					if (leftResolution != inputStereoFormat.GetResolution(StereoChannel::Right))
						throw invalid_argument("Input stereo format not supported by this codec.");

					X(outputImageResolution) = max(X(outputImageResolution), X(leftResolution));
					Y(outputImageResolution) = max(Y(outputImageResolution), Y(leftResolution));

					imageFormats.emplace_back
					(
						vec<size_t, 2> { 2*X(leftResolution), Y(leftResolution) },
						imageEncoding
					);
				}
					break;
			}
		}

		return
			Video::Frame::Format
			(
				StereoFormat(std::move(imageFormats)),
				ImageFormat::GetFormat
				(
					inputImageEncodingInfo.value(),
					outputImageResolution,
					inputImageFormat.GetColorspace(),
					inputImageFormat.GetAlphaBlending()
				)
			);
	}
	else
		throw invalid_argument("Input frame format not supported by this codec.");
}

void StereoCodec::Convert(Frame&& in, Frame& out)
{
	const Frame::Format& inputFormat = in.GetFormat();
	const Frame::Format& outputFormat = out.GetFormat();
	const auto outputChannels = outputFormat.GetStereoChannels();
	const ImageFormat& outImageFormat = outputFormat.GetImageFormat();

	for (auto& image : out.GetImages())
	{
		for (size_t p = 0; p < outImageFormat.GetPlanesCount(); ++p)
		{
			auto& plane = image.GetPlane(p);
			plane.Buffer = mBufferPool.Allocate(outImageFormat.GetPlane(p).DataSize.value());
		}
	}

	for (const auto channel : outputChannels)
	{
		const auto& inSubimage = in.GetSubimage(channel);
		const auto& outSubimage = out.GetSubimage(channel);

		auto& inImage = inSubimage.GetWholeImage();
		auto& outImage = outSubimage.GetWholeImage();

		for (size_t p = 0; p < outImageFormat.GetPlanesCount(); ++p)
		{
			const auto pixelDataSize = outImageFormat.GetPlane(p).PixelDataSize.value();
			
			const auto inDataSlice =
				inSubimage.GetPixelsSlice() * pixelDataSize;
			const auto outDataSlice =
				outSubimage.GetPixelsSlice() * pixelDataSize;

			auto inPlaneBufferSliced = inDataSlice(inImage.GetPlane(p).Buffer.ToSpan());
			auto outPlaneBufferSliced = outDataSlice(outImage.GetPlane(p).Buffer.ToSpan());

			copy(inPlaneBufferSliced.begin(), inPlaneBufferSliced.end(), outPlaneBufferSliced.begin());

			// TODO: Even after this is complete, some values in the buffer are still uninitialized according to Valgrind Memcheck. Fix this.
		}
	}
}

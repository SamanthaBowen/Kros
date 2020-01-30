#include "StereoCodec.hpp"

#include "Unicorn/Aux/Media/Video/IntraframeFormat.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;
using namespace Unicorn::Aux::Media::Video::Filters;

StereoCodec::StereoCodec(StereoEncoding encoding) :
	mEncoding(encoding)
{
}

poly_flyweight<StreamFormat> StereoCodec::GetConvertedFormat(const poly_flyweight<StreamFormat> &inputFormat) const
{
	if (const auto inputFormatIf = dynamic_cast<const Video::IntraframeFormat *>(&(inputFormat.get())))
		return Video::IntraframeFormat(GetConvertedFormat(inputFormatIf->GetFrameFormat()));
	else
		throw invalid_argument("Input stream format not supported by this codec.");
}

poly_flyweight<Frame::Format> StereoCodec::GetConvertedFormat(const poly_flyweight<Frame::Format> &inputFormat) const
{
	const auto &inputFrameFormat = inputFormat.get();
	const auto &inputStereoFormat = inputFrameFormat.GetStereoFormat();
	const auto &inputImageFormat = inputFrameFormat.GetImageFormat();
	const auto inputImageEncodingInfo = ImageEncodingInfo(inputImageFormat.GetEncoding());

	if (const auto pixelSizeOpt = inputImageEncodingInfo.GetPixelDataSize())
	{
		std::vector<ImageStereoFormat> imageFormats;
		imageFormats.reserve(mEncoding.GetImageCount());

		for (size_t i = 0; i < mEncoding.GetImageCount(); ++i)
		{
			const auto &imageEncoding = mEncoding.GetImageEncoding(i);

			switch (imageEncoding)
			{
				case ImageStereoEncoding::WholeCenter:
					imageFormats.emplace_back(inputStereoFormat.GetResolution(StereoChannel::Center), imageEncoding);
					break;
				case ImageStereoEncoding::WholeLeft:
					imageFormats.emplace_back(inputStereoFormat.GetResolution(StereoChannel::Left), imageEncoding);
					break;
				case ImageStereoEncoding::WholeRight:
					imageFormats.emplace_back(inputStereoFormat.GetResolution(StereoChannel::Right), imageEncoding);
					break;
				case ImageStereoEncoding::SideBySideLeftRight:
				{
					const auto leftResolution = inputStereoFormat.GetResolution(StereoChannel::Left);

					if (leftResolution != inputStereoFormat.GetResolution(StereoChannel::Right))
						throw invalid_argument("Input stereo format not supported by this codec.");

					imageFormats.emplace_back
					(
						vec<size_t, 2> { 2*X(leftResolution), Y(leftResolution) },
						imageEncoding
					);
				}
					break;
			}
		}

		return Video::Frame::Format(StereoFormat(std::move(imageFormats)), inputImageFormat);
	}
	else
		throw invalid_argument("Input frame format not supported by this codec.");
}

void StereoCodec::ConvertImpl(Frame &&in, Frame &out)
{
	const auto &inputFormat = in.GetFormat().get();
	const auto &outputFormat = out.GetFormat().get();
	const auto outputChannels = outputFormat.GetStereoChannels();
	const auto outImageFormat = outputFormat.GetImageFormat();
	const auto pixelDataSize = ImageEncodingInfo(outImageFormat.GetEncoding()).GetPixelDataSize().value();

	for (auto &image : out.GetImages())
	{
		for (size_t p = 0; p < outImageFormat.GetPlanesCount(); ++p)
		{
			auto &plane = image.GetPlane(p);
			plane.Buffer = mBufferPool.Allocate(outImageFormat.GetPlane(p).DataSize.value());
		}
	}

	for (const auto channel : outputChannels)
	{
		const auto &inSubimage = in.GetSubimage(channel);
		const auto &outSubimage = out.GetSubimage(channel);

		auto &inImage = inSubimage.GetWholeImage();
		auto &outImage = outSubimage.GetWholeImage();

		for (size_t p = 0; p < outImageFormat.GetPlanesCount(); ++p)
		{
			const auto dataSlice = inSubimage.GetPixelsSlice() * outImageFormat.GetPlane(p).PixelDataSize.value();

			auto inPlaneBufferSliced = dataSlice(inImage.GetPlane(p).Buffer.ToArrayProxy());
			auto outPlaneBufferSliced = dataSlice(outImage.GetPlane(p).Buffer.ToArrayProxy());

			copy(inPlaneBufferSliced.begin(), inPlaneBufferSliced.end(), outPlaneBufferSliced.begin());
		}
	}
}

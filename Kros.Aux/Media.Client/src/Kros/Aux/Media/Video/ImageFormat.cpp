#include "ImageFormat.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Aux::Media::Video;

ImageFormat ImageFormat::GetFormat
(
	ImageEncoding encoding,
	vec<uint32_t, 2> resolution,
	const shared_ptr<const IccProfile> &colorspace
)
{
	// TODO: Get plane count from encoding info.

	// TODO: Use C++20 designated initializers once they are available.
	PlaneFormat plane;

	if (const auto &encodingInfo = MacropixelImageEncodingInfo::TryGet(encoding))
	{
		const auto macropixelSize = encodingInfo->GetMacropixelDataSize();
		const auto &macropixelRes = encodingInfo->GetMacropixelResolution();

		plane.MacropixelDataSize = macropixelSize;
		plane.MacropixelResolution = macropixelRes;

		if (encodingInfo->GetIsMacropixelPixel())
			plane.PixelDataSize = macropixelSize;

		if ((X(resolution) % X(macropixelRes) == 0) and (Y(macropixelRes) == 1))
		{
			plane.RowDataSize = (X(resolution) / X(macropixelRes)) * macropixelSize;
			plane.DataSize = Y(resolution) * *plane.RowDataSize;
		}
	}

	return
		ImageFormat
		(
			resolution,
			encoding,
			colorspace,
			{ plane }
		);
}

ImageFormat ImageFormat::GetMjpegFormat
(
	vec<uint32_t, 2> resolution,
	const shared_ptr<const IccProfile> &colorspace
)
{
	return GetFormat(ImageEncoding::Mjpeg, resolution, colorspace);
}

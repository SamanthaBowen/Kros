#include "ImageFormat.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Aux::Media::Video;

ImageFormat ImageFormat::GetFormat
(
	PixelImageEncoding encoding,
	vec<uint32_t, 2> resolution,
	const shared_ptr<const IccProfile> &colorspace
)
{
	// TODO: Use C++20 designated initializers once they are available.
	PlaneFormat plane;
	plane.PixelDataSize = PixelImageEncodingInfo(encoding).GetPixelDataSize();
	plane.RowDataSize = X(resolution) * *plane.PixelDataSize;
	plane.DataSize = Y(resolution) * *plane.RowDataSize;

	return
		ImageFormat
		(
			resolution,
			ImageEncoding(encoding),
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
	// TODO: Use C++20 designated initializers once they are available.
	PlaneFormat plane;
	plane.RowDataSize = nullopt;
	plane.DataSize = nullopt;

	return
		ImageFormat
		(
			resolution,
			ImageEncoding::Mjpeg,
			colorspace,
			{ plane }
		);
}

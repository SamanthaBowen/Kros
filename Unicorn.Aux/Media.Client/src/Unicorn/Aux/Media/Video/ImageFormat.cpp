#include "ImageFormat.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Aux::Media::Video;

namespace
{
	size_t GetPixelDataSize(RgbImageEncoding encoding)
	{
		switch (encoding)
		{
			case RgbImageEncoding::B8G8R8:
				return 3;
		}
	}
}

ImageFormat ImageFormat::GetRgbFormat
(
	RgbImageEncoding encoding,
	vec<uint32_t, 2> resolution,
	const shared_ptr<const IccProfile> &colorspace
)
{
	// TODO: Use C++20 designated initializers once they are available.
	PlaneFormat plane;
	plane.RowDataSize = X(resolution) * GetPixelDataSize(encoding);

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

	return
		ImageFormat
		(
			resolution,
			ImageEncoding::Mjpeg,
			colorspace,
			{ plane }
		);
}

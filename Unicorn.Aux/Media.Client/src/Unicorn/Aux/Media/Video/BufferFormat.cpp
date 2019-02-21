#include "BufferFormat.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Aux::Media::Video;

namespace
{
	size_t GetPixelDataSize(RgbBufferEncoding encoding)
	{
		switch (encoding)
		{
			case RgbBufferEncoding::B8G8R8:
				return 3;
		}
	}
}

BufferFormat BufferFormat::GetRgbFormat
(
	RgbBufferEncoding encoding,
	vec<uint32_t, 2> resolution,
	const shared_ptr<const IccProfile> &colorspace
)
{
	// TODO: Use C++20 designated initializers once they are available.
	PlaneFormat plane;
	plane.RowDataSize = X(resolution) * GetPixelDataSize(encoding);

	return
		BufferFormat
		(
			resolution,
			BufferEncoding(encoding),
			colorspace,
			{ plane }
		);
}

BufferFormat BufferFormat::GetMjpegFormat
(
	vec<uint32_t, 2> resolution,
	const shared_ptr<const IccProfile> &colorspace
)
{
	// TODO: Use C++20 designated initializers once they are available.
	PlaneFormat plane;
	plane.RowDataSize = nullopt;

	return
		BufferFormat
		(
			resolution,
			BufferEncoding::Mjpeg,
			colorspace,
			{ plane }
		);
}

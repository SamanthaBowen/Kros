#include "FrameFormat.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::Aux::Media::Video;

FrameFormat FrameFormat::GetFormat
(
	ImageEncoding encoding,
	vec<uint32_t, 2> resolution,
	const shared_ptr<const IccProfile> &colorspace
)
{
	return FrameFormat(ImageFormat::GetFormat(encoding, resolution, colorspace));
}

FrameFormat FrameFormat::GetMjpegFormat
(
	vec<uint32_t, 2> resolution,
	const shared_ptr<const IccProfile> &colorspace
)
{
	return GetFormat(ImageEncoding::Mjpeg, resolution, colorspace);
}

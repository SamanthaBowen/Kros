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
	const shared_ptr<const IccProfile> &colorspace,
	AlphaBlending alphaBlending
)
{
	return FrameFormat(ImageFormat::GetFormat(encoding, resolution, colorspace, alphaBlending));
}

FrameFormat FrameFormat::GetUyvyFormat
(
	vec<uint32_t, 2> resolution,
	const shared_ptr<const IccProfile> &colorspace
)
{
	return FrameFormat(ImageFormat::GetUyvyFormat(resolution, colorspace));
}

FrameFormat FrameFormat::GetYuyvFormat
(
	vec<uint32_t, 2> resolution,
	const shared_ptr<const IccProfile> &colorspace
)
{
	return FrameFormat(ImageFormat::GetYuyvFormat(resolution, colorspace));
}

FrameFormat FrameFormat::GetMjpegFormat
(
	vec<uint32_t, 2> resolution,
	const shared_ptr<const IccProfile> &colorspace
)
{
	return FrameFormat(ImageFormat::GetMjpegFormat(resolution, colorspace));
}

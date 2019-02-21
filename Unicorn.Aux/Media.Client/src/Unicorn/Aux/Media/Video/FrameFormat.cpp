#include "FrameFormat.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Aux::Media::Video;

FrameFormat FrameFormat::GetRgbFormat
(
	RgbBufferEncoding encoding,
	vec<uint32_t, 2> resolution,
	const shared_ptr<const IccProfile> &colorspace
)
{
	return FrameFormat(BufferFormat::GetRgbFormat(encoding, resolution, colorspace));
}

FrameFormat FrameFormat::GetMjpegFormat
(
	vec<uint32_t, 2> resolution,
	const shared_ptr<const IccProfile> &colorspace
)
{
	return FrameFormat(BufferFormat::GetMjpegFormat(resolution, colorspace));
}

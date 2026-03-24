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

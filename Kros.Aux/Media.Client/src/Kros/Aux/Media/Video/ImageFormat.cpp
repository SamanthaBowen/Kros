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

#include "ImageFormat.hpp"

#include "MacropixelImageEncoding.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::Aux::Media::Video;

ImageFormat ImageFormat::GetFormat
(
	ImageEncoding encoding,
	vec<uint32_t, 2> resolution,
	const shared_ptr<const IccProfile> &colorspace,
	AlphaBlending alphaBlending
)
{
	// TODO: Get plane count from encoding info.

	PlaneFormat plane;

	// Constructor will populate important plane format information.

	return
		ImageFormat
		(
			resolution,
			encoding,
			colorspace,
			alphaBlending,
			{ plane }
		);
}

ImageFormat ImageFormat::GetUyvyFormat
(
	vec<uint32_t, 2> resolution,
	const shared_ptr<const IccProfile> &colorspace
)
{
	return GetFormat(ImageEncoding::UYVY, resolution, colorspace, AlphaBlending::Unspecified);
}

ImageFormat ImageFormat::GetYuyvFormat
(
	vec<uint32_t, 2> resolution,
	const shared_ptr<const IccProfile> &colorspace
)
{
	return GetFormat(ImageEncoding::YUYV, resolution, colorspace, AlphaBlending::Unspecified);
}

ImageFormat ImageFormat::GetMjpegFormat
(
	vec<uint32_t, 2> resolution,
	const shared_ptr<const IccProfile> &colorspace
)
{
	return GetFormat(ImageEncoding::Mjpeg, resolution, colorspace, AlphaBlending::Unspecified);
}

namespace
{
	template <typename T, typename U>
	inline void Fill(optional<T> &lhs, U &&rhs)
	{
		if (lhs)
		{
			if (*lhs != rhs)
				throw logic_error("Internal Kros Error: Mismatch plane format information.");
		}
		else
			lhs = forward<U>(rhs);
	}
}

ImageFormat::ImageFormat
(
	vec<uint32_t, 2> resolution,
	ImageEncoding encoding,
	const shared_ptr<const IccProfile> &colorspace,
	AlphaBlending alphaBlending,
	vector<ImageFormat::PlaneFormat> &&planes
) :
	mResolution(resolution),
	mEncoding(encoding),
	mColorspace(colorspace),
	mAlphaBlending(alphaBlending),
	mPlanes(move(planes))
{
	// Populate missing Plane Format information.
	if (const auto &encodingInfo = MacropixelImageEncodingInfo::TryGet(encoding))
	{
		if (encodingInfo->GetHasAlphaChannel())
		{
			if (mAlphaBlending == AlphaBlending::Unspecified)
				mAlphaBlending = AlphaBlending::Straight;
		}
		else
			mAlphaBlending = AlphaBlending::Unspecified;

		if (mPlanes.size() != 1)
			throw logic_error("Internal Kros Error: No known macropixel image encoding with multiple planes.");

		auto &plane = mPlanes[0];

		const auto macropixelSize = encodingInfo->GetMacropixelDataSize();
		const auto &macropixelRes = encodingInfo->GetMacropixelResolution();

		Fill(plane.MacropixelDataSize, macropixelSize);
		Fill(plane.MacropixelResolution, macropixelRes);

		if (encodingInfo->GetIsMacropixelPixel())
			Fill(plane.PixelDataSize, macropixelSize);

		if ((X(resolution) % X(macropixelRes) == 0) and (Y(macropixelRes) == 1))
		{
			Fill(plane.RowDataSize, (X(resolution) / X(macropixelRes)) * macropixelSize);
			Fill(plane.DataSize, Y(resolution) * *plane.RowDataSize);
		}
	}
	else
	{
		if (mAlphaBlending != AlphaBlending::Unspecified)
			throw invalid_argument("Can not specify alpha blending for non-macropixel encodings.");
	}
}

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
	const shared_ptr<const IccProfile> &colorspace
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
	vector<ImageFormat::PlaneFormat> &&planes
) :
	mResolution(resolution),
	mEncoding(encoding),
	mColorspace(colorspace),
	mPlanes(move(planes))
{
	// Populate missing Plane Format information.
	if (const auto &encodingInfo = MacropixelImageEncodingInfo::TryGet(encoding))
	{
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
}

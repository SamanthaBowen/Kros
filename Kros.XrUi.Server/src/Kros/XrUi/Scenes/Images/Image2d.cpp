#include "Image2d.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils;
using namespace Kros::XrUi::Scenes;

namespace
{
	bool GetAreFormatsCompatible(const Image2dFormat& format, const Image2dFormat& subFormat)
	{
		return
			(format.PixelFormat == subFormat.PixelFormat) and
			(format.MipmapCount == subFormat.MipmapCount);
	}
}

void Image2d::Blit
(
	const Image2d& subimage,
	BoxEdges2d<size_t> subimageSlice,
	vec<size_t, 2> startCorner
)
{
	const auto format = GetFormat();
	const auto subFormat = subimage.GetFormat();
	const vec<size_t, 2> subViewResolution =
		{
			subimageSlice.Right - subimageSlice.Left,
			subimageSlice.Top - subimageSlice.Bottom
		};

	if (GetAreFormatsCompatible(format, subFormat))
	{
		if
		(
			(X(format.Resolution) < X(startCorner) + X(subViewResolution)) or
			(Y(format.Resolution) < Y(startCorner) + Y(subViewResolution))
		)
			throw out_of_range("Sliced subimage does not fit in image for blit.");

		for (size_t subY = 0; subY < Y(subViewResolution); ++subY)
		{
			// TODO: std::copy scanlines instead.
			for (size_t subX = 0; subX < X(subViewResolution); ++subX)
			{
				at(X(startCorner) + subX, Y(startCorner) + subY) =
					subimage.at(subimageSlice.Left + subX, subimageSlice.Bottom + subY);
			}
		}
	}
	else
		throw logic_error("Internal Kros Error: Blitting different images encodings not yet supported.");
}

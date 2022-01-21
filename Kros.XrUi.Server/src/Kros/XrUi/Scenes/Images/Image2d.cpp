#include "Image2d.hpp"

using namespace std;
using namespace boost::qvm;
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

void Image2d::Blit(const Image2d& subimage, vec<size_t, 2> startCorner)
{
	const auto format = GetFormat();
	const auto subFormat = subimage.GetFormat();

	if (GetAreFormatsCompatible(format, subFormat))
	{
		if
		(
			(X(format.Resolution) < X(startCorner) + X(subFormat.Resolution)) or
			(Y(format.Resolution) < Y(startCorner) + Y(subFormat.Resolution))
		)
			throw out_of_range("Subimage does not fit in image for blit.");

		for (size_t subY = 0; subY < Y(subFormat.Resolution); ++subY)
		{
			// TODO: std::copy scanlines instead.
			for (size_t subX = 0; subX < X(subFormat.Resolution); ++subX)
				at(X(startCorner) + subX, Y(startCorner) + subY) = subimage.at(subX, subY);
		}
	}
	else
		throw logic_error("Internal Kros Error: Blitting different images encodings not yet supported.");
}

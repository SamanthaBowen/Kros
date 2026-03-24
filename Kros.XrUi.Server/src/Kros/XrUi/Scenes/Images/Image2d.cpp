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
			const auto subBegin = (const byte *)(subimage.at(subimageSlice.Left, subimageSlice.Bottom + subY).data());
			const auto subEnd = (const byte *)(subimage.at(subimageSlice.Left + X(subViewResolution), subimageSlice.Bottom + subY).data());

			copy(subBegin, subEnd, (byte *)(at(X(startCorner), Y(startCorner) + subY).data()));
		}
	}
	else
		throw logic_error("Internal Kros Error: Blitting different images encodings not yet supported.");
}

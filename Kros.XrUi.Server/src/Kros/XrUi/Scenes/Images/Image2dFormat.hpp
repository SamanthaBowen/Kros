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

#ifndef Kros_XrUi_Scenes_Image2dFormat_hpp
#define Kros_XrUi_Scenes_Image2dFormat_hpp

#include <boost/qvm/swizzle.hpp>

#include "../Elements/ElementFormat.hpp"

#include "ImageShape.hpp"

namespace Kros::XrUi::Scenes
{
	struct Image2dFormat
	{
		StructFormat PixelFormat;
		boost::qvm::vec<size_t, 2> Resolution;
		size_t MipmapCount;

		Image2dFormat(StructFormat pixelFormat, boost::qvm::vec<size_t, 2> resolution, size_t mipmapCount = 1);

		bool operator ==(Image2dFormat rhs) const;
		bool operator !=(Image2dFormat rhs) const;

		ImageShape GetShape() const;
	};

	inline Image2dFormat::Image2dFormat(StructFormat pixelFormat, boost::qvm::vec<size_t, 2> resolution, size_t mipmapCount) :
		PixelFormat(pixelFormat),
		Resolution(resolution),
		MipmapCount(mipmapCount)
	{
	}

	inline bool Image2dFormat::operator ==(Image2dFormat rhs) const
	{
		return
			(PixelFormat == rhs.PixelFormat) and
			(X(Resolution) == X(rhs.Resolution)) and
			(Y(Resolution) == Y(rhs.Resolution)) and
			(MipmapCount == rhs.MipmapCount);
	}

	inline bool Image2dFormat::operator !=(Image2dFormat rhs) const
	{
		return !(*this == rhs);
	}

	inline ImageShape Image2dFormat::GetShape() const
	{
		return ImageShape(ImageType::_2d, XY1(Resolution), 1);
	}
}

#endif

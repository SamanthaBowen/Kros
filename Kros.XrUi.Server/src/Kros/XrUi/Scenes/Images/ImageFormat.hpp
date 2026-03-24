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

#ifndef Kros_XrUi_Scenes_ImageFormat_hpp
#define Kros_XrUi_Scenes_ImageFormat_hpp

#include "../Elements/ElementFormat.hpp"

#include "ImageShape.hpp"
#include "Image2dFormat.hpp"

namespace Kros::XrUi::Scenes
{
	struct ImageFormat
	{
		StructFormat PixelFormat;
		ImageShape Shape;
		size_t MipmapCount;

		ImageFormat(StructFormat pixelFormat, ImageShape shape, size_t mipmapCount = 1);

		ImageFormat(const Image2dFormat& other);

		bool operator ==(ImageFormat rhs) const;
		bool operator !=(ImageFormat rhs) const;
	};

	inline ImageFormat::ImageFormat(StructFormat pixelFormat, ImageShape shape, size_t mipmapCount) :
		PixelFormat(pixelFormat),
		Shape(shape),
		MipmapCount(mipmapCount)
	{
	}

	inline ImageFormat::ImageFormat(const Image2dFormat& other) :
		PixelFormat(other.PixelFormat),
		Shape(other.GetShape()),
		MipmapCount(other.MipmapCount)
	{
	}

	inline bool ImageFormat::operator ==(ImageFormat rhs) const
	{
		return
			(PixelFormat == rhs.PixelFormat) and
			(Shape == rhs.Shape) and
			(MipmapCount == rhs.MipmapCount);
	}

	inline bool ImageFormat::operator !=(ImageFormat rhs) const
	{
		return !(*this == rhs);
	}
}

#endif

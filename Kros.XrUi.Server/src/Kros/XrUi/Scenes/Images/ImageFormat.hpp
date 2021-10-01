#ifndef Kros_XrUi_Scenes_ImageFormat_hpp
#define Kros_XrUi_Scenes_ImageFormat_hpp

#include "../Elements/ElementFormat.hpp"

#include "ImageShape.hpp"
#include "Image2dFormat.hpp"

namespace Kros::XrUi::Scenes
{
	struct ImageFormat
	{
		ElementFormat PixelFormat;
		ImageShape Shape;
		size_t MipmapCount;

		ImageFormat(ElementFormat pixelFormat, ImageShape shape, size_t mipmapCount = 1);

		ImageFormat(const Image2dFormat& other);

		bool operator ==(ImageFormat rhs) const;
		bool operator !=(ImageFormat rhs) const;
	};

	inline ImageFormat::ImageFormat(ElementFormat pixelFormat, ImageShape shape, size_t mipmapCount) :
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

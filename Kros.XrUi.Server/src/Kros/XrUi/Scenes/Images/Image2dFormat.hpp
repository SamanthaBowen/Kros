#ifndef Kros_XrUi_Scenes_Image2dFormat_hpp
#define Kros_XrUi_Scenes_Image2dFormat_hpp

#include <boost/qvm/swizzle.hpp>

#include "../Elements/ElementFormat.hpp"

#include "ImageShape.hpp"

namespace Kros::XrUi::Scenes
{
	struct Image2dFormat
	{
		ElementFormat PixelFormat;
		boost::qvm::vec<size_t, 2> Resolution;
		size_t MipmapCount;

		Image2dFormat(ElementFormat pixelFormat, boost::qvm::vec<size_t, 2> resolution, size_t mipmapCount = 1);

		bool operator ==(Image2dFormat rhs) const;
		bool operator !=(Image2dFormat rhs) const;

		ImageShape GetShape() const;
	};

	inline Image2dFormat::Image2dFormat(ElementFormat pixelFormat, boost::qvm::vec<size_t, 2> resolution, size_t mipmapCount) :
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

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

		bool operator ==(Image2dFormat rhs) const;
		bool operator !=(Image2dFormat rhs) const;

		ImageShape GetShape() const;
	};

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

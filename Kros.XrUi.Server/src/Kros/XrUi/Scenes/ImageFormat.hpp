#ifndef Kros_XrUi_Scenes_ImageFormat_hpp
#define Kros_XrUi_Scenes_ImageFormat_hpp

#include "Elements/ElementFormat.hpp"

namespace Kros::XrUi::Scenes
{
	struct ImageFormat
	{
		boost::qvm::vec<size_t, 2> Resolution;
		ElementFormat PixelFormat;

		bool operator ==(ImageFormat rhs) const;
		bool operator !=(ImageFormat rhs) const;
	};

	inline bool ImageFormat::operator ==(ImageFormat rhs) const
	{
		return
			(X(Resolution) == X(rhs.Resolution)) and
			(Y(Resolution) == Y(rhs.Resolution)) and
			(PixelFormat == rhs.PixelFormat);
	}

	inline bool ImageFormat::operator !=(ImageFormat rhs) const
	{
		return !(*this == rhs);
	}
}

#endif

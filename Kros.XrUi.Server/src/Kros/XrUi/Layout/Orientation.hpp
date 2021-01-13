#ifndef Kros_XrUi_Layout_Orientation_hpp
#define Kros_XrUi_Layout_Orientation_hpp

#include "LinearDirection.hpp"

namespace Kros::XrUi::Layout
{
	// TODO: Obsolete, merge with Styling.

	//! \brief The orientation along which content flow mostly occurs.
	enum class Orientation
	{
		Horizontal,		//!< Content (such as text), is horizontal.
		Vertical,		//!< Content (such as text), is vertical.
		Auto,
	};
}

#endif

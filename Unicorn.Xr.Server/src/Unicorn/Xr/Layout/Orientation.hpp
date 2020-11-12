#ifndef Unicorn_Xr_Layout_Orientation_hpp
#define Unicorn_Xr_Layout_Orientation_hpp

#include "LinearDirection.hpp"

namespace Unicorn::Xr::Layout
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

#ifndef Unicorn_Xr_Flow_ContentOrientation_hpp
#define Unicorn_Xr_Flow_ContentOrientation_hpp

#include "ContentLinearDirection.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Flow
{
	//! \brief The orientation along which flow mostly occurs.
	enum class ContentOrientation
	{
		Horizontal,		//!< Content (such as text), is horizontal.
		Vertical,		//!< Content (such as text), is vertical.
		Auto,
	};
}
}
}

#endif

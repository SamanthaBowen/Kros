#ifndef Unicorn_Xr_Flow_ContentLinearPosition_hpp
#define Unicorn_Xr_Flow_ContentLinearPosition_hpp

namespace Unicorn
{
namespace Xr
{
namespace Flow
{
	//! \brief The position to align along a given axis.
	enum class ContentLinearPosition :
		char
	{
		Start = -1,	//!< At the negative end or where the user would start reading.
		Center = 0,	//!< At the center.
		End = 1,	//!< At the positive end or where the user would stop reading.
	};
}
}
}

#endif

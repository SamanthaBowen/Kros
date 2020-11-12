#ifndef Unicorn_Xr_Layout_LinearAlignment_hpp
#define Unicorn_Xr_Layout_LinearAlignment_hpp

namespace Unicorn::Xr::Layout
{
	// TODO: Obsolete, merge with Styling.

	//! \brief The position to align along a given axis.
	enum class LinearAlignment :
		int8_t
	{
		Start = -1,	//!< At the negative end or where the user would start reading.
		Center = 0,	//!< At the center.
		End = 1,	//!< At the positive end or where the user would stop reading.
	};
}

#endif

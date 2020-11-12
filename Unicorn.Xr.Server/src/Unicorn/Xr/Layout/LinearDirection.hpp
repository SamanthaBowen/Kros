#ifndef Unicorn_Xr_Layout_LinearDirection_hpp
#define Unicorn_Xr_Layout_LinearDirection_hpp

namespace Unicorn::Xr::Layout
{
	// TODO: Obsolete, merge with Styling.

	//! \brief The direction that content is placed.
	enum class LinearDirection :
		int8_t
	{
		Decreasing = -1,	//! \brief The X/Y/Z position increases as logical position increases.
		Increasing = 1,		//! \brief The X/Y/Z position decreases as logical position increases.
		Auto = 0,
	};
}

#endif

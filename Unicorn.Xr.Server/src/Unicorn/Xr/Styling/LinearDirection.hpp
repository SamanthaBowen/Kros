#ifndef Unicorn_Xr_Styling_LinearDirection_hpp
#define Unicorn_Xr_Styling_LinearDirection_hpp

namespace Unicorn::Xr::Styling
{
	//! \brief The direction on the axis that content is placed.
	enum class LinearDirection :
		int8_t
	{
		Negative	= -1,	//! \brief The X/Y/Z position decreases as logical position increases.
		Positive	=  1,	//! \brief The X/Y/Z position increases as logical position increases.
	};
}


#endif

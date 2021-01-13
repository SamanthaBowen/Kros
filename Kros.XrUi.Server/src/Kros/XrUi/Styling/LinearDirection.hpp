#ifndef Kros_XrUi_Styling_LinearDirection_hpp
#define Kros_XrUi_Styling_LinearDirection_hpp

namespace Kros::XrUi::Styling
{
	//! \brief The direction on the axis that content is placed.
	enum class LinearDirection :
		int8_t
	{
		Negative	= -1,	//!< The X/Y/Z position decreases as logical position increases.
		Positive	=  1,	//!< The X/Y/Z position increases as logical position increases.
	};
}


#endif

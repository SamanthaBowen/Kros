#ifndef Unicorn_Xr_Flow_ContentLinearDirection_hpp
#define Unicorn_Xr_Flow_ContentLinearDirection_hpp

namespace Unicorn
{
namespace Xr
{
namespace Flow
{
	//! \brief The direction that content is placed.
	enum class ContentLinearDirection :
		char
	{
		Decreasing = -1,	//! \brief The X/Y/Z position increases as logical position increases.
		Increasing = 1,		//! \brief The X/Y/Z position decreases as logical position increases.
		// TODO: Auto,
	};
}
}
}

#endif

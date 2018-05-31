#ifndef Unicorn_Xr_Flow_ContentAxis_hpp
#define Unicorn_Xr_Flow_ContentAxis_hpp

namespace Unicorn
{
namespace Xr
{
namespace Flow
{
	//! \brief The axis used by ContentDirection.
	enum class ContentAxis :
		char
	{
		LogicalPrimary,		//!< The axis along which content is first placed (left to right for English text).
		LogicalSecondary,	//!< The axis along which content arrays are placed (top to bottom for English text).
		LogicalTertiary,	//!< The axis from front to back (equivalent to negative Z).
		X,					//!< The physical/visual X axis.
		Y,					//!< The physical/visual Y axis.
		Z					//!< The physical/visual Z axis.
	};
}
}
}

#endif

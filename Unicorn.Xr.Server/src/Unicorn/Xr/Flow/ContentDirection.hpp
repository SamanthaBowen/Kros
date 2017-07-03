#ifndef Unicorn_Xr_Flow_ContentDirection_hpp
#define Unicorn_Xr_Flow_ContentDirection_hpp

#include "ContentLinearDirection.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Flow
{
	//! \brief The axis used by ContentDirection.
	enum class ContentAxis
	{
		LogicalPrimary,		//!< The axis along which content is first placed (left to right for English text).
		LogicalSecondary,	//!< The axis along which content arrays are placed (top to bottom for English text).
		LogicalTertiary,	//!< The axis along which content arrays are placed (top to bottom for English text).
		X,					//!< The physical/visual X axis.
		Y,					//!< The physical/visual Y axis.
		Z					//!< The physical/visual Z axis.
	};

	//! \brief A culture-neutral direction.
	class ContentDirection
	{
		public:
			static const ContentDirection Up;		//!< The physcial/visual up direction.
			static const ContentDirection Down;		//!< The physcial/visual down direction.
			static const ContentDirection Left;		//!< The physcial/visual left direction.
			static const ContentDirection Right;	//!< The physcial/visual right direction.

			ContentAxis Axis;							//! \brief The axis along which the direction points.
			ContentLinearDirection LinearDirection;		//! \brief The direction along the axis.

			constexpr ContentDirection
			(
				ContentAxis axis,
				ContentLinearDirection linearDirection
			) :
				Axis(axis),
				LinearDirection(linearDirection)
			{
			}
	};

	inline constexpr const ContentDirection ContentDirection::Up =
		ContentDirection
		(
			ContentAxis::Y,
			ContentLinearDirection::Increasing
		);

	inline constexpr const ContentDirection ContentDirection::Down =
		ContentDirection
		(
			ContentAxis::Y,
			ContentLinearDirection::Decreasing
		);

	inline constexpr const ContentDirection ContentDirection::Left =
		ContentDirection
		(
			ContentAxis::X,
			ContentLinearDirection::Decreasing
		);

	inline constexpr const ContentDirection ContentDirection::Right =
		ContentDirection
		(
			ContentAxis::X,
			ContentLinearDirection::Increasing
		);
}
}
}

#endif

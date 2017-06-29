#ifndef Unicorn_Xr_Flow_ContentDirection_hpp
#define Unicorn_Xr_Flow_ContentDirection_hpp

#include "ContentLinearDirection.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Flow
{
	enum class ContentAxis
	{
		LogicalPrimary,
		LogicalSecondary,
		LogicalTertiary,
		X,
		Y,
		Z
	};

	class ContentDirection
	{
		public:
			static const ContentDirection Up;
			static const ContentDirection Down;
			static const ContentDirection Left;
			static const ContentDirection Right;

			ContentAxis Axis;
			ContentLinearDirection LinearDirection;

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

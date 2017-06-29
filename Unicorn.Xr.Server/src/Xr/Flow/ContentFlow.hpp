#ifndef Unicorn_Xr_Flow_ContentFlow_hpp
#define Unicorn_Xr_Flow_ContentFlow_hpp

#include "ContentLinearDirection.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Flow
{
	enum class ContentOrientation
	{
		Horizontal,
		Vertical,
		// TODO: Auto,
	};

	class ContentFlow
	{
		public:
			static const ContentFlow LtrTtb;

			ContentOrientation Orientation;
			ContentLinearDirection PrimaryDirection;
			ContentLinearDirection SecondaryDirection;

			constexpr ContentFlow
			(
				ContentOrientation orientation,
				ContentLinearDirection primaryDirection,
				ContentLinearDirection secondaryDirection
			) :
				Orientation(orientation),
				PrimaryDirection(primaryDirection),
				SecondaryDirection(secondaryDirection)
			{
			}
	};

	inline constexpr const ContentFlow ContentFlow::LtrTtb =
		ContentFlow
		(
			ContentOrientation::Horizontal,
			ContentLinearDirection::Increasing,
			ContentLinearDirection::Decreasing
		);
}
}
}

#endif

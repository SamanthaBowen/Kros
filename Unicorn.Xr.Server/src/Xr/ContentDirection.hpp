#ifndef Unicorn_Xr_ContentDirection_hpp
#define Unicorn_Xr_ContentDirection_hpp

namespace Unicorn
{
namespace Xr
{
	enum class ContentOrientation
	{
		Horizontal,
		Vertical,
		// TODO: Auto,
	};

	enum class ContentLinearDirection :
		char
	{
		Decreasing = -1,
		Increasing = 1,
		// TODO: Auto,
	};

	class ContentDirection
	{
		public:
			static const ContentDirection LtrTtb;

			ContentOrientation Orientation;
			ContentLinearDirection PrimaryDirection;
			ContentLinearDirection SecondaryDirection;

			constexpr ContentDirection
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

	inline constexpr const ContentDirection ContentDirection::LtrTtb =
		ContentDirection
		(
			ContentOrientation::Horizontal,
			ContentLinearDirection::Increasing,
			ContentLinearDirection::Decreasing
		);
}
}

#endif

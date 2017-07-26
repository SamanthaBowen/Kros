#ifndef Unicorn_Xr_Flow_ContentFlow_hpp
#define Unicorn_Xr_Flow_ContentFlow_hpp

#include "ContentLinearDirection.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Flow
{
	//! \brief The orientation along which flow mostly occurs.
	enum class ContentOrientation
	{
		Horizontal,		//!< Content (such as text), is horizontal.
		Vertical,		//!< Content (such as text), is vertical.
		Auto,
	};

	//! \brief The directions along which content (such as text) is placed.
	class ContentFlow
	{
		public:
			static const ContentLinearDirection TertiaryDirection;
			static const ContentFlow LtrTtb;	//!< Left-to-Right then Top-to-Bottom
			static const ContentFlow RtlTtb;	//!< Right-to-Left then Top-to-Bottom
			static const ContentFlow TtbLtr;	//!< Top-to-Bottom then Left-to-Right
			// TODO: static const ContentFlow AutoHorizontal;
			// TODO: static const ContentFlow AutoVertical;
			// TODO: static const ContentFlow Auto;

			ContentOrientation Orientation;				//!< The orientation of lines of content (such as text).
			ContentLinearDirection PrimaryDirection;	//!< The direction that a line of content is placed.
			ContentLinearDirection SecondaryDirection;	//!< The direction that lines of content is placed.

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

			constexpr ContentLinearDirection GetHorizontalDirection() const
			{
				switch (Orientation)
				{
					case ContentOrientation::Horizontal:
						return PrimaryDirection;
					case ContentOrientation::Vertical:
						return SecondaryDirection;
					default:
						throw std::invalid_argument("ContentFlow::GetHorizontalDirection expects a specific Orientation.");
				}
			}

			constexpr ContentLinearDirection GetVerticalDirection() const
			{
				switch (Orientation)
				{
					case ContentOrientation::Horizontal:
						return SecondaryDirection;
					case ContentOrientation::Vertical:
						return PrimaryDirection;
					default:
						throw std::invalid_argument("ContentFlow::GetHorizontalDirection expects a specific Orientation.");
				}
			}
	};

	inline constexpr const ContentLinearDirection TertiaryDirection = ContentLinearDirection::Decreasing;

	inline constexpr const ContentFlow ContentFlow::LtrTtb =
		ContentFlow
		(
			ContentOrientation::Horizontal,
			ContentLinearDirection::Increasing,
			ContentLinearDirection::Decreasing
		);

	inline constexpr const ContentFlow ContentFlow::RtlTtb =
		ContentFlow
		(
			ContentOrientation::Horizontal,
			ContentLinearDirection::Decreasing,
			ContentLinearDirection::Decreasing
		);

	inline constexpr const ContentFlow ContentFlow::TtbLtr =
		ContentFlow
		(
			ContentOrientation::Vertical,
			ContentLinearDirection::Decreasing,
			ContentLinearDirection::Increasing
		);
}
}
}

#endif

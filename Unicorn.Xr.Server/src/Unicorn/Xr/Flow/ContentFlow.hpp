#ifndef Unicorn_Xr_Flow_ContentFlow_hpp
#define Unicorn_Xr_Flow_ContentFlow_hpp

#include "ContentLinearDirection.hpp"
#include "ContentOrientation.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Flow
{
	//! \brief The directions along which content (such as text) is placed.
	class ContentFlow
	{
		public:
			static constexpr ContentLinearDirection TertiaryDirection = ContentLinearDirection::Decreasing;

			static const ContentFlow LtrTtb;			//!< Left-to-Right then Top-to-Bottom
			static const ContentFlow RtlTtb;			//!< Right-to-Left then Top-to-Bottom
			static const ContentFlow TtbLtr;			//!< Top-to-Bottom then Left-to-Right
			static const ContentFlow AutoHorizontal;	//!< Preferred Horizontal Flow based on Culture
			static const ContentFlow AutoVertical;		//!< Preferred Vertical Flow based on Culture
			static const ContentFlow Auto;				//!< Preferred Flow based on Culture

			static boost::qvm::vec<double, 3> GetTertiaryPhysicalVector();
			static boost::qvm::vec<double, 3> GetTertiaryPositivePhysicalVector();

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
					case ContentOrientation::Auto:
						throw std::invalid_argument("ContentFlow::GetHorizontalDirection expects a specific Orientation.");
				}

				throw std::invalid_argument("Invalid enum value.");
			}

			constexpr ContentLinearDirection GetVerticalDirection() const
			{
				switch (Orientation)
				{
					case ContentOrientation::Horizontal:
						return SecondaryDirection;
					case ContentOrientation::Vertical:
						return PrimaryDirection;
					case ContentOrientation::Auto:
						throw std::invalid_argument("ContentFlow::GetHorizontalDirection expects a specific Orientation.");
				}

				throw std::invalid_argument("Invalid enum value.");
			}

			boost::qvm::vec<double, 3> GetPrimaryPhysicalVector() const;
			boost::qvm::vec<double, 3> GetSecondaryPhysicalVector() const;
			boost::qvm::vec<double, 3> GetPrimaryPositivePhysicalVector() const;
			boost::qvm::vec<double, 3> GetSecondaryPositivePhysicalVector() const;
	};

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

	inline constexpr const ContentFlow ContentFlow::AutoHorizontal =
		ContentFlow
		(
			ContentOrientation::Horizontal,
			ContentLinearDirection::Auto,
			ContentLinearDirection::Auto
		);

	inline constexpr const ContentFlow ContentFlow::AutoVertical =
		ContentFlow
		(
			ContentOrientation::Vertical,
			ContentLinearDirection::Auto,
			ContentLinearDirection::Auto
		);

	inline constexpr const ContentFlow ContentFlow::Auto =
		ContentFlow
		(
			ContentOrientation::Auto,
			ContentLinearDirection::Auto,
			ContentLinearDirection::Auto
		);

	inline boost::qvm::vec<double, 3> ContentFlow::GetTertiaryPhysicalVector()
	{
		return {0, 0, double(TertiaryDirection)};
	}

	inline boost::qvm::vec<double, 3> ContentFlow::GetTertiaryPositivePhysicalVector()
	{
		return {0, 0, 1};
	}

	inline boost::qvm::vec<double, 3> ContentFlow::GetPrimaryPhysicalVector() const
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return {double(PrimaryDirection), 0, 0};
			case ContentOrientation::Vertical:
				return {0, double(PrimaryDirection), 0};
			case ContentOrientation::Auto:
				throw std::invalid_argument("ContentFlow::GetPrimaryPositivePhysicalVector expects a specific Orientation.");
		}
	}

	inline boost::qvm::vec<double, 3> ContentFlow::GetSecondaryPhysicalVector() const
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return {0, double(SecondaryDirection), 0};
			case ContentOrientation::Vertical:
				return {double(SecondaryDirection), 0, 0};
			case ContentOrientation::Auto:
				throw std::invalid_argument("ContentFlow::GetPrimaryPositivePhysicalVector expects a specific Orientation.");
		}
	}

	inline boost::qvm::vec<double, 3> ContentFlow::GetPrimaryPositivePhysicalVector() const
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return {1, 0, 0};
			case ContentOrientation::Vertical:
				return {0, 1, 0};
			case ContentOrientation::Auto:
				throw std::invalid_argument("ContentFlow::GetPrimaryPositivePhysicalVector expects a specific Orientation.");
		}
	}

	inline boost::qvm::vec<double, 3> ContentFlow::GetSecondaryPositivePhysicalVector() const
	{
		switch (Orientation)
		{
			case ContentOrientation::Horizontal:
				return {0, 1, 0};
			case ContentOrientation::Vertical:
				return {1, 0, 0};
			case ContentOrientation::Auto:
				throw std::invalid_argument("ContentFlow::GetPrimaryPositivePhysicalVector expects a specific Orientation.");
		}
	}
}
}
}

#endif

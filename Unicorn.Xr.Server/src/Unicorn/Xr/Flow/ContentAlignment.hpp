#ifndef Unicorn_Xr_Flow_ContentAlignment_hpp
#define Unicorn_Xr_Flow_ContentAlignment_hpp

#include <stdexcept>

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

#include "ContentFlow.hpp"
#include "ContentLinearPosition.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Flow
{
	//! \brief The coordinate system used by ContentAlignment.
	enum class ContentAlignmentMode
	{
		AutoLogical,		//!< A logical coordinate system based on user culture.
		HorizontalLogical,	//!< A logical horizontal-major coordinate system based on user culture.
		XYZ,				//!< The physical/visual XYZ coordinate system.
	};

	//! \brief A culture-neutral vector by which to align content.
	class ContentAlignment
	{
		public:
			static const ContentAlignment TextStart;
			static const ContentAlignment TextEnd;
			static const ContentAlignment Center;
			static const ContentAlignment CenterStart;
			static const ContentAlignment CenterEnd;
			static const ContentAlignment CenterBack;

			/*!
				\brief Get physical/visual Z alignment factor given a LinearPosition and a ContentAlignmentMode.

				\param position The LinearPosition for the logical or physical Z axis.
				\param mode The ContentAlignmentMode to use.
				\return The physical/visual Z alignment factor.
			*/
			static double GetZ(ContentLinearPosition position, ContentAlignmentMode mode = ContentAlignmentMode::AutoLogical);

			ContentAlignmentMode Mode;						//! \brief The coordinate system to use.
			boost::qvm::vec<ContentLinearPosition, 3> Positions;	//! \brief The positions to align to for each axis.

			ContentAlignment(ContentAlignmentMode mode, const boost::qvm::vec<ContentLinearPosition, 3> &positions) :
				Mode(mode),
				Positions(positions)
			{
			}

			/*!
				\brief Get physical/visual XYZ alignment factors given a ContentFlow.

				\param flow The directions along which user-read content is placed.
				\return The physical/visual XYZ alignment factors.
			*/
			boost::qvm::vec<double, 3> GetXYZ(ContentFlow flow) const;
	};

	inline double ContentAlignment::GetZ(ContentLinearPosition position, ContentAlignmentMode mode)
	{
		constexpr char zDirection = char(ContentLinearDirection::Decreasing);

		switch (mode)
		{
			case ContentAlignmentMode::AutoLogical:
			case ContentAlignmentMode::HorizontalLogical:
				return double(char(position) * zDirection);
				break;
			case ContentAlignmentMode::XYZ:
				return double(char(position));
				break;
			default:
				throw std::invalid_argument("Invalid Content Alignment Mode (not listed in enum)");
		}
	}

	inline boost::qvm::vec<double, 3> ContentAlignment::GetXYZ(ContentFlow flow) const
	{
		constexpr char zDirection = char(ContentLinearDirection::Decreasing);

		switch (Mode)
		{
			case ContentAlignmentMode::AutoLogical:
				switch (flow.Orientation)
				{
					case ContentOrientation::Horizontal:
						return
							{{
								double(char(X(Positions)) * char(flow.PrimaryLinearDirection)),
								double(char(Y(Positions)) * char(flow.SecondaryLinearDirection)),
								double(char(Z(Positions)) * zDirection)
							}};
					case ContentOrientation::Vertical:
						return
							{{
								double(char(Y(Positions)) * char(flow.SecondaryLinearDirection)),
								double(char(X(Positions)) * char(flow.PrimaryLinearDirection)),
								double(char(Z(Positions)) * zDirection)
							}};
					default:
						throw std::invalid_argument("ContentAlignment::GetXYZ expects an exact Content Flow.");
				}
				break;
			case ContentAlignmentMode::HorizontalLogical:
				return
					{{
						double(char(X(Positions)) * char(flow.GetHorizontalDirection())),
						double(char(Y(Positions)) * char(flow.GetVerticalDirection())),
						double(char(Z(Positions)) * zDirection)
					}};
				break;
			case ContentAlignmentMode::XYZ:
				return
				{{
					double(X(Positions)),
					double(Y(Positions)),
					double(Z(Positions))
				}};
			default:
				throw std::invalid_argument("Invalid Content Alignment Mode (not listed in enum)");
		}
	}
}
}
}

#endif

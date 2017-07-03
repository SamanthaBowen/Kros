#ifndef Unicorn_Xr_Flow_ContentAlignment_hpp
#define Unicorn_Xr_Flow_ContentAlignment_hpp

#include <stdexcept>

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

#include "ContentFlow.hpp"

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
			//! \brief The position to align along a given axis.
			enum class LinearPosition :
				char
			{
				Start = -1,	//!< At the negative end or where the user would start reading.
				Center = 0,	//!< At the center.
				End = 1,	//!< At the positive end or where the user would stop reading.
			};

			/*!
				\brief Get physical/visual Z alignment factor given a LinearPosition and a ContentAlignmentMode.

				\param position The LinearPosition for the logical or physical Z axis.
				\param mode The ContentAlignmentMode to use.
				\return The physical/visual Z alignment factor.
			*/
			static double GetZ(LinearPosition position, ContentAlignmentMode mode = ContentAlignmentMode::AutoLogical);

			ContentAlignmentMode Mode;						//! \brief The coordinate system to use.
			boost::qvm::vec<LinearPosition, 3> Positions;	//! \brief The positions to align to for each axis.

			ContentAlignment(ContentAlignmentMode mode, const boost::qvm::vec<LinearPosition, 3> &positions) :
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

	inline double ContentAlignment::GetZ(ContentAlignment::LinearPosition position, ContentAlignmentMode mode)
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
								double(char(X(Positions)) * char(flow.PrimaryDirection)),
								double(char(Y(Positions)) * char(flow.SecondaryDirection)),
								double(char(Z(Positions)) * zDirection)
							}};
					case ContentOrientation::Vertical:
						return
							{{
								double(char(Y(Positions)) * char(flow.SecondaryDirection)),
								double(char(X(Positions)) * char(flow.PrimaryDirection)),
								double(char(Z(Positions)) * zDirection)
							}};
					default:
						throw std::invalid_argument("ContentAlignment::GetXYZ expects an exact Content Direction.");
				}
				break;
			case ContentAlignmentMode::HorizontalLogical:
				switch (flow.Orientation)
				{
					case ContentOrientation::Horizontal:
						return
							{{
								double(char(X(Positions)) * char(flow.PrimaryDirection)),
								double(char(Y(Positions)) * char(flow.SecondaryDirection)),
								double(char(Z(Positions)) * zDirection)
							}};
					case ContentOrientation::Vertical:
						return
								{{
									double(char(X(Positions)) * char(flow.SecondaryDirection)),
									double(char(Y(Positions)) * char(flow.PrimaryDirection)),
									double(char(Z(Positions)) * zDirection)
								}};
					default:
						throw std::invalid_argument("ContentAlignment::GetXYZ expects an exact Content Direction.");
				}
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

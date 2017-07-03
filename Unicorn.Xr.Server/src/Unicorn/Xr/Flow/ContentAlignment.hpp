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
	enum class ContentAlignmentMode
	{
		AutoLogical,
		HorizontalLogical,
		XYZ,
	};

	class ContentAlignment
	{
		public:
			enum class LinearPosition :
				char
			{
				Start = -1,
				Center = 0,
				End = 1,
			};

			static double GetZ(LinearPosition position, ContentAlignmentMode mode = ContentAlignmentMode::AutoLogical);

			ContentAlignmentMode Mode;
			boost::qvm::vec<LinearPosition, 3> Positions;

			ContentAlignment(ContentAlignmentMode mode, const boost::qvm::vec<LinearPosition, 3> &positions) :
				Mode(mode),
				Positions(positions)
			{
			}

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

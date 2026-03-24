/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_XrUi_Layout_Alignment_hpp
#define Kros_XrUi_Layout_Alignment_hpp

#include <stdexcept>

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

#include "Flow.hpp"
#include "LinearAlignment.hpp"

namespace Kros::XrUi::Layout
{
	// TODO: Obsolete, merge with Styling.

	// ** TODO: AxisMode?
	//! \brief The coordinate system used by Alignment.
	enum class AlignmentMode
	{
		AutoLogical,		//!< A logical coordinate system based on user culture.
		HorizontalLogical,	//!< A logical horizontal-major coordinate system based on user culture.
		XYZ,				//!< The physical/visual XYZ coordinate system.
	};

	//! \brief A culture-neutral vector by which to align content.
	class Alignment
	{
		public:
			static const Alignment TextStartCenter;
			static const Alignment TextStartBack;
			static const Alignment TextEndCenter;
			static const Alignment TextEndBack;
			static const Alignment CenterCenter;
			static const Alignment CenterBack;
			static const Alignment CenterStartBack;
			static const Alignment CenterEndBack;

			/*!
				\brief Get physical/visual Z alignment factor given a LinearPosition and an AlignmentMode.

				\param position The LinearPosition for the logical or physical Z axis.
				\param mode The AlignmentMode to use.
				\return The physical/visual Z alignment factor.
			*/
			//static double GetZ(LinearPosition position, AlignmentMode mode = AlignmentMode::AutoLogical);

			AlignmentMode Mode;						//! \brief The coordinate system to use.
			boost::qvm::vec<LinearAlignment, 3> Positions;	//! \brief The positions to align to for each axis.

			constexpr Alignment(AlignmentMode mode, const boost::qvm::vec<LinearAlignment, 3> &positions);

			/*!
				\brief Get physical/visual XYZ alignment factors given a Flow.

				\param flow The directions along which user-read content is placed.
				\return The physical/visual XYZ alignment factors.
			*/
			boost::qvm::vec<double, 3> GetXYZ(Flow flow) const;
	};

	inline constexpr Alignment::Alignment(AlignmentMode mode, const boost::qvm::vec<LinearAlignment, 3> &positions) :
		Mode(mode),
		Positions(positions)
	{
	}

	/*
	inline double Alignment::GetZ(ContentLinearPosition position, ContentAlignmentMode mode)
	{
		constexpr signed char zDirection = signed char(LinearDirection::Decreasing);

		switch (mode)
		{
			case AlignmentMode::AutoLogical:
			case AlignmentMode::HorizontalLogical:
				return double(signed char(position) * zDirection);
				break;
			case AlignmentMode::XYZ:
				return double(signed char(position));
				break;
			default:
				throw std::invalid_argument("Invalid Layout Alignment Mode (not listed in enum)");
		}
	}
	*/

	inline boost::qvm::vec<double, 3> Alignment::GetXYZ(Flow flow) const
	{
		constexpr int8_t zDirection = int8_t(LinearDirection::Decreasing);

		switch (Mode)
		{
			case AlignmentMode::AutoLogical:
				switch (flow.Orientation)
				{
					case Orientation::Horizontal:
						return
							{
								double(int8_t(X(Positions)) * int8_t(flow.PrimaryLinearDirection)),
								double(int8_t(Y(Positions)) * int8_t(flow.SecondaryLinearDirection)),
								double(int8_t(Z(Positions)) * zDirection)
							};
					case Orientation::Vertical:
						return
							{
								double(int8_t(Y(Positions)) * int8_t(flow.SecondaryLinearDirection)),
								double(int8_t(X(Positions)) * int8_t(flow.PrimaryLinearDirection)),
								double(int8_t(Z(Positions)) * zDirection)
							};
					default:
						throw std::invalid_argument("Layout::Alignment::GetXYZ expects an exact Flow.");
				}
				break;
			case AlignmentMode::HorizontalLogical:
				return
					{
						double(int8_t(X(Positions)) * int8_t(flow.GetHorizontalDirection())),
						double(int8_t(Y(Positions)) * int8_t(flow.GetVerticalDirection())),
						double(int8_t(Z(Positions)) * zDirection)
					};
				break;
			case AlignmentMode::XYZ:
				return
					{
						double(X(Positions)),
						double(Y(Positions)),
						double(Z(Positions))
					};
				break;
		}

		throw std::invalid_argument("Invalid Layout Alignment Mode (not listed in enum)");
	}
}

#endif

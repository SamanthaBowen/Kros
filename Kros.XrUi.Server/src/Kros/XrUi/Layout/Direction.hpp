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

#ifndef Kros_XrUi_Layout_Direction_hpp
#define Kros_XrUi_Layout_Direction_hpp

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

#include "Axis.hpp"
#include "LinearDirection.hpp"
#include "Orientation.hpp"

namespace Kros::XrUi::Layout
{
	// TODO: Obsolete, merge with Styling.

	class Flow;

	//! \brief A culture-neutral direction.
	class Direction
	{
		public:
			static const Direction Up;				//!< The physcial/visual up direction.
			static const Direction Down;			//!< The physcial/visual down direction.
			static const Direction Left;			//!< The physcial/visual left direction.
			static const Direction Right;			//!< The physcial/visual right direction.

			static const Direction Front;			//!< The physcial/visual front direction.
			static const Direction Back;			//!< The physcial/visual back direction.

			static const Direction Previous;		//!< The logical previous direction.
			static const Direction Next;			//!< The logical next direction.
			static const Direction PreviousLine;	//!< The logical previous line direction.
			static const Direction NextLine;		//!< The logical next line direction.

			Axis Axis;								//! \brief The axis along which the direction points.
			LinearDirection LinearDirection;		//! \brief The direction along the axis.

			constexpr Direction(Layout::Axis axis, Layout::LinearDirection linearDirection);

			boost::qvm::vec<double, 3> GetUnitVec() const;
			boost::qvm::vec<double, 3> GetUnitVec(Flow flow) const;
			boost::qvm::vec<double, 3> GetPositiveUnitVec() const;
			boost::qvm::vec<double, 3> GetPositiveUnitVec(Flow flow) const;
			boost::qvm::vec<bool, 3> GetPositiveMaskVec() const;
			boost::qvm::vec<bool, 3> GetPositiveMaskVec(Flow flow) const;
			Orientation GetOrientation(Flow flow) const;

			Direction GetLogicalDirection(Flow flow) const;
			Direction GetPhysicalDirection(Flow flow) const;

			template <typename T>
			T GetDirectedComponentOf(const boost::qvm::vec<T, 3> &v) const;

			template <typename T>
			T GetAxisAlignedComponentOf(const boost::qvm::vec<T, 3> &v) const;

			template <typename T>
			T &GetAxisAlignedComponentOf(boost::qvm::vec<T, 3> &v) const;
	};

	inline constexpr Direction::Direction(Layout::Axis axis, Layout::LinearDirection linearDirection) :
		Axis(axis),
		LinearDirection(linearDirection)
	{
	}

	inline constexpr const Direction Direction::Up =
		Direction(Axis::Y, LinearDirection::Increasing);

	inline constexpr const Direction Direction::Down =
		Direction(Axis::Y, LinearDirection::Decreasing);

	inline constexpr const Direction Direction::Left =
		Direction(Axis::X, LinearDirection::Decreasing);

	inline constexpr const Direction Direction::Right =
		Direction(Axis::X, LinearDirection::Increasing);

	inline constexpr const Direction Direction::Front =
		Direction(Axis::Z, LinearDirection::Increasing);

	inline constexpr const Direction Direction::Back =
		Direction(Axis::Z, LinearDirection::Decreasing);

	inline constexpr const Direction Direction::Previous =
		Direction(Axis::LogicalPrimary, LinearDirection::Decreasing);

	inline constexpr const Direction Direction::Next =
		Direction(Axis::LogicalPrimary, LinearDirection::Increasing);

	inline constexpr const Direction Direction::PreviousLine =
		Direction(Axis::LogicalSecondary, LinearDirection::Decreasing);

	inline constexpr const Direction Direction::NextLine =
		Direction(Axis::LogicalSecondary, LinearDirection::Increasing);
}

#include "Flow.hpp"

namespace Kros::XrUi::Layout
{
	inline boost::qvm::vec<double, 3> Direction::GetUnitVec() const
	{
		switch (Axis)
		{
			case Axis::X:
				return {double(LinearDirection), 0, 0};
			case Axis::Y:
				return {0, double(LinearDirection), 0};
			case Axis::Z:
				return {0, 0, double(LinearDirection)};
			case Axis::LogicalPrimary:
			case Axis::LogicalSecondary:
			case Axis::LogicalTertiary:
				throw std::logic_error("Without a known Flow, the Direction must be physical.");
		}
	}

	inline boost::qvm::vec<double, 3> Direction::GetUnitVec(Flow flow) const
	{
		return GetPhysicalDirection(flow).GetUnitVec();
	}

	inline boost::qvm::vec<double, 3> Direction::GetPositiveUnitVec() const
	{
		switch (Axis)
		{
			case Axis::X:
				return {1, 0, 0};
			case Axis::Y:
				return {0, 1, 0};
			case Axis::Z:
				return {0, 0, 1};
			case Axis::LogicalPrimary:
			case Axis::LogicalSecondary:
			case Axis::LogicalTertiary:
				throw std::logic_error("Without a known Flow, the Direction must be physical.");
		}
	}

	inline boost::qvm::vec<double, 3> Direction::GetPositiveUnitVec(Flow flow) const
	{
		return GetPhysicalDirection(flow).GetPositiveUnitVec();
	}

	inline boost::qvm::vec<bool, 3> Direction::GetPositiveMaskVec() const
	{
		switch (Axis)
		{
			case Axis::X:
				return {true, false, false};
			case Axis::Y:
				return {false, true, false};
			case Axis::Z:
				return {false, false, true};
			case Axis::LogicalPrimary:
			case Axis::LogicalSecondary:
			case Axis::LogicalTertiary:
				throw std::logic_error("Without a known Flow, the Direction must be physical.");
		}
	}

	inline boost::qvm::vec<bool, 3> Direction::GetPositiveMaskVec(Flow flow) const
	{
		return GetPhysicalDirection(flow).GetPositiveMaskVec();
	}

	inline Orientation Direction::GetOrientation(Flow flow) const
	{
		switch (Axis)
		{
			case Axis::LogicalPrimary:
				return flow.Orientation;
				break;
			case Axis::LogicalSecondary:
				switch (flow.Orientation)
				{
					case Orientation::Horizontal:
						return Orientation::Vertical;
					case Orientation::Vertical:
						return Orientation::Horizontal;
					case Orientation::Auto:
						throw std::invalid_argument("Layout::Direction::GetLogicalDirection expects an exact Layout Flow.");
				}

				throw std::invalid_argument("Invalid Flow Orientation enum value");
				break;
			case Axis::X:
				return Orientation::Horizontal;
			case Axis::Y:
				return Orientation::Vertical;
			case Axis::LogicalTertiary:
			case Axis::Z:
				throw std::invalid_argument("Z Direction is neither horizontal nor vertical.");
		}

		throw std::logic_error("Invalid Layout Direction Axis (not listed in enum)");
	}

	inline Direction Direction::GetLogicalDirection(Flow flow) const
	{
		switch (Axis)
		{
			case Axis::LogicalPrimary:
			case Axis::LogicalSecondary:
			case Axis::LogicalTertiary:
				return *this;
				break;
			case Axis::X:
				switch (flow.Orientation)
				{
					case Orientation::Horizontal:
						return
							Direction
							(
								Axis::LogicalPrimary,
								Layout::LinearDirection(int8_t(flow.PrimaryLinearDirection) * int8_t(LinearDirection))
							);
					case Orientation::Vertical:
						return
							Direction
							(
								Axis::LogicalSecondary,
								Layout::LinearDirection(int8_t(flow.SecondaryLinearDirection) * int8_t(LinearDirection))
							);
					case Orientation::Auto:
						throw std::invalid_argument("Layout::Direction::GetLogicalDirection expects an exact Layout Flow.");
				}

				throw std::invalid_argument("Invalid Flow Orientation enum value");
				break;
			case Axis::Y:
				switch (flow.Orientation)
				{
					case Orientation::Horizontal:
						return
							Direction
							(
								Axis::LogicalSecondary,
								Layout::LinearDirection(int8_t(flow.SecondaryLinearDirection) * int8_t(LinearDirection))
							);
					case Orientation::Vertical:
						return
							Direction
							(
								Axis::LogicalPrimary,
								Layout::LinearDirection(int8_t(flow.PrimaryLinearDirection) * int8_t(LinearDirection))
							);
					case Orientation::Auto:
						throw std::invalid_argument("Layout::Direction::GetLogicalDirection expects an exact Layout Flow.");
				}

				throw std::invalid_argument("Invalid Flow Orientation enum value");
				break;
			case Axis::Z:
				return
					Direction
					(
						Axis::LogicalTertiary,
						Layout::LinearDirection(-int8_t(LinearDirection))
					);
				break;
		}

		throw std::logic_error("Invalid Layout Direction Axis (not listed in enum)");
	}

	inline Direction Direction::GetPhysicalDirection(Flow flow) const
	{
		switch (Axis)
		{
			case Axis::X:
			case Axis::Y:
			case Axis::Z:
				return *this;
				break;
			case Axis::LogicalPrimary:
				switch (flow.Orientation)
				{
					case Orientation::Horizontal:
						return
							Direction
							(
								Axis::X,
								Layout::LinearDirection(int8_t(flow.PrimaryLinearDirection) * int8_t(LinearDirection))
							);
					case Orientation::Vertical:
						return
							Direction
							(
								Axis::Y,
								Layout::LinearDirection(int8_t(flow.PrimaryLinearDirection) * int8_t(LinearDirection))
							);
					case Orientation::Auto:
						throw std::invalid_argument("Layout::Direction::GetPhysicalDirection expects an exact Layout Flow.");
				}

				throw std::invalid_argument("Invalid Flow Orientation enum value");
				break;
			case Axis::LogicalSecondary:
				switch (flow.Orientation)
				{
					case Orientation::Horizontal:
						return
							Direction
							(
								Axis::Y,
								Layout::LinearDirection(int8_t(flow.SecondaryLinearDirection) * int8_t(LinearDirection))
							);
					case Orientation::Vertical:
						return
							Direction
							(
								Axis::X,
								Layout::LinearDirection(int8_t(flow.SecondaryLinearDirection) * int8_t(LinearDirection))
							);
					case Orientation::Auto:
						throw std::invalid_argument("Layout::Direction::GetPhysicalDirection expects an exact Layout Flow.");
				}

				throw std::invalid_argument("Invalid Layout Orientation enum value");
				break;
			case Axis::LogicalTertiary:
				return
					Direction
					(
						Axis::Z,
						Layout::LinearDirection(-int8_t(LinearDirection))
					);
				break;
		}

		throw std::logic_error("Invalid Layout Direction Axis (not listed in enum)");
	}

	template <typename T>
	inline T Direction::GetDirectedComponentOf(const boost::qvm::vec<T, 3> &v) const
	{
		return int8_t(LinearDirection) * GetAxisAlignedComponentOf(v);
	}

	template <typename T>
	inline T Direction::GetAxisAlignedComponentOf(const boost::qvm::vec<T, 3> &v) const
	{
		switch (Axis)
		{
			case Axis::X:
				return boost::qvm::X(v);
			case Axis::Y:
				return boost::qvm::Y(v);
			case Axis::Z:
				return boost::qvm::Z(v);
			case Axis::LogicalPrimary:
			case Axis::LogicalSecondary:
			case Axis::LogicalTertiary:
				throw std::invalid_argument("Layout::Direction::GetAxisAlignedComponentOf only works on Physical Axises.");
		}

		throw std::logic_error("Invalid Layout Direction Axis (not listed in enum)");
	}

	template <typename T>
	inline T &Direction::GetAxisAlignedComponentOf(boost::qvm::vec<T, 3> &v) const
	{
		switch (Axis)
		{
			case Axis::X:
				return boost::qvm::X(v);
			case Axis::Y:
				return boost::qvm::Y(v);
			case Axis::Z:
				return boost::qvm::Z(v);
			case Axis::LogicalPrimary:
			case Axis::LogicalSecondary:
			case Axis::LogicalTertiary:
				throw std::logic_error("Layout::Direction::GetAxisAlignedComponentOf only works on Physical Axises.");
		}

		throw std::logic_error("Invalid Layout Direction Axis (not listed in enum)");
	}
}

#endif

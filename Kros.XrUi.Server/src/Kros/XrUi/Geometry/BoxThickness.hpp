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

#ifndef Kros_XrUi_Geometry_BoxThickness_hpp
#define Kros_XrUi_Geometry_BoxThickness_hpp

#include <utility>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Utils/Geometry/BoxFaces3d.hpp>

#include "Quantities.hpp"

namespace Kros::XrUi::Geometry
{
	//! \brief Describes a thickness length for each side of a 3D box.
	struct BoxThickness
	{
		using Length = boost::units::quantity<boost::units::si::length>;

		Length Left;	//!< The thickness of the left side.
		Length Right;	//!< The thickness of the right side.
		Length Bottom;	//!< The thickness of the bottom side.
		Length Top;		//!< The thickness of the top side.
		Length Back;	//!< The thickness of the back side.
		Length Front;	//!< The thickness of the front side.

		//! \brief Construct with zero thickness on each side.
		constexpr BoxThickness();

		constexpr BoxThickness(Length value);
		constexpr BoxThickness(std::pair<Length, Length> xValues, std::pair<Length, Length> yValues, std::pair<Length, Length> zValues);
		constexpr BoxThickness(Length left, Length right, Length bottom, Length top, Length back, Length front);
		constexpr BoxThickness(Utils::BoxFaces3d<Length> value);
		
		constexpr bool operator ==(const BoxThickness &rhs) const;
		constexpr bool operator !=(const BoxThickness &rhs) const;
		BoxThickness &operator +=(const BoxThickness &rhs);
		BoxThickness operator +(const BoxThickness &rhs) const;
		BoxThickness operator *(double rhs) const;
		BoxThickness operator /(double rhs) const;
		
		size_t hash_code() const;

		//! \brief Get the offset of the center of a box caused by padding of this thickness.
		boost::qvm::vec<Length, 3> GetCenterDelta() const;

		//! \brief Get the difference of the size of a box caused by padding of this thickness.
		boost::qvm::vec<Length, 3> GetSizeDelta() const;
	};
	
	inline constexpr BoxThickness::BoxThickness() :
		BoxThickness(Length::from_value(0))
	{
	}
	
	inline constexpr BoxThickness::BoxThickness(Length value) :
		BoxThickness(value, value, value, value, value, value)
	{
	}
	
	inline constexpr BoxThickness::BoxThickness
	(
		std::pair<Length, Length> xValues, std::pair<Length, Length> yValues, std::pair<Length, Length> zValues
	) :
		BoxThickness(xValues.first, xValues.second, yValues.first, yValues.second, zValues.first, zValues.second)
	{
	}

	inline constexpr BoxThickness::BoxThickness(Length left, Length right, Length bottom, Length top, Length back, Length front) :
		Left(left),
		Right(right),
		Bottom(bottom),
		Top(top),
		Back(back),
		Front(front)
	{
	}

	inline constexpr BoxThickness::BoxThickness(Utils::BoxFaces3d<Length> value) :
		Left(value.Left),
		Right(value.Right),
		Bottom(value.Bottom),
		Top(value.Top),
		Back(value.Back),
		Front(value.Front)
	{
	}

	inline constexpr bool BoxThickness::operator ==(const BoxThickness &rhs) const
	{
		return
			(Left == rhs.Left) and
			(Right == rhs.Right) and
			(Bottom == rhs.Bottom) and
			(Top == rhs.Top) and
			(Front == rhs.Front) and
			(Back == rhs.Back);
	}

	inline constexpr bool BoxThickness::operator !=(const BoxThickness &rhs) const
	{
		return
			(Left != rhs.Left) or
			(Right != rhs.Right) or
			(Bottom != rhs.Bottom) or
			(Top != rhs.Top) or
			(Front != rhs.Front) or
			(Back != rhs.Back);
	}
	
	inline BoxThickness &BoxThickness::operator +=(const BoxThickness &rhs)
	{
		Left += rhs.Left;
		Right += rhs.Right;
		Bottom += rhs.Bottom;
		Top += rhs.Top;
		Front += rhs.Front;
		Back += rhs.Back;
		
		return *this;
	}
	
	inline BoxThickness BoxThickness::operator +(const BoxThickness &rhs) const
	{
		return
			BoxThickness
			(
				std::pair<Length, Length> { Left + rhs.Left, Right + rhs.Right },
				std::pair<Length, Length> { Bottom + rhs.Bottom, Top + rhs.Top },
				std::pair<Length, Length> { Back + rhs.Back, Front + rhs.Front }
			);
	}

	inline BoxThickness BoxThickness::operator *(double rhs) const
	{
		return
			BoxThickness
			(
				std::pair<Length, Length> { Left * rhs, Right * rhs },
				std::pair<Length, Length> { Bottom * rhs, Top * rhs },
				std::pair<Length, Length> { Back * rhs, Front * rhs }
			);
	}

	inline BoxThickness BoxThickness::operator /(double rhs) const
	{
		return
			BoxThickness
			(
				std::pair<Length, Length> { Left / rhs, Right / rhs },
				std::pair<Length, Length> { Bottom / rhs, Top / rhs },
				std::pair<Length, Length> { Back / rhs, Front / rhs }
			);
	}


	inline size_t BoxThickness::hash_code() const
	{
		return
			Utils::combined_hash
			(
				Left.value(), Right.value(),
				Bottom.value(), Top.value(),
				Front.value(), Back.value()
			);
	}
	
	inline boost::qvm::vec<Length, 3> BoxThickness::GetCenterDelta() const
	{
		return
			{
				(Left - Right)/2,
				(Bottom - Top)/2,
				(Back - Front)/2
			};
	}
	
	inline boost::qvm::vec<Length, 3> BoxThickness::GetSizeDelta() const
	{
		return
			{
				Left + Right,
				Bottom + Top,
				Back + Front
			};
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Geometry::BoxThickness>
	{
		inline size_t operator ()(const Kros::XrUi::Geometry::BoxThickness &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif

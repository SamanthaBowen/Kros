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

#ifndef Kros_XrUi_Styling_Layout_Resizability_hpp
#define Kros_XrUi_Styling_Layout_Resizability_hpp

#include <cstddef>
#include <Kros/Utils/Geometry/Vec.hpp>
#include <Kros/Utils/Hash/hash.hpp>

namespace Kros::XrUi::Styling
{
	struct Resizability
	{
		bool Horizontal;
		bool Vertical;
		bool Depthical;

		constexpr Resizability();
		constexpr Resizability(bool all);
		constexpr Resizability(bool horizontal, bool vertical);
		constexpr Resizability(bool horizontal, bool vertical, bool depthical);

		operator Utils::Geometry::Vec3<bool>() const;

		constexpr bool operator ==(Resizability rhs) const;
		constexpr bool operator !=(Resizability rhs) const;

		constexpr size_t hash_code() const;
	};

	inline constexpr Resizability::Resizability() :
		Resizability(false, false)
	{
	}

	inline constexpr Resizability::Resizability(bool all) :
		Resizability(all, all, all)
	{
	}

	inline constexpr Resizability::Resizability(bool horizontal, bool vertical) :
		Resizability(horizontal, vertical, false)
	{
	}

	inline constexpr Resizability::Resizability(bool horizontal, bool vertical, bool depthical) :
		Horizontal(horizontal),
		Vertical(vertical),
		Depthical(depthical)
	{
	}

	inline Resizability::operator Utils::Geometry::Vec3<bool>() const
	{
		return { Horizontal, Vertical, Depthical };
	}

	inline constexpr bool Resizability::operator ==(Resizability rhs) const
	{
		return
			(Horizontal == rhs.Horizontal) and
			(Vertical == rhs.Vertical) and
			(Depthical == rhs.Depthical);
	}

	inline constexpr bool Resizability::operator !=(Resizability rhs) const
	{
		return
			(Horizontal != rhs.Horizontal) or
			(Vertical != rhs.Vertical) or
			(Depthical != rhs.Depthical);
	}

	inline constexpr size_t Resizability::hash_code() const
	{
		return Utils::combined_hash(Horizontal, Vertical, Depthical);
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Styling::Resizability>
	{
		inline constexpr size_t operator ()(const Kros::XrUi::Styling::Resizability &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif

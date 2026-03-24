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

#ifndef Kros_XrUi_Styling_Layout_Framing_hpp
#define Kros_XrUi_Styling_Layout_Framing_hpp

#include <boost/qvm/vec.hpp>
#include <Kros/Utils/Geometry/BoxFaces3d.hpp>
#include "Kros/XrUi/Geometry/BoxThickness.hpp"
#include "Kros/XrUi/Geometry/Quantities.hpp"

namespace Kros::XrUi::Styling
{
	class FramingFaces
	{
		public:
			static const FramingFaces None;

			constexpr FramingFaces();

			constexpr FramingFaces
			(
				Utils::BoxFaces3d<Geometry::Length> thickness,
				Utils::BoxFaces3d<bool> visibility
			);

			constexpr bool operator ==(const FramingFaces &rhs) const;
			constexpr bool operator !=(const FramingFaces &rhs) const;
			constexpr size_t hash_code() const;

			constexpr Utils::BoxFaces3d<Geometry::Length> GetThickness() const;
			constexpr Utils::BoxFaces3d<bool> GetVisibility() const;
		private:
			Utils::BoxFaces3d<Geometry::Length> mThickness;
			Utils::BoxFaces3d<bool> mVisibility;
	};

	inline constexpr FramingFaces::FramingFaces() :
		FramingFaces
		(
			{
				Geometry::Length::from_value(0), Geometry::Length::from_value(0),
				Geometry::Length::from_value(0), Geometry::Length::from_value(0),
				Geometry::Length::from_value(0), Geometry::Length::from_value(0)
			},
			{
				false, false, false, false, false, false
			}
		)
	{
	}

	inline constexpr FramingFaces::FramingFaces
	(
		Utils::BoxFaces3d<Geometry::Length> thickness,
		Utils::BoxFaces3d<bool> visibility
	) :
		mThickness
		{
			visibility.Left ? thickness.Left : Geometry::Length::from_value(0),
			visibility.Right ? thickness.Right : Geometry::Length::from_value(0),
			visibility.Bottom ? thickness.Bottom : Geometry::Length::from_value(0),
			visibility.Top ? thickness.Top : Geometry::Length::from_value(0),
			visibility.Back ? thickness.Back : Geometry::Length::from_value(0),
			visibility.Front ? thickness.Front : Geometry::Length::from_value(0)
		},
		mVisibility(visibility)
	{
	}
	
	constexpr const FramingFaces FramingFaces::None {};

	inline constexpr bool FramingFaces::operator ==(const FramingFaces &rhs) const
	{
		return
			(mThickness == rhs.mThickness) and
			(mVisibility == rhs.mVisibility);
	}

	inline constexpr bool FramingFaces::operator !=(const FramingFaces &rhs) const
	{
		return !(*this == rhs);
	}

	inline constexpr size_t FramingFaces::hash_code() const
	{
		return
			Utils::combined_hash
			(
				mThickness.Left.value(), mThickness.Right.value(),
				mThickness.Bottom.value(), mThickness.Top.value(),
				mThickness.Back.value(), mThickness.Front.value(),
				mVisibility
			);
	}

	inline constexpr Utils::BoxFaces3d<Geometry::Length> FramingFaces::GetThickness() const
	{
		return mThickness;
	}

	inline constexpr Utils::BoxFaces3d<bool> FramingFaces::GetVisibility() const
	{
		return mVisibility;
	}

	struct Framing
	{
		static const Framing None;

		FramingFaces Faces;

		constexpr Framing() = default;
		constexpr Framing(const FramingFaces &faces);

		constexpr bool operator ==(const Framing &rhs) const;
		constexpr bool operator !=(const Framing &rhs) const;
		constexpr size_t hash_code() const;

		Geometry::BoxThickness GetThickness() const;
	};

	inline constexpr Framing::Framing(const FramingFaces &faces) :
		Faces(faces)
	{
	}

	constexpr const Framing Framing::None {};

	inline constexpr bool Framing::operator ==(const Framing &rhs) const
	{
		return Faces == rhs.Faces;
	}

	inline constexpr bool Framing::operator !=(const Framing &rhs) const
	{
		return Faces != rhs.Faces;
	}

	inline constexpr size_t Framing::hash_code() const
	{
		return Faces.hash_code();
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Styling::Framing>
	{
		constexpr size_t operator ()(const Kros::XrUi::Styling::Framing &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif

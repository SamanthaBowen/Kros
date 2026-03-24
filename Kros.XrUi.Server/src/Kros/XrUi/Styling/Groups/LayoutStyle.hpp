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

#ifndef Kros_XrUi_Styling_Groups_LayoutStyle_hpp
#define Kros_XrUi_Styling_Groups_LayoutStyle_hpp

#include <optional>
#include <Kros/Utils/Hash/hash.hpp>
#include "Kros/XrUi/Geometry/BoxThickness.hpp"
#include "Kros/XrUi/Styling/Layout/SizeComputed.hpp"
#include "Kros/XrUi/Styling/Layout/Resizability.hpp"
#include "Kros/XrUi/Styling/Layout/Framing.hpp"

namespace Kros::XrUi::Styling
{
	class ColorStyle;
	class ModelStyle;
	class Flow;
	class FlowStyleSpec;

	struct LayoutStyle
	{
		SizeComputed Size;

		//! \brief The spacing between frame border and surroundings.
		Geometry::BoxThickness Margin;

		//! \brief The spacing between Widget border and frame border.
		Geometry::BoxThickness Padding;

		Resizability Resizability;
		Framing Framing;

		LayoutStyle();

		LayoutStyle
		(
			const SizeComputed &size,
			struct Resizability resizability,
			const Geometry::BoxThickness &margin,
			const Geometry::BoxThickness &padding,
			const struct Framing &framing
		);

		bool operator ==(const LayoutStyle &rhs) const;
		bool operator !=(const LayoutStyle &rhs) const;

		size_t hash_code() const;

		Geometry::BoxThickness GetArrangementBoxThickness() const;
		boost::qvm::vec<Geometry::Length, 3> GetArrangementSizeDelta() const;
		SizeSemiresolved GetSemiresolvedArrangementSize(boost::qvm::vec<Geometry::Length, 3> preferredSize) const;
	};

	inline LayoutStyle::LayoutStyle() :
		Size(SizeComputed::Auto),
		Resizability()
	{
	}

	inline LayoutStyle::LayoutStyle
	(
		const SizeComputed &size,
		struct Resizability resizability,
		const Geometry::BoxThickness &margin, const Geometry::BoxThickness &padding,
		const struct Framing &framing
	) :
		Size(size),
		Resizability(resizability),
		Margin(margin),
		Padding(padding),
		Framing(framing)
	{
	}

	inline bool LayoutStyle::operator ==(const LayoutStyle &rhs) const
	{
		return
			Size == rhs.Size and
			Resizability == rhs.Resizability and
			Margin == rhs.Margin and
			Padding == rhs.Padding and
			Framing == rhs.Framing;
	}

	inline bool LayoutStyle::operator !=(const LayoutStyle &rhs) const
	{
		return !(*this == rhs);
	}

	inline size_t LayoutStyle::hash_code() const
	{
		return Utils::combined_hash(Size, Resizability, Margin, Padding, Framing);
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Styling::LayoutStyle>
	{
		inline size_t operator ()(const Kros::XrUi::Styling::LayoutStyle &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif

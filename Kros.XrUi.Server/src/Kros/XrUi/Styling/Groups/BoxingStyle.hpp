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

#ifndef Kros_XrUi_Styling_Groups_BoxingStyle_hpp
#define Kros_XrUi_Styling_Groups_BoxingStyle_hpp

#include <optional>
#include <Kros/Utils/Hash/hash.hpp>

#include "Kros/XrUi/Scenes/Materials/PhongMaterial.hpp"

#include "../BoxThicknessSpec.hpp"
#include "../MaterialSpec.hpp"

namespace Kros::XrUi::Styling
{
	class ColorStyle;
	class ModelStyle;
	class Flow;
	class FlowStyleSpec;

	struct BoxingStyle
	{
		Utils::poly_any<Scenes::Material> FrameMaterial;

		BoxingStyle();
		BoxingStyle(Utils::poly_any<Scenes::Material> frameMaterial);

		bool operator ==(const BoxingStyle &rhs) const;
		bool operator !=(const BoxingStyle &rhs) const;

		size_t hash_code() const;
	};

	inline BoxingStyle::BoxingStyle() :
		FrameMaterial(Scenes::PhongMaterial({ 0.5, 0.5, 0.5, 1.0 }, { 0.25, 0.25, 0.25, 1.0 }, { 0.25, 0.25, 0.25, 1.0 }))
	{
	}

	inline BoxingStyle::BoxingStyle(Utils::poly_any<Scenes::Material> frameMaterial) :
		FrameMaterial(std::move(frameMaterial))
	{
	}

	inline bool BoxingStyle::operator ==(const BoxingStyle &rhs) const
	{
		return
			FrameMaterial == rhs.FrameMaterial;
	}

	inline bool BoxingStyle::operator !=(const BoxingStyle &rhs) const
	{
		return
			FrameMaterial != rhs.FrameMaterial;
	}

	inline size_t BoxingStyle::hash_code() const
	{
		return Utils::combined_hash(FrameMaterial);
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Styling::BoxingStyle>
	{
		inline size_t operator ()(const Kros::XrUi::Styling::BoxingStyle &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif

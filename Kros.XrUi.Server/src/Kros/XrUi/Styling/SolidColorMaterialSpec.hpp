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

#ifndef Kros_XrUi_Styling_SolidColorMaterialSpec_hpp
#define Kros_XrUi_Styling_SolidColorMaterialSpec_hpp

#include "Kros/XrUi/Scenes/Materials/SolidColorMaterial.hpp"
#include "ColoraSpec.hpp"

namespace Kros::XrUi::Styling
{
	class SolidColorMaterialSpec
	{
		public:
			constexpr SolidColorMaterialSpec();
			constexpr SolidColorMaterialSpec(const SolidColorMaterialSpec &other) = default;
			
			constexpr SolidColorMaterialSpec(const ColoraSpec &color);
			
			explicit operator Scenes::SolidColorMaterial() const;
			
			constexpr bool operator ==(const SolidColorMaterialSpec &rhs) const;
			constexpr bool operator !=(const SolidColorMaterialSpec &rhs) const;
			
			constexpr ColoraSpec GetColor() const;
			
			constexpr bool GetIsFullySpecified() const;
			Scenes::SolidColorMaterial Compute(const ColorStyle &colorStyle) const;
		private:
			ColoraSpec mColor;
	};
	
	inline constexpr SolidColorMaterialSpec::SolidColorMaterialSpec()
	{
	}
	
	inline constexpr SolidColorMaterialSpec::SolidColorMaterialSpec(const ColoraSpec &color) :
		mColor(color)
	{
	}
	
	inline SolidColorMaterialSpec::operator Scenes::SolidColorMaterial() const
	{
		return
			Scenes::SolidColorMaterial(Aux::Graphics::Colors::Colora(mColor));
	}
	
	inline constexpr bool SolidColorMaterialSpec::operator ==(const SolidColorMaterialSpec &rhs) const
	{
		return
			(mColor == rhs.mColor);
	}
	
	inline constexpr bool SolidColorMaterialSpec::operator !=(const SolidColorMaterialSpec &rhs) const
	{
		return
			(mColor != rhs.mColor);
	}
	
	inline constexpr bool SolidColorMaterialSpec::GetIsFullySpecified() const
	{
		return
			mColor.GetIsFullySpecified();
	}
	
	inline Scenes::SolidColorMaterial SolidColorMaterialSpec::Compute(const ColorStyle &colorStyle) const
	{
		return Scenes::SolidColorMaterial(mColor.Compute(colorStyle, std::nullopt));
	}
}

#endif

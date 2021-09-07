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

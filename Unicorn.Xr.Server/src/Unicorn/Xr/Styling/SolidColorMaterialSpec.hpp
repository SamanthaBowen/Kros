#ifndef Unicorn_Xr_Styling_SolidColorMaterialSpec_hpp
#define Unicorn_Xr_Styling_SolidColorMaterialSpec_hpp

#include "ColoraSpec.hpp"
#include "SolidColorMaterial.hpp"

namespace Unicorn::Xr::Styling
{
	class SolidColorMaterialSpec
	{
		public:
			constexpr SolidColorMaterialSpec();
			constexpr SolidColorMaterialSpec(const SolidColorMaterialSpec &other) = default;
			
			constexpr SolidColorMaterialSpec(const ColoraSpec &color);
			
			explicit operator SolidColorMaterial() const;
			
			constexpr bool operator ==(const SolidColorMaterialSpec &rhs) const;
			constexpr bool operator !=(const SolidColorMaterialSpec &rhs) const;
			
			constexpr ColoraSpec GetColor() const;
			
			constexpr bool GetIsFullySpecified() const;
			SolidColorMaterial Compute(const ColorStyle &colorStyle) const;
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
	
	inline SolidColorMaterialSpec::operator SolidColorMaterial() const
	{
		return
			SolidColorMaterial(Aux::Graphics::Colors::Colora(mColor));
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
	
	inline SolidColorMaterial SolidColorMaterialSpec::Compute(const ColorStyle &colorStyle) const
	{
		return SolidColorMaterial(mColor.Compute(colorStyle, std::nullopt));
	}
}

#endif

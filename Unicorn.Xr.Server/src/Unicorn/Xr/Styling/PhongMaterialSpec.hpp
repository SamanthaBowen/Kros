#ifndef Unicorn_Xr_Styling_PhongMaterialSpec_hpp
#define Unicorn_Xr_Styling_PhongMaterialSpec_hpp

#include "ColoraSpec.hpp"
#include "PhongMaterial.hpp"

namespace Unicorn::Xr::Styling
{
	enum class SpecularShininessSpecOption
	{
		//Unspecified,
	};
	
	class SpecularShininessSpec
	{
		public:
			//static constexpr SpecularShininessSpecOption Unspecified = SpecularShininessSpecOption::Unspecified;
			
			constexpr SpecularShininessSpec();
			//constexpr SpecularShininessSpec(SpecularShininessSpecOption other);
			constexpr SpecularShininessSpec(double other);
			
			constexpr operator double() const;
			
			constexpr bool operator ==(SpecularShininessSpec rhs) const;
			constexpr bool operator !=(SpecularShininessSpec rhs) const;
			
			constexpr bool GetIsFullySpecified() const;
		private:
			std::optional<double> mValue;
	};
	
	inline constexpr SpecularShininessSpec::SpecularShininessSpec() :
		//SpecularShininessSpec(Unspecified)
		SpecularShininessSpec(1.0)
	{
	}
	
	/*
	inline constexpr SpecularShininessSpec::SpecularShininessSpec(SpecularShininessSpecOption other) :
		mValue(std::nullopt) // NOTE: Assumes other is always Unspecified
	{
	}
	*/
	
	inline constexpr SpecularShininessSpec::SpecularShininessSpec(double other) :
		mValue(other)
	{
	}
	
	inline constexpr SpecularShininessSpec::operator double() const
	{
		return mValue.value();
	}
	
	inline constexpr bool SpecularShininessSpec::operator ==(SpecularShininessSpec rhs) const
	{
		return mValue == rhs.mValue;
	}
	
	inline constexpr bool SpecularShininessSpec::operator !=(SpecularShininessSpec rhs) const
	{
		return mValue != rhs.mValue;
	}
	
	inline constexpr bool SpecularShininessSpec::GetIsFullySpecified() const
	{
		return mValue.has_value();
	}
	
	class PhongMaterialSpec
	{
		public:
			constexpr PhongMaterialSpec();
			constexpr PhongMaterialSpec(const PhongMaterialSpec &other) = default;
			
			constexpr PhongMaterialSpec
			(
				const ColoraSpec &emissiveColor,
				const ColoraSpec &ambientColor,
				const ColoraSpec &diffuseColor,
				const ColoraSpec &specularColor,
				SpecularShininessSpec specularShininess
			);
			
			virtual ~PhongMaterialSpec() = default;
			
			explicit operator PhongMaterial() const;
			
			constexpr bool operator ==(const PhongMaterialSpec &rhs) const;
			constexpr bool operator !=(const PhongMaterialSpec &rhs) const;
			
			constexpr ColoraSpec GetEmissiveColor() const;
			constexpr ColoraSpec GetAmbientColor() const;
			constexpr ColoraSpec GetDiffuseColor() const;
			constexpr ColoraSpec GetSpecularColor() const;
			constexpr double GetSpecularShininess() const;
			
			constexpr bool GetIsFullySpecified() const;
			PhongMaterial Compute(const ColorStyle &colorStyle) const;
		private:
			ColoraSpec mEmissiveColor;
			ColoraSpec mAmbientColor;
			ColoraSpec mDiffuseColor;
			ColoraSpec mSpecularColor;
			SpecularShininessSpec mSpecularShininess;
	};
	
	inline constexpr PhongMaterialSpec::PhongMaterialSpec()
	{
	}
	
	inline constexpr PhongMaterialSpec::PhongMaterialSpec
	(
		const ColoraSpec &emissiveColor,
		const ColoraSpec &ambientColor,
		const ColoraSpec &diffuseColor,
		const ColoraSpec &specularColor,
		SpecularShininessSpec specularShininess
	) :
		mEmissiveColor(emissiveColor),
		mAmbientColor(ambientColor),
		mDiffuseColor(diffuseColor),
		mSpecularColor(specularColor),
		mSpecularShininess(specularShininess)
	{
	}
	
	inline PhongMaterialSpec::operator PhongMaterial() const
	{
		return
			PhongMaterial
			(
				Aux::Graphics::Colors::Colora(mEmissiveColor),
				Aux::Graphics::Colors::Colora(mAmbientColor),
				Aux::Graphics::Colors::Colora(mDiffuseColor),
				Aux::Graphics::Colors::Colora(mSpecularColor),
				double(mSpecularShininess)
			);
	}
	
	inline constexpr bool PhongMaterialSpec::operator ==(const PhongMaterialSpec &rhs) const
	{
		return
			(mEmissiveColor == rhs.mEmissiveColor) and
			(mAmbientColor == rhs.mAmbientColor) and
			(mDiffuseColor == rhs.mDiffuseColor) and
			(mSpecularColor == rhs.mSpecularColor) and
			(mSpecularShininess == rhs.mSpecularShininess);
	}
	
	inline constexpr bool PhongMaterialSpec::operator !=(const PhongMaterialSpec &rhs) const
	{
		return
			(mEmissiveColor != rhs.mEmissiveColor) or
			(mAmbientColor != rhs.mAmbientColor) or
			(mDiffuseColor != rhs.mDiffuseColor) or
			(mSpecularColor != rhs.mSpecularColor) or
			(mSpecularShininess != rhs.mSpecularShininess);
	}
	
	inline constexpr bool PhongMaterialSpec::GetIsFullySpecified() const
	{
		return
			mEmissiveColor.GetIsFullySpecified() and
			mAmbientColor.GetIsFullySpecified() and
			mDiffuseColor.GetIsFullySpecified() and
			mSpecularColor.GetIsFullySpecified() and
			mSpecularShininess.GetIsFullySpecified();
	}
	
	inline PhongMaterial PhongMaterialSpec::Compute(const ColorStyle &colorStyle) const
	{
		return
			PhongMaterial
			(
				mEmissiveColor.Compute(colorStyle, std::nullopt),
				mAmbientColor.Compute(colorStyle, std::nullopt),
				mDiffuseColor.Compute(colorStyle, std::nullopt),
				mSpecularColor.Compute(colorStyle, std::nullopt),
				mSpecularShininess
			);
	}
}

#endif

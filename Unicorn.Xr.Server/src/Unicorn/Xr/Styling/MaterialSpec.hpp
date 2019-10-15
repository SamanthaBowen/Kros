#ifndef Unicorn_Xr_Styling_MaterialSpec_hpp
#define Unicorn_Xr_Styling_MaterialSpec_hpp

#include <Unicorn/Utils/Poly/poly_any.hpp>

#include "ColorStyle.hpp"
#include "Material.hpp"
#include "PhongMaterialSpec.hpp"

namespace Unicorn::Xr::Styling
{
	enum MaterialSpecOption
	{
		Unspecified,
		Inherit,
	};
	
	struct MaterialSpec
	{
		public:
			static constexpr MaterialSpecOption Unspecified = MaterialSpecOption::Unspecified;
			static constexpr MaterialSpecOption Inherit = MaterialSpecOption::Inherit;
			
			constexpr MaterialSpec();
			constexpr MaterialSpec(MaterialSpecOption other);
			constexpr MaterialSpec(const PhongMaterialSpec &other);
			MaterialSpec(const Material &other);
			MaterialSpec(const Utils::poly_any<Material> &other);
			
			explicit operator const Material &() const;
			
			bool operator ==(const MaterialSpec &rhs) const;
			bool operator !=(const MaterialSpec &rhs) const;
			
			constexpr bool GetIsFullySpecified() const;
			MaterialSpec Cascade(const MaterialSpec &upper) const;
			Utils::poly_any<Material> Compute
			(
				const ColorStyle &colorStyle,
				std::optional<std::reference_wrapper<const Material>> parent
			) const;
		private:
			std::variant
			<
				MaterialSpecOption,
				PhongMaterialSpec,
				Utils::poly_any<Material>
			>
			mValue;
	};
	
	inline constexpr MaterialSpec::MaterialSpec() :
		MaterialSpec(MaterialSpecOption::Unspecified)
	{
	}
	
	inline constexpr MaterialSpec::MaterialSpec(MaterialSpecOption other) :
		mValue(other)
	{
	}
	
	inline constexpr MaterialSpec::MaterialSpec(const PhongMaterialSpec &other) :
		mValue(Unspecified)
	{
		if (other.GetIsFullySpecified())
			mValue.emplace<Utils::poly_any<Material>>(std::in_place_type<PhongMaterial>, other);
		else
			mValue = other;
	}
	
	inline MaterialSpec::MaterialSpec(const Material &other) :
		mValue(Utils::poly_any<Material>(other))
	{
	}
	
	inline MaterialSpec::MaterialSpec(const Utils::poly_any<Material> &other) :
		mValue(other)
	{
	}
	
	inline MaterialSpec::operator const Material &() const
	{
		return (const Material &)(std::get<Utils::poly_any<Material>>(mValue));
	}
	
	inline bool MaterialSpec::operator ==(const MaterialSpec &rhs) const
	{
		return mValue == rhs.mValue;
	}
	
	inline bool MaterialSpec::operator !=(const MaterialSpec &rhs) const
	{
		return mValue != rhs.mValue;
	}
	
	inline constexpr bool MaterialSpec::GetIsFullySpecified() const
	{
		if (std::get_if<Utils::poly_any<Material>>(&mValue))
			return true;
		else if (const auto phongMaterialSpec = std::get_if<PhongMaterialSpec>(&mValue))
			return phongMaterialSpec->GetIsFullySpecified();
		else
			return false;
	}
	
	inline MaterialSpec MaterialSpec::Cascade(const MaterialSpec &upper) const
	{
		if (*this == Unspecified)
			return upper;
		else
			return *this;
	}
	
	inline Utils::poly_any<Material> MaterialSpec::Compute
	(
		const ColorStyle &colorStyle,
		std::optional<std::reference_wrapper<const Material>> parent
	) const
	{
		if (const auto option = std::get_if<MaterialSpecOption>(&mValue))
		{
			switch (*option)
			{
				case Unspecified:
				case Inherit:
					return parent.value().get();
			}
		}
		else if (const auto phongMaterialSpec = std::get_if<PhongMaterialSpec>(&mValue))
			return phongMaterialSpec->Compute(colorStyle);
		else if (const auto material = std::get_if<Utils::poly_any<Material>>(&mValue))
			return *material;
		else
			throw std::bad_variant_access();
	}
}

#endif

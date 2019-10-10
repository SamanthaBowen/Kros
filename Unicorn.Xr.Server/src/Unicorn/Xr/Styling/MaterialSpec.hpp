#ifndef Unicorn_Xr_Styling_MaterialSpec_hpp
#define Unicorn_Xr_Styling_MaterialSpec_hpp

#include "Material.hpp"

namespace Unicorn::Xr::Styling
{
	enum MaterialSpecOption
	{
		Unspecified,
	};
	
	struct MaterialSpec
	{
		public:
			static constexpr MaterialSpecOption Unspecified = MaterialSpecOption::Unspecified;
			
			constexpr MaterialSpec();
			MaterialSpec(const Material &other);
			constexpr MaterialSpec(MaterialSpecOption other);
			
			explicit operator const Material &() const;
			
			constexpr bool GetIsFullySpecified() const;
			MaterialSpec Cascade(const MaterialSpec &upper) const;
			Utils::poly_any<Material> Compute(std::optional<std::reference_wrapper<const Material>> parent) const;
			Utils::poly_any<Material> Compute(std::optional<Utils::poly_any<Material>> parent) const;
			Utils::poly_any<Material> Compute(const Material &parent) const;
		private:
			// TODO: Should poly_any be nullable?
			std::optional<Utils::poly_any<Material>> mMaterial;
	};
	
	inline constexpr MaterialSpec::MaterialSpec() :
		MaterialSpec(MaterialSpecOption::Unspecified)
	{
	}
	
	inline MaterialSpec::MaterialSpec(const Material &other) :
		mMaterial(other)
	{
	}
	
	inline constexpr MaterialSpec::MaterialSpec(MaterialSpecOption other) :
		mMaterial(std::nullopt) // NOTE: This assumes other is always "Unspecified".
	{
	}
	
	inline MaterialSpec::operator const Material &() const
	{
		return mMaterial.value();
	}
	
	inline constexpr bool MaterialSpec::GetIsFullySpecified() const
	{
		return mMaterial.has_value();
	}
	
	inline MaterialSpec MaterialSpec::Cascade(const MaterialSpec &upper) const
	{
		if (mMaterial)
			return *mMaterial;
		else
			return upper;
	}
	
	inline Utils::poly_any<Material> MaterialSpec::Compute(std::optional<std::reference_wrapper<const Material>> parent) const
	{
		return mMaterial ? *mMaterial : Utils::poly_any<Material>(parent.value());
	}
	
	inline Utils::poly_any<Material> MaterialSpec::Compute(std::optional<Utils::poly_any<Material>> parent) const
	{
		return mMaterial ? *mMaterial : parent.value();
	}
	
	inline Utils::poly_any<Material> MaterialSpec::Compute(const Material &parent) const
	{
		return mMaterial ? *mMaterial : Utils::poly_any<Material>(parent);
	}
}

#endif

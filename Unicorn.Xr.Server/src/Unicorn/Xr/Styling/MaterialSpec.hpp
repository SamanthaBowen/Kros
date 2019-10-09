#ifndef Unicorn_Xr_Styling_MaterialSpec_hpp
#define Unicorn_Xr_Styling_MaterialSpec_hpp

#include "Material.hpp"

namespace Unicorn::Xr::Styling
{
	enum MaterialSpecOption
	{
		Auto,
	};
	
	struct MaterialSpec
	{
		public:
			static constexpr MaterialSpecOption Auto = MaterialSpecOption::Auto;
			
			MaterialSpec(const Material &other);
			constexpr MaterialSpec(MaterialSpecOption other);
			
			constexpr bool GetIsFullySpecified() const;
			Utils::poly_any<Material> Calculate(const Material &parent) const;
		private:
			// TODO: Should poly_any be nullable?
			std::optional<Utils::poly_any<Material>> mMaterial;
	};
	
	inline MaterialSpec::MaterialSpec(const Material &other) :
		mMaterial(other)
	{
	}
	
	inline constexpr MaterialSpec::MaterialSpec(MaterialSpecOption other) :
		mMaterial(std::nullopt) // NOTE: This assumes other is always "Auto".
	{
	}
	
	inline constexpr bool MaterialSpec::GetIsFullySpecified() const
	{
		return mMaterial.has_value();
	}
	
	inline Utils::poly_any<Material> Calculate(const Material &parent) const
	{
		if (mMaterial)
			return *mMaterial;
		else
			return parent;
	}
}

#endif

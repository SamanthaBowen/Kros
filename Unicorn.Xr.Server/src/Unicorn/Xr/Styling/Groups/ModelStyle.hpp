#ifndef Unicorn_Xr_Styling_Groups_ModelStyle_hpp
#define Unicorn_Xr_Styling_Groups_ModelStyle_hpp

#include <optional>

#include "../MaterialSpec.hpp"

namespace Unicorn::Xr::Styling
{
	class ColorStyle;
	
	struct ModelStyle
	{
		Utils::poly_any<class Material> Material;
		Utils::poly_any<class Material> BackgroundMaterial;
		
		ModelStyle();
		ModelStyle(Utils::poly_any<class Material> material, Utils::poly_any<class Material> backgroundMaterial);
	};
	
	struct ModelStyleSpec
	{
		MaterialSpec Material;
		MaterialSpec BackgroundMaterial;
		
		explicit operator ModelStyle() const;
		
		/* TODO: 
		bool operator ==(const ModelStyleSpec &rhs) const;
		bool operator !=(const ModelStyleSpec &rhs) const;
		*/
		
		bool GetIsDefault() const;
		bool GetIsFullySpecified() const;
		ModelStyleSpec Cascade(const ModelStyleSpec &upper) const;
		ModelStyle Compute(const ColorStyle &colors, std::optional<std::reference_wrapper<const ModelStyle>> parent) const;
	};
	
	inline ModelStyle::ModelStyle() :
		Material(PhongMaterial({ 0.5, 0.5, 0.5, 1.0 }, { 0.25, 0.25, 0.25, 1.0 }, { 0.25, 0.25, 0.25, 1.0 })),
		BackgroundMaterial(PhongMaterial({ 0.5, 0.5, 0.5, 1.0 }, { 0.25, 0.25, 0.25, 1.0 }, { 0.25, 0.25, 0.25, 1.0 }))
	{
	}
	
	inline ModelStyle::ModelStyle(Utils::poly_any<class Material> material, Utils::poly_any<class Material> backgroundMaterial) :
		Material(std::move(material)),
		BackgroundMaterial(std::move(backgroundMaterial))
	{
	}
	
	inline ModelStyleSpec::operator ModelStyle() const
	{
		return
			ModelStyle
			{
				(const class Material &)(Material),
				(const class Material &)(BackgroundMaterial)
			};
	}
	
	/* TODO: 
	inline bool ModelStyleSpec::operator ==(const ModelStyleSpec &rhs) const
	{
		return
			(Material == rhs.Material) and
			(BackgroundMaterial == rhs.BackgroundMaterial);
	}
	
	inline bool ModelStyleSpec::operator !=(const ModelStyleSpec &rhs) const
	{
		return
			(Material != rhs.Material) or
			(BackgroundMaterial != rhs.BackgroundMaterial);
	}
	*/
	
	inline bool ModelStyleSpec::GetIsDefault() const
	{
		return
			(Material == MaterialSpec::Unspecified) and
			(BackgroundMaterial == MaterialSpec::Unspecified);
	}
	
	inline bool ModelStyleSpec::GetIsFullySpecified() const
	{
		return
			Material.GetIsFullySpecified() and
			BackgroundMaterial.GetIsFullySpecified();
	}
	
	inline ModelStyleSpec ModelStyleSpec::Cascade(const ModelStyleSpec &upper) const
	{
		return
			ModelStyleSpec
			{
				Material.Cascade(upper.Material),
				BackgroundMaterial.Cascade(upper.BackgroundMaterial)
			};
	}
	
	inline ModelStyle ModelStyleSpec::Compute(const ColorStyle &colors, std::optional<std::reference_wrapper<const ModelStyle>> parent) const
	{
		return
			ModelStyle
			{
				Material.Compute
				(
					colors,
					std::nullopt,
					parent ? (const class Material &)(parent->get().Material) : std::optional<std::reference_wrapper<const class Material>>(std::nullopt)
				),
				BackgroundMaterial.Compute
				(
					colors,
					std::nullopt,
					parent ? (const class Material &)(parent->get().BackgroundMaterial) : std::optional<std::reference_wrapper<const class Material>>(std::nullopt)
				)
			};
	}
}

#endif

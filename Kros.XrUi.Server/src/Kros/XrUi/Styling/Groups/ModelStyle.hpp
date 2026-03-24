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

#ifndef Kros_XrUi_Styling_Groups_ModelStyle_hpp
#define Kros_XrUi_Styling_Groups_ModelStyle_hpp

#include <optional>
#include <Kros/Utils/Hash/hash.hpp>

#include "../MaterialSpec.hpp"

namespace Kros::XrUi::Styling
{
	class ColorStyle;

	struct ModelStyle
	{
		Utils::poly_any<Scenes::Material> Material;			//!< Foreground Material
		Utils::poly_any<Scenes::Material> BackgroundMaterial;	//!< Background Material
		Utils::poly_any<Scenes::Material> AccentMaterial;		//!< Accent Material
		
		ModelStyle();

		ModelStyle
		(
			Utils::poly_any<Scenes::Material> material,
			Utils::poly_any<Scenes::Material> backgroundMaterial,
			Utils::poly_any<Scenes::Material> accentMaterial
		);

		bool operator ==(const ModelStyle &rhs) const;
		bool operator !=(const ModelStyle &rhs) const;

		size_t hash_code() const;
	};

	inline ModelStyle::ModelStyle() :
		Material(Scenes::PhongMaterial({ 0.5, 0.5, 0.5, 1.0 }, { 0.25, 0.25, 0.25, 1.0 }, { 0.25, 0.25, 0.25, 1.0 })),
		BackgroundMaterial(Scenes::PhongMaterial({ 0.5, 0.5, 0.5, 1.0 }, { 0.25, 0.25, 0.25, 1.0 }, { 0.25, 0.25, 0.25, 1.0 })),
		AccentMaterial(Scenes::PhongMaterial({ 0.5, 0.5, 0.5, 1.0 }, { 0.25, 0.25, 0.25, 1.0 }, { 0.25, 0.25, 0.25, 1.0 }))
	{
	}

	inline ModelStyle::ModelStyle
	(
		Utils::poly_any<Scenes::Material> material,
		Utils::poly_any<Scenes::Material> backgroundMaterial,
		Utils::poly_any<Scenes::Material> accentMaterial
	) :
		Material(std::move(material)),
		BackgroundMaterial(std::move(backgroundMaterial)),
		AccentMaterial(std::move(accentMaterial))
	{
	}

	inline bool ModelStyle::operator ==(const ModelStyle &rhs) const
	{
		return
			Material == rhs.Material and
			BackgroundMaterial == rhs.BackgroundMaterial and
			AccentMaterial == rhs.AccentMaterial;
	}

	inline bool ModelStyle::operator !=(const ModelStyle &rhs) const
	{
		return
			Material != rhs.Material or
			BackgroundMaterial != rhs.BackgroundMaterial or
			AccentMaterial != rhs.AccentMaterial;
	}

	inline size_t ModelStyle::hash_code() const
	{
		return Utils::combined_hash(Material, BackgroundMaterial, AccentMaterial);
	}

	struct ModelStyleSpec
	{
		static const ModelStyleSpec Unspecified;
		static const ModelStyleSpec Inherit;

		MaterialSpec Material;
		MaterialSpec BackgroundMaterial;
		MaterialSpec AccentMaterial;
		
		ModelStyleSpec();
		ModelStyleSpec(const MaterialSpec &material);
		ModelStyleSpec(const MaterialSpec &material, const MaterialSpec &backgroundMaterial);
		ModelStyleSpec(const MaterialSpec &material, const MaterialSpec &backgroundMaterial, const MaterialSpec &accentMaterial);
		ModelStyleSpec(const ModelStyle &other);
		
		explicit operator ModelStyle() const;
		
		/* TODO: 
		bool operator ==(const ModelStyleSpec &rhs) const;
		bool operator !=(const ModelStyleSpec &rhs) const;
		*/
		
		bool GetIsDefault() const;
		bool GetIsFullySpecified() const;
		bool GetIsFullySpecified(const ColorStyleSpec &colors) const;
		ModelStyleSpec GetCascaded(const ModelStyleSpec &upper) const;
		void Cascade(const ModelStyleSpec &upper);
		ModelStyle Compute(const ColorStyle &colors, std::optional<std::reference_wrapper<const ModelStyle>> parent) const;
	};

	inline ModelStyleSpec::operator ModelStyle() const
	{
		return
			ModelStyle
			{
				(const Scenes::Material &)(Material),
				(const Scenes::Material &)(BackgroundMaterial),
				(const Scenes::Material &)(AccentMaterial)
			};
	}

	inline ModelStyleSpec::ModelStyleSpec()
	{
	}

	inline ModelStyleSpec::ModelStyleSpec(const MaterialSpec &material) :
		Material(material)
	{
	}

	inline ModelStyleSpec::ModelStyleSpec(const MaterialSpec &material, const MaterialSpec &backgroundMaterial) :
		Material(material),
		BackgroundMaterial(backgroundMaterial)
	{
	}

	inline ModelStyleSpec::ModelStyleSpec(const MaterialSpec &material, const MaterialSpec &backgroundMaterial, const MaterialSpec &accentMaterial) :
		Material(material),
		BackgroundMaterial(backgroundMaterial),
		AccentMaterial(accentMaterial)
	{
	}

	inline ModelStyleSpec::ModelStyleSpec(const ModelStyle &other) :
		Material(other.Material),
		BackgroundMaterial(other.BackgroundMaterial),
		AccentMaterial(other.AccentMaterial)
	{
	}

	/* TODO: 
	inline bool ModelStyleSpec::operator ==(const ModelStyleSpec &rhs) const
	{
		return
			(Material == rhs.Material) and
			(BackgroundMaterial == rhs.BackgroundMaterial) and
			(AccentMaterial == rhs.AccentMaterial);
	}

	inline bool ModelStyleSpec::operator !=(const ModelStyleSpec &rhs) const
	{
		return
			(Material != rhs.Material) or
			(BackgroundMaterial != rhs.BackgroundMaterial) or
			(AccentMaterial != rhs.AccentMaterial);
	}
	*/

	inline bool ModelStyleSpec::GetIsDefault() const
	{
		return
			(Material == MaterialSpec::Unspecified) and
			(BackgroundMaterial == MaterialSpec::Unspecified) and
			(AccentMaterial == MaterialSpec::Unspecified);
	}

	inline bool ModelStyleSpec::GetIsFullySpecified() const
	{
		return
			Material.GetIsFullySpecified() and
			BackgroundMaterial.GetIsFullySpecified() and
			AccentMaterial.GetIsFullySpecified();
	}

	inline bool ModelStyleSpec::GetIsFullySpecified(const ColorStyleSpec &colors) const
	{
		return
			Material.GetIsFullySpecified(colors) and
			BackgroundMaterial.GetIsFullySpecified(colors) and
			AccentMaterial.GetIsFullySpecified(colors);
	}

	inline ModelStyleSpec ModelStyleSpec::GetCascaded(const ModelStyleSpec &upper) const
	{
		return
			ModelStyleSpec
			{
				Material.GetCascaded(upper.Material),
				BackgroundMaterial.GetCascaded(upper.BackgroundMaterial),
				AccentMaterial.GetCascaded(upper.AccentMaterial)
			};
	}

	inline void ModelStyleSpec::Cascade(const ModelStyleSpec &upper)
	{
		Material.Cascade(upper.Material);
		BackgroundMaterial.Cascade(upper.BackgroundMaterial);
		AccentMaterial.Cascade(upper.AccentMaterial);
	}

	inline ModelStyle ModelStyleSpec::Compute(const ColorStyle &colors, std::optional<std::reference_wrapper<const ModelStyle>> parent) const
	{
		return
			ModelStyle
			{
				Material.Compute
				(
					colors,
					parent,
					parent
						? (const Scenes::Material &)(parent->get().Material)
						: std::optional<std::reference_wrapper<const Scenes::Material>>(std::nullopt)
				),
				BackgroundMaterial.Compute
				(
					colors,
					parent,
					parent
						? (const Scenes::Material &)(parent->get().BackgroundMaterial)
						: std::optional<std::reference_wrapper<const Scenes::Material>>(std::nullopt)
				),
				AccentMaterial.Compute
				(
					colors,
					parent,
					parent
						? (const Scenes::Material &)(parent->get().AccentMaterial)
						: std::optional<std::reference_wrapper<const Scenes::Material>>(std::nullopt)
				)
			};
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Styling::ModelStyle>
	{
		inline size_t operator ()(const Kros::XrUi::Styling::ModelStyle &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif

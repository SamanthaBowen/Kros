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

#ifndef Kros_XrUi_Styling_MaterialSpec_hpp
#define Kros_XrUi_Styling_MaterialSpec_hpp

#include <Kros/Utils/Poly/poly_any.hpp>

#include "Kros/XrUi/Scenes/Materials/Material.hpp"
#include "SolidColorMaterialSpec.hpp"
#include "PhongMaterialSpec.hpp"
#include "Groups/ColorStyleSpec.hpp"

namespace Kros::XrUi::Styling
{
	class ModelStyle;
	class ModelStyleSpec;
	
	enum class MaterialSpecOption
	{
		Unspecified,
		Inherit,		//!< Inherit effective value from parent.
		Foreground,		//!< Use BackgroundMaterial from the ModelStyle.
		Background,		//!< Use Material from the ModelStyle.
	};
	
	//! \brief Specification of Material.
	struct MaterialSpec
	{
		public:
			static constexpr MaterialSpecOption Unspecified	= MaterialSpecOption::Unspecified;
			static constexpr MaterialSpecOption Inherit		= MaterialSpecOption::Inherit;
			static constexpr MaterialSpecOption Foreground	= MaterialSpecOption::Foreground;
			static constexpr MaterialSpecOption Background	= MaterialSpecOption::Background;
			
			constexpr MaterialSpec();
			constexpr MaterialSpec(MaterialSpecOption other);
			constexpr MaterialSpec(const SolidColorMaterialSpec &other);
			constexpr MaterialSpec(const PhongMaterialSpec &other);
			MaterialSpec(const Scenes::Material &other);
			MaterialSpec(Utils::poly_any<Scenes::Material> other);
			
			explicit operator const Scenes::Material &() const;
			
			bool operator ==(const MaterialSpec &rhs) const;
			bool operator !=(const MaterialSpec &rhs) const;
			
			constexpr bool GetIsFullySpecified() const;
			constexpr bool GetIsFullySpecified(const ColorStyleSpec &colors) const;
			bool GetIsFullySpecified(const ColorStyleSpec &colors, const ModelStyleSpec &model) const;
			MaterialSpec GetCascaded(const MaterialSpec &upper) const;
			void Cascade(const MaterialSpec &upper);
			Utils::poly_any<Scenes::Material> Compute
			(
				const ColorStyle &colorStyle,
				std::optional<std::reference_wrapper<const ModelStyle>> modelStyle,
				std::optional<std::reference_wrapper<const Scenes::Material>> parent
			) const;
		private:
			std::variant
			<
				MaterialSpecOption,
				SolidColorMaterialSpec,
				PhongMaterialSpec,
				Utils::poly_any<Scenes::Material>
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
	
	inline constexpr MaterialSpec::MaterialSpec(const SolidColorMaterialSpec &other) :
		mValue(Unspecified)
	{
		if (other.GetIsFullySpecified())
			mValue.emplace<Utils::poly_any<Scenes::Material>>(std::in_place_type<Scenes::SolidColorMaterial>, other);
		else
			mValue = other;
	}
	
	inline constexpr MaterialSpec::MaterialSpec(const PhongMaterialSpec &other) :
		mValue(Unspecified)
	{
		if (other.GetIsFullySpecified())
			mValue.emplace<Utils::poly_any<Scenes::Material>>(std::in_place_type<Scenes::PhongMaterial>, other);
		else
			mValue = other;
	}
	
	inline MaterialSpec::MaterialSpec(const Scenes::Material &other) :
		mValue(Utils::poly_any<Scenes::Material>(other))
	{
	}
	
	inline MaterialSpec::MaterialSpec(Utils::poly_any<Scenes::Material> other) :
		mValue(std::move(other))
	{
	}
	
	inline MaterialSpec::operator const Scenes::Material &() const
	{
		return (const Scenes::Material &)(std::get<Utils::poly_any<Scenes::Material>>(mValue));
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
		if (std::get_if<Utils::poly_any<Scenes::Material>>(&mValue))
			return true;
		else if (const auto solidColorMaterialSpec = std::get_if<SolidColorMaterialSpec>(&mValue))
			return solidColorMaterialSpec->GetIsFullySpecified();
		else if (const auto phongMaterialSpec = std::get_if<PhongMaterialSpec>(&mValue))
			return phongMaterialSpec->GetIsFullySpecified();
		else
			return false;
	}
	
	inline constexpr bool MaterialSpec::GetIsFullySpecified(const ColorStyleSpec &colors) const
	{
		// HACK: It should be smarter about this, but let's just assume that it's fully specified if the Color Style is fully specified.
		
		if (std::get_if<Utils::poly_any<Scenes::Material>>(&mValue))
			return true;
		else if (const auto solidColorMaterialSpec = std::get_if<SolidColorMaterialSpec>(&mValue))
			return solidColorMaterialSpec->GetIsFullySpecified() or colors.GetIsFullySpecified();
		else if (const auto phongMaterialSpec = std::get_if<PhongMaterialSpec>(&mValue))
			return phongMaterialSpec->GetIsFullySpecified() or colors.GetIsFullySpecified();
		else
			return false;
	}
	
	inline MaterialSpec MaterialSpec::GetCascaded(const MaterialSpec &upper) const
	{
		if (*this == Unspecified)
			return upper;
		else
			return *this;
	}

	inline void MaterialSpec::Cascade(const MaterialSpec &upper)
	{
		if (*this == Unspecified)
			*this = upper;
	}
}

#endif

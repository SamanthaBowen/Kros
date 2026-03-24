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

#ifndef Kros_XrUi_Scenes_Text2d_detail_GlyphMapMaterial_hpp
#define Kros_XrUi_Scenes_Text2d_detail_GlyphMapMaterial_hpp

#include <Kros/Utils/intrusive_flyweight.hpp>
#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Aux/Graphics/Colors/Color.hpp>

#include "Kros/XrUi/Scenes/CompositionState.hpp"
#include "Kros/XrUi/Scenes/Materials/Material.hpp"

#include "../GlyphMap.hpp"

namespace Kros::XrUi::Scenes::Text2d::detail
{
	class GlyphMapMaterial final :
		public Material
	{
		public:
			GlyphMapMaterial(const GlyphMapMaterial &other) = default;
			GlyphMapMaterial(GlyphMapMaterial &&other) = default;

			GlyphMapMaterial
			(
				std::shared_ptr<const Text2d::GlyphMap> glyphMap,
				Aux::Graphics::Colors::Colora color,
				CompositionState compositionState,
				PrimitiveFaces primitiveFaces = PrimitiveFaces::Both
			);
			
			virtual ~GlyphMapMaterial() = default;
			
			constexpr bool operator ==(const GlyphMapMaterial &rhs) const;
			constexpr bool operator !=(const GlyphMapMaterial &rhs) const;
			
			virtual bool equals(const Material &rhs) const override final;
			virtual Material *clone() const& override final;
			virtual Material *clone() && override final;
			virtual size_t hash_code() const override final;

			virtual ForwardShadingMaterial GetForwardShadingMaterial() const override final;
			
			std::shared_ptr<const GlyphMap> GetGlyphMap() const;
			Aux::Graphics::Colors::Colora GetColor() const;
			CompositionState GetCompositionState() const;
			PrimitiveFaces GetPrimitiveFaces() const;
		private:
			std::shared_ptr<const GlyphMap> mGlyphMap;
			Aux::Graphics::Colors::Colora mColor;
			CompositionState mCompositionState;
			PrimitiveFaces mPrimitiveFaces;
	};
	
	inline constexpr bool GlyphMapMaterial::operator ==(const GlyphMapMaterial &rhs) const
	{
		return
			(mGlyphMap == rhs.mGlyphMap) and
			(mColor == rhs.mColor) and
			(mCompositionState == rhs.mCompositionState) and
			(mPrimitiveFaces == rhs.mPrimitiveFaces);
	}
	
	inline constexpr bool GlyphMapMaterial::operator !=(const GlyphMapMaterial &rhs) const
	{
		return !(*this == rhs);
	}
	
	inline bool GlyphMapMaterial::equals(const Material &rhs) const
	{
		if (const auto rhsUt = dynamic_cast<const GlyphMapMaterial *>(&rhs))
			return *this == *rhsUt;
		else
			return false;
	}

	inline Material *GlyphMapMaterial::clone() const&
	{
		return new GlyphMapMaterial(*this);
	}
	
	inline Material *GlyphMapMaterial::clone() &&
	{
		return new GlyphMapMaterial(std::move(*this));
	}
	
	inline size_t GlyphMapMaterial::hash_code() const
	{
		return Utils::combined_hash(mGlyphMap, mColor, mCompositionState, mPrimitiveFaces);
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::Text2d::detail::GlyphMapMaterial>
	{
		size_t operator ()(const Kros::XrUi::Scenes::Text2d::detail::GlyphMapMaterial &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif

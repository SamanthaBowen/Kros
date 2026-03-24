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

#ifndef Kros_XrUi_Scenes_Materials_UnlitTextureMaterial_hpp
#define Kros_XrUi_Scenes_Materials_UnlitTextureMaterial_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include "Kros/XrUi/Scenes/CompositionState.hpp"
#include "Kros/XrUi/Scenes/TextureUnitView.hpp"
#include "Material.hpp"

namespace Kros::XrUi::Scenes
{
	class UnlitTextureMaterial final :
		public Material
	{
		public:
			UnlitTextureMaterial(const UnlitTextureMaterial &other) = default;
			UnlitTextureMaterial(UnlitTextureMaterial &&other) = default;

			UnlitTextureMaterial(CompositionState compositionState);
			UnlitTextureMaterial(std::shared_ptr<TextureUnitView> textureUnitView, CompositionState compositionState);
			UnlitTextureMaterial(ImageHandle texture, CompositionState compositionState);
			
			virtual ~UnlitTextureMaterial() = default;
			
			constexpr bool operator ==(const UnlitTextureMaterial &rhs) const;
			constexpr bool operator !=(const UnlitTextureMaterial &rhs) const;
			
			virtual bool equals(const Material &rhs) const override final;
			virtual Material *clone() const& override final;
			virtual Material *clone() && override final;
			virtual size_t hash_code() const override final;

			virtual ForwardShadingMaterial GetForwardShadingMaterial() const override final;
			
			std::shared_ptr<TextureUnitView> GetTextureUnitView() const;
			CompositionState GetCompositionState() const;
		private:
			std::shared_ptr<TextureUnitView> mTextureUnitView;
			CompositionState mCompositionState;
			// TODO: Add blending and depth write settings to key. struct Key;
	};
	
	inline constexpr bool UnlitTextureMaterial::operator ==(const UnlitTextureMaterial &rhs) const
	{
		return
			(mTextureUnitView == rhs.mTextureUnitView) and
			(mCompositionState == rhs.mCompositionState);
	}
	
	inline constexpr bool UnlitTextureMaterial::operator !=(const UnlitTextureMaterial &rhs) const
	{
		return !(*this == rhs);
	}
	
	inline bool UnlitTextureMaterial::equals(const Material &rhs) const
	{
		if (const auto rhsUt = dynamic_cast<const UnlitTextureMaterial *>(&rhs))
			return *this == *rhsUt;
		else
			return false;
	}

	inline Material *UnlitTextureMaterial::clone() const&
	{
		return new UnlitTextureMaterial(*this);
	}
	
	inline Material *UnlitTextureMaterial::clone() &&
	{
		return new UnlitTextureMaterial(std::move(*this));
	}
	
	inline size_t UnlitTextureMaterial::hash_code() const
	{
		return Utils::combined_hash(mTextureUnitView.get(), mCompositionState);
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::UnlitTextureMaterial>
	{
		size_t operator ()(const Kros::XrUi::Scenes::UnlitTextureMaterial &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif

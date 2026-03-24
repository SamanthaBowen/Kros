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

#ifndef Kros_XrUi_Scenes_Materials_PhongTexturesMaterial_hpp
#define Kros_XrUi_Scenes_Materials_PhongTexturesMaterial_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include "Kros/XrUi/Scenes/TextureUnitView.hpp"
#include "Kros/XrUi/Scenes/Materials/Material.hpp"

namespace Kros::XrUi::Scenes
{
	//! \brief A Material that uses the Phong lighting model.
	class PhongTexturesMaterial final :
		public Material
	{
		public:
			PhongTexturesMaterial(const PhongTexturesMaterial &other) = default;
			
			PhongTexturesMaterial
			(
				std::shared_ptr<TextureUnitView> normal,
				std::shared_ptr<TextureUnitView> emissive,
				std::shared_ptr<TextureUnitView> ambient,
				std::shared_ptr<TextureUnitView> diffuse,
				std::shared_ptr<TextureUnitView> specular,
				double specularShininess
			);
			
			virtual ~PhongTexturesMaterial() = default;
			
			bool operator ==(const PhongTexturesMaterial &rhs) const;
			bool operator !=(const PhongTexturesMaterial &rhs) const;
			
			virtual bool equals(const Material &rhs) const override final;
			//virtual bool not_equals(const Material &rhs) const override final;
			virtual Material *clone() const& override final;
			virtual Material *clone() && override final;
			virtual size_t hash_code() const override final;

			virtual ForwardShadingMaterial GetForwardShadingMaterial() const override final;

			const std::shared_ptr<TextureUnitView>& GetNormal() const;
			const std::shared_ptr<TextureUnitView>& GetEmissive() const;
			const std::shared_ptr<TextureUnitView>& GetAmbient() const;
			const std::shared_ptr<TextureUnitView>& GetDiffuse() const;
			const std::shared_ptr<TextureUnitView>& GetSpecular() const;
			double GetSpecularShininess() const;
		private:
			std::shared_ptr<TextureUnitView> mNormal;
			std::shared_ptr<TextureUnitView> mEmissive;
			std::shared_ptr<TextureUnitView> mAmbient;
			std::shared_ptr<TextureUnitView> mDiffuse;
			std::shared_ptr<TextureUnitView> mSpecular;
			double mSpecularShininess;
	};

	inline bool PhongTexturesMaterial::operator ==(const PhongTexturesMaterial &rhs) const
	{
		return
			(mNormal == rhs.mNormal) and
			(mEmissive == rhs.mEmissive) and
			(mAmbient == rhs.mAmbient) and
			(mDiffuse == rhs.mDiffuse) and
			(mSpecular == rhs.mSpecular) and
			(mSpecularShininess == rhs.mSpecularShininess);
	}

	inline bool PhongTexturesMaterial::operator !=(const PhongTexturesMaterial &rhs) const
	{
		return !(*this == rhs);
	}

	inline bool PhongTexturesMaterial::equals(const Material &rhs) const
	{
		if (const auto rhsPhong = dynamic_cast<const PhongTexturesMaterial *>(&rhs))
			return *this == *rhsPhong;
		else
			return false;
	}

	inline Material *PhongTexturesMaterial::clone() const&
	{
		return new PhongTexturesMaterial(*this);
	}

	inline Material *PhongTexturesMaterial::clone() &&
	{
		return new PhongTexturesMaterial(std::move(*this));
	}

	inline size_t PhongTexturesMaterial::hash_code() const
	{
		return
			Utils::combined_hash
			(
				mNormal, mEmissive, mAmbient, mNormal, mDiffuse, mSpecular, mSpecularShininess
			);
	}

	inline const std::shared_ptr<TextureUnitView>& PhongTexturesMaterial::GetNormal() const
	{
		return mNormal;
	}

	inline const std::shared_ptr<TextureUnitView>& PhongTexturesMaterial::GetEmissive() const
	{
		return mEmissive;
	}

	inline const std::shared_ptr<TextureUnitView>& PhongTexturesMaterial::GetAmbient() const
	{
		return mAmbient;
	}

	inline const std::shared_ptr<TextureUnitView>& PhongTexturesMaterial::GetDiffuse() const
	{
		return mDiffuse;
	}

	inline const std::shared_ptr<TextureUnitView>& PhongTexturesMaterial::GetSpecular() const
	{
		return mSpecular;
	}

	inline double PhongTexturesMaterial::GetSpecularShininess() const
	{
		return mSpecularShininess;
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::PhongTexturesMaterial>
	{
		size_t operator ()(const Kros::XrUi::Scenes::PhongTexturesMaterial &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif

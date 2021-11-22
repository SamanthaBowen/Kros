#ifndef Kros_XrUi_Scenes_Material_TextureWindowMaterial_hpp
#define Kros_XrUi_Scenes_Material_TextureWindowMaterial_hpp

#include "Kros/XrUi/Scenes/TextureUnitView.hpp"
#include "Material.hpp"

namespace Kros::XrUi::Scenes
{
	class TextureWindowMaterial :
		public Material
	{
		public:
			TextureWindowMaterial();
			TextureWindowMaterial(const TextureWindowMaterial& other) = default;
			TextureWindowMaterial(TextureWindowMaterial&& other) = default;

			TextureWindowMaterial(std::shared_ptr<TextureUnitView> textureUnitView);
			
			constexpr bool operator ==(const TextureWindowMaterial &rhs) const;
			constexpr bool operator !=(const TextureWindowMaterial &rhs) const;

			virtual bool equals(const Material &rhs) const override final;
			//virtual bool not_equals(const Material &rhs) const override final;
			
			virtual Material* clone() const& override final;
			virtual Material* clone() && override final;
			
			virtual size_t hash_code() const override final;

			virtual ForwardShadingMaterial GetForwardShadingMaterial() const override final;

			std::shared_ptr<TextureUnitView> GetTextureUnitView() const;
		private:
			std::shared_ptr<TextureUnitView> mTextureUnitView;

			ForwardShadingMaterial GenerateForwardShadingMaterial() const;

			virtual std::shared_ptr<Ogre::Material> GetOgreMaterial() const override;
			std::shared_ptr<Ogre::Material> GenerateOgreMaterial() const;
	};

	inline TextureWindowMaterial::TextureWindowMaterial(std::shared_ptr<TextureUnitView> textureUnitView) :
		mTextureUnitView(std::move(textureUnitView))
	{
	}

	inline constexpr bool TextureWindowMaterial::operator ==(const TextureWindowMaterial &rhs) const
	{
		return
			(mTextureUnitView == rhs.mTextureUnitView);
	}

	inline constexpr bool TextureWindowMaterial::operator !=(const TextureWindowMaterial &rhs) const
	{
		return !(*this == rhs);
	}

	inline bool TextureWindowMaterial::equals(const Material &rhs) const
	{
		if (const auto* rhsTw = dynamic_cast<const TextureWindowMaterial*>(&rhs))
			return *this == *rhsTw;
		else
			return false;
	}

	inline Material* TextureWindowMaterial::clone() const&
	{
		return new TextureWindowMaterial(*this);
	}

	inline Material* TextureWindowMaterial::clone() &&
	{
		return new TextureWindowMaterial(std::move(*this));
	}

	inline size_t TextureWindowMaterial::hash_code() const
	{
		return Utils::combined_hash(mTextureUnitView);
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::TextureWindowMaterial>
	{
		inline constexpr size_t operator ()(const Kros::XrUi::Scenes::TextureWindowMaterial& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif

#ifndef Kros_XrUi_Scenes_Materials_SolidColorMaterial_hpp
#define Kros_XrUi_Scenes_Materials_SolidColorMaterial_hpp

#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Aux/Graphics/Colors/Color.hpp>

#include "Kros/XrUi/Scenes/Materials/Material.hpp"

namespace Kros::XrUi::Scenes
{
	//! \brief A Material that is a solid color and not affected by lighting.
	class SolidColorMaterial final :
		public Material
	{
		public:
			constexpr SolidColorMaterial(const SolidColorMaterial &other) = default;
			
			constexpr SolidColorMaterial(Aux::Graphics::Colors::Colora color);
			constexpr SolidColorMaterial(Aux::Graphics::Colors::Color color);
			constexpr SolidColorMaterial(float red, float green, float blue);
			
			virtual ~SolidColorMaterial() = default;
			
			constexpr bool operator ==(const SolidColorMaterial &rhs) const;
			constexpr bool operator !=(const SolidColorMaterial &rhs) const;
			
			virtual bool equals(const Material &rhs) const override final;
			//virtual bool not_equals(const Material &rhs) const override final;
			
			virtual Material *clone() const& override final;
			virtual Material *clone() && override final;
			
			virtual size_t hash_code() const override final;

			virtual ForwardShadingMaterial GetForwardShadingMaterial() const override final;

			constexpr Aux::Graphics::Colors::Colora GetColor() const;
		private:
			Aux::Graphics::Colors::Colora mColor;
			
			virtual std::shared_ptr<Ogre::Material> GetOgreMaterial() const override;
	};
	
	inline constexpr SolidColorMaterial::SolidColorMaterial(Aux::Graphics::Colors::Colora color) :
		mColor(color)
	{
	}
	
	inline constexpr SolidColorMaterial::SolidColorMaterial(Aux::Graphics::Colors::Color color) :
		mColor(color, 1.0)
	{
	}
	
	inline constexpr SolidColorMaterial::SolidColorMaterial(float red, float green, float blue) :
		SolidColorMaterial(Aux::Graphics::Colors::Color(red, green, blue))
	{
	}
	
	inline constexpr bool SolidColorMaterial::operator ==(const SolidColorMaterial &rhs) const
	{
		return
			(mColor == rhs.mColor);
	}
	
	inline constexpr bool SolidColorMaterial::operator !=(const SolidColorMaterial &rhs) const
	{
		return
			(mColor != rhs.mColor);
	}
	
	inline bool SolidColorMaterial::equals(const Material &rhs) const
	{
		if (const auto rhsSolidColor = dynamic_cast<const SolidColorMaterial *>(&rhs))
			return *this == *rhsSolidColor;
		else
			return false;
	}
	
	/*
	inline bool SolidColorMaterial::not_equals(const Material &rhs) const
	{
		if (const auto rhsSolidColor = dynamic_cast<const SolidColorMaterial *>(&rhs))
			return *this != *rhsSolidColor;
		else
			return true;
	}
	*/
	
	inline Material *SolidColorMaterial::clone() const&
	{
		return new SolidColorMaterial(*this);
	}
	
	inline Material *SolidColorMaterial::clone() &&
	{
		return new SolidColorMaterial(std::move(*this));
	}
	
	inline size_t SolidColorMaterial::hash_code() const
	{
		return Utils::combined_hash(mColor);
	}
	
	inline constexpr Aux::Graphics::Colors::Colora SolidColorMaterial::GetColor() const
	{
		return mColor;
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::SolidColorMaterial>
	{
		size_t operator ()(const Kros::XrUi::Scenes::SolidColorMaterial &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif

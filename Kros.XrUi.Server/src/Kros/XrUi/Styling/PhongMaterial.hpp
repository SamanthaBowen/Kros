#ifndef Unicorn_Xr_Styling_PhongMaterial_hpp
#define Unicorn_Xr_Styling_PhongMaterial_hpp

#include <Unicorn/Utils/Hash/hash.hpp>
#include <Unicorn/Aux/Graphics/Colors/Color.hpp>

#include "Material.hpp"

namespace Unicorn::Xr::Styling
{
	//! \brief A Material that uses the Phong lighting model.
	class PhongMaterial final :
		public Material
	{
		public:
			constexpr PhongMaterial(const PhongMaterial &other) = default;
			
			constexpr PhongMaterial
			(
				Aux::Graphics::Colors::Colora emissiveColor,
				Aux::Graphics::Colors::Colora ambientColor,
				Aux::Graphics::Colors::Colora diffuseColor
			);
			
			constexpr PhongMaterial
			(
				Aux::Graphics::Colors::Colora emissiveColor,
				Aux::Graphics::Colors::Colora ambientColor,
				Aux::Graphics::Colors::Colora diffuseColor,
				Aux::Graphics::Colors::Colora specularColor,
				double specularShininess
			);
			
			virtual ~PhongMaterial() = default;
			
			constexpr bool operator ==(const PhongMaterial &rhs) const;
			constexpr bool operator !=(const PhongMaterial &rhs) const;
			
			virtual bool equals(const Material &rhs) const override final;
			//virtual bool not_equals(const Material &rhs) const override final;
			
			virtual Material *clone() const& override final;
			virtual Material *clone() && override final;
			
			virtual size_t hash_code() const override final;
			
			constexpr Aux::Graphics::Colors::Colora GetEmissiveColor() const;
			constexpr Aux::Graphics::Colors::Colora GetAmbientColor() const;
			constexpr Aux::Graphics::Colors::Colora GetDiffuseColor() const;
			constexpr Aux::Graphics::Colors::Colora GetSpecularColor() const;
			constexpr double GetSpecularShininess() const;
		private:
			Aux::Graphics::Colors::Colora mEmissiveColor;
			Aux::Graphics::Colors::Colora mAmbientColor;
			Aux::Graphics::Colors::Colora mDiffuseColor;
			Aux::Graphics::Colors::Colora mSpecularColor;
			double mSpecularShininess;

		// TODO: Make GetOgreMaterial private?
		public:
			virtual std::shared_ptr<Ogre::Material> GetOgreMaterial() const override;
	};

	inline constexpr PhongMaterial::PhongMaterial
	(
		Aux::Graphics::Colors::Colora emissiveColor,
		Aux::Graphics::Colors::Colora ambientColor,
		Aux::Graphics::Colors::Colora diffuseColor
	) :
		PhongMaterial
		(
			emissiveColor,
			ambientColor,
			diffuseColor,
			Aux::Graphics::Colors::Colora(0, 0, 0, 0),
			1
		)
	{
	}

	inline constexpr PhongMaterial::PhongMaterial
	(
		Aux::Graphics::Colors::Colora emissiveColor,
		Aux::Graphics::Colors::Colora ambientColor,
		Aux::Graphics::Colors::Colora diffuseColor,
		Aux::Graphics::Colors::Colora specularColor,
		double specularShininess
	) :
		mEmissiveColor(emissiveColor),
		mAmbientColor(ambientColor),
		mDiffuseColor(diffuseColor),
		mSpecularColor(specularColor),
		mSpecularShininess(specularShininess)
	{
	}

	inline constexpr bool PhongMaterial::operator ==(const PhongMaterial &rhs) const
	{
		return
			(mEmissiveColor == rhs.mEmissiveColor) and
			(mAmbientColor == rhs.mAmbientColor) and
			(mDiffuseColor == rhs.mDiffuseColor) and
			(mSpecularColor == rhs.mSpecularColor) and
			(mSpecularShininess == rhs.mSpecularShininess);
	}

	inline constexpr bool PhongMaterial::operator !=(const PhongMaterial &rhs) const
	{
		return
			(mEmissiveColor != rhs.mEmissiveColor) or
			(mAmbientColor != rhs.mAmbientColor) or
			(mDiffuseColor != rhs.mDiffuseColor) or
			(mSpecularColor != rhs.mSpecularColor) or
			(mSpecularShininess != rhs.mSpecularShininess);
	}

	inline bool PhongMaterial::equals(const Material &rhs) const
	{
		if (const auto rhsPhong = dynamic_cast<const PhongMaterial *>(&rhs))
			return *this == *rhsPhong;
		else
			return false;
	}

	/*
	inline bool PhongMaterial::not_equals(const Material &rhs) const
	{
		if (const auto rhsPhong = dynamic_cast<const PhongMaterial *>(&rhs))
			return *this != *rhsPhong;
		else
			return true;
	}
	*/

	inline Material *PhongMaterial::clone() const&
	{
		return new PhongMaterial(*this);
	}

	inline Material *PhongMaterial::clone() &&
	{
		return new PhongMaterial(std::move(*this));
	}

	inline size_t PhongMaterial::hash_code() const
	{
		return
			Utils::combined_hash
			(
				mEmissiveColor, mAmbientColor, mDiffuseColor, mSpecularColor, mSpecularShininess
			);
	}

	inline constexpr Aux::Graphics::Colors::Colora PhongMaterial::GetEmissiveColor() const
	{
		return mEmissiveColor;
	}

	inline constexpr Aux::Graphics::Colors::Colora PhongMaterial::GetAmbientColor() const
	{
		return mAmbientColor;
	}

	inline constexpr Aux::Graphics::Colors::Colora PhongMaterial::GetDiffuseColor() const
	{
		return mDiffuseColor;
	}

	inline constexpr Aux::Graphics::Colors::Colora PhongMaterial::GetSpecularColor() const
	{
		return mSpecularColor;
	}

	inline constexpr double PhongMaterial::GetSpecularShininess() const
	{
		return mSpecularShininess;
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Xr::Styling::PhongMaterial>
	{
		size_t operator ()(const Unicorn::Xr::Styling::PhongMaterial &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif

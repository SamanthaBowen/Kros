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

#ifndef Kros_XrUi_Scenes_Materials_FallbackMaterial_hpp
#define Kros_XrUi_Scenes_Materials_FallbackMaterial_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include "Material.hpp"

namespace Kros::XrUi::Scenes
{
	class FallbackMaterial final :
		public Material
	{
		public:
			constexpr FallbackMaterial();
			constexpr FallbackMaterial(const FallbackMaterial &other) = default;
			
			virtual ~FallbackMaterial() = default;
			
			constexpr bool operator ==(const FallbackMaterial &rhs) const;
			constexpr bool operator !=(const FallbackMaterial &rhs) const;
			
			virtual bool equals(const Material &rhs) const override final;
			virtual Material *clone() const& override final;
			virtual Material *clone() && override final;
			virtual size_t hash_code() const override final;

			virtual ForwardShadingMaterial GetForwardShadingMaterial() const override final;
	};
	
	inline constexpr FallbackMaterial::FallbackMaterial()
	{
	}

	inline constexpr bool FallbackMaterial::operator ==(const FallbackMaterial &rhs) const
	{
		return true;
	}
	
	inline constexpr bool FallbackMaterial::operator !=(const FallbackMaterial &rhs) const
	{
		return false;
	}
	
	inline bool FallbackMaterial::equals(const Material &rhs) const
	{
		if (const auto rhsFallback = dynamic_cast<const FallbackMaterial *>(&rhs))
			return *this == *rhsFallback;
		else
			return false;
	}

	inline Material *FallbackMaterial::clone() const&
	{
		return new FallbackMaterial(*this);
	}
	
	inline Material *FallbackMaterial::clone() &&
	{
		return new FallbackMaterial(std::move(*this));
	}
	
	inline size_t FallbackMaterial::hash_code() const
	{
		return Utils::combined_hash();
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::FallbackMaterial>
	{
		size_t operator ()(const Kros::XrUi::Scenes::FallbackMaterial &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif

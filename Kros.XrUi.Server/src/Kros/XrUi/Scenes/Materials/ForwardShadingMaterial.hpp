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

#ifndef Kros_XrUi_Scenes_Material_ForwardShadingMaterial_hpp
#define Kros_XrUi_Scenes_Material_ForwardShadingMaterial_hpp

#include "Material.hpp"
#include "Kros/XrUi/Scenes/Shaders/Pass.hpp"
#include "Kros/XrUi/Scenes/Shaders/ShaderArg.hpp"
#include "Kros/XrUi/Scenes/Shaders/Subparameter.hpp"

namespace Kros::XrUi::Scenes
{
	class OgreClassicRenderer;

	class ForwardShadingMaterial :
		public Material
	{
		friend OgreClassicRenderer;

		public:
			struct PassEntry
			{
				Pass Pass;
				std::optional<size_t> MaxLightCount;

				bool operator ==(const PassEntry& rhs) const;
				bool operator !=(const PassEntry& rhs) const;
				size_t hash_code() const;
			};

			ForwardShadingMaterial(const ForwardShadingMaterial &other) = default;

			ForwardShadingMaterial(std::vector<PassEntry> passes, std::unordered_map<Subparameter, ShaderArg> arguments);
			
			bool operator ==(const ForwardShadingMaterial &rhs) const;
			bool operator !=(const ForwardShadingMaterial &rhs) const;
			
			virtual bool equals(const Material &rhs) const override final;
			
			virtual Material* clone() const& override final;
			virtual Material* clone() && override final;
			
			virtual size_t hash_code() const override final;

			virtual ForwardShadingMaterial GetForwardShadingMaterial() const override final;
		private:
			std::vector<PassEntry> mPasses;
			std::unordered_map<Subparameter, ShaderArg> mArguments;

		// HACK: 
		private:
			std::shared_ptr<Ogre::Material> GetOgreMaterial() const;
			std::shared_ptr<Ogre::Material> GenerateOgreMaterial() const;
	};

	inline bool ForwardShadingMaterial::PassEntry::operator ==(const PassEntry& rhs) const
	{
		return
			(Pass == rhs.Pass) and
			(MaxLightCount == rhs.MaxLightCount);
	}

	inline bool ForwardShadingMaterial::PassEntry::operator !=(const PassEntry& rhs) const
	{
		return !(*this == rhs);
	}

	inline size_t ForwardShadingMaterial::PassEntry::hash_code() const
	{
		return Utils::combined_hash(Pass, MaxLightCount);
	}

	inline bool ForwardShadingMaterial::operator ==(const ForwardShadingMaterial &rhs) const
	{
		return
			(mPasses == rhs.mPasses) and
			(mArguments == rhs.mArguments);
	}

	inline bool ForwardShadingMaterial::operator !=(const ForwardShadingMaterial &rhs) const
	{
		return !(*this == rhs);
	}

	inline bool ForwardShadingMaterial::equals(const Material &rhs) const
	{
		if (const auto* rhsFs = dynamic_cast<const ForwardShadingMaterial*>(&rhs))
			return *this == *rhsFs;
		else
			return false;
	}

	inline Material* ForwardShadingMaterial::clone() const&
	{
		return new ForwardShadingMaterial(*this);
	}

	inline Material* ForwardShadingMaterial::clone() &&
	{
		return new ForwardShadingMaterial(std::move(*this));
	}

	inline size_t ForwardShadingMaterial::hash_code() const
	{
		// HACK: Don't include arguments in hash, since ShaderArgs are not hashable.
		return Utils::collection_hash(mPasses);
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::ForwardShadingMaterial::PassEntry>
	{
		size_t operator ()(const Kros::XrUi::Scenes::ForwardShadingMaterial::PassEntry &obj) const
		{
			return obj.hash_code();
		}
	};

	template <>
	struct hash<Kros::XrUi::Scenes::ForwardShadingMaterial>
	{
		size_t operator ()(const Kros::XrUi::Scenes::ForwardShadingMaterial &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif

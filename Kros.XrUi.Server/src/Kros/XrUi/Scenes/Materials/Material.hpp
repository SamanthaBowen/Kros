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

#ifndef Kros_XrUi_Scenes_Material_hpp
#define Kros_XrUi_Scenes_Material_hpp

#include <memory>
#include <Kros/Utils/cloneable.hpp>
#include <Kros/Utils/equatable.hpp>
#include <Kros/Aux/Graphics/Colors/Color.hpp>

namespace Ogre
{
	class Material;
}

namespace Kros::XrUi
{
	class XrUiSession;
}

namespace Kros::XrUi::Scenes
{
	class ForwardShadingMaterial;

	//! \brief Base class of all materials used for rendering.
	class Material :
		public Utils::equatable<Material>,
		public Utils::cloneable<Material>
	{
		friend XrUi::XrUiSession;
		
		public:
			virtual ~Material() = default;

			virtual ForwardShadingMaterial GetForwardShadingMaterial() const = 0;
		protected:
			constexpr Material() = default;
	};
}

namespace std
{
	template<>
	struct hash<Kros::XrUi::Scenes::Material>
	{
		std::size_t operator()(const Kros::XrUi::Scenes::Material &obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "ForwardShadingMaterial.hpp"

#endif

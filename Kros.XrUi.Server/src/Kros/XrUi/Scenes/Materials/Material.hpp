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
		// TODO: Make GetOgreMaterial private?
		//private:
		public:
			virtual std::shared_ptr<Ogre::Material> GetOgreMaterial() const = 0;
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

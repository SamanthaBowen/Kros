#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassic_MaterialImpl_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassic_MaterialImpl_hpp

#include <OgreMaterial.h>

#include "Kros/XrUi/Scenes/Materials/MaterialHandle.hpp"

namespace Kros::XrUi::Scenes::detail::OgreClassic
{
	struct MaterialImpl :
		public Scenes::MaterialImpl
	{
		const std::shared_ptr<Ogre::Material> Material;

		MaterialImpl(std::shared_ptr<Ogre::Material> Material);
	};
}

#endif

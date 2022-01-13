#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassic_MeshImpl_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassic_MeshImpl_hpp

#include <OgreMesh.h>

#include "Kros/XrUi/Scenes/Meshes/MeshHandle.hpp"

#include "Bounds.hpp"

namespace Kros::XrUi::Scenes
{
	class OgreClassicRenderer;
}

namespace Kros::XrUi::Scenes::detail::OgreClassic
{
	struct MeshImpl final :
		public Scenes::MeshImpl
	{
		OgreClassicRenderer *const Renderer;
		const std::shared_ptr<Ogre::Mesh> Mesh;
		Bounds Bounds;

		MeshImpl(OgreClassicRenderer* renderer, std::shared_ptr<Ogre::Mesh> mesh);

		virtual bool GetIsDynamic() override final;
		virtual void Set(struct Mesh value) override final;

		void AddSubmesh(Submesh submesh);
	};
}

#endif

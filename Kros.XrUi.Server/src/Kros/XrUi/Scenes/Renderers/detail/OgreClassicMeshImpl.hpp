#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassicMeshImpl_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassicMeshImpl_hpp

#include <OgreMesh.h>

#include "Kros/XrUi/Scenes/Meshes/MeshHandle.hpp"

#include "OgreClassicBounds.hpp"

namespace Kros::XrUi::Scenes
{
	class OgreClassicRenderer;
}

namespace Kros::XrUi::Scenes::detail
{
	struct OgreClassicMeshImpl final :
		public MeshImpl
	{
		OgreClassicRenderer *const Renderer;
		const std::shared_ptr<Ogre::Mesh> Mesh;
		OgreClassicBounds Bounds;

		OgreClassicMeshImpl(OgreClassicRenderer* renderer, std::shared_ptr<Ogre::Mesh> mesh);

		virtual bool GetIsDynamic() override final;
		virtual void Set(struct Mesh value) override final;

		void AddSubmesh(Submesh submesh);
	};
}

#endif

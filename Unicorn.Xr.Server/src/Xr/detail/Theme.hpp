#ifndef Unicorn_Xr_detail_Theme_hpp
#define Unicorn_Xr_detail_Theme_hpp

#include <OgreFont.h>
#include <OgrePrerequisites.h>

namespace Unicorn
{
namespace Xr
{
namespace detail
{
	class Theme
	{
		public:
			Ogre::FontPtr GetFont();

			double GetFenceThickness() const;

			const Ogre::MaterialPtr &GetRegularMaterial();
			const Ogre::MaterialPtr &GetHighlightedMaterial();
			const Ogre::MaterialPtr &GetBackgroundMaterial();
			const Ogre::MaterialPtr &GetTestMaterial();

			const Ogre::MeshPtr &GetCubeMesh();
			const Ogre::MeshPtr &GetPlaneMesh();
			const Ogre::MeshPtr &GetTestCubeMesh();

			Theme(Ogre::SceneManager *sceneManager);
		private:
			Ogre::FontPtr mFont;

			Ogre::MaterialPtr mMaterialRegular;
			Ogre::MaterialPtr mMaterialHighlighted;
			Ogre::MaterialPtr mMaterialBackground;
			Ogre::MaterialPtr mMaterialTest;

			Ogre::MeshPtr mMeshCube;
			Ogre::MeshPtr mMeshPlane;
			Ogre::MeshPtr mMeshCubeTest;
	};
}
}
}

#endif

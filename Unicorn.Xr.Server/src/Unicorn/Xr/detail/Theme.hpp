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
			static Theme &GetFallbackTheme();

			Ogre::FontPtr GetFont();

			double GetOuterMargin() const;
			double GetInnerMargin() const;

			double GetFenceCornerThickness() const;
			double GetFenceEdgeThickness() const;
			double GetFenceFaceThickness() const;

			double GetButtonBlockDepth() const;
			double GetButtonSlotDepth() const;
			double GetButtonSlotInnerMargin() const;
			double GetButtonMaxTravel() const;

			double GetCaretThickness() const;
			double GetCaretDepth() const;

			const Ogre::MaterialPtr &GetRegularMaterial();
			const Ogre::MaterialPtr &GetHighlightedMaterial();
			const Ogre::MaterialPtr &GetBackgroundMaterial();
			const Ogre::MaterialPtr &GetPaperMaterial();
			const Ogre::MaterialPtr &GetTestMaterial();
			const Ogre::MaterialPtr &GetDangerMaterial();

			const Ogre::MeshPtr &GetCubeMesh();
			const Ogre::MeshPtr &GetPlaneMesh();
			const Ogre::MeshPtr &GetInsideOutCubeMesh();

			Theme(Ogre::SceneManager *sceneManager);
		private:
			static Theme *const gThemeFallback;

			Ogre::FontPtr mFont;

			Ogre::MaterialPtr mMaterialRegular;
			Ogre::MaterialPtr mMaterialHighlighted;
			Ogre::MaterialPtr mMaterialBackground;
			Ogre::MaterialPtr mMaterialPaper;
			Ogre::MaterialPtr mMaterialTest;
			Ogre::MaterialPtr mMaterialDanger;

			Ogre::MeshPtr mMeshCube;
			Ogre::MeshPtr mMeshPlane;
			Ogre::MeshPtr mMeshInsideOutCube;

			Theme();
	};
}
}
}

#endif

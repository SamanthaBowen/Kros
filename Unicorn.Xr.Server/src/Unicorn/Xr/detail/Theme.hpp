#ifndef Unicorn_Xr_detail_Theme_hpp
#define Unicorn_Xr_detail_Theme_hpp

#include <OgreFont.h>
#include <OgrePrerequisites.h>

#include "Material.hpp"

namespace Unicorn
{
namespace Xr
{
	class Root;

	namespace Widgets
	{
	namespace Features
	{
		class PictureView;
	}
	}

	namespace detail
	{
		namespace Parts
		{
			class Proxy;
			class Cube;
			class InsideOutCube;
			class Plane;
			class WireCube;
		}

		class Theme
		{
			friend class Xr::Root;
			friend class Parts::Proxy;
			friend class Parts::Cube;
			friend class Parts::InsideOutCube;
			friend class Parts::Plane;
			friend class Parts::WireCube;
			friend class Widgets::Features::PictureView;

			public:
				static const std::string ResourceGroupName;

				static Theme &GetFallbackTheme();

				Ogre::FontPtr GetFont() const;
				Ogre::MaterialPtr GetFontMaterial() const;

				double GetPadding() const;

				double GetFenceCornerThickness() const;
				double GetFenceEdgeThickness() const;
				double GetFenceFaceThickness() const;

				double GetButtonMinimumThickness() const;
				double GetButtonBlockDepth() const;
				double GetButtonSlotDepth() const;
				double GetButtonSlotInnerMargin() const;
				double GetButtonMaxTravel() const;
				double GetButtonToggledMaxTravel() const;

				double GetTextHeight() const;
				double GetCaretThickness() const;
				double GetCaretDepth() const;

				double GetSliderHandleThickness() const;
				double GetSliderHandleHeight() const;
				double GetSliderHandleDepth() const;
				double GetSliderTrackThickness() const;
				double GetSliderTrackTickThickness() const;
				double GetSliderTrackTickHeight() const;
				double GetSliderTrackFillingThickness() const;
			private:
				static Theme *const gThemeFallback;

				Ogre::FontPtr mFont;
				Ogre::MaterialPtr mFontMaterial;

				Ogre::MaterialPtr mMaterialRegular;
				Ogre::MaterialPtr mMaterialHighlighted;
				Ogre::MaterialPtr mMaterialBackground;
				Ogre::MaterialPtr mMaterialPaper;
				Ogre::MaterialPtr mMaterialTest;
				Ogre::MaterialPtr mMaterialDanger;
				Ogre::MaterialPtr mMaterialGreen;

				Ogre::MeshPtr mMeshCube;
				Ogre::MeshPtr mMeshPlane;
				Ogre::MeshPtr mMeshPlaneOneSided;
				Ogre::MeshPtr mMeshInsideOutCube;
				Ogre::MeshPtr mMeshPlaneCanvas;
				Ogre::MeshPtr mMeshWireCube;

				Theme();
				Theme(Ogre::SceneManager *sceneManager);

				const Ogre::MaterialPtr &GetMaterial(detail::Material material) const;
				const Ogre::MaterialPtr &GetTestMaterial() const;

				const Ogre::MeshPtr &GetCubeMesh() const;
				const Ogre::MeshPtr &GetPlaneMesh() const;
				const Ogre::MeshPtr &GetOneSidedPlaneMesh() const;
				const Ogre::MeshPtr &GetInsideOutCubeMesh() const;
				const Ogre::MeshPtr &GetPlaneCanvasMesh() const;
				const Ogre::MeshPtr &GetWireCubeMesh() const;
		};
	}
}
}

#endif

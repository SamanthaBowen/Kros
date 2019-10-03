#ifndef Unicorn_Xr_detail_Theme_hpp
#define Unicorn_Xr_detail_Theme_hpp

#include <optional>
#include <OgreFont.h>
#include <OgrePrerequisites.h>
#include <Unicorn/Utils/Poly/poly_any.hpp>

#include "Unicorn/Xr/Geometry/Quantities.hpp"
#include "Unicorn/Xr/Layout/BoxThicknessSpec.hpp"
#include "Unicorn/Xr/Styling/Material.hpp"

#include "Material.hpp"
// TODO: #include "Fonts/FontRasterization.hpp"

namespace Unicorn::Xr
{
	class Root;

	namespace Widgets::Features
	{
		class PictureView;
	}

	namespace detail
	{
		namespace Parts
		{
			class Proxy;
			class Cube;
			class InsideOutCube;
			class IsoscelesTriangularPrism;
			class Plane;
			class WireCube;
		}

		class Theme
		{
			friend class Xr::Root;
			friend class Parts::Proxy;
			friend class Parts::Cube;
			friend class Parts::InsideOutCube;
			friend class Parts::IsoscelesTriangularPrism;
			friend class Parts::Plane;
			friend class Parts::WireCube;
			friend class Widgets::Features::PictureView;

			public:
				static const std::string ResourceGroupName;

				static Theme &GetFallbackTheme();

				// TODO: std::optional<Fonts::FontRasterization> GetFontRasterization() const;
				Ogre::FontPtr GetFont() const;
				Ogre::MaterialPtr GetFontMaterial() const;

				Layout::BoxThicknessSpec GetPadding() const;	// !< Spacing between Widget border and frame border.
				Layout::BoxThicknessSpec GetMargin() const;		// !< Spacing between frame border and arrangment border.
				
				/*!
					\brief Get the spacing between Widget border and frame border in FreeformContainers when frames are visible.
				*/
				Layout::BoxThicknessSpec GetFreeformContainerFramePadding() const;
				
				/*!
					\brief Get the spacing between Widget border and frame border in LinearContainers with horizontal direction when frames are visible.
				*/
				Layout::BoxThicknessSpec GetHorizontalLinearContainerFramePadding() const;
				
				/*!
					\brief Get the spacing between Widget border and frame border in LinearContainers with vertical direction when frames are visible.
				*/
				Layout::BoxThicknessSpec GetVerticalLinearContainerFramePadding() const;
				
				Geometry::Length GetFrameCornerOuterThickness() const;
				Geometry::Length GetFrameCornerInnerThickness() const;
				Geometry::Length GetFrameEdgeOuterThickness() const;
				Geometry::Length GetFrameEdgeInnerThickness() const;
				Geometry::Length GetFrameFaceOuterThickness() const;
				Geometry::Length GetFrameFaceInnerThickness() const;
				Geometry::Length GetFrameWispOuterThickness() const;
				Geometry::Length GetFrameWispInnerThickness() const;

				Geometry::Length GetButtonMinimumThickness() const;
				Geometry::Length GetButtonBlockDepth() const;
				Geometry::Length GetButtonSlotDepth() const;
				Geometry::Length GetButtonSlotInnerPadding() const;
				Geometry::Length GetButtonMaxTravel() const;
				Geometry::Length GetButtonToggledMaxTravel() const;

				Geometry::Length GetTextHeight() const;
				Geometry::Length GetCaretThickness() const;
				Geometry::Length GetCaretDepth() const;

				Geometry::Length GetSliderHandleThickness() const;
				Geometry::Length GetSliderHandleHeight() const;
				Geometry::Length GetSliderHandleDepth() const;
				Geometry::Length GetSliderTrackThickness() const;
				Geometry::Length GetSliderTrackTickThickness() const;
				Geometry::Length GetSliderTrackTickHeight() const;
				Geometry::Length GetSliderTrackFillingThickness() const;

				Utils::poly_any<Styling::Material> GetMaterial(detail::Material material) const;

				// HACK: This has been made public so Sdk.Simulator.Viewers.Camera can use it.
				const Ogre::MeshPtr &GetPlaneCanvasMesh() const;
			private:
				static Theme *const gThemeFallback;

				// TODO: std::optional<Fonts::FontRasterization> mFontRasterization;
				Ogre::FontPtr mFont;
				Ogre::MaterialPtr mFontMaterial;

				Ogre::MaterialPtr mMaterialRegular;
				Ogre::MaterialPtr mMaterialHighlighted;
				Ogre::MaterialPtr mMaterialTranslucent;
				Ogre::MaterialPtr mMaterialAccent;
				Ogre::MaterialPtr mMaterialAccentHighlighted;
				Ogre::MaterialPtr mMaterialAccentTranslucent;
				Ogre::MaterialPtr mMaterialPaper;
				Ogre::MaterialPtr mMaterialTest;
				Ogre::MaterialPtr mMaterialDanger;
				Ogre::MaterialPtr mMaterialGreen;
				Ogre::MaterialPtr mMaterialBlue;

				Ogre::MeshPtr mMeshCube;
				Ogre::MeshPtr mMeshCubeFrontless;
				Ogre::MeshPtr mMeshIsoscelesTriangularPrism;
				Ogre::MeshPtr mMeshPlane;
				Ogre::MeshPtr mMeshPlaneOneSided;
				Ogre::MeshPtr mMeshInsideOutCube;
				Ogre::MeshPtr mMeshInsideOutCubeFrontless;
				Ogre::MeshPtr mMeshPlaneCanvas;
				Ogre::MeshPtr mMeshWireCube;

				Theme();

				// TODO: Don't take in the SceneManager as a parameter.
				Theme(Ogre::SceneManager *sceneManager);

				const Ogre::MaterialPtr &GetOgreMaterial(detail::Material material) const;
				const Ogre::MaterialPtr &GetTestOgreMaterial() const;

				const Ogre::MeshPtr &GetCubeMesh() const;
				const Ogre::MeshPtr &GetFrontlessCubeMesh() const;
				const Ogre::MeshPtr &GetIsoscelesTriangularPrismMesh() const;
				const Ogre::MeshPtr &GetPlaneMesh() const;
				const Ogre::MeshPtr &GetOneSidedPlaneMesh() const;
				const Ogre::MeshPtr &GetInsideOutCubeMesh() const;
				const Ogre::MeshPtr &GetFrontlessInsideOutCubeMesh() const;
				const Ogre::MeshPtr &GetWireCubeMesh() const;
		};
	}
}

#endif

#ifndef Kros_XrUi_detail_Theme_hpp
#define Kros_XrUi_detail_Theme_hpp

#include <optional>
#include <OgreFont.h>
#include <OgrePrerequisites.h>
#include <Kros/Utils/Poly/poly_any.hpp>

#include "Kros/XrUi/Geometry/Quantities.hpp"
#include "Kros/XrUi/Layout/BoxThicknessSpec.hpp"
#include "Kros/XrUi/Scenes/Materials/Material.hpp"
#include "Kros/XrUi/Scenes/Meshes/MeshHandle.hpp"

#include "Material.hpp"
// TODO: #include "Fonts/FontRasterization.hpp"

namespace Kros::XrUi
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
			class Cube;
			class InsideOutCube;
			class IsoscelesTriangularPrism;
			class Plane;
			class WireCube;
		}

		//! \brief The precursor to Styling::Style that needs to be made obsolete.
		class Theme
		{
			friend XrUi::Root;
			friend Parts::Cube;
			friend Parts::InsideOutCube;
			friend Parts::IsoscelesTriangularPrism;
			friend Parts::Plane;
			friend Parts::WireCube;
			friend Widgets::Features::PictureView;

			public:
				static const std::string ResourceGroupName;

				static Theme &GetFallbackTheme();

				// TODO: std::optional<Fonts::FontRasterization> GetFontRasterization() const;
				Ogre::FontPtr GetFont() const;
				Ogre::MaterialPtr GetFontMaterial() const;
				
				// TODO: BoxingStyle. frame-corner-000-visible, frame-edge-x00-outerthickness, frame-face-x0-innerthickness, etc
				Geometry::Length GetFrameCornerOuterThickness() const;
				Geometry::Length GetFrameCornerInnerThickness() const;
				Geometry::Length GetFrameEdgeOuterThickness() const;
				Geometry::Length GetFrameEdgeInnerThickness() const;
				Geometry::Length GetFrameFaceInnerThickness() const;
				Geometry::Length GetFrameWispOuterThickness() const;
				Geometry::Length GetFrameWispInnerThickness() const;

				Geometry::Length GetButtonMinimumThickness() const;

				// TODO: TextStyle. caret-thickness, caret-depth
				Geometry::Length GetCaretThickness() const;
				Geometry::Length GetCaretDepth() const;

				// TODO: SliderStyle. endhandle-size, midhandle-size, track-thickness, tracktick-size,
				Geometry::Length GetSliderHandleThickness() const;
				Geometry::Length GetSliderHandleHeight() const;
				Geometry::Length GetSliderHandleDepth() const;
				Geometry::Length GetSliderTrackThickness() const;
				Geometry::Length GetSliderTrackTickThickness() const;
				Geometry::Length GetSliderTrackTickHeight() const;
				Geometry::Length GetSliderTrackFillingThickness() const;

				Utils::poly_any<Scenes::Material> GetTestMaterial() const;
				Utils::poly_any<Scenes::Material> GetSkyMaterial() const;
				Utils::poly_any<Scenes::Material> GetFloorMaterial() const;
				Utils::poly_any<Scenes::Material> GetMaterial(detail::Material material) const;
			private:
				static Theme *const gThemeFallback;

				// TODO: std::optional<Fonts::FontRasterization> mFontRasterization;
				Ogre::FontPtr mFont;
				Ogre::MaterialPtr mFontMaterial;

				Utils::poly_any<Scenes::Material> mMaterialRegular;
				Utils::poly_any<Scenes::Material> mMaterialHighlighted;
				Utils::poly_any<Scenes::Material> mMaterialTranslucent;
				Ogre::MaterialPtr mMaterialTest;
				Ogre::MaterialPtr mMaterialDanger;

				Ogre::MaterialPtr mMaterialSky;
				Ogre::MaterialPtr mMaterialFloor;

				Scenes::MeshHandle mMeshCube;
				Scenes::MeshHandle mMeshIsoscelesTriangularPrism;
				Scenes::MeshHandle mMeshPlane;
				Scenes::MeshHandle mMeshPlaneOneSided;
				Scenes::MeshHandle mMeshInsideOutCube;
				Scenes::MeshHandle mMeshInsideOutCubeFrontless;
				Scenes::MeshHandle mMeshWireCube;

				Theme();

				// TODO: Don't take in the SceneManager as a parameter.
				Theme(Ogre::SceneManager *sceneManager);

				Ogre::MaterialPtr GetOgreMaterial(detail::Material material) const;
				const Ogre::MaterialPtr &GetTestOgreMaterial() const;

				Scenes::MeshHandle GetCubeMesh() const;
				Scenes::MeshHandle GetIsoscelesTriangularPrismMesh() const;
				Scenes::MeshHandle GetPlaneMesh() const;
				Scenes::MeshHandle GetOneSidedPlaneMesh() const;
				Scenes::MeshHandle GetInsideOutCubeMesh() const;
				Scenes::MeshHandle GetFrontlessInsideOutCubeMesh() const;
				Scenes::MeshHandle GetWireCubeMesh() const;
		};
	}
}

#endif

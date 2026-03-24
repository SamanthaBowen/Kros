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

#ifndef Kros_XrUi_detail_Theme_hpp
#define Kros_XrUi_detail_Theme_hpp

#include <optional>
#include <Kros/Utils/Poly/poly_any.hpp>

#include "Kros/XrUi/Geometry/Quantities.hpp"
#include "Kros/XrUi/Layout/BoxThicknessSpec.hpp"
#include "Kros/XrUi/Scenes/Fonts/FontFace.hpp"
#include "Kros/XrUi/Scenes/Materials/Material.hpp"
#include "Kros/XrUi/Scenes/Meshes/MeshHandle.hpp"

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
				static Theme& GetInstance();

				Scenes::Fonts::FontFace GetFontFace() const;
				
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

				Utils::poly_any<Scenes::Material> GetSkyMaterial() const;
				Utils::poly_any<Scenes::Material> GetFloorMaterial() const;
				//Utils::poly_any<Scenes::Material> GetMaterial(detail::Material material) const;
			private:
				Scenes::Fonts::FontFace mFontFace;

				Utils::poly_any<Scenes::Material> mMaterialSky;
				Utils::poly_any<Scenes::Material> mMaterialFloor;

				Scenes::MeshHandle mMeshCube;
				Scenes::MeshHandle mMeshIsoscelesTriangularPrism;
				Scenes::MeshHandle mMeshPlane;
				Scenes::MeshHandle mMeshPlaneOneSided;
				Scenes::MeshHandle mMeshInsideOutCube;
				Scenes::MeshHandle mMeshInsideOutCubeFrontless;
				Scenes::MeshHandle mMeshWireCube;

				Theme();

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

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

#include "Theme.hpp"

#include <array>
#include <cmath>
#include <boost/qvm/map_vec_mat.hpp>

#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

#include "Kros/XrUi/Graphics/detail/FreeImagePicture.hpp"

#include "Kros/XrUi/Scenes/Elements/ElementTraits.hpp"
#include "Kros/XrUi/Scenes/Images/Image.hpp"
#include "Kros/XrUi/Scenes/Fonts/FontFaceCollection.hpp"

#include "Kros/XrUi/Scenes/Materials/Material.hpp"
#include "Kros/XrUi/Scenes/Materials/PhongMaterial.hpp"
#include "Kros/XrUi/Scenes/Materials/PhongTexturesMaterial.hpp"
#include "Kros/XrUi/Scenes/Materials/UnlitTextureMaterial.hpp"

#include "Kros/XrUi/Scenes/Meshes/Mesh.hpp"

#include "Kros/XrUi/Scenes/Prefabs/Cube.hpp"
#include "Kros/XrUi/Scenes/Prefabs/InsideOutCube.hpp"
#include "Kros/XrUi/Scenes/Prefabs/FrontlessInsideOutCube.hpp"
#include "Kros/XrUi/Scenes/Prefabs/WireCube.hpp"
#include "Kros/XrUi/Scenes/Prefabs/Plane.hpp"
#include "Kros/XrUi/Scenes/Prefabs/OneSidedPlane.hpp"
#include "Kros/XrUi/Scenes/Prefabs/IsoscelesTriangularPrism.hpp"

#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils;

using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Layout;
using namespace Kros::XrUi::Reference;

//static const double cRegluarAlpha = 0.75;
static const double cRegluarAlpha = 1.0;
static const double cTranslucentAlpha = 0.25;

namespace
{
	Color cColorRegular = Color(0.9, 0.9, 0.9);
	Color cColorAccent = Color(0.25, 0.25, 1.0);
	
	Color cHighlightEmissive = Color(0.25, 0.25, 0.25);
	
	Colora GetShade(Color base, int shade, double alpha)
	{
		constexpr double shadeDelta = 0.125;
		
		return
			Colora
			(
				clamp(base.Red + shadeDelta * (shade - 0.5), 0.0, 1.0),
				clamp(base.Green + shadeDelta * (shade - 0.5), 0.0, 1.0),
				clamp(base.Blue + shadeDelta * (shade - 0.5), 0.0, 1.0),
				alpha
			);
	}
}

namespace
{
	Scenes::Image2d LoadImage2d(filesystem::path filePath, Scenes::StructFormat pixelFormat)
	{
		Graphics::detail::FreeImagePicture picture(filePath);
		Scenes::StructBuffer buffer(Scenes::ElementTraits<Colora>::GetFormat(), picture.GetPixelCount());
		picture.FillBuffer(reinterpret_cast<Colora(&)[]>(*buffer.GetView<Colora>().data()));

		return Scenes::Image2d(move(buffer).Reinterpret(pixelFormat), picture.GetResolution());
	}

	Scenes::Image2d LoadImage2d(filesystem::path filePath)
	{
		return LoadImage2d(move(filePath), Scenes::ElementTraits<Colora>::GetFormat());
	}

	Scenes::Image2d LoadNormalMap2d(filesystem::path filePath)
	{
		// TODO: This should not be doing any color space conversion because there is no color space for normals.
		return LoadImage2d(move(filePath), Scenes::ElementTraits<vec<float, 4>>::GetFormat());
	}

	poly_any<Scenes::Material> GenerateSkyMaterial()
	{
		const auto texture = Scenes::Renderer::GetInstance()->MakeImage(LoadImage2d("data/textures/Eso-SBrunier-MilkyWay.png"));
		const auto sampler = Scenes::Renderer::GetInstance()->MakeSampler(Scenes::Sampler(Scenes::Filter::Anisotropic, Scenes::MipsFilter::Linear));

		const auto textureTransform =
			Scenes::TextureTransform::FromCoordinateTransform(diag_mat(XY11(vec<double, 2> { 1, -1 })));

		return Scenes::UnlitTextureMaterial(make_shared<Scenes::TextureUnitView>(texture, sampler, textureTransform), Scenes::CompositionState::Opaque);
	}
	
	poly_any<Scenes::Material> GenerateFloorMaterial()
	{
		const auto textureEmissive = Scenes::Renderer::GetInstance()->MakeImage(LoadImage2d("data/textures/Floor-Emissive.png"), 8);
		const auto textureAmbient = Scenes::Renderer::GetInstance()->MakeImage(LoadImage2d("data/textures/Floor-Ambient.png"), 8);
		const auto textureNormal = Scenes::Renderer::GetInstance()->MakeImage(LoadNormalMap2d("data/textures/Floor-Normal.png"), 8);
		const auto textureDiffuseAndSpecular = Scenes::Renderer::GetInstance()->MakeImage(LoadImage2d("data/textures/Floor-DiffuseAndSpecularColor.png"), 8);

		const vec<double, 4> textureTransformScale = XY11(vec<double, 2> { 512.0 + 1.0, -(512.0 + 1.0) });
		const auto textureTransform =
			Scenes::TextureTransform::FromCoordinateTransform(diag_mat(textureTransformScale));

		// TODO: Rename Scenes::Filter to TextureFiltering
		const auto sampler = Scenes::Renderer::GetInstance()->MakeSampler(Scenes::Sampler(Scenes::Filter::Anisotropic, Scenes::MipsFilter::Linear));

		auto textureViewNormal =
			make_shared<Scenes::TextureUnitView>(textureNormal, sampler, textureTransform);

		auto textureViewEmissive =
			make_shared<Scenes::TextureUnitView>(textureEmissive, sampler, textureTransform);

		auto textureViewAmbient =
			make_shared<Scenes::TextureUnitView>(textureAmbient, sampler, textureTransform);

		auto textureViewDiffuseAndSpecular =
			make_shared<Scenes::TextureUnitView>(textureDiffuseAndSpecular, sampler, textureTransform);

		return
			Scenes::PhongTexturesMaterial
			(
				textureViewNormal,
				textureViewEmissive,
				textureViewAmbient,
				textureViewDiffuseAndSpecular,
				textureViewDiffuseAndSpecular,
				1.0
			);
	}

	enum class CubeFace
	{
		X0 = 0,
		Y0 = 1,
		Z0 = 2,
		X1 = 3,
		Y1 = 4,
		Z1 = 5,
	};

	vec<double, 2> GetUv(CubeFace face, bool x, bool y)
	{
		// HACK: This is a super hacky way to make the sky material look good on our cubes.
		constexpr int facePixelCount = 1500;
		
		double third = 1.0/3.0;
		double pixHalfWidth = (third/facePixelCount)/2.0;
		double pixHalfHeight = (0.5/facePixelCount)/2.0;

		double left = pixHalfWidth;
		double right = third - pixHalfWidth;

		double top = pixHalfHeight;
		double bottom = 0.5 - pixHalfHeight;

		switch (face)
		{
			case CubeFace::X0:
				return { x ? right : left, y ? top : bottom };
			case CubeFace::Y0:
				return { third + (x ? right : left), y ? top : bottom };
			case CubeFace::Z0:
				return { 2 * third + (x ? right : left), y ? top : bottom };
			case CubeFace::X1:
				return { x ? right : left, 0.5 + (y ? top : bottom) };
			case CubeFace::Y1:
				return { third + (x ? right : left), 0.5 + (y ? top : bottom) };
			case CubeFace::Z1:
				return { 2 * third + (x ? right : left), 0.5 + (y ? top : bottom) };
		}
	}

	struct TexturePoint
	{
		vec<float, 2> Value;
	};
}

template <>
struct Scenes::StructTraits<TexturePoint>
{
	inline static const array<StructFormatField, 1> Fields =
		{
			StructFormatField { Attribute::TexturePoint, &TexturePoint::Value }
		};
};

namespace
{
	array<TexturePoint, 24> cubeTexturePoints =
		{
			// X- Face
			TexturePoint { GetUv(CubeFace::X0, false, false) },
			TexturePoint { GetUv(CubeFace::X0, true, false) },
			TexturePoint { GetUv(CubeFace::X0, true, true) },
			TexturePoint { GetUv(CubeFace::X0, false, true) },
			// X+ Face
			TexturePoint { GetUv(CubeFace::X1, true, false) },
			TexturePoint { GetUv(CubeFace::X1, true, true) },
			TexturePoint { GetUv(CubeFace::X1, false, true) },
			TexturePoint { GetUv(CubeFace::X1, false, false) },
			// Y- Face
			TexturePoint { GetUv(CubeFace::Y0, false, false) },
			TexturePoint { GetUv(CubeFace::Y0, false, true) },
			TexturePoint { GetUv(CubeFace::Y0, true, true) },
			TexturePoint { GetUv(CubeFace::Y0, true, false) },
			// Y+ Face
			TexturePoint { GetUv(CubeFace::Y1, false, true) },
			TexturePoint { GetUv(CubeFace::Y1, false, false) },
			TexturePoint { GetUv(CubeFace::Y1, true, false) },
			TexturePoint { GetUv(CubeFace::Y1, true, true) },
			// Z- Face
			TexturePoint { GetUv(CubeFace::Z0, true, false) },
			TexturePoint { GetUv(CubeFace::Z0, true, true) },
			TexturePoint { GetUv(CubeFace::Z0, false, true) },
			TexturePoint { GetUv(CubeFace::Z0, false, false) },
			// Z+ Face
			TexturePoint { GetUv(CubeFace::Z1, false, false) },
			TexturePoint { GetUv(CubeFace::Z1, true, false) },
			TexturePoint { GetUv(CubeFace::Z1, true, true) },
			TexturePoint { GetUv(CubeFace::Z1, false, true) },
		};

	array<TexturePoint, 20> frontlessCubeTexturePoints =
		{
			// X- Face
			TexturePoint { GetUv(CubeFace::X0, false, false) },
			TexturePoint { GetUv(CubeFace::X0, true, false) },
			TexturePoint { GetUv(CubeFace::X0, true, true) },
			TexturePoint { GetUv(CubeFace::X0, false, true) },
			// X+ Face
			TexturePoint { GetUv(CubeFace::X1, true, false) },
			TexturePoint { GetUv(CubeFace::X1, true, true) },
			TexturePoint { GetUv(CubeFace::X1, false, true) },
			TexturePoint { GetUv(CubeFace::X1, false, false) },
			// Y- Face
			TexturePoint { GetUv(CubeFace::Y0, false, false) },
			TexturePoint { GetUv(CubeFace::Y0, false, true) },
			TexturePoint { GetUv(CubeFace::Y0, true, true) },
			TexturePoint { GetUv(CubeFace::Y0, true, false) },
			// Y+ Face
			TexturePoint { GetUv(CubeFace::Y1, false, true) },
			TexturePoint { GetUv(CubeFace::Y1, false, false) },
			TexturePoint { GetUv(CubeFace::Y1, true, false) },
			TexturePoint { GetUv(CubeFace::Y1, true, true) },
			// Z- Face
			TexturePoint { GetUv(CubeFace::Z0, true, false) },
			TexturePoint { GetUv(CubeFace::Z0, true, true) },
			TexturePoint { GetUv(CubeFace::Z0, false, true) },
			TexturePoint { GetUv(CubeFace::Z0, false, false) },
		};
	
	array<TexturePoint, 8> planeTexturePoints =
		{
			// Z- Face
			TexturePoint { 0, 0 },
			TexturePoint { 0, 1 },
			TexturePoint { 1, 1 },
			TexturePoint { 1, 0 },
			// Z+ Face
			TexturePoint { 0, 0 },
			TexturePoint { 1, 0 },
			TexturePoint { 1, 1 },
			TexturePoint { 0, 1 },
		};

	array<TexturePoint, 4> oneSidedPlaneTexturePoints =
		{
			// Z+ Face
			TexturePoint { 0, 0 },
			TexturePoint { 1, 0 },
			TexturePoint { 1, 1 },
			TexturePoint { 0, 1 },
		};

	array<TexturePoint, 18> isoscelesTriangularPrismTexturePoints =
		{
			// X- Face
			TexturePoint { GetUv(CubeFace::X0, false, true) },
			TexturePoint { GetUv(CubeFace::X0, false, false) },
			TexturePoint { GetUv(CubeFace::X0, true, false) },
			TexturePoint { GetUv(CubeFace::X0, true, true) },
			// X+ Face
			TexturePoint { GetUv(CubeFace::X1, true, false) },
			TexturePoint { GetUv(CubeFace::X1, true, true) },
			TexturePoint { GetUv(CubeFace::X1, false, true) },
			TexturePoint { GetUv(CubeFace::X1, false, false) },
			// Y- Face
			TexturePoint { GetUv(CubeFace::Y0, false, false) },
			TexturePoint { GetUv(CubeFace::Y0, true, false) },
			TexturePoint { GetUv(CubeFace::Y0, true, true) },
			TexturePoint { GetUv(CubeFace::Y0, false, true) },
			// Z- Face
			TexturePoint { GetUv(CubeFace::Z0, false, false) },
			TexturePoint { GetUv(CubeFace::Z0, true, false) },
			TexturePoint { GetUv(CubeFace::Z0, false, true) },
			// Z+ Face
			TexturePoint { GetUv(CubeFace::Z1, false, false) },
			TexturePoint { GetUv(CubeFace::Z1, true, false) },
			TexturePoint { GetUv(CubeFace::Z1, true, true) },
		};

	Scenes::MeshHandle GenerateCubeMesh()
	{
		Scenes::Mesh mesh;

		mesh.Submeshes.emplace_back
		(
			nullptr,
			Scenes::Renderer::GetInstance()->MakeTopology(Scenes::Prefabs::Cube::Topology),
			Scenes::Renderer::GetInstance()->MakeVertexBuffer(Scenes::Prefabs::Cube::VertexesWithNormal),
			Scenes::Renderer::GetInstance()->MakeVertexBuffer(cubeTexturePoints)
		);

		return Scenes::Renderer::GetInstance()->MakeMesh(move(mesh));
	}

	Scenes::MeshHandle GenerateIsoscelesTriangularPrismMesh()
	{
		Scenes::Mesh mesh;

		mesh.Submeshes.emplace_back
		(
			nullptr,
			Scenes::Renderer::GetInstance()->MakeTopology(Scenes::Prefabs::IsoscelesTriangularPrism::Topology),
			Scenes::Renderer::GetInstance()->MakeVertexBuffer(Scenes::Prefabs::IsoscelesTriangularPrism::VertexesWithNormal),
			Scenes::Renderer::GetInstance()->MakeVertexBuffer(isoscelesTriangularPrismTexturePoints)
		);

		return Scenes::Renderer::GetInstance()->MakeMesh(move(mesh));
	}

	Scenes::MeshHandle GenerateInsideOutCubeMesh(bool hasFront)
	{
		Scenes::Mesh mesh;

		if (hasFront)
		{
			mesh.Submeshes.emplace_back
			(
				nullptr,
				Scenes::Renderer::GetInstance()->MakeTopology(Scenes::Prefabs::InsideOutCube::Topology),
				Scenes::Renderer::GetInstance()->MakeVertexBuffer(Scenes::Prefabs::InsideOutCube::VertexesWithNormal),
				Scenes::Renderer::GetInstance()->MakeVertexBuffer(cubeTexturePoints)
			);
		}
		else
		{
			mesh.Submeshes.emplace_back
			(
				nullptr,
				Scenes::Renderer::GetInstance()->MakeTopology(Scenes::Prefabs::FrontlessInsideOutCube::Topology),
				Scenes::Renderer::GetInstance()->MakeVertexBuffer(Scenes::Prefabs::FrontlessInsideOutCube::VertexesWithNormal),
				Scenes::Renderer::GetInstance()->MakeVertexBuffer(frontlessCubeTexturePoints)
			);
		}

		return Scenes::Renderer::GetInstance()->MakeMesh(move(mesh));
	}

	Scenes::MeshHandle GenerateWireCubeMesh()
	{
		Scenes::Mesh mesh;

		mesh.Submeshes.emplace_back
		(
			nullptr,
			Scenes::Renderer::GetInstance()->MakeTopology(Scenes::Prefabs::WireCube::Topology),
			Scenes::Renderer::GetInstance()->MakeVertexBuffer(Scenes::Prefabs::WireCube::VertexesWithNormal),
			Scenes::Renderer::GetInstance()->MakeVertexBuffer(cubeTexturePoints)
		);

		return Scenes::Renderer::GetInstance()->MakeMesh(move(mesh));
	}

	Scenes::MeshHandle GeneratePlaneMesh()
	{
		Scenes::Mesh mesh;

		mesh.Submeshes.emplace_back
		(
			nullptr,
			Scenes::Renderer::GetInstance()->MakeTopology(Scenes::Prefabs::Plane::Topology),
			Scenes::Renderer::GetInstance()->MakeVertexBuffer(Scenes::Prefabs::Plane::VertexesWithNormal),
			Scenes::Renderer::GetInstance()->MakeVertexBuffer(planeTexturePoints)
		);

		return Scenes::Renderer::GetInstance()->MakeMesh(move(mesh));
	}

	Scenes::MeshHandle GenerateOneSidedPlaneMesh()
	{
		Scenes::Mesh mesh;

		mesh.Submeshes.emplace_back
		(
			nullptr,
			Scenes::Renderer::GetInstance()->MakeTopology(Scenes::Prefabs::OneSidedPlane::Topology),
			Scenes::Renderer::GetInstance()->MakeVertexBuffer(Scenes::Prefabs::OneSidedPlane::VertexesWithNormal),
			Scenes::Renderer::GetInstance()->MakeVertexBuffer(oneSidedPlaneTexturePoints)
		);

		return Scenes::Renderer::GetInstance()->MakeMesh(move(mesh));
	}

	Scenes::Fonts::FontFace GenerateFontFace()
	{
		Scenes::Fonts::FontFaceCollection fontFaceCollection("data/fonts/NotoSansCustomMerge-Regular.ttf");
		return fontFaceCollection.GetFace(0);
	}

	Scenes::Fonts::FontFace GetFontFace()
	{
		static const auto fontFace = GenerateFontFace();

		return fontFace;
	}
}

Theme& Theme::GetInstance()
{
	static Theme gInstance;

	return gInstance;
}

Theme::Theme() :
	mFontFace(::GetFontFace())
{
	mMaterialSky = GenerateSkyMaterial();
	mMaterialFloor = GenerateFloorMaterial();

	mMeshCube = GenerateCubeMesh();
	mMeshIsoscelesTriangularPrism = GenerateIsoscelesTriangularPrismMesh();
	mMeshPlane = GeneratePlaneMesh();
	mMeshPlaneOneSided = GenerateOneSidedPlaneMesh();
	mMeshInsideOutCube = GenerateInsideOutCubeMesh(true);
	mMeshInsideOutCubeFrontless = GenerateInsideOutCubeMesh(false);
	mMeshWireCube = GenerateWireCubeMesh();
}

Scenes::Fonts::FontFace Theme::GetFontFace() const
{
	return mFontFace;
}

Length Theme::GetFrameCornerOuterThickness() const
{
	return 0.5*cm;
}

Length Theme::GetFrameCornerInnerThickness() const
{
	return 0*cm;
}

Length Theme::GetFrameEdgeOuterThickness() const
{
	return 0.25*cm;
}

Length Theme::GetFrameEdgeInnerThickness() const
{
	return 0*cm;
}

Length Theme::GetFrameFaceInnerThickness() const
{
	//return 0.125*cm;
	//return 1.0*cm;
	return 0.0*cm;
}

Length Theme::GetFrameWispOuterThickness() const
{
	return (1/32.0)*cm;
}

Length Theme::GetFrameWispInnerThickness() const
{
	return 0.0*cm;
}

Length Theme::GetButtonMinimumThickness() const
{
	return 3*cm;
}

Length Theme::GetCaretThickness() const
{
	return 0.5*cm;
}

Length Theme::GetCaretDepth() const
{
	return 1*cm;
}

Length Theme::GetSliderHandleThickness() const
{
	return 1.25*cm;
}

Length Theme::GetSliderHandleHeight() const
{
	return 2*cm;
}

Length Theme::GetSliderHandleDepth() const
{
	return 1*cm;
}

Length Theme::GetSliderTrackThickness() const
{
	return 1*cm;
}

Length Theme::GetSliderTrackTickThickness() const
{
	return 0.75*cm;
}

Length Theme::GetSliderTrackTickHeight() const
{
	return 1.5*cm;
}

Length Theme::GetSliderTrackFillingThickness() const
{
	return 0.75*cm;
}

poly_any<Scenes::Material> Theme::GetSkyMaterial() const
{
	return mMaterialSky;
}

poly_any<Scenes::Material> Theme::GetFloorMaterial() const
{
	return mMaterialFloor;
}

Scenes::MeshHandle Theme::GetCubeMesh() const
{
	return mMeshCube;
}

Scenes::MeshHandle Theme::GetIsoscelesTriangularPrismMesh() const
{
	return mMeshIsoscelesTriangularPrism;
}

Scenes::MeshHandle Theme::GetPlaneMesh() const
{
	return mMeshPlane;
}

Scenes::MeshHandle Theme::GetOneSidedPlaneMesh() const
{
	return mMeshPlaneOneSided;
}

Scenes::MeshHandle Theme::GetInsideOutCubeMesh() const
{
	return mMeshInsideOutCube;
}

Scenes::MeshHandle Theme::GetFrontlessInsideOutCubeMesh() const
{
	return mMeshInsideOutCubeFrontless;
}

Scenes::MeshHandle Theme::GetWireCubeMesh() const
{
	return mMeshWireCube;
}

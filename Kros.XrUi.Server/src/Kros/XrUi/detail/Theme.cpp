#include "Theme.hpp"

#include <array>
#include <cmath>

#include <OgreFontManager.h>
#include <OgreHardwarePixelBuffer.h>
#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgreTexture.h>
#include <OgreTextureManager.h>
#include <OgrePass.h>

#include <Kros/XrUi/Scenes/Elements/ElementTraits.hpp>

#include "Kros/XrUi/Reference/Metric.hpp"
#include "Kros/XrUi/Scenes/Materials/Material.hpp"
#include "Kros/XrUi/Scenes/Materials/PhongMaterial.hpp"
#include "Kros/XrUi/Scenes/Materials/detail/OgreMaterial.hpp"
#include "Kros/XrUi/Scenes/Meshes/Mesh.hpp"

#include "Kros/XrUi/Scenes/Prefabs/Cube.hpp"
#include "Kros/XrUi/Scenes/Prefabs/InsideOutCube.hpp"
#include "Kros/XrUi/Scenes/Prefabs/FrontlessInsideOutCube.hpp"
#include "Kros/XrUi/Scenes/Prefabs/WireCube.hpp"
#include "Kros/XrUi/Scenes/Prefabs/Plane.hpp"
#include "Kros/XrUi/Scenes/Prefabs/OneSidedPlane.hpp"
#include "Kros/XrUi/Scenes/Prefabs/IsoscelesTriangularPrism.hpp"

#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"

#include "Fonts/FontFaceCollection.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Ogre;
using namespace Kros::Utils;

using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Fonts;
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

const string Theme::ResourceGroupName = "Kros XR UI";

namespace
{
	void CreateResourceGroup()
	{
		ResourceGroupManager &rgMan = ResourceGroupManager::getSingleton();
		rgMan.createResourceGroup(Theme::ResourceGroupName);
		rgMan.initialiseResourceGroup(Theme::ResourceGroupName);
		rgMan.loadResourceGroup(Theme::ResourceGroupName);
	}

	FontPtr GenerateFont()
	{
		//auto font = Ogre::FontManager::getSingleton().create("Unifont", Theme::ResourceGroupName);
		auto font = Ogre::FontManager::getSingleton().create("DefaultFont", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

		font->setType(Ogre::FontType::FT_TRUETYPE);
		//font->setSource("Unifont.ttf");
		//font->setSource("DejaVuSansMono.ttf");
		//font->setSource("NotoSans-Regular.ttf");
		font->setSource("NotoSansCustomMerge-Regular.ttf");
		font->setTrueTypeSize(96);
		//font->addCodePointRange(make_pair(0x0000, 0x28FF));
		font->addCodePointRange(make_pair(0x0000, 0x00FF));
		font->addCodePointRange(make_pair(0x2100, 0x21FF));
		font->addCodePointRange(make_pair(0x2300, 0x23FF));
		font->addCodePointRange(make_pair(0x2700, 0x27FF));
		//font->addCodePointRange(make_pair(0x1F5B0, 0x1F5B1));

		font->load();
		return font;
	}

	MaterialPtr GenerateFontMaterial(const FontPtr &font)
	{
		auto material = font->getMaterial()->clone("Kros_XrUi_Mat_Font_" + font->getName());
		if (!material->isLoaded())
			material->load();

		Technique *t0 = material->getTechnique(0);
		Pass *p0 = t0->getPass(0);

		if (auto tus = p0->getTextureUnitState(0))
			tus->setTextureFiltering(Ogre::TFO_NONE);

		p0->setIlluminationStage(Ogre::IS_AMBIENT);
		p0->setVertexProgram("Text_v");
		p0->setFragmentProgram("Text_f");

		/*
		material->setDepthCheckEnabled(true);
		material->setDepthBias(1.0,1.0);
		material->setDepthWriteEnabled(false);
		*/

		return material;
	}

	TexturePtr GenerateCubeTexture(const string &name, const array<ColourValue, 24> &cornerColours)
	{
		auto pixelFormat = PixelFormat::PF_A8R8G8B8;

		TexturePtr texture =
			TextureManager::getSingleton().createManual
			(
				name, Theme::ResourceGroupName,
				TextureType::TEX_TYPE_2D,
				6, 4,
				1, pixelFormat
			);

		HardwarePixelBufferSharedPtr texBuf = texture->getBuffer();

		texBuf->lock(HardwareBuffer::HBL_DISCARD);
		const auto &pixelBox = texBuf->getCurrentLock();

		uint8_t *data = static_cast<uint8_t*>(pixelBox.data);
		size_t delta = PixelUtil::getNumElemBytes(pixelFormat);

		for (int s = 0; s < 2; ++s)
		{
			for (int vr = 0; vr < 2; ++vr)
			{
				for (int d = 0; d < 3; ++d)
				{
					for (int ur = 0; ur < 2; ++ur)
					{
						ColourValue colour =
							cornerColours.at((d << 3) + (s << 2) + (!vr << 1) + ur);

						PixelUtil::packColour(colour, pixelFormat, data);
						data += delta;
					}
				}

				data += pixelBox.getRowSkip() * delta;
			}
		}

		texBuf->unlock();
		return texture;
	}

	TexturePtr GenerateCubeTexture(const string &name, const array<ColourValue, 8> &cornerColours)
	{
		return GenerateCubeTexture
		(
			name,
			array<ColourValue, 24>
			{
				cornerColours[0],
				cornerColours[4],
				cornerColours[2],
				cornerColours[6],

				cornerColours[5],
				cornerColours[1],
				cornerColours[7],
				cornerColours[3],

				cornerColours[0],
				cornerColours[1],
				cornerColours[4],
				cornerColours[5],

				cornerColours[6],
				cornerColours[7],
				cornerColours[2],
				cornerColours[3],

				cornerColours[1],
				cornerColours[0],
				cornerColours[3],
				cornerColours[2],

				cornerColours[4],
				cornerColours[5],
				cornerColours[6],
				cornerColours[7]
			}
		);
	}

	ColourValue ToOgre(Colora colora)
	{
		return ColourValue(colora.Red, colora.Green, colora.Blue, colora.Alpha);
	}

	poly_any<Scenes::Material> GenerateRegularMaterial(string_view name, Colora baseColor, Colora emissive)
	{
		/*
		string materialName = "Kros_XrUi_Mat_";
		materialName += name;
		
		MaterialManager &matMan = MaterialManager::getSingleton();
		MaterialPtr mat = matMan.create(move(materialName), Theme::ResourceGroupName);

		Technique *t0 = mat->getTechnique(0);
		
		Pass *p0 = t0->getPass(0);
		p0->setIlluminationStage(Ogre::IS_AMBIENT);
		p0->setAmbient(ToOgre(baseColor));
		p0->setEmissive(ToOgre(emissive));
		p0->setVertexProgram("PrePhong_v");
		p0->setFragmentProgram("PrePhong_f");
		
		// TODO: Threshold
		if (baseColor.Alpha + emissive.Alpha < 0.9375)
		{
			p0->setSceneBlending(SBT_TRANSPARENT_ALPHA);
			p0->setDepthWriteEnabled(false);
		}
		
		Pass *p1 = t0->createPass();
		p1->setIlluminationStage(Ogre::IS_PER_LIGHT);
		p1->setIteratePerLight(true);
		p1->setSceneBlending(Ogre::SBT_ADD);
		p1->setDiffuse(ToOgre(Colora(Color(baseColor)/2, baseColor.Alpha)));
		p1->setSpecular(ColourValue(1.0, 1.0, 1.0));
		p1->setShininess(64.0);
		p1->setVertexProgram("Phong_v");
		p1->setFragmentProgram("Phong_f");
		*/

		return
			Scenes::PhongMaterial
			{
				emissive,
				baseColor,
				Colora(Color(baseColor)/2, baseColor.Alpha),
				Color(1, 1, 1),
				64
			};

		//return poly_any<Scenes::Material>(make_unique<Scenes::detail::OgreMaterial>(mat));
	}

	poly_any<Scenes::Material> GenerateRegularMaterial(string_view name, Colora baseColor)
	{
		return GenerateRegularMaterial(name, baseColor, Colora(0.0, 0.0, 0.0, baseColor.Alpha));
	}

	MaterialPtr GenerateTestMaterial()
	{
		auto texture =
			GenerateCubeTexture
			(
				"Kros_XrUi_Tex_Test",
				array<ColourValue, 8>
				{
					ColourValue(0.0, 0.0, 0.0, 1.0),
					ColourValue(1.0, 0.0, 0.0, 1.0),
					ColourValue(0.0, 1.0, 0.0, 1.0),
					ColourValue(1.0, 1.0, 0.0, 1.0),
					ColourValue(0.0, 0.0, 1.0, 1.0),
					ColourValue(1.0, 0.0, 1.0, 1.0),
					ColourValue(0.0, 1.0, 1.0, 1.0),
					ColourValue(1.0, 1.0, 1.0, 1.0),
				}
			);

		MaterialManager &matMan = MaterialManager::getSingleton();
		MaterialPtr mat = matMan.create("Kros_XrUi_Mat_Test", Theme::ResourceGroupName);

		Technique *t0 = mat->getTechnique(0);
		Pass *p0 = t0->getPass(0);

		p0->setIlluminationStage(Ogre::IS_AMBIENT);
		p0->setVertexProgram("Textured_v");
		p0->setFragmentProgram("Textured_f");

		auto texUnitState0 = p0->createTextureUnitState();
		texUnitState0->setTexture(texture);
		texUnitState0->setTextureFiltering(TextureFilterOptions::TFO_BILINEAR);

		return mat;
	}

	MaterialPtr GenerateSkyMaterial()
	{
		auto texture =
			TextureManager::getSingleton().load
			(
				"Eso-SBrunier-MilkyWay.png",
				Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
				Ogre::TextureType::TEX_TYPE_2D, 1
			);

		MaterialManager &matMan = MaterialManager::getSingleton();
		MaterialPtr mat = matMan.create("Kros_XrUi_Mat_Sky", Theme::ResourceGroupName);

		Technique *t0 = mat->getTechnique(0);
		Pass *p0 = t0->getPass(0);

		p0->setIlluminationStage(Ogre::IS_AMBIENT);
		p0->setVertexProgram("Textured_v");
		p0->setFragmentProgram("Textured_f");

		auto texUnitState0 = p0->createTextureUnitState();
		texUnitState0->setTexture(texture);
		texUnitState0->setTextureFiltering(TextureFilterOptions::TFO_ANISOTROPIC);

		return mat;
	}
	
	MaterialPtr GenerateFloorMaterial()
	{
		auto textureEmissive =
			TextureManager::getSingleton().load
			(
				"Floor-Emissive.png", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME
			);
		auto textureAmbient =
			TextureManager::getSingleton().load
			(
				"Floor-Ambient.png", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME
			);
		auto textureNormal =
			TextureManager::getSingleton().load
			(
				"Floor-Normal.png", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME
			);
		auto textureDiffuseAndSpecular =
			TextureManager::getSingleton().load
			(
				"Floor-DiffuseAndSpecularColor.png", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME
			);

		MaterialManager &matMan = MaterialManager::getSingleton();
		MaterialPtr mat = matMan.create("Kros_XrUi_Mat_Floor", Theme::ResourceGroupName);

		Technique *t0 = mat->getTechnique(0);
		Pass *prephong = t0->getPass(0);

		prephong->setIlluminationStage(Ogre::IS_AMBIENT);
		prephong->setVertexProgram("PrephongTex_v");
		prephong->setFragmentProgram("PrephongTex_f");

		const auto textureTransform = Ogre::Affine3::getScale(512.0 + 1.0, -(512.0 + 1.0), 1.0);

		auto emissiveTus = prephong->createTextureUnitState();
		emissiveTus->setTexture(textureEmissive);
		emissiveTus->setTextureFiltering(TextureFilterOptions::TFO_ANISOTROPIC);
		emissiveTus->setTextureTransform(textureTransform);
		
		auto ambientTus = prephong->createTextureUnitState();
		ambientTus->setTexture(textureAmbient);
		ambientTus->setTextureFiltering(TextureFilterOptions::TFO_ANISOTROPIC);
		ambientTus->setTextureTransform(textureTransform);

		Pass *phong = t0->createPass();
		phong->setIlluminationStage(Ogre::IS_PER_LIGHT);
		phong->setIteratePerLight(true);
		phong->setSceneBlending(Ogre::SBT_ADD);
		phong->setVertexProgram("PhongTex_v");
		phong->setFragmentProgram("PhongTex_f");
		phong->setShininess(1.0);

		auto normalTus = phong->createTextureUnitState();
		normalTus->setTexture(textureNormal);
		normalTus->setTextureFiltering(TextureFilterOptions::TFO_ANISOTROPIC);
		normalTus->setTextureTransform(textureTransform);

		auto diffuseTus = phong->createTextureUnitState();
		diffuseTus->setTexture(textureAmbient);
		diffuseTus->setTextureFiltering(TextureFilterOptions::TFO_ANISOTROPIC);
		diffuseTus->setTextureTransform(textureTransform);

		auto specularTus = phong->createTextureUnitState();
		specularTus->setTexture(textureEmissive);
		specularTus->setTextureFiltering(TextureFilterOptions::TFO_ANISOTROPIC);
		specularTus->setTextureTransform(textureTransform);

		return mat;
	}

	MaterialPtr GenerateDangerMaterial()
	{
		auto texture = GenerateCubeTexture
		(
			"Kros_XrUi_Tex_Danger",
			array<ColourValue, 8>
			{
				ColourValue(0.0, 0.0, 0.0, 1.0),
				ColourValue(0.5, 0.0, 0.0, 1.0),
				ColourValue(0.5, 0.0, 0.0, 1.0),
				ColourValue(1.0, 0.0, 0.0, 1.0),
				ColourValue(0.5, 0.0, 0.0, 1.0),
				ColourValue(1.0, 0.0, 0.0, 1.0),
				ColourValue(1.0, 0.0, 0.0, 1.0),
				ColourValue(1.0, 0.5, 0.5, 1.0),
			}
		);

		MaterialManager &matMan = MaterialManager::getSingleton();
		MaterialPtr mat = matMan.create("Kros_XrUi_Mat_Danger", Theme::ResourceGroupName);

		Technique *t0 = mat->getTechnique(0);
		Pass *p0 = t0->getPass(0);

		p0->setIlluminationStage(Ogre::IS_AMBIENT);
		p0->setVertexProgram("Textured_v");
		p0->setFragmentProgram("Textured_f");

		auto texState = p0->createTextureUnitState("Kros_XrUi_Tex_Danger");
		texState->setTextureFiltering(TextureFilterOptions::TFO_BILINEAR);

		return mat;
	}

	MaterialPtr GenerateSolidColorMaterial(string name, ColourValue color)
	{
		// TODO: Solid Color Material using single Pass.
		
		GenerateCubeTexture
		(
			"Kros_XrUi_Tex_" + name,
			array<ColourValue, 8>
			{
				color, color, color, color,
				color, color, color, color
			}
		);

		MaterialManager &matMan = MaterialManager::getSingleton();
		MaterialPtr mat = matMan.create("Kros_XrUi_Mat_" + name, Theme::ResourceGroupName);

		Technique *t0 = mat->getTechnique(0);
		Pass *p0 = t0->getPass(0);

		p0->setIlluminationStage(Ogre::IS_AMBIENT);
		p0->setVertexProgram("Textured_v");
		p0->setFragmentProgram("Textured_f");

		auto texUnitState0 = p0->createTextureUnitState("Kros_XrUi_Tex_" + name);
		texUnitState0->setTextureFiltering(TextureFilterOptions::TFO_BILINEAR);

		return mat;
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

	Vector2 ToOgre(vec<double, 2> v)
	{
		return Vector2(X(v), Y(v));
	}

	Scenes::MeshHandle GenerateCubeMesh()
	{
		Scenes::Mesh mesh;

		mesh.Submeshes.emplace_back
		(
			Kros::Utils::poly_any<Scenes::Material>(),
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
			Kros::Utils::poly_any<Scenes::Material>(),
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
				Kros::Utils::poly_any<Scenes::Material>(),
				Scenes::Renderer::GetInstance()->MakeTopology(Scenes::Prefabs::InsideOutCube::Topology),
				Scenes::Renderer::GetInstance()->MakeVertexBuffer(Scenes::Prefabs::InsideOutCube::VertexesWithNormal),
				Scenes::Renderer::GetInstance()->MakeVertexBuffer(cubeTexturePoints)
			);
		}
		else
		{
			mesh.Submeshes.emplace_back
			(
				Kros::Utils::poly_any<Scenes::Material>(),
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
			Kros::Utils::poly_any<Scenes::Material>(),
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
			Kros::Utils::poly_any<Scenes::Material>(),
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
			Kros::Utils::poly_any<Scenes::Material>(),
			Scenes::Renderer::GetInstance()->MakeTopology(Scenes::Prefabs::OneSidedPlane::Topology),
			Scenes::Renderer::GetInstance()->MakeVertexBuffer(Scenes::Prefabs::OneSidedPlane::VertexesWithNormal),
			Scenes::Renderer::GetInstance()->MakeVertexBuffer(oneSidedPlaneTexturePoints)
		);

		return Scenes::Renderer::GetInstance()->MakeMesh(move(mesh));
	}
}

Theme *const Theme::gThemeFallback = new Theme();

Theme &Theme::GetFallbackTheme()
{
	return *gThemeFallback;
}

Theme::Theme()
{
	mMaterialRegular = GenerateRegularMaterial("Regular", Colora(cColorRegular, cRegluarAlpha));
	mMaterialHighlighted = GenerateRegularMaterial("Highlighted", Colora(cColorRegular, cRegluarAlpha), cHighlightEmissive);
	mMaterialTranslucent = GenerateRegularMaterial("Translucent", Colora(cColorRegular, cTranslucentAlpha));
}

Theme::Theme(SceneManager *sceneManager) :
	Theme()
{
	CreateResourceGroup();

	// TODO: Uncomment when it's time to switch from OGRE font system.
	/*
	
	const auto fontFaceCollection = FontFaceCollection("/usr/share/fonts/TTF/DejaVuSansMono.ttf");

	for (size_t i = 0; i < fontFaceCollection.GetFacesCount(); ++i)
		cout << to_string(fontFaceCollection.GetFace(i).GetFontDescription()) << endl;
	
	const auto fontFace = fontFaceCollection.TryGetFace({ "DejaVu Sans Mono", "Book" });

	if (fontFace)
		mFontRasterization = fontFace->Rasterize(GetTextHeight(), 38.0/cm); // 38/cm is roughly 98/in
	else
		throw exception();
	*/

	mFont = GenerateFont();
	mFontMaterial = GenerateFontMaterial(mFont);

	mMaterialTest = GenerateTestMaterial();
	mMaterialDanger = GenerateDangerMaterial();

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

// TODO: Uncomment when it's time to switch from OGRE font system.
/*
optional<FontRasterization> Theme::GetFontRasterization() const
{
	return mFontRasterization;
}
*/

FontPtr Theme::GetFont() const
{
	return mFont;
}

MaterialPtr Theme::GetFontMaterial() const
{
	return mFontMaterial;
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

poly_any<Scenes::Material> Theme::GetTestMaterial() const
{
	return poly_any<Scenes::Material>(make_unique<Scenes::detail::OgreMaterial>(mMaterialTest));
}

poly_any<Scenes::Material> Theme::GetSkyMaterial() const
{
	return poly_any<Scenes::Material>(make_unique<Scenes::detail::OgreMaterial>(mMaterialSky));
}

poly_any<Scenes::Material> Theme::GetFloorMaterial() const
{
	return poly_any<Scenes::Material>(make_unique<Scenes::detail::OgreMaterial>(mMaterialFloor));
}

poly_any<Scenes::Material> Theme::GetMaterial(detail::Material material) const
{
	switch (material)
	{
		case detail::Material::Regular:
			return mMaterialRegular;
		case detail::Material::Highlighted:
			return mMaterialHighlighted;
		case detail::Material::Translucent:
			return mMaterialTranslucent;
		default:
			return
				poly_any<Scenes::Material>
				(
					make_unique<Scenes::detail::OgreMaterial>(GetOgreMaterial(material))
				);
	}
}

Ogre::MaterialPtr Theme::GetOgreMaterial(detail::Material material) const
{
	switch (material)
	{
		case detail::Material::Danger:
			return mMaterialDanger;
		default:
			return GetMaterial(material)->GetOgreMaterial();
	}
}

const Ogre::MaterialPtr &Theme::GetTestOgreMaterial() const
{
	return mMaterialTest;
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

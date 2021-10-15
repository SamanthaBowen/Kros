#include "Theme.hpp"

#include <array>
#include <cmath>

#include <OgreFontManager.h>
#include <OgreHardwarePixelBuffer.h>
#include <OgreManualObject.h>
#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgreTexture.h>
#include <OgreTextureManager.h>
#include <OgrePass.h>

#include <Kros/XrUi/Scenes/Elements/ElementTraits.hpp>

#include "Kros/XrUi/Reference/Metric.hpp"
#include "Kros/XrUi/Scenes/Materials/Material.hpp"
#include "Kros/XrUi/Scenes/Materials/detail/OgreMaterial.hpp"
#include "Kros/XrUi/Scenes/Meshes/Mesh.hpp"
#include "Kros/XrUi/Scenes/Prefabs/Cube.hpp"
#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"

#include "Fonts/FontFaceCollection.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Ogre;
using namespace Kros::Utils;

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
	ColourValue cColorRegular = ColourValue(0.9, 0.9, 0.9);
	ColourValue cColorAccent = ColourValue(0.25, 0.25, 1.0);
	
	ColourValue cHighlightEmissive = ColourValue(0.25, 0.25, 0.25);
	
	ColourValue GetShade(ColourValue base, int shade, double alpha)
	{
		constexpr double shadeDelta = 0.125;
		
		return
			ColourValue
			(
				clamp(base.r + shadeDelta * (shade - 0.5), 0.0, 1.0),
				clamp(base.g + shadeDelta * (shade - 0.5), 0.0, 1.0),
				clamp(base.b + shadeDelta * (shade - 0.5), 0.0, 1.0),
				alpha
			);
	}
	
	ColourValue GetShade(ColourValue base, double alpha)
	{
		return ColourValue(base.r, base.g, base.b, alpha);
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

	MaterialPtr GenerateRegularMaterial(string_view name, ColourValue baseColor, ColourValue emissive = ColourValue(0.0, 0.0, 0.0, 0.0))
	{
		string materialName = "Kros_XrUi_Mat_";
		materialName += name;
		
		MaterialManager &matMan = MaterialManager::getSingleton();
		MaterialPtr mat = matMan.create(move(materialName), Theme::ResourceGroupName);

		Technique *t0 = mat->getTechnique(0);
		
		Pass *p0 = t0->getPass(0);
		p0->setIlluminationStage(Ogre::IS_AMBIENT);
		p0->setAmbient(baseColor);
		p0->setEmissive(emissive);
		p0->setVertexProgram("PrePhong_v");
		p0->setFragmentProgram("PrePhong_f");
		
		// TODO: Threshold
		if (baseColor.a + emissive.a < 0.9375)
		{
			p0->setSceneBlending(SBT_TRANSPARENT_ALPHA);
			p0->setDepthWriteEnabled(false);
		}
		
		Pass *p1 = t0->createPass();
		p1->setIlluminationStage(Ogre::IS_PER_LIGHT);
		p1->setIteratePerLight(true);
		p1->setSceneBlending(Ogre::SBT_ADD);
		p1->setDiffuse(baseColor/2);
		p1->setSpecular(ColourValue(1.0, 1.0, 1.0));
		p1->setShininess(64.0);
		p1->setVertexProgram("Phong_v");
		p1->setFragmentProgram("Phong_f");

		return mat;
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

	Vector2 ToOgre(vec<double, 2> v)
	{
		return Vector2(X(v), Y(v));
	}

	Scenes::MeshHandle GenerateCubeMesh(string name, bool hasFront, MaterialPtr mat)
	{
		if (hasFront)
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

		shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Kros_XrUi_Mo_" + name));

		mo->begin(mat->getName(), Ogre::RenderOperation::OT_TRIANGLE_LIST, Theme::ResourceGroupName);
		{
			constexpr float width = 1;
			constexpr float r = width / 2;

			// X- Face
			mo->position(-r, -r, -r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X0, false, false)));
			mo->position(-r, r, -r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X0, false, true)));
			mo->position(-r, r, r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X0, true, true)));
			mo->position(-r, -r, r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X0, true, false)));
			mo->quad(3, 2, 1, 0);

			// X+ Face
			mo->position(r, -r, r);
			mo->normal(1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X1, false, false)));
			mo->position(r, r, r);
			mo->normal(1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X1, false, true)));
			mo->position(r, r, -r);
			mo->normal(1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X1, true, true)));
			mo->position(r, -r, -r);
			mo->normal(1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X1, true, false)));
			mo->quad(7, 6, 5, 4);

			// Y- Face
			mo->position(-r, -r, -r);
			mo->normal(0, -1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y0, false, false)));
			mo->position(-r, -r, r);
			mo->normal(0, -1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y0, false, true)));
			mo->position(r, -r, r);
			mo->normal(0, -1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y0, true, true)));
			mo->position(r, -r, -r);
			mo->normal(0, -1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y0, true, false)));
			mo->quad(11, 10, 9, 8);

			// Y+ Face
			mo->position(-r, r, r);
			mo->normal(0, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y1, false, false)));
			mo->position(-r, r, -r);
			mo->normal(0, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y1, false, true)));
			mo->position(r, r, -r);
			mo->normal(0, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y1, true, true)));
			mo->position(r, r, r);
			mo->normal(0, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y1, true, false)));
			mo->quad(15, 14, 13, 12);

			// Z- Face
			mo->position(r, -r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z0, false, false)));
			mo->position(r, r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z0, false, true)));
			mo->position(-r, r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z0, true, true)));
			mo->position(-r, -r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z0, true, false)));
			mo->quad(19, 18, 17, 16);

			// Z+ Face
			if (hasFront)
			{
				mo->position(-r, -r, r);
				mo->normal(0, 0, 1);
				mo->textureCoord(ToOgre(GetUv(CubeFace::Z1, false, false)));
				mo->position(-r, r, r);
				mo->normal(0, 0, 1);
				mo->textureCoord(ToOgre(GetUv(CubeFace::Z1, false, true)));
				mo->position(r, r, r);
				mo->normal(0, 0, 1);
				mo->textureCoord(ToOgre(GetUv(CubeFace::Z1, true, true)));
				mo->position(r, -r, r);
				mo->normal(0, 0, 1);
				mo->textureCoord(ToOgre(GetUv(CubeFace::Z1, true, false)));
				mo->quad(23, 22, 21, 20);
			}
		}
		mo->end();

		return mo->convertToMesh("Kros_XrUi_" + name, Theme::ResourceGroupName);
	}

	MeshPtr GenerateIsoscelesTriangularPrismMesh(MaterialPtr mat)
	{
		shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Kros_XrUi_Mo_IsoscelesTriangularPrism"));

		mo->begin(mat->getName(), Ogre::RenderOperation::OT_TRIANGLE_LIST, Theme::ResourceGroupName);
		{
			constexpr float width = 1;
			constexpr float r = width / 2;

			// TODO: Do these off-axis normals need to be... err... normalized?

			// X- Face
			mo->position(-r, -r, -r);
			mo->normal(-2, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X0, false, false)));
			mo->position(0, r, -r);
			mo->normal(-2, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X0, false, true)));
			mo->position(0, r, r);
			mo->normal(-2, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X0, true, true)));
			mo->position(-r, -r, r);
			mo->normal(-2, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X0, true, false)));
			mo->quad(3, 2, 1, 0);

			// X+ Face
			mo->position(r, -r, r);
			mo->normal(2, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X1, false, false)));
			mo->position(0, r, r);
			mo->normal(2, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X1, false, true)));
			mo->position(0, r, -r);
			mo->normal(2, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X1, true, true)));
			mo->position(r, -r, -r);
			mo->normal(2, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X1, true, false)));
			mo->quad(7, 6, 5, 4);

			// Y- Face
			mo->position(-r, -r, -r);
			mo->normal(0, -1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y0, false, false)));
			mo->position(-r, -r, r);
			mo->normal(0, -1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y0, false, true)));
			mo->position(r, -r, r);
			mo->normal(0, -1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y0, true, true)));
			mo->position(r, -r, -r);
			mo->normal(0, -1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y0, true, false)));
			mo->quad(11, 10, 9, 8);

			// Y+ Face
			// None

			// Z- Face
			mo->position(r, -r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z0, false, false)));
			mo->position(0, r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z0, false, true)));
			mo->position(-r, -r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z0, true, false)));
			mo->triangle(14, 13, 12);

			// Z+ Face
			mo->position(-r, -r, r);
			mo->normal(0, 0, 1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z1, false, false)));
			mo->position(0, r, r);
			mo->normal(0, 0, 1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z1, true, true)));
			mo->position(r, -r, r);
			mo->normal(0, 0, 1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z1, true, false)));
			mo->triangle(17, 16, 15);
		}
		mo->end();

		return mo->convertToMesh("Kros_XrUi_IsoscelesTriangularPrism", Theme::ResourceGroupName);
	}

	MeshPtr GenerateInsideOutCubeMesh(string name, bool hasFront, MaterialPtr mat)
	{
		shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Kros_XrUi_Mo_" + name));

		mo->begin(mat->getName(), Ogre::RenderOperation::OT_TRIANGLE_LIST, Theme::ResourceGroupName);
		{
			const float width = 1;
			const float r = width / 2;

			// X- Face
			mo->position(-r, -r, -r);
			mo->normal(1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X0, false, false)));
			mo->position(-r, r, -r);
			mo->normal(1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X0, false, true)));
			mo->position(-r, r, r);
			mo->normal(1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X0, true, true)));
			mo->position(-r, -r, r);
			mo->normal(1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X0, true, false)));
			mo->quad(0, 1, 2, 3);

			// X+ Face
			mo->position(r, -r, r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X1, false, false)));
			mo->position(r, r, r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X1, false, true)));
			mo->position(r, r, -r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X1, true, true)));
			mo->position(r, -r, -r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X1, true, false)));
			mo->quad(4, 5, 6, 7);

			// Y- Face
			mo->position(-r, -r, -r);
			mo->normal(0, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y0, false, false)));
			mo->position(-r, -r, r);
			mo->normal(0, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y0, false, true)));
			mo->position(r, -r, r);
			mo->normal(0, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y0, true, true)));
			mo->position(r, -r, -r);
			mo->normal(0, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y0, true, false)));
			mo->quad(8, 9, 10, 11);

			// Y+ Face
			mo->position(-r, r, r);
			mo->normal(0, -1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y1, false, false)));
			mo->position(-r, r, -r);
			mo->normal(0, -1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y1, false, true)));
			mo->position(r, r, -r);
			mo->normal(0, -1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y1, true, true)));
			mo->position(r, r, r);
			mo->normal(0, -1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y1, true, false)));
			mo->quad(12, 13, 14, 15);

			// Z- Face
			mo->position(r, -r, -r);
			mo->normal(0, 0, 1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z0, false, false)));
			mo->position(r, r, -r);
			mo->normal(0, 0, 1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z0, false, true)));
			mo->position(-r, r, -r);
			mo->normal(0, 0, 1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z0, true, true)));
			mo->position(-r, -r, -r);
			mo->normal(0, 0, 1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z0, true, false)));
			mo->quad(16, 17, 18, 19);

			// Z+ Face
			if (hasFront)
			{
				mo->position(-r, -r, r);
				mo->normal(0, 0, -1);
				mo->textureCoord(ToOgre(GetUv(CubeFace::Z1, false, false)));
				mo->position(-r, r, r);
				mo->normal(0, 0, -1);
				mo->textureCoord(ToOgre(GetUv(CubeFace::Z1, false, true)));
				mo->position(r, r, r);
				mo->normal(0, 0, -1);
				mo->textureCoord(ToOgre(GetUv(CubeFace::Z1, true, true)));
				mo->position(r, -r, r);
				mo->normal(0, 0, -1);
				mo->textureCoord(ToOgre(GetUv(CubeFace::Z1, true, false)));
				mo->quad(20, 21, 22, 23);
			}
		}
		mo->end();

		return mo->convertToMesh("Kros_XrUi_" + name, Theme::ResourceGroupName);
	}

	MeshPtr GenerateWireCubeMesh(MaterialPtr mat)
	{
		shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Kros_XrUi_Mo_WireCube"));

		mo->begin(mat->getName(), Ogre::RenderOperation::OT_LINE_LIST, Theme::ResourceGroupName);
		{
			const float width = 1;
			const float r = width / 2;

			// X- Face
			mo->position(-r, -r, -r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X0, false, false)));
			mo->position(-r, r, -r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X0, false, true)));
			mo->position(-r, r, r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X0, true, true)));
			mo->position(-r, -r, r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X0, true, false)));
			mo->index(3);
			mo->index(2);
			mo->index(2);
			mo->index(1);
			mo->index(1);
			mo->index(0);
			mo->index(0);
			mo->index(3);

			// X+ Face
			mo->position(r, -r, r);
			mo->normal(1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X1, false, false)));
			mo->position(r, r, r);
			mo->normal(1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X1, false, true)));
			mo->position(r, r, -r);
			mo->normal(1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X1, true, true)));
			mo->position(r, -r, -r);
			mo->normal(1, 0, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::X1, true, false)));
			mo->index(7);
			mo->index(6);
			mo->index(6);
			mo->index(5);
			mo->index(5);
			mo->index(4);
			mo->index(4);
			mo->index(7);

			// Y- Face
			mo->position(-r, -r, -r);
			mo->normal(0, -1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y0, false, false)));
			mo->position(-r, -r, r);
			mo->normal(0, -1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y0, false, true)));
			mo->position(r, -r, r);
			mo->normal(0, -1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y0, true, true)));
			mo->position(r, -r, -r);
			mo->normal(0, -1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y0, true, false)));
			mo->index(11);
			mo->index(10);
			mo->index(10);
			mo->index(9);
			mo->index(9);
			mo->index(8);
			mo->index(8);
			mo->index(11);

			// Y+ Face
			mo->position(-r, r, r);
			mo->normal(0, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y1, false, false)));
			mo->position(-r, r, -r);
			mo->normal(0, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y1, false, true)));
			mo->position(r, r, -r);
			mo->normal(0, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y1, true, true)));
			mo->position(r, r, r);
			mo->normal(0, 1, 0);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Y1, true, false)));
			mo->index(15);
			mo->index(14);
			mo->index(14);
			mo->index(13);
			mo->index(13);
			mo->index(12);
			mo->index(12);
			mo->index(15);

			// Z- Face
			mo->position(r, -r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z0, false, false)));
			mo->position(r, r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z0, false, true)));
			mo->position(-r, r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z0, true, true)));
			mo->position(-r, -r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z0, true, false)));
			mo->index(19);
			mo->index(18);
			mo->index(18);
			mo->index(17);
			mo->index(17);
			mo->index(16);
			mo->index(16);
			mo->index(19);

			// Z+ Face
			mo->position(-r, -r, r);
			mo->normal(0, 0, 1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z1, false, false)));
			mo->position(-r, r, r);
			mo->normal(0, 0, 1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z1, false, true)));
			mo->position(r, r, r);
			mo->normal(0, 0, 1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z1, true, true)));
			mo->position(r, -r, r);
			mo->normal(0, 0, 1);
			mo->textureCoord(ToOgre(GetUv(CubeFace::Z1, true, false)));
			mo->index(23);
			mo->index(22);
			mo->index(22);
			mo->index(21);
			mo->index(21);
			mo->index(20);
			mo->index(20);
			mo->index(23);
		}
		mo->end();

		return mo->convertToMesh("Kros_XrUi_WireCube", Theme::ResourceGroupName);
	}

	MeshPtr GeneratePlaneMesh(MaterialPtr mat)
	{
		shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Kros_XrUi_Mo_Plane"));
		mo->setDynamic(false);

		mo->begin(mat->getName(), Ogre::RenderOperation::OT_TRIANGLE_LIST, Theme::ResourceGroupName);
		{
			const float width = 1;
			const float r = width / 2;

			// Front
			mo->position(-r, -r, 0);
			mo->normal(0, 0, 1);
			mo->textureCoord(0, 0);
			//mo->textureCoord(GetUv(CubeFace::Z0, false, false));
			mo->position(r, -r, 0);
			mo->normal(0, 0, 1);
			mo->textureCoord(1, 0);
			//mo->textureCoord(GetUv(CubeFace::Z0, true, false));
			mo->position(r, r, 0);
			mo->normal(0, 0, 1);
			mo->textureCoord(1, 1);
			//mo->textureCoord(GetUv(CubeFace::Z0, true, true));
			mo->normal(0, 0, 1);
			mo->position(-r, r, 0);
			mo->textureCoord(0, 1);
			//mo->textureCoord(GetUv(CubeFace::Z0, false, true));
			mo->quad(0, 1, 2, 3);
			
			// Back
			mo->position(-r, -r, 0);
			mo->normal(0, 0, -1);
			mo->textureCoord(0, 0);
			//mo->textureCoord(GetUv(CubeFace::Z0, false, false));
			mo->position(r, -r, 0);
			mo->normal(0, 0, -1);
			mo->textureCoord(1, 0);
			//mo->textureCoord(GetUv(CubeFace::Z0, true, false));
			mo->position(r, r, 0);
			mo->normal(0, 0, -1);
			mo->textureCoord(1, 1);
			//mo->textureCoord(GetUv(CubeFace::Z0, true, true));
			mo->normal(0, 0, -1);
			mo->position(-r, r, 0);
			mo->textureCoord(0, 1);
			//mo->textureCoord(GetUv(CubeFace::Z0, false, true));
			mo->quad(7, 6, 5, 4);
		}
		mo->end();

		return mo->convertToMesh("Kros_XrUi_Plane", Theme::ResourceGroupName);
	}

	MeshPtr GenerateOneSidedPlaneMesh(MaterialPtr mat)
	{
		shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Kros_XrUi_Mo_PlaneOneSided"));
		mo->setDynamic(false);

		mo->begin(mat->getName(), Ogre::RenderOperation::OT_TRIANGLE_LIST, Theme::ResourceGroupName);
		{
			const float width = 1;
			const float r = width / 2;

			// Right Upper Front = 0
			mo->position(r, r, 0);
			mo->normal(0, 0, 1);
			mo->textureCoord(1, 1);
			//mo->textureCoord(GetUv(CubeFace::Z0, true, true));

			// Right Lower Front = 1
			mo->position(r, -r, 0);
			mo->normal(0, 0, 1);
			mo->textureCoord(1, 0);
			//mo->textureCoord(GetUv(CubeFace::Z0, true, false));

			// Left Upper Front = 2
			mo->position(-r, r, 0);
			mo->normal(0, 0, 1);
			mo->textureCoord(0, 1);
			//mo->textureCoord(GetUv(CubeFace::Z0, false, true));

			// Left Lower Front = 3
			mo->position(-r, -r, 0);
			mo->normal(0, 0, 1);
			mo->textureCoord(0, 0);
			//mo->textureCoord(GetUv(CubeFace::Z0, false, false));

			// Front
			mo->triangle(2, 1, 0);
			mo->triangle(3, 1, 2);
		}
		mo->end();

		return mo->convertToMesh("Kros_XrUi_PlaneOneSided", Theme::ResourceGroupName);
	}

	MeshPtr GeneratePlaneCanvasMesh(MaterialPtr mat)
	{
		shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Kros_XrUi_Mo_PlaneCanvas"));
		mo->setDynamic(false);

		mo->begin(mat->getName(), Ogre::RenderOperation::OT_TRIANGLE_LIST, Theme::ResourceGroupName);
		{
			const float width = 1;
			const float r = width / 2;

			// Right Upper Front = 0
			mo->position(r, r, 0);
			mo->textureCoord(1.0, 1.0);

			// Right Lower Front = 1
			mo->position(r, -r, 0);
			mo->textureCoord(1.0, 0.0);

			// Left Upper Front = 2
			mo->position(-r, r, 0);
			mo->textureCoord(0.0, 1.0);

			// Left Lower Front = 3
			mo->position(-r, -r, 0);
			mo->textureCoord(0.0, 0.0);

			// Front
			mo->triangle(2, 1, 0);
			mo->triangle(3, 1, 2);

			// Back
			mo->triangle(0, 1, 2);
			mo->triangle(2, 1, 3);
		}
		mo->end();

		return mo->convertToMesh("Kros_XrUi_PlaneCanvas", Theme::ResourceGroupName);
	}
}

Theme *const Theme::gThemeFallback = new Theme();

Theme &Theme::GetFallbackTheme()
{
	return *gThemeFallback;
}

Theme::Theme()
{
}

Theme::Theme(SceneManager *sceneManager)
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

	mMaterialRegular = GenerateRegularMaterial("Regular", GetShade(cColorRegular, cRegluarAlpha));
	mMaterialHighlighted = GenerateRegularMaterial("Highlighted", GetShade(cColorRegular, cRegluarAlpha), cHighlightEmissive);
	mMaterialTranslucent = GenerateRegularMaterial("Translucent", GetShade(cColorRegular, cTranslucentAlpha));
	mMaterialTest = GenerateTestMaterial();
	mMaterialDanger = GenerateDangerMaterial();

	mMaterialSky = GenerateSkyMaterial();
	mMaterialFloor = GenerateFloorMaterial();

	mMeshCube = GenerateCubeMesh("Cube", true, mMaterialRegular);
	mMeshCubeFrontless = GenerateCubeMesh("Cube_Frontless", false, mMaterialRegular);
	mMeshIsoscelesTriangularPrism = GenerateIsoscelesTriangularPrismMesh(mMaterialRegular);
	mMeshPlane = GeneratePlaneMesh(mMaterialRegular);
	mMeshPlaneOneSided = GenerateOneSidedPlaneMesh(mMaterialRegular);
	mMeshInsideOutCube = GenerateInsideOutCubeMesh("Cube_InsideOut", true, mMaterialRegular);
	mMeshInsideOutCubeFrontless = GenerateInsideOutCubeMesh("Cube_InsideOut_Frontless", false, mMaterialRegular);
	mMeshPlaneCanvas = GeneratePlaneCanvasMesh(mMaterialTest);
	mMeshWireCube = GenerateWireCubeMesh(mMaterialTest);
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
		default:
			return
				poly_any<Scenes::Material>
				(
					make_unique<Scenes::detail::OgreMaterial>(GetOgreMaterial(material))
				);
	}
}

const Ogre::MaterialPtr &Theme::GetOgreMaterial(detail::Material material) const
{
	switch (material)
	{
		case detail::Material::Regular:
			return mMaterialRegular;
		case detail::Material::Highlighted:
			return mMaterialHighlighted;
		case detail::Material::Translucent:
			return mMaterialTranslucent;
		case detail::Material::Danger:
			return mMaterialDanger;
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

Scenes::MeshHandle Theme::GetFrontlessCubeMesh() const
{
	return mMeshCubeFrontless;
}

const MeshPtr &Theme::GetIsoscelesTriangularPrismMesh() const
{
	return mMeshIsoscelesTriangularPrism;
}

const MeshPtr &Theme::GetPlaneMesh() const
{
	return mMeshPlane;
}

const MeshPtr &Theme::GetOneSidedPlaneMesh() const
{
	return mMeshPlaneOneSided;
}

const MeshPtr &Theme::GetInsideOutCubeMesh() const
{
	return mMeshInsideOutCube;
}

const MeshPtr &Theme::GetFrontlessInsideOutCubeMesh() const
{
	return mMeshInsideOutCubeFrontless;
}

const MeshPtr &Theme::GetPlaneCanvasMesh() const
{
	return mMeshPlaneCanvas;
}

const MeshPtr &Theme::GetWireCubeMesh() const
{
	return mMeshWireCube;
}

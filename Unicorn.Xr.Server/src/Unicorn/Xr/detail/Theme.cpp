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

#include "Unicorn/Xr/Reference/Metric.hpp"
#include "Unicorn/Xr/Styling/Material.hpp"
#include "Unicorn/Xr/Styling/detail/OgreMaterial.hpp"

#include "Fonts/FontFaceCollection.hpp"

using namespace std;
using namespace Ogre;
using namespace Unicorn::Utils;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Fonts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Layout;
using namespace Unicorn::Xr::Reference;

//static const double cRegluarAlpha = 0.75;
static const double cRegluarAlpha = 1.0;
static const double cTranslucentAlpha = 0.25;
//static const double cPaperAlpha = 0.875;
static const double cPaperAlpha = 1.0;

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

static const ColourValue cPaperColorShade = ColourValue(1, 1, 1, cPaperAlpha);

const string Theme::ResourceGroupName = "Unicorn Xr";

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
		font->setSource("NotoSans-Regular.ttf");
		font->setTrueTypeSize(96);
		font->addCodePointRange(make_pair(0x0000, 0x28FF));
		//font->addCodePointRange(make_pair(0x1F5B0, 0x1F5B1));

		font->load();
		return font;
	}

	MaterialPtr GenerateFontMaterial(const FontPtr &font)
	{
		auto material = font->getMaterial()->clone("Unicorn_Xr_Mat_Font_" + font->getName());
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
		string materialName = "Unicorn_Xr_Mat_";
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

	MaterialPtr GeneratePaperMaterial()
	{
		MaterialManager &matMan = MaterialManager::getSingleton();
		MaterialPtr mat = matMan.create("Unicorn_Xr_Mat_Paper", Theme::ResourceGroupName);

		Technique *t0 = mat->getTechnique(0);
		Pass *p0 = t0->getPass(0);

		p0->setIlluminationStage(Ogre::IS_AMBIENT);
		p0->setEmissive(cPaperColorShade);
		p0->setVertexProgram("PrePhong_v");
		p0->setFragmentProgram("PrePhong_f");

		//p0->setSceneBlending(SBT_TRANSPARENT_ALPHA);
		//p0->setDepthWriteEnabled(false);

		return mat;
	}

	MaterialPtr GenerateTestMaterial()
	{
		GenerateCubeTexture
		(
			"Unicorn_Xr_Tex_Test",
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
		MaterialPtr mat = matMan.create("Unicorn_Xr_Mat_Test", Theme::ResourceGroupName);

		Technique *t0 = mat->getTechnique(0);
		Pass *p0 = t0->getPass(0);

		p0->setIlluminationStage(Ogre::IS_AMBIENT);
		p0->setVertexProgram("Ads_v");
		p0->setFragmentProgram("Ads_f");

		auto texUnitState0 = p0->createTextureUnitState("Unicorn_Xr_Tex_Test");
		texUnitState0->setTextureFiltering(TextureFilterOptions::TFO_BILINEAR);

		return mat;
	}

	MaterialPtr GenerateDangerMaterial()
	{
		auto texture = GenerateCubeTexture
		(
			"Unicorn_Xr_Tex_Danger",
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
		MaterialPtr mat = matMan.create("Unicorn_Xr_Mat_Danger", Theme::ResourceGroupName);

		Technique *t0 = mat->getTechnique(0);
		Pass *p0 = t0->getPass(0);

		p0->setIlluminationStage(Ogre::IS_AMBIENT);
		p0->setVertexProgram("Ads_v");
		p0->setFragmentProgram("Ads_f");

		auto texState = p0->createTextureUnitState("Unicorn_Xr_Tex_Danger");
		texState->setTextureFiltering(TextureFilterOptions::TFO_BILINEAR);

		return mat;
	}

	MaterialPtr GenerateSolidColorMaterial(string name, ColourValue color)
	{
		// TODO: Solid Color Material using single Pass.
		
		GenerateCubeTexture
		(
			"Unicorn_Xr_Tex_" + name,
			array<ColourValue, 8>
			{
				color, color, color, color,
				color, color, color, color
			}
		);

		MaterialManager &matMan = MaterialManager::getSingleton();
		MaterialPtr mat = matMan.create("Unicorn_Xr_Mat_" + name, Theme::ResourceGroupName);

		Technique *t0 = mat->getTechnique(0);
		Pass *p0 = t0->getPass(0);

		p0->setIlluminationStage(Ogre::IS_AMBIENT);
		p0->setVertexProgram("Ads_v");
		p0->setFragmentProgram("Ads_f");

		auto texUnitState0 = p0->createTextureUnitState("Unicorn_Xr_Tex_" + name);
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

	Vector2 GetUv(CubeFace face, bool x, bool y)
	{
		Ogre::Real third = 1.0/3.0;
		Ogre::Real pixHalfWidth = third/4;
		Ogre::Real pixHalfHeight = 1.0/8.0;

		Ogre::Real left = pixHalfWidth;
		Ogre::Real right = third - pixHalfWidth;

		Ogre::Real top = pixHalfHeight;
		Ogre::Real bottom = 0.5 - pixHalfHeight;

		switch (face)
		{
			case CubeFace::X0:
				return Vector2(x ? right : left, y ? top : bottom);
			case CubeFace::Y0:
				return Vector2(third + (x ? right : left), y ? top : bottom);
			case CubeFace::Z0:
				return Vector2(2 * third + (x ? right : left), y ? top : bottom);
			case CubeFace::X1:
				return Vector2(x ? right : left, 0.5 + (y ? top : bottom));
			case CubeFace::Y1:
				return Vector2(third + (x ? right : left), 0.5 + (y ? top : bottom));
			case CubeFace::Z1:
				return Vector2(2 * third + (x ? right : left), 0.5 + (y ? top : bottom));
			default:
				return Vector2(6, 4);
		}
	}

	MeshPtr GenerateCubeMesh(string name, bool hasFront, MaterialPtr mat)
	{
		shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Unicorn_Xr_Mo_" + name));

		mo->begin(mat->getName(), Ogre::RenderOperation::OT_TRIANGLE_LIST, Theme::ResourceGroupName);
		{
			constexpr float width = 1;
			constexpr float r = width / 2;

			// X- Face
			mo->position(-r, -r, -r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X0, false, false));
			mo->position(-r, r, -r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X0, false, true));
			mo->position(-r, r, r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X0, true, true));
			mo->position(-r, -r, r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X0, true, false));
			mo->quad(3, 2, 1, 0);

			// X+ Face
			mo->position(r, -r, r);
			mo->normal(1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X1, false, false));
			mo->position(r, r, r);
			mo->normal(1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X1, false, true));
			mo->position(r, r, -r);
			mo->normal(1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X1, true, true));
			mo->position(r, -r, -r);
			mo->normal(1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X1, true, false));
			mo->quad(7, 6, 5, 4);

			// Y- Face
			mo->position(-r, -r, -r);
			mo->normal(0, -1, 0);
			mo->textureCoord(GetUv(CubeFace::Y0, false, false));
			mo->position(-r, -r, r);
			mo->normal(0, -1, 0);
			mo->textureCoord(GetUv(CubeFace::Y0, false, true));
			mo->position(r, -r, r);
			mo->normal(0, -1, 0);
			mo->textureCoord(GetUv(CubeFace::Y0, true, true));
			mo->position(r, -r, -r);
			mo->normal(0, -1, 0);
			mo->textureCoord(GetUv(CubeFace::Y0, true, false));
			mo->quad(11, 10, 9, 8);

			// Y+ Face
			mo->position(-r, r, r);
			mo->normal(0, 1, 0);
			mo->textureCoord(GetUv(CubeFace::Y1, false, false));
			mo->position(-r, r, -r);
			mo->normal(0, 1, 0);
			mo->textureCoord(GetUv(CubeFace::Y1, false, true));
			mo->position(r, r, -r);
			mo->normal(0, 1, 0);
			mo->textureCoord(GetUv(CubeFace::Y1, true, true));
			mo->position(r, r, r);
			mo->normal(0, 1, 0);
			mo->textureCoord(GetUv(CubeFace::Y1, true, false));
			mo->quad(15, 14, 13, 12);

			// Z- Face
			mo->position(r, -r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(GetUv(CubeFace::Z0, false, false));
			mo->position(r, r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(GetUv(CubeFace::Z0, false, true));
			mo->position(-r, r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(GetUv(CubeFace::Z0, true, true));
			mo->position(-r, -r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(GetUv(CubeFace::Z0, true, false));
			mo->quad(19, 18, 17, 16);

			// Z+ Face
			if (hasFront)
			{
				mo->position(-r, -r, r);
				mo->normal(0, 0, 1);
				mo->textureCoord(GetUv(CubeFace::Z1, false, false));
				mo->position(-r, r, r);
				mo->normal(0, 0, 1);
				mo->textureCoord(GetUv(CubeFace::Z1, false, true));
				mo->position(r, r, r);
				mo->normal(0, 0, 1);
				mo->textureCoord(GetUv(CubeFace::Z1, true, true));
				mo->position(r, -r, r);
				mo->normal(0, 0, 1);
				mo->textureCoord(GetUv(CubeFace::Z1, true, false));
				mo->quad(23, 22, 21, 20);
			}
		}
		mo->end();

		return mo->convertToMesh("Unicorn_Xr_" + name, Theme::ResourceGroupName);
	}

	MeshPtr GenerateIsoscelesTriangularPrismMesh(MaterialPtr mat)
	{
		shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Unicorn_Xr_Mo_IsoscelesTriangularPrism"));

		mo->begin(mat->getName(), Ogre::RenderOperation::OT_TRIANGLE_LIST, Theme::ResourceGroupName);
		{
			constexpr float width = 1;
			constexpr float r = width / 2;

			// TODO: Do these off-axis normals need to be... err... normalized?

			// X- Face
			mo->position(-r, -r, -r);
			mo->normal(-2, 1, 0);
			mo->textureCoord(GetUv(CubeFace::X0, false, false));
			mo->position(0, r, -r);
			mo->normal(-2, 1, 0);
			mo->textureCoord(GetUv(CubeFace::X0, false, true));
			mo->position(0, r, r);
			mo->normal(-2, 1, 0);
			mo->textureCoord(GetUv(CubeFace::X0, true, true));
			mo->position(-r, -r, r);
			mo->normal(-2, 1, 0);
			mo->textureCoord(GetUv(CubeFace::X0, true, false));
			mo->quad(3, 2, 1, 0);

			// X+ Face
			mo->position(r, -r, r);
			mo->normal(2, 1, 0);
			mo->textureCoord(GetUv(CubeFace::X1, false, false));
			mo->position(0, r, r);
			mo->normal(2, 1, 0);
			mo->textureCoord(GetUv(CubeFace::X1, false, true));
			mo->position(0, r, -r);
			mo->normal(2, 1, 0);
			mo->textureCoord(GetUv(CubeFace::X1, true, true));
			mo->position(r, -r, -r);
			mo->normal(2, 1, 0);
			mo->textureCoord(GetUv(CubeFace::X1, true, false));
			mo->quad(7, 6, 5, 4);

			// Y- Face
			mo->position(-r, -r, -r);
			mo->normal(0, -1, 0);
			mo->textureCoord(GetUv(CubeFace::Y0, false, false));
			mo->position(-r, -r, r);
			mo->normal(0, -1, 0);
			mo->textureCoord(GetUv(CubeFace::Y0, false, true));
			mo->position(r, -r, r);
			mo->normal(0, -1, 0);
			mo->textureCoord(GetUv(CubeFace::Y0, true, true));
			mo->position(r, -r, -r);
			mo->normal(0, -1, 0);
			mo->textureCoord(GetUv(CubeFace::Y0, true, false));
			mo->quad(11, 10, 9, 8);

			// Y+ Face
			// None

			// Z- Face
			mo->position(r, -r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(GetUv(CubeFace::Z0, false, false));
			mo->position(0, r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(GetUv(CubeFace::Z0, false, true));
			mo->position(-r, -r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(GetUv(CubeFace::Z0, true, false));
			mo->triangle(14, 13, 12);

			// Z+ Face
			mo->position(-r, -r, r);
			mo->normal(0, 0, 1);
			mo->textureCoord(GetUv(CubeFace::Z1, false, false));
			mo->position(0, r, r);
			mo->normal(0, 0, 1);
			mo->textureCoord(GetUv(CubeFace::Z1, true, true));
			mo->position(r, -r, r);
			mo->normal(0, 0, 1);
			mo->textureCoord(GetUv(CubeFace::Z1, true, false));
			mo->triangle(17, 16, 15);
		}
		mo->end();

		return mo->convertToMesh("Unicorn_Xr_IsoscelesTriangularPrism", Theme::ResourceGroupName);
	}

	MeshPtr GenerateInsideOutCubeMesh(string name, bool hasFront, MaterialPtr mat)
	{
		shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Unicorn_Xr_Mo_" + name));

		mo->begin(mat->getName(), Ogre::RenderOperation::OT_TRIANGLE_LIST, Theme::ResourceGroupName);
		{
			const float width = 1;
			const float r = width / 2;

			// X- Face
			mo->position(-r, -r, -r);
			mo->normal(1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X0, false, false));
			mo->position(-r, r, -r);
			mo->normal(1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X0, false, true));
			mo->position(-r, r, r);
			mo->normal(1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X0, true, true));
			mo->position(-r, -r, r);
			mo->normal(1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X0, true, false));
			mo->quad(0, 1, 2, 3);

			// X+ Face
			mo->position(r, -r, r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X1, false, false));
			mo->position(r, r, r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X1, false, true));
			mo->position(r, r, -r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X1, true, true));
			mo->position(r, -r, -r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X1, true, false));
			mo->quad(4, 5, 6, 7);

			// Y- Face
			mo->position(-r, -r, -r);
			mo->normal(0, 1, 0);
			mo->textureCoord(GetUv(CubeFace::Y0, false, false));
			mo->position(-r, -r, r);
			mo->normal(0, 1, 0);
			mo->textureCoord(GetUv(CubeFace::Y0, false, true));
			mo->position(r, -r, r);
			mo->normal(0, 1, 0);
			mo->textureCoord(GetUv(CubeFace::Y0, true, true));
			mo->position(r, -r, -r);
			mo->normal(0, 1, 0);
			mo->textureCoord(GetUv(CubeFace::Y0, true, false));
			mo->quad(8, 9, 10, 11);

			// Y+ Face
			mo->position(-r, r, r);
			mo->normal(0, -1, 0);
			mo->textureCoord(GetUv(CubeFace::Y1, false, false));
			mo->position(-r, r, -r);
			mo->normal(0, -1, 0);
			mo->textureCoord(GetUv(CubeFace::Y1, false, true));
			mo->position(r, r, -r);
			mo->normal(0, -1, 0);
			mo->textureCoord(GetUv(CubeFace::Y1, true, true));
			mo->position(r, r, r);
			mo->normal(0, -1, 0);
			mo->textureCoord(GetUv(CubeFace::Y1, true, false));
			mo->quad(12, 13, 14, 15);

			// Z- Face
			mo->position(r, -r, -r);
			mo->normal(0, 0, 1);
			mo->textureCoord(GetUv(CubeFace::Z0, false, false));
			mo->position(r, r, -r);
			mo->normal(0, 0, 1);
			mo->textureCoord(GetUv(CubeFace::Z0, false, true));
			mo->position(-r, r, -r);
			mo->normal(0, 0, 1);
			mo->textureCoord(GetUv(CubeFace::Z0, true, true));
			mo->position(-r, -r, -r);
			mo->normal(0, 0, 1);
			mo->textureCoord(GetUv(CubeFace::Z0, true, false));
			mo->quad(16, 17, 18, 19);

			// Z+ Face
			if (hasFront)
			{
				mo->position(-r, -r, r);
				mo->normal(0, 0, -1);
				mo->textureCoord(GetUv(CubeFace::Z1, false, false));
				mo->position(-r, r, r);
				mo->normal(0, 0, -1);
				mo->textureCoord(GetUv(CubeFace::Z1, false, true));
				mo->position(r, r, r);
				mo->normal(0, 0, -1);
				mo->textureCoord(GetUv(CubeFace::Z1, true, true));
				mo->position(r, -r, r);
				mo->normal(0, 0, -1);
				mo->textureCoord(GetUv(CubeFace::Z1, true, false));
				mo->quad(20, 21, 22, 23);
			}
		}
		mo->end();

		return mo->convertToMesh("Unicorn_Xr_" + name, Theme::ResourceGroupName);
	}

	MeshPtr GenerateWireCubeMesh(MaterialPtr mat)
	{
		shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Unicorn_Xr_Mo_WireCube"));

		mo->begin(mat->getName(), Ogre::RenderOperation::OT_LINE_LIST, Theme::ResourceGroupName);
		{
			const float width = 1;
			const float r = width / 2;

			// X- Face
			mo->position(-r, -r, -r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X0, false, false));
			mo->position(-r, r, -r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X0, false, true));
			mo->position(-r, r, r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X0, true, true));
			mo->position(-r, -r, r);
			mo->normal(-1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X0, true, false));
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
			mo->textureCoord(GetUv(CubeFace::X1, false, false));
			mo->position(r, r, r);
			mo->normal(1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X1, false, true));
			mo->position(r, r, -r);
			mo->normal(1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X1, true, true));
			mo->position(r, -r, -r);
			mo->normal(1, 0, 0);
			mo->textureCoord(GetUv(CubeFace::X1, true, false));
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
			mo->textureCoord(GetUv(CubeFace::Y0, false, false));
			mo->position(-r, -r, r);
			mo->normal(0, -1, 0);
			mo->textureCoord(GetUv(CubeFace::Y0, false, true));
			mo->position(r, -r, r);
			mo->normal(0, -1, 0);
			mo->textureCoord(GetUv(CubeFace::Y0, true, true));
			mo->position(r, -r, -r);
			mo->normal(0, -1, 0);
			mo->textureCoord(GetUv(CubeFace::Y0, true, false));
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
			mo->textureCoord(GetUv(CubeFace::Y1, false, false));
			mo->position(-r, r, -r);
			mo->normal(0, 1, 0);
			mo->textureCoord(GetUv(CubeFace::Y1, false, true));
			mo->position(r, r, -r);
			mo->normal(0, 1, 0);
			mo->textureCoord(GetUv(CubeFace::Y1, true, true));
			mo->position(r, r, r);
			mo->normal(0, 1, 0);
			mo->textureCoord(GetUv(CubeFace::Y1, true, false));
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
			mo->textureCoord(GetUv(CubeFace::Z0, false, false));
			mo->position(r, r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(GetUv(CubeFace::Z0, false, true));
			mo->position(-r, r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(GetUv(CubeFace::Z0, true, true));
			mo->position(-r, -r, -r);
			mo->normal(0, 0, -1);
			mo->textureCoord(GetUv(CubeFace::Z0, true, false));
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
			mo->textureCoord(GetUv(CubeFace::Z1, false, false));
			mo->position(-r, r, r);
			mo->normal(0, 0, 1);
			mo->textureCoord(GetUv(CubeFace::Z1, false, true));
			mo->position(r, r, r);
			mo->normal(0, 0, 1);
			mo->textureCoord(GetUv(CubeFace::Z1, true, true));
			mo->position(r, -r, r);
			mo->normal(0, 0, 1);
			mo->textureCoord(GetUv(CubeFace::Z1, true, false));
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

		return mo->convertToMesh("Unicorn_Xr_WireCube", Theme::ResourceGroupName);
	}

	MeshPtr GeneratePlaneMesh(MaterialPtr mat)
	{
		shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Unicorn_Xr_Mo_Plane"));
		mo->setDynamic(false);

		mo->begin(mat->getName(), Ogre::RenderOperation::OT_TRIANGLE_LIST, Theme::ResourceGroupName);
		{
			const float width = 1;
			const float r = width / 2;

			// Front
			mo->position(-r, -r, 0);
			mo->normal(0, 0, 1);
			mo->textureCoord(GetUv(CubeFace::Z0, false, false));
			mo->position(r, -r, 0);
			mo->normal(0, 0, 1);
			mo->textureCoord(GetUv(CubeFace::Z0, true, false));
			mo->position(r, r, 0);
			mo->normal(0, 0, 1);
			mo->textureCoord(GetUv(CubeFace::Z0, true, true));
			mo->normal(0, 0, 1);
			mo->position(-r, r, 0);
			mo->textureCoord(GetUv(CubeFace::Z0, false, true));
			mo->quad(0, 1, 2, 3);
			
			// Back
			mo->position(-r, -r, 0);
			mo->normal(0, 0, -1);
			mo->textureCoord(GetUv(CubeFace::Z0, false, false));
			mo->position(r, -r, 0);
			mo->normal(0, 0, -1);
			mo->textureCoord(GetUv(CubeFace::Z0, true, false));
			mo->position(r, r, 0);
			mo->normal(0, 0, -1);
			mo->textureCoord(GetUv(CubeFace::Z0, true, true));
			mo->normal(0, 0, -1);
			mo->position(-r, r, 0);
			mo->textureCoord(GetUv(CubeFace::Z0, false, true));
			mo->quad(7, 6, 5, 4);
		}
		mo->end();

		return mo->convertToMesh("Unicorn_Xr_Plane", Theme::ResourceGroupName);
	}

	MeshPtr GenerateOneSidedPlaneMesh(MaterialPtr mat)
	{
		shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Unicorn_Xr_Mo_PlaneOneSided"));
		mo->setDynamic(false);

		mo->begin(mat->getName(), Ogre::RenderOperation::OT_TRIANGLE_LIST, Theme::ResourceGroupName);
		{
			const float width = 1;
			const float r = width / 2;

			// Right Upper Front = 0
			mo->position(r, r, 0);
			mo->normal(0, 0, 1);
			mo->textureCoord(GetUv(CubeFace::Z0, true, true));

			// Right Lower Front = 1
			mo->position(r, -r, 0);
			mo->normal(0, 0, 1);
			mo->textureCoord(GetUv(CubeFace::Z0, true, false));

			// Left Upper Front = 2
			mo->position(-r, r, 0);
			mo->normal(0, 0, 1);
			mo->textureCoord(GetUv(CubeFace::Z0, false, true));

			// Left Lower Front = 3
			mo->position(-r, -r, 0);
			mo->normal(0, 0, 1);
			mo->textureCoord(GetUv(CubeFace::Z0, false, false));

			// Front
			mo->triangle(2, 1, 0);
			mo->triangle(3, 1, 2);
		}
		mo->end();

		return mo->convertToMesh("Unicorn_Xr_PlaneOneSided", Theme::ResourceGroupName);
	}

	MeshPtr GeneratePlaneCanvasMesh(MaterialPtr mat)
	{
		shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Unicorn_Xr_Mo_PlaneCanvas"));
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

		return mo->convertToMesh("Unicorn_Xr_PlaneCanvas", Theme::ResourceGroupName);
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

	const auto fontFaceCollection = FontFaceCollection("/usr/share/fonts/TTF/DejaVuSansMono.ttf");

	for (size_t i = 0; i < fontFaceCollection.GetFacesCount(); ++i)
	{
		cout << to_string(fontFaceCollection.GetFace(i).GetFontDescription()) << endl;
	}

	// TODO: Uncomment when it's time to switch from OGRE font system.
	/*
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
	mMaterialAccent = GenerateRegularMaterial("Accent", GetShade(cColorAccent, cRegluarAlpha)/2, GetShade(cColorAccent, cRegluarAlpha)/2);
	mMaterialAccentHighlighted = GenerateRegularMaterial("Accent_Highlighted", GetShade(cColorAccent, cRegluarAlpha)/2, GetShade(cColorAccent, cRegluarAlpha)/2 + cHighlightEmissive);
	mMaterialAccentTranslucent = GenerateRegularMaterial("Accent_Translucent", GetShade(cColorAccent, cTranslucentAlpha)/2, GetShade(cColorAccent, cTranslucentAlpha)/2);
	mMaterialPaper = GeneratePaperMaterial();
	mMaterialTest = GenerateTestMaterial();
	mMaterialDanger = GenerateDangerMaterial();
	mMaterialGreen = GenerateSolidColorMaterial("Green", ColourValue(0.0, 1.0, 0.0, 1.0));
	mMaterialBlue = GenerateSolidColorMaterial("Blue", ColourValue(0.0, 0.0, 1.0, 1.0));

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

BoxThicknessSpec Theme::GetPadding() const
{
	return BoxThicknessSpec(0*cm);
}

BoxThicknessSpec Theme::GetMargin() const
{
	// TODO: Only have non-Z margin?
	//return BoxThicknessSpec(0.0625*cm);
	
	BoxThicknessSpec margin(AxisMode::Physical);
	margin.PrimaryPrevious =	0.0625*cm;
	margin.PrimaryNext =		0.0625*cm;
	margin.SecondaryPrevious =	0.0625*cm;
	margin.SecondaryNext =		0.0625*cm;
	return margin;
}

BoxThicknessSpec Theme::GetFreeformContainerFramePadding() const
{
	BoxThicknessSpec padding(AxisMode::Logical);
	
	padding.PrimaryPrevious =	2*cm;
	padding.PrimaryNext =		2*cm;
	padding.SecondaryPrevious =	2*cm;
	padding.SecondaryNext =		2*cm;
	padding.Back =				0.0625*cm;
	return padding;
}

BoxThicknessSpec Theme::GetHorizontalLinearContainerFramePadding() const
{
	// TODO: Semi-logical with known Horizontal and Vertical axises?
	BoxThicknessSpec padding(AxisMode::Physical);
	
	padding.SecondaryNext =		2*cm;
	padding.Back =				0.0625*cm;
	return padding;
}

BoxThicknessSpec Theme::GetVerticalLinearContainerFramePadding() const
{
	// TODO: Semi-logical with known Horizontal and Vertical axises?
	BoxThicknessSpec padding(AxisMode::Physical);
	
	padding.PrimaryPrevious =	2*cm;
	padding.Back =				0.0625*cm;
	return padding;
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

Length Theme::GetFrameFaceOuterThickness() const
{
	//return 0.125*cm;
	return 1.0*cm;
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

Length Theme::GetButtonBlockDepth() const
{
	return 0.5 * GetButtonSlotDepth();
}

Length Theme::GetButtonSlotDepth() const
{
	return 2.5*cm;
}

Length Theme::GetButtonSlotInnerPadding() const
{
	return 0.125*cm;
}

Length Theme::GetButtonMaxTravel() const
{
	return 0.75 * GetButtonSlotDepth();
}

Length Theme::GetButtonToggledMaxTravel() const
{
	return 0.375 * GetButtonSlotDepth();
}

Length Theme::GetTextHeight() const
{
	return 1.75*cm;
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

poly_any<Styling::Material> Theme::GetMaterial(detail::Material material) const
{
	switch (material)
	{
		default:
			return
				poly_any<Styling::Material>
				(
					make_unique<Styling::detail::OgreMaterial>(GetOgreMaterial(material))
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
		case detail::Material::Accent:
			return mMaterialAccent;
		case detail::Material::AccentHighlighted:
			return mMaterialAccentHighlighted;
		case detail::Material::AccentTranslucent:
			return mMaterialAccentTranslucent;
		case detail::Material::Danger:
			return mMaterialDanger;
		case detail::Material::Paper:
			return mMaterialPaper;
		case detail::Material::Green:
			return mMaterialGreen;
		case detail::Material::Blue:
			return mMaterialBlue;
		case detail::Material::Test:
			return mMaterialTest;
	}
}

const Ogre::MaterialPtr &Theme::GetTestOgreMaterial() const
{
	return mMaterialTest;
}

const MeshPtr &Theme::GetCubeMesh() const
{
	return mMeshCube;
}

const MeshPtr &Theme::GetFrontlessCubeMesh() const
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

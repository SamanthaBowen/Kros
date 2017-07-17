#include "Theme.hpp"

#include <cmath>

#include <OgreFontManager.h>
#include <OgreManualObject.h>
#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>

using namespace std;
using namespace Ogre;

using namespace Unicorn::Xr::detail;

static const double cRegluarAlpha = 0.75;
static const ColourValue cColorShade2 = ColourValue(0.75, 0.75, 1, cRegluarAlpha);
static const ColourValue cColorShade1 = ColourValue(0.50, 0.50, 1, cRegluarAlpha);
static const ColourValue cColorShade0 = ColourValue(0.00, 0.00, 1, cRegluarAlpha);

static const double cBackgroundAlpha = 0.25;
static const ColourValue cBackgroundColorShade1 = ColourValue(0.50, 0.50, 1, cBackgroundAlpha);
static const ColourValue cBackgroundColorShade0 = ColourValue(0.00, 0.00, 1, cBackgroundAlpha);

static const string cResourceGroupName = "Unicorn Xr";

void CreateResourceGroup()
{
	ResourceGroupManager &rgMan = ResourceGroupManager::getSingleton();
	rgMan.createResourceGroup(cResourceGroupName);
	rgMan.initialiseResourceGroup(cResourceGroupName);
	rgMan.loadResourceGroup(cResourceGroupName);
}

FontPtr GenerateFont()
{
	auto font = Ogre::FontManager::getSingleton().create("Unifont", cResourceGroupName);

	font->setType(Ogre::FontType::FT_TRUETYPE);
	font->setSource("Unifont.ttf");
	font->setTrueTypeSize(96);
	font->addCodePointRange(make_pair(0x0000, 0x28FF));
	//font->addCodePointRange(make_pair(0x1F5B0, 0x1F5B1));

	return font;
}

MaterialPtr GenerateRegularMaterial()
{
	MaterialManager &matMan = MaterialManager::getSingleton();
	MaterialPtr mat = matMan.create("Unicorn_Xr_Mat_Regular", cResourceGroupName);

	Technique *t0 = mat->getTechnique(0);
	Pass *p0 = t0->getPass(0);

	p0->setLightingEnabled(true);
	p0->setVertexColourTracking(TVC_EMISSIVE | TVC_AMBIENT | TVC_DIFFUSE | TVC_SPECULAR);
	p0->setDiffuse(cColorShade2);

	p0->setSceneBlending(SBT_TRANSPARENT_ALPHA);
	p0->setDepthWriteEnabled(false);

	return mat;
}

MaterialPtr GenerateHighlightedMaterial()
{
	MaterialManager &matMan = MaterialManager::getSingleton();
	MaterialPtr mat = matMan.create("Unicorn_Xr_Mat_Highlighted", cResourceGroupName);

	Technique *t0 = mat->getTechnique(0);
	Pass *p0 = t0->getPass(0);

	p0->setLightingEnabled(true);
	p0->setVertexColourTracking(TVC_EMISSIVE | TVC_AMBIENT | TVC_DIFFUSE | TVC_SPECULAR);
	p0->setEmissive(0.5, 0.5, 0.5);
	p0->setDiffuse(cColorShade2);

	p0->setSceneBlending(SBT_TRANSPARENT_ALPHA);
	p0->setDepthWriteEnabled(false);

	return mat;
}

MaterialPtr GenerateBackgroundMaterial()
{
	MaterialManager &matMan = MaterialManager::getSingleton();
	MaterialPtr mat = matMan.create("Unicorn_Xr_Mat_Background", cResourceGroupName);

	Technique *t0 = mat->getTechnique(0);
	Pass *p0 = t0->getPass(0);

	p0->setLightingEnabled(false);

	p0->setSceneBlending(SBT_TRANSPARENT_ALPHA);
	p0->setDepthWriteEnabled(false);

	return mat;
}

MaterialPtr GenerateTestMaterial()
{
	MaterialManager &matMan = MaterialManager::getSingleton();
	MaterialPtr mat = matMan.create("Unicorn_Xr_Mat_Test", cResourceGroupName);

	Technique *t0 = mat->getTechnique(0);
	Pass *p0 = t0->getPass(0);

	p0->setLightingEnabled(false);

	//p0->setVertexColourTracking(TVC_EMISSIVE | TVC_AMBIENT | TVC_DIFFUSE | TVC_SPECULAR);
	p0->setVertexColourTracking(TVC_DIFFUSE);
	p0->setSelfIllumination(ColourValue(0, 0, 0, 1));
	p0->setAmbient(ColourValue(0, 0, 0, 1));
	p0->setDiffuse(ColourValue(0, 0, 0, 1));
	p0->setSpecular(ColourValue(1, 1, 1, 1));

	return mat;
}

MeshPtr GenerateCubeMesh(MaterialPtr mat)
{
	shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Unicorn_Xr_Mo_Cube"));
	mo->setDynamic(false);

	mo->begin(mat->getName(), Ogre::RenderOperation::OT_TRIANGLE_LIST, cResourceGroupName);
	{
		const float width = 1;
		const float r = width / 2;

		const auto &&sqrt2 = sqrt(2.0);

		auto &&shade0h = (2 - sqrt2)/2 * cColorShade1 + sqrt2/2 * cColorShade0;
		auto &&shade1h = sqrt2/2 * cColorShade1 + (2 - sqrt2)/2 * cColorShade0;

		// Right Upper Front = 0
		mo->position(r, r, r);
		mo->colour(cColorShade1);

		// Right Upper Back = 1
		mo->position(r, r, -r);
		mo->colour(shade1h);

		// Right Lower Front = 2
		mo->position(r, -r, r);
		mo->colour(shade1h);

		// Right Lower Back = 3
		mo->position(r, -r, -r);
		mo->colour(shade0h);

		// Left Upper Front = 4
		mo->position(-r, r, r);
		mo->colour(shade1h);

		// Left Upper Back = 5
		mo->position(-r, r, -r);
		mo->colour(shade0h);

		// Left Lower Front = 6
		mo->position(-r, -r, r);
		mo->colour(shade0h);

		// Left Lower Back = 7
		mo->position(-r, -r, -r);
		mo->colour(cColorShade0);

		// Front
		mo->triangle(0, 6, 2);
		mo->triangle(6, 0, 4);

		// Back
		mo->triangle(7, 5, 1);
		mo->triangle(1, 3, 7);

		// Top
		mo->triangle(5, 4, 0);
		mo->triangle(0, 1, 5);

		// Bottom
		mo->triangle(7, 3, 2);
		mo->triangle(2, 6, 7);

		// Right
		mo->triangle(3, 1, 0);
		mo->triangle(0, 2, 3);

		// Left
		mo->triangle(4, 5, 7);
		mo->triangle(7, 6, 4);
	}
	mo->end();

	return mo->convertToMesh("Unicorn_Xr_Cube");
}

MeshPtr GeneratePlaneMesh(MaterialPtr mat)
{
	shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Unicorn_Xr_Mo_Plane"));
	mo->setDynamic(false);

	mo->begin(mat->getName(), Ogre::RenderOperation::OT_TRIANGLE_LIST, cResourceGroupName);
	{
		const float width = 1;
		const float r = width / 2;

		auto &&shadeMid = 0.5 * cBackgroundColorShade1 + 0.5 * cBackgroundColorShade0;

		// Right Upper Front = 0
		mo->position(r, r, 0);
		mo->colour(cBackgroundColorShade1);

		// Right Lower Front = 1
		mo->position(r, -r, 0);
		mo->colour(shadeMid);

		// Left Upper Front = 2
		mo->position(-r, r, 0);
		mo->colour(shadeMid);

		// Left Lower Front = 3
		mo->position(-r, -r, 0);
		mo->colour(cBackgroundColorShade0);

		// Front
		mo->triangle(2, 1, 0);
		mo->triangle(3, 1, 2);
	}
	mo->end();

	return mo->convertToMesh("Unicorn_Xr_Plane");
}

MeshPtr GenerateTestCubeMesh(MaterialPtr mat)
{
	shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Unicorn_Xr_Mo_Cube_Test"));

	mo->begin(mat->getName(), Ogre::RenderOperation::OT_TRIANGLE_LIST, cResourceGroupName);
	{
		const float width = 1;
		const float r = width / 2;

		// Right Upper Front = 0
		mo->position(r, r, r);
		mo->colour(Ogre::ColourValue(1, 1, 1, 1));

		// Right Upper Back = 1
		mo->position(r, r, -r);
		mo->colour(Ogre::ColourValue(1, 1, 0, 1));

		// Right Lower Front = 2
		mo->position(r, -r, r);
		mo->colour(Ogre::ColourValue(1, 0, 1, 1));

		// Right Lower Back = 3
		mo->position(r, -r, -r);
		mo->colour(Ogre::ColourValue(1, 0, 0, 1));

		// Left Upper Front = 4
		mo->position(-r, r, r);
		mo->colour(Ogre::ColourValue(0, 1, 1, 1));

		// Left Upper Back = 5
		mo->position(-r, r, -r);
		mo->colour(Ogre::ColourValue(0, 1, 0, 1));

		// Left Lower Front = 6
		mo->position(-r, -r, r);
		mo->colour(Ogre::ColourValue(0, 0, 1, 1));

		// Left Lower Back = 7
		mo->position(-r, -r, -r);
		mo->colour(Ogre::ColourValue(0, 0, 0, 1));

		// Front
		mo->triangle(0, 6, 2);
		mo->triangle(6, 0, 4);

		// Back
		mo->triangle(7, 5, 1);
		mo->triangle(1, 3, 7);

		// Top
		mo->triangle(5, 4, 0);
		mo->triangle(0, 1, 5);

		// Bottom
		mo->triangle(7, 3, 2);
		mo->triangle(2, 6, 7);

		// Right
		mo->triangle(3, 1, 0);
		mo->triangle(0, 2, 3);

		// Left
		mo->triangle(4, 5, 7);
		mo->triangle(7, 6, 4);
	}
	mo->end();

	return mo->convertToMesh("Unicorn_Xr_Cube_Test");
}

MeshPtr GenerateTestDangerCubeMesh(MaterialPtr mat)
{
	shared_ptr<Ogre::ManualObject> mo(new Ogre::ManualObject("Unicorn_Xr_Mo_Cube_TestDanger"));

	mo->begin(mat->getName(), Ogre::RenderOperation::OT_TRIANGLE_LIST, cResourceGroupName);
	{
		const float width = 1;
		const float r = width / 2;

		// Right Upper Front = 0
		mo->position(r, r, r);
		mo->colour(Ogre::ColourValue(1, 0.5, 0.5, 1));

		// Right Upper Back = 1
		mo->position(r, r, -r);
		mo->colour(Ogre::ColourValue(1, 0.5, 0, 1));

		// Right Lower Front = 2
		mo->position(r, -r, r);
		mo->colour(Ogre::ColourValue(1, 0, 0.5, 1));

		// Right Lower Back = 3
		mo->position(r, -r, -r);
		mo->colour(Ogre::ColourValue(1, 0, 0, 1));

		// Left Upper Front = 4
		mo->position(-r, r, r);
		mo->colour(Ogre::ColourValue(0.5, 0.25, 0.25, 1));

		// Left Upper Back = 5
		mo->position(-r, r, -r);
		mo->colour(Ogre::ColourValue(0.5, 0.25, 0, 1));

		// Left Lower Front = 6
		mo->position(-r, -r, r);
		mo->colour(Ogre::ColourValue(0.5, 0, 0.05, 1));

		// Left Lower Back = 7
		mo->position(-r, -r, -r);
		mo->colour(Ogre::ColourValue(0, 0, 0, 1));

		// Front
		mo->triangle(0, 6, 2);
		mo->triangle(6, 0, 4);

		// Back
		mo->triangle(7, 5, 1);
		mo->triangle(1, 3, 7);

		// Top
		mo->triangle(5, 4, 0);
		mo->triangle(0, 1, 5);

		// Bottom
		mo->triangle(7, 3, 2);
		mo->triangle(2, 6, 7);

		// Right
		mo->triangle(3, 1, 0);
		mo->triangle(0, 2, 3);

		// Left
		mo->triangle(4, 5, 7);
		mo->triangle(7, 6, 4);
	}
	mo->end();

	return mo->convertToMesh("Unicorn_Xr_Cube_TestDanger");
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

	mFont = GenerateFont();

	mMaterialRegular = GenerateRegularMaterial();
	mMaterialHighlighted = GenerateHighlightedMaterial();
	mMaterialBackground = GenerateBackgroundMaterial();
	mMaterialTest = GenerateTestMaterial();

	mMeshCube = GenerateCubeMesh(mMaterialRegular);
	mMeshPlane = GeneratePlaneMesh(mMaterialBackground);
	mMeshCubeTest = GenerateTestCubeMesh(mMaterialTest);
	mMeshCubeTestDanger = GenerateTestDangerCubeMesh(mMaterialTest);
}

FontPtr Theme::GetFont()
{
	return mFont;
}

double Theme::GetOuterMargin() const
{
	return 0;
}

double Theme::GetInnerMargin() const
{
	return 0.02;
}

double Theme::GetFenceCornerThickness() const
{
	return 0.02;
}

double Theme::GetFenceEdgeThickness() const
{
	return 0.01;
}

double Theme::GetFenceFaceThickness() const
{
	return 0.005;
}

double Theme::GetButtonBlockDepth() const
{
	return 0.025;
}

double Theme::GetButtonSlotDepth() const
{
	return GetButtonBlockDepth();
}

double Theme::GetButtonSlotInnerMargin() const
{
	return 0.005;
}

double Theme::GetButtonMaxTravel() const
{
	return 0.75 * GetButtonSlotDepth();
}

double Theme::GetCaretThickness() const
{
	return 0.005;
}

double Theme::GetCaretDepth() const
{
	return 0.01;
}

const MaterialPtr &Theme::GetRegularMaterial()
{
	return mMaterialRegular;
}

const MaterialPtr &Theme::GetHighlightedMaterial()
{
	return mMaterialHighlighted;
}

const MaterialPtr &Theme::GetBackgroundMaterial()
{
	return mMaterialBackground;
}

const MaterialPtr &Theme::GetTestMaterial()
{
	return mMaterialTest;
}

const MeshPtr &Theme::GetCubeMesh()
{
	return mMeshCube;
}

const MeshPtr &Theme::GetPlaneMesh()
{
	return mMeshPlane;
}

const MeshPtr &Theme::GetTestCubeMesh()
{
	return mMeshCubeTest;
}

const MeshPtr &Theme::GetTestDangerCubeMesh()
{
	return mMeshCubeTestDanger;
}

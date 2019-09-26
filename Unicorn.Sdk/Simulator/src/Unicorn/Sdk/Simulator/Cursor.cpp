#include "Cursor.hpp"

#include <OgreLight.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include <Unicorn/Xr/detail/Parts/Cube.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;

using namespace Unicorn::Sdk::Simulator;

Cursor::Cursor() :
	MovableEntity("Cursor"),
	mMode(Mode::Normal),
	mCube(AddChildUnowned(make_unique<Cube>(Material::Test, vec<Length, 3>{ 0.01*m, 0.01*m, 0.01*m })))
{
	InitializeOgre();
}

void Cursor::InitializeOgre()
{
	const auto sceneNode = GetSceneNode();
	
	mLight = sceneNode->getCreator()->createLight();
	
	mLight->setType(Ogre::Light::LT_POINT);
	mLight->setAttenuation(8.0, 1.0, 0.0, 1.0);
	mLight->setDiffuseColour(1.0, 1.0, 1.0);
	mLight->setSpecularColour(1.0, 1.0, 1.0);
	
	sceneNode->attachObject(mLight);
}

Cursor::Mode Cursor::GetMode() const
{
	return mMode;
}

void Cursor::SetMode(Cursor::Mode mode)
{
	mMode = mode;

	UpdateMode();
}

void Cursor::HandleThemeChanged()
{
	UpdateMode();
}

void Cursor::UpdateMode()
{
	switch (mMode)
	{
		case Mode::Normal:
		default:
			mCube->SetMaterial(Material::Test);
			break;
		case Mode::Push:
			mCube->SetMaterial(Material::Danger);
			break;
	}
}

#include "Cursor.hpp"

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
	mCube(AddChildUnowned(make_unique<Cube>(vec<Length, 3>{ 0.01*m, 0.01*m, 0.01*m }))),
	mLight(AddChildUnowned(make_unique<Light>()))
{
	/*
		TODO: Configure Light
		
		mLight->setType(Ogre::Light::LT_POINT);
		mLight->setAttenuation(8.0, 1.0, 0.0, 1.0);
		mLight->setDiffuseColour(1.0, 1.0, 1.0);
		mLight->setSpecularColour(1.0, 1.0, 1.0);
	*/
}

Cursor::Mode Cursor::GetMode() const
{
	return mMode;
}

void Cursor::SetMode(Cursor::Mode mode)
{
	mMode = mode;

	UpdateMaterial();
}

void Cursor::HandleThemeChanged()
{
	UpdateMaterial();
}

void Cursor::UpdateMaterial()
{
	switch (mMode)
	{
		case Mode::Normal:
		default:
			mCube->SetMaterial(GetTheme()->GetMaterial(Material::Test));
			break;
		case Mode::Push:
			mCube->SetMaterial(GetTheme()->GetMaterial(Material::Danger));
			break;
	}
}

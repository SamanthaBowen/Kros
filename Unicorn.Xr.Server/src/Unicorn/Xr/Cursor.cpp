#include "Cursor.hpp"

#include <OgreEntity.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "detail/Theme.hpp"
#include "detail/Parts/Cube.hpp"
#include "Reference/Metric.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Reference;

Cursor::Cursor() :
	MovableEntity("Cursor"),
	mMode(Mode::Normal),
	mCube(AddChild(yield_shared(new Cube(Material::Test, { 0.01*m, 0.01*m, 0.01*m }))))
{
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

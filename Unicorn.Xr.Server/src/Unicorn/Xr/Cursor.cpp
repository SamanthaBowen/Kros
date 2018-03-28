#include "Cursor.hpp"

#include <OgreEntity.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "detail/Theme.hpp"
#include "detail/Basics/Cube.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail::Basics;

Cursor::Cursor() :
	MovableEntity("Cursor"),
	mMode(Mode::Normal),
	mCube(AddChild(yield_shared(new Cube({0.01, 0.01, 0.01}))))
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
			mCube->SetMaterial(GetTheme()->GetTestMaterial());
			break;
		case Mode::Push:
			mCube->SetMaterial(GetTheme()->GetDangerMaterial());
			break;
	}
}

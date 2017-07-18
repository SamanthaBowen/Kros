#include "Cursor.hpp"

#include <OgreEntity.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "detail/Theme.hpp"

using namespace std;
using namespace Unicorn::Xr;

Cursor::Cursor() :
	Entity("Cursor"),
	mMode(Mode::Normal),
	mOgreInner(),
	mOgreEntity(nullptr)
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

void Cursor::HandleSceneChanged()
{
	mOgreEntity = nullptr;

	if (auto &&sceneNode = GetSceneNode())
	{
		mOgreInner = sceneNode->createChildSceneNode();
		mOgreInner->setScale(0.01, 0.01, 0.01);
		mOgreEntity = sceneNode->getCreator()->createEntity(GetTheme()->GetCubeMesh());
		mOgreEntity->setMaterial(GetTheme()->GetTestMaterial());
		mOgreInner->attachObject(mOgreEntity);

		UpdateMode();
	}
}

void Cursor::UpdateMode()
{
	if (mOgreEntity)
	{
		switch (mMode)
		{
			case Mode::Normal:
			default:
				mOgreEntity->setMaterial(GetTheme()->GetTestMaterial());
				break;
			case Mode::Push:
				mOgreEntity->setMaterial(GetTheme()->GetDangerMaterial());
				break;
		}

	}
}

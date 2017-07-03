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
	mOgreInner()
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
	auto &&sceneNode = GetSceneNode();

	mOgreInner = sceneNode->createChildSceneNode();
	mOgreInner->setScale(0.01, 0.01, 0.01);

	UpdateMode();
}

void Cursor::UpdateMode()
{
	if (auto sceneNode = GetSceneNode())
	{
		auto &&objectIter = mOgreInner->getAttachedObjectIterator();

		while (objectIter.hasMoreElements())
			sceneNode->getCreator()->destroyMovableObject(objectIter.getNext());

		mOgreInner->detachAllObjects();

		switch (mMode)
		{
			case Mode::Normal:
			default:
				mOgreInner->attachObject(sceneNode->getCreator()->createEntity(GetTheme()->GetTestCubeMesh()));
				break;
			case Mode::Push:
				mOgreInner->attachObject(sceneNode->getCreator()->createEntity(GetTheme()->GetTestDangerCubeMesh()));
				break;
		}

	}
}

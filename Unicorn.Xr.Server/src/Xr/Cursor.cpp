#include <OgreEntity.h>
#include <OgreSceneManager.h>

#include "Cursor.hpp"

using namespace std;
using namespace Unicorn::Xr;

Cursor::Cursor() :
	Entity("Cursor")
{
}

void Cursor::HandleSceneChanged()
{
	auto &&sceneNode = GetSceneNode();

	auto &&inner = sceneNode->createChildSceneNode();
	inner->setScale(0.01, 0.01, 0.01);
	inner->attachObject(sceneNode->getCreator()->createEntity(GetTheme()->GetTestCubeMesh()));
}

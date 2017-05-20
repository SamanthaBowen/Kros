#include <cmath>
#include <boost/qvm/quat_operations.hpp>
#include <boost/qvm/vec_access.hpp>

#include <OgreEntity.h>
#include <OgreManualObject.h>
#include <OgreMesh.h>
#include <OgreSceneManager.h>

#include "../Gestures/Pointing.hpp"

#include "TestWidget.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;

using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets;

static Ogre::MeshPtr gMeshDefault;
static Ogre::MeshPtr gMeshPointed;

TestWidget::TestWidget() :
	Widget("Test Widget"),
	mPointings(0)
{
	AddSizeChangedHandler([this](auto &&, auto &&){HandleSizeChanged();});

	AddGestureMadeHandler([this](auto &&g) { HandleGestureMade(g); });
	AddGestureUnmadeHandler([this](auto &&g) { HandleGestureUnmade(g); });
}

void TestWidget::UpdateSceneNode()
{
	if (!gMeshDefault)
	{
		Ogre::ManualObject *mo = new Ogre::ManualObject("CubeMo");
		mo->setDynamic(true);

		mo->begin("BaseWhiteNoLighting", Ogre::RenderOperation::OT_TRIANGLE_LIST);
		{
			const float width = 1;
			const float r = width / 2;

			// Right Upper Front = 0
			mo->position(r, r, r);
			mo->colour(Ogre::ColourValue(0.75, 0.75, 1, 1));

			// Right Upper Back = 1
			mo->position(r, r, -r);
			mo->colour(Ogre::ColourValue(0.5, 0.5, 1, 1));

			// Right Lower Front = 2
			mo->position(r, -r, r);
			mo->colour(Ogre::ColourValue(0.5, 0.5, 1, 1));

			// Right Lower Back = 3
			mo->position(r, -r, -r);
			mo->colour(Ogre::ColourValue(0.25, 0.25, 1, 1));

			// Left Upper Front = 4
			mo->position(-r, r, r);
			mo->colour(Ogre::ColourValue(0.5, 0.5, 1, 1));

			// Left Upper Back = 5
			mo->position(-r, r, -r);
			mo->colour(Ogre::ColourValue(0.25, 0.25, 1, 1));

			// Left Lower Front = 6
			mo->position(-r, -r, r);
			mo->colour(Ogre::ColourValue(0.25, 0.25, 1, 1));

			// Left Lower Back = 7
			mo->position(-r, -r, -r);
			mo->colour(Ogre::ColourValue(0, 0, 1, 1));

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

		gMeshDefault = mo->convertToMesh("Unicorn_Xr_Widgets_TestWidget_Default");
	}

	if (!gMeshPointed)
	{
		Ogre::ManualObject *mo = new Ogre::ManualObject("CubeMo");
		mo->setDynamic(true);

		mo->begin("BaseWhiteNoLighting", Ogre::RenderOperation::OT_TRIANGLE_LIST);
		{
			const float width = 1;
			const float r = width / 2;

			// Right Upper Front = 0
			mo->position(r, r, r);
			mo->colour(Ogre::ColourValue(1, 1, 1, 1));

			// Right Upper Back = 1
			mo->position(r, r, -r);
			mo->colour(Ogre::ColourValue(1, 1, 1, 1));

			// Right Lower Front = 2
			mo->position(r, -r, r);
			mo->colour(Ogre::ColourValue(1, 1, 1, 1));

			// Right Lower Back = 3
			mo->position(r, -r, -r);
			mo->colour(Ogre::ColourValue(1, 1, 1, 1));

			// Left Upper Front = 4
			mo->position(-r, r, r);
			mo->colour(Ogre::ColourValue(1, 1, 1, 1));

			// Left Upper Back = 5
			mo->position(-r, r, -r);
			mo->colour(Ogre::ColourValue(1, 1, 1, 1));

			// Left Lower Front = 6
			mo->position(-r, -r, r);
			mo->colour(Ogre::ColourValue(1, 1, 1, 1));

			// Left Lower Back = 7
			mo->position(-r, -r, -r);
			mo->colour(Ogre::ColourValue(1, 1, 1, 1));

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

		gMeshPointed = mo->convertToMesh("Unicorn_Xr_Widgets_TestWidget_Pointed");
	}

	auto &&sceneNode = GetSceneNode();

	if (sceneNode)
	{
		auto &&size = GetSize();

		sceneNode->scale(X(size), Y(size), Z(size));

		if (mPointings > 0)
			sceneNode->attachObject(sceneNode->getCreator()->createEntity(gMeshPointed));
		else
			sceneNode->attachObject(sceneNode->getCreator()->createEntity(gMeshDefault));
	}
}

void TestWidget::HandleSizeChanged()
{
	auto &&sceneNode = GetSceneNode();

	auto &&size = GetSize();

	if (sceneNode)
		sceneNode->scale(X(size), Y(size), Z(size));
}

void TestWidget::HandleGestureMade(shared_ptr<Gesture> gesture)
{
	if (dynamic_pointer_cast<Pointing>(gesture))
		HandlePointingMade();
}

void TestWidget::HandleGestureUnmade(shared_ptr<Gesture> gesture)
{
	if (dynamic_pointer_cast<Pointing>(gesture))
		HandlePointingUnmade();
}

void TestWidget::HandlePointingMade()
{
	++mPointings;

	if (mPointings == 1)
	{
		auto &&sceneNode = GetSceneNode();

		sceneNode->detachAllObjects();
		sceneNode->attachObject(sceneNode->getCreator()->createEntity(gMeshPointed));
	}
}

void TestWidget::HandlePointingUnmade()
{
	--mPointings;

	if (mPointings == 0)
	{
		auto &&sceneNode = GetSceneNode();

		sceneNode->detachAllObjects();
		sceneNode->attachObject(sceneNode->getCreator()->createEntity(gMeshDefault));
	}
}

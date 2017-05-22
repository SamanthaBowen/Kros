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
	mEntity = nullptr;

	auto &&sceneNode = GetSceneNode();

	if (sceneNode)
	{
		auto &&size = GetSize();

		sceneNode->scale(X(size), Y(size), Z(size));

		mEntity = sceneNode->getCreator()->createEntity(GetRoot().lock()->GetTheme().GetCubeMesh());

		// Since we have a SceneNode, we presumably have a existant parent, so we can lock.
		if (mPointings > 0)
			mEntity->setMaterial(GetRoot().lock()->GetTheme().GetHighlightedMaterial());
		else
			mEntity->setMaterial(GetRoot().lock()->GetTheme().GetRegularMaterial());

		sceneNode->attachObject(mEntity);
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
	if (++mPointings == 1)
		mEntity->setMaterial(GetRoot().lock()->GetTheme().GetHighlightedMaterial());
}

void TestWidget::HandlePointingUnmade()
{
	if (--mPointings == 0)
		mEntity->setMaterial(GetRoot().lock()->GetTheme().GetRegularMaterial());
}

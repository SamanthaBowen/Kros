#include "TestEntity.hpp"

#include <cmath>
#include <boost/qvm/quat_operations.hpp>

#include <OgreEntity.h>
#include <OgreManualObject.h>
#include <OgreMesh.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Tests;

TestEntity::TestEntity(int extra) :
	MovableEntity("Test Entity")
{
	if (extra > 0)
	{
		shared_ptr<TestEntity> next = yield_shared(new TestEntity(extra - 1));

		auto &&orientation = rotx_quat<double>( acos(-1.0)*2 * (1.0/64.0) );

		next->SetPose(Pose(0, 2, 0, orientation));

		AddChild(next);
	}
}

void TestEntity::HandleSceneChanged()
{
	auto sceneNode = GetSceneNode();
	auto &&theme = GetTheme();

	auto inner = sceneNode->createChildSceneNode();
	auto entity = sceneNode->getCreator()->createEntity(theme->GetCubeMesh());

	entity->setMaterial(theme->GetTestMaterial());
	inner->attachObject(entity);
}

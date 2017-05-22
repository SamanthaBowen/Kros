#include <cmath>
#include <boost/qvm/quat_operations.hpp>

#include <OgreEntity.h>
#include <OgreManualObject.h>
#include <OgreMesh.h>
#include <OgreSceneManager.h>

#include "TestEntity.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils;

using namespace Unicorn::Xr;

//static Ogre::MeshPtr sMesh;

TestEntity::TestEntity(int extra, float alpha) :
	Entity("Test Entity"),
	mAlpha(alpha)
{
	if (extra > 0)
	{
		shared_ptr<TestEntity> next = yield_shared(new TestEntity(extra - 1, alpha * 0.75));

		auto &&orientation = rotx_quat<double>( acos(-1.0)*2 * (1.0/64.0) );

		next->SetPose(Pose(0, 2, 0, orientation));

		AddChild(next);
	}
}

void TestEntity::UpdateSceneNode()
{
	auto &&sceneNode = GetSceneNode();

	auto &&inner = sceneNode->createChildSceneNode();
	inner->attachObject(sceneNode->getCreator()->createEntity(GetRoot().lock()->GetTheme().GetTestCubeMesh()));
}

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
		next->SetPose(Pose(0, 32, 0, identity_quat<double>() * rotx_quat<double>( acos(-1.0)*2 * (1.0/32.0) )));

		AddChild(next);
	}
}

void TestEntity::UpdateSceneNode()
{
	// TODO: Store meshes.
	Ogre::MeshPtr mesh;

	if (!mesh)
	{
		Ogre::ManualObject *mo = new Ogre::ManualObject("CubeMo");
		mo->setDynamic(true);

		mo->begin("BaseWhiteNoLighting", Ogre::RenderOperation::OT_TRIANGLE_LIST);
		{
			const float width = 20;
			const float r = width / 2;

			// Right Upper Front = 0
			mo->position(r, r, r);
			mo->colour(Ogre::ColourValue(1, 1, 1, 1) * mAlpha);

			// Right Upper Back = 1
			mo->position(r, r, -r);
			mo->colour(Ogre::ColourValue(1, 1, 0, 1) * mAlpha);

			// Right Lower Front = 2
			mo->position(r, -r, r);
			mo->colour(Ogre::ColourValue(1, 0, 1, 1) * mAlpha);

			// Right Lower Back = 3
			mo->position(r, -r, -r);
			mo->colour(Ogre::ColourValue(1, 0, 0, 1) * mAlpha);

			// Left Upper Front = 4
			mo->position(-r, r, r);
			mo->colour(Ogre::ColourValue(0, 1, 1, 1) * mAlpha);

			// Left Upper Back = 5
			mo->position(-r, r, -r);
			mo->colour(Ogre::ColourValue(0, 1, 0, 1) * mAlpha);

			// Left Lower Front = 6
			mo->position(-r, -r, r);
			mo->colour(Ogre::ColourValue(0, 0, 1, 1) * mAlpha);

			// Left Lower Back = 7
			mo->position(-r, -r, -r);
			mo->colour(Ogre::ColourValue(0, 0, 0, 1) * mAlpha);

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

		mesh = mo->convertToMesh("Unicorn_Xr_TestCube" + to_string(mAlpha));
	}

	auto &&sceneNode = GetSceneNode();

	sceneNode->attachObject(sceneNode->getCreator()->createEntity(mesh));
}

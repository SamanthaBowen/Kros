#include "Player.hpp"

#include "World.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils::Geometry;

using namespace Unicorn::Sdk::Simulator::Mockups::VrGame;

Player::Player(World *world) :
	mWorld(world),
	mSword(new PlayerSword(world)),
	mPhysicsShape(make_unique<btCapsuleShape>(0.22, 0.60)),
	mPhysicsObject(make_unique<btCollisionObject>())
{
	world->mScene->getRootSceneNode()->addChild(mSword->mNode);

	mPhysicsObject->setCollisionShape(mPhysicsShape.get());
	mWorld->mPhysicsWorld->addCollisionObject(mPhysicsObject.get());
}

Player::~Player()
{
	mWorld->mPhysicsWorld->removeCollisionObject(mPhysicsObject.get());
}

namespace
{
	btTransform ToBullet(const Pose &pose)
	{
		const auto &orientation = pose.Orientation;
		const auto &positionInMeters = pose.GetPositionInMeters();

		return
			btTransform
			(
				btQuaternion(X(orientation), Y(orientation), Z(orientation), S(orientation)),
				btVector3(X(positionInMeters), Y(positionInMeters), Z(positionInMeters))
			);
	}

	Pose ToXr(const btTransform &transform)
	{
		const auto &origin = transform.getOrigin();
		const auto &rotation = transform.getRotation();

		return
			Pose
			(
				vec<quantity<si::length>, 3> { origin.getX() * si::meters, origin.getY() * si::meters, origin.getZ() * si::meters },
				normalized(quat<double> { rotation.getW(), rotation.getX(), rotation.getY(), rotation.getZ() })
			);
	}
}

Pose Player::GetPose() const
{
	return ToXr(mPhysicsObject->getWorldTransform());
}

void Player::SetPose(const Pose &pose)
{
	mPhysicsObject->setWorldTransform(ToBullet(pose));
}

void Player::Update(quantity<si::time> timeDelta)
{
}

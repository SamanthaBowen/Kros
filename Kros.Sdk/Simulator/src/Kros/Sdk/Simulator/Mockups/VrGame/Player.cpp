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

// TODO: Move to BulletConvert
namespace
{
	btVector3 ToBullet(const boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> &v)
	{
		return btVector3(X(v) / boost::units::si::meters, Y(v) / boost::units::si::meters, Z(v) / boost::units::si::meters);
	}

	btTransform ToBullet(const Pose &pose)
	{
		const auto &orientation = pose.Orientation;

		return
			btTransform
			(
				btQuaternion(X(orientation), Y(orientation), Z(orientation), S(orientation)),
				ToBullet(pose.Position)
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

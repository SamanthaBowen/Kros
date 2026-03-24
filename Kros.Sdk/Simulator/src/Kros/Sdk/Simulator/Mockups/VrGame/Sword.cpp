/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "Sword.hpp"

#include <OgreMaterialManager.h>
#include <OgreSceneManager.h>
#include <OgreSubEntity.h>
#include <OgreTechnique.h>

#include <Kros/XrUi/detail/OgreConvert.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>
#include <Kros/XrUi/Scenes/Materials/SolidColorMaterial.hpp>
#include <Kros/XrUi/Scenes/Materials/PhongMaterial.hpp>

#include "Kros/Sdk/Simulator/detail/MaterialConverter.hpp"
#include "World.hpp"

using namespace std;
using namespace Kros::Utils::Geometry;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;
using namespace Kros::Sdk::Simulator::detail;
using namespace Kros::Sdk::Simulator::Mockups::VrGame;

Sword::Sword(World *world, const char *meshName) :
	mWorld(world),
	mNode(mWorld->mScene->createSceneNode()),
	mEntity(mWorld->mScene->createEntity(meshName)),
	mHandle(mEntity->getSubEntity("Handle")),
	mBlade(mEntity->getSubEntity("Blade")),
	mPhysicsShape(make_unique<btCapsuleShape>(0.02, 0.58)),
	mPhysicsObject(make_unique<btCollisionObject>()),
	mCollisionOffset(0*m, 0.33*m, 0*m)
{
	mNode->attachObject(mEntity);

	mHandle->setMaterial(MaterialConverter::GetMaterial(SolidColorMaterial(1, 0, 0)));
	mBlade->setMaterial(MaterialConverter::GetMaterial(SolidColorMaterial(1, 1, 1)));

	mPhysicsObject->setCollisionShape(mPhysicsShape.get());
	mWorld->mPhysicsWorld->addCollisionObject(mPhysicsObject.get());

	SetPose(mPose);
}

Sword::~Sword()
{
	mNode->detachObject(mEntity);
	mWorld->mScene->destroyEntity(mEntity);
	mWorld->mScene->destroySceneNode(mNode);
	mWorld->mPhysicsWorld->removeCollisionObject(mPhysicsObject.get());
}

Pose Sword::GetPose() const
{
	return mPose;
}

void Sword::SetPose(const Pose &pose)
{
	mPose = pose;

	const auto &orientation = pose.Orientation;

	mNode->setPosition(ToOgre(pose.Position));
	mNode->setOrientation(ToOgre(pose.Orientation));

	UpdatePhysicsObjectPose();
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
}

void Sword::UpdatePhysicsObjectPose()
{
	mPhysicsObject->setWorldTransform(ToBullet(mPose.OffsetBy(mCollisionOffset)));
}

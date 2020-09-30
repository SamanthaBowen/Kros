#include "Sword.hpp"

#include <OgreMaterialManager.h>
#include <OgreSceneManager.h>
#include <OgreSubEntity.h>
#include <OgreTechnique.h>

#include <Unicorn/Xr/detail/OgreConvert.hpp>
#include <Unicorn/Xr/Styling/SolidColorMaterial.hpp>
#include <Unicorn/Xr/Styling/PhongMaterial.hpp>

#include "Unicorn/Sdk/Simulator/detail/MaterialConverter.hpp"
#include "World.hpp"

using namespace std;
using namespace Unicorn::Utils::Geometry;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Sdk::Simulator::detail;
using namespace Unicorn::Sdk::Simulator::Mockups::VrGame;

Sword::Sword(World *world, const char *meshName) :
	mWorld(world),
	mNode(mWorld->mScene->createSceneNode()),
	mEntity(mWorld->mScene->createEntity(meshName)),
	mHandle(mEntity->getSubEntity("Handle")),
	mBlade(mEntity->getSubEntity("Blade"))
{
	mNode->attachObject(mEntity);

	mHandle->setMaterial(MaterialConverter::GetMaterial(SolidColorMaterial(1, 0, 0)));
	mBlade->setMaterial(MaterialConverter::GetMaterial(SolidColorMaterial(1, 1, 1)));
}

Sword::~Sword()
{
	mNode->detachObject(mEntity);
	mWorld->mScene->destroyEntity(mEntity);
	mWorld->mScene->destroySceneNode(mNode);
}

Pose Sword::GetPose() const
{
	return ToXrPose(mNode->getPosition(), mNode->getOrientation());
}

void Sword::SetPose(const Pose &pose)
{
	mNode->setPosition(ToOgre(pose.Position));
	mNode->setOrientation(ToOgre(pose.Orientation));
}

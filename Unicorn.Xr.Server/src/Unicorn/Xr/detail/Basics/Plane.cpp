#include "Plane.hpp"

#include <OgreEntity.h>
#include <OgreMesh.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail::Basics;

Plane::Plane(bool isDoubleSided) :
	Plane({1, 1}, isDoubleSided)
{
}

Plane::Plane(boost::qvm::vec<double, 2> size, bool isDoubleSided) :
	MovableEntity("Plane"),
	mSize(size),
	mIsDoubleSided(isDoubleSided),
	mMaterial(nullptr),
	mOgreInner(nullptr),
	mOgreEntity(nullptr)
{
}

void Plane::SetSize(const vec<double, 2> &size)
{
	mSize = size;

	if (mOgreInner)
		mOgreInner->setScale(X(mSize), Y(mSize), 1.0);
}

void Plane::SetIsDoubleSided(bool isDoubleSided)
{
	mIsDoubleSided = isDoubleSided;

	auto theme = GetTheme();

	if (mOgreEntity)
	{
		mOgreInner->detachObject(mOgreEntity);
		delete mOgreEntity;

		if (mIsDoubleSided)
			mOgreEntity = mOgreInner->getCreator()->createEntity(theme->GetPlaneMesh());
		else
			mOgreEntity = mOgreInner->getCreator()->createEntity(theme->GetOneSidedPlaneMesh());

		if (mMaterial)
			mOgreEntity->setMaterial(mMaterial);
		else
			mOgreEntity->setMaterial(theme->GetTestMaterial());

		mOgreInner->attachObject(mOgreEntity);
	}
}

void Plane::SetMaterial(const shared_ptr<Ogre::Material> &material)
{
	mMaterial = material;

	if (mOgreEntity)
		mOgreEntity->setMaterial(material);
}

void Plane::HandleSceneChanged()
{
	auto sceneNode = GetSceneNode();
	auto theme = GetTheme();

	mOgreInner = sceneNode->createChildSceneNode();
	mOgreInner->setScale(X(mSize), Y(mSize), 1.0);

	if (mIsDoubleSided)
		mOgreEntity = sceneNode->getCreator()->createEntity(theme->GetPlaneMesh());
	else
		mOgreEntity = sceneNode->getCreator()->createEntity(theme->GetOneSidedPlaneMesh());

	if (mMaterial)
		mOgreEntity->setMaterial(mMaterial);
	else
		mOgreEntity->setMaterial(theme->GetTestMaterial());

	mOgreInner->attachObject(mOgreEntity);
}

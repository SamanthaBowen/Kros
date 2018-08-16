#include "Plane.hpp"

#include <OgreEntity.h>
#include <OgreMesh.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Unicorn/Xr/detail/Theme.hpp"
#include "Unicorn/Xr/Reference/Metric.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;

Plane::Plane(Material material, bool isDoubleSided) :
	Plane(material, { 1*m, 1*m }, isDoubleSided)
{
}

Plane::Plane(Material material, boost::qvm::vec<Length, 2> size, bool isDoubleSided) :
	MovableEntity("Plane"),
	mSize(size),
	mIsDoubleSided(isDoubleSided),
	mMaterial(material),
	mOgreInner(nullptr),
	mOgreEntity(nullptr)
{
}

void Plane::SetSize(const vec<Length, 2> &size)
{
	mSize = size;

	if (mOgreInner)
		mOgreInner->setScale(X(mSize) / si::meters, Y(mSize) / si::meters, 1.0);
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

		mOgreEntity->setMaterial(theme->GetMaterial(mMaterial));

		mOgreInner->attachObject(mOgreEntity);
	}
}

void Plane::SetMaterial(Material material)
{
	mMaterial = material;

	if (mOgreEntity)
		mOgreEntity->setMaterial(GetTheme()->GetMaterial(mMaterial));
}

void Plane::HandleSceneChanged()
{
	auto sceneNode = GetSceneNode();

	if (sceneNode)
	{
		auto theme = GetTheme();

		mOgreInner = sceneNode->createChildSceneNode();
		mOgreInner->setScale(X(mSize) / si::meters, Y(mSize) / si::meters, 1.0);

		if (mIsDoubleSided)
			mOgreEntity = sceneNode->getCreator()->createEntity(theme->GetPlaneMesh());
		else
			mOgreEntity = sceneNode->getCreator()->createEntity(theme->GetOneSidedPlaneMesh());

		mOgreEntity->setMaterial(GetTheme()->GetMaterial(mMaterial));

		mOgreInner->attachObject(mOgreEntity);
	}
	else
		mOgreInner = nullptr;
}

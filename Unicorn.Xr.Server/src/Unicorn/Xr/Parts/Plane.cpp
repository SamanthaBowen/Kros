#include "Plane.hpp"

#include <boost/qvm/vec_access.hpp>

#include <OgreEntity.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Unicorn/Xr/detail/Theme.hpp"

using namespace boost::qvm;
using namespace Unicorn::Xr::Parts;

// TODO: Background and Highlighted Background Materials

Plane::Plane(bool isDoubleSided) :
	Plane({{0, 0, 0}}, isDoubleSided)
{
}

Plane::Plane(vec<double, 3> size, bool isDoubleSided) :
	MovableEntity("Plane"),
	mSize(size),
	mIsDoubleSided(isDoubleSided),
	mHighlighted(false),
	mOgreEntity(nullptr)
{
}

vec<double, 3> Plane::GetSize() const
{
	return mSize;
}

void Plane::SetSize(const vec<double, 3> &size)
{
	mSize = size;

	auto &&sceneNode = GetSceneNode();

	if (sceneNode)
		sceneNode->setScale(X(size), Y(size), 1);
}

bool Plane::GetIsDoubleSided() const
{
	return mIsDoubleSided;
}

void Plane::SetIsDoubleSided(bool isDoubleSided)
{
	mIsDoubleSided = isDoubleSided;

	if (auto &&sceneNode = GetSceneNode())
	{
		sceneNode->removeAndDestroyAllChildren();

		if (mIsDoubleSided)
			mOgreEntity = sceneNode->getCreator()->createEntity(GetTheme()->GetPlaneMesh());
		else
			mOgreEntity = sceneNode->getCreator()->createEntity(GetTheme()->GetOneSidedPlaneMesh());

		if (mHighlighted)
			mOgreEntity->setMaterial(GetTheme()->GetBackgroundMaterial());
		else
			mOgreEntity->setMaterial(GetTheme()->GetBackgroundMaterial());

		sceneNode->attachObject(mOgreEntity);
	}
}

bool Plane::GetHighlighted() const
{
	return mHighlighted;
}

void Plane::SetHighlighted(bool highlighted)
{
	mHighlighted = highlighted;

	if (mOgreEntity)
	{
		if (mHighlighted)
			mOgreEntity->setMaterial(GetTheme()->GetBackgroundMaterial());
		else
			mOgreEntity->setMaterial(GetTheme()->GetBackgroundMaterial());
	}
}

void Plane::HandleSceneChanged()
{
	mOgreEntity = nullptr;

	auto &&sceneNode = GetSceneNode();

	if (sceneNode)
	{
		auto &&size = GetSize();

		sceneNode->setScale(X(size), Y(size), 1);

		if (mIsDoubleSided)
			mOgreEntity = sceneNode->getCreator()->createEntity(GetTheme()->GetPlaneMesh());
		else
			mOgreEntity = sceneNode->getCreator()->createEntity(GetTheme()->GetOneSidedPlaneMesh());

		if (mHighlighted)
			mOgreEntity->setMaterial(GetTheme()->GetBackgroundMaterial());
		else
			mOgreEntity->setMaterial(GetTheme()->GetBackgroundMaterial());

		sceneNode->attachObject(mOgreEntity);
	}
}

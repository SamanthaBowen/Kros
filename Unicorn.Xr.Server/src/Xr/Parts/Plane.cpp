#include <boost/qvm/vec_access.hpp>

#include <OgreEntity.h>
#include <OgreSceneManager.h>

#include "Plane.hpp"

using namespace boost::qvm;
using namespace Unicorn::Xr::Parts;

// TODO: Background and Highlighted Background Materials

Plane::Plane() :
	Plane({{0, 0, 0}})
{
}

Plane::Plane(vec<double, 3> size) :
	Entity("Plane"),
	mSize(size),
	mHighlighted(false),
	mOgreEntity(nullptr)
{
}

const vec<double, 3> &Plane::GetSize() const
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
			mOgreEntity->setMaterial(GetRoot().lock()->GetTheme().GetBackgroundMaterial());
		else
			mOgreEntity->setMaterial(GetRoot().lock()->GetTheme().GetBackgroundMaterial());
	}
}

void Plane::UpdateSceneNode()
{
	mOgreEntity = nullptr;

	auto &&sceneNode = GetSceneNode();

	if (sceneNode)
	{
		auto &&size = GetSize();

		sceneNode->setScale(X(size), Y(size), 1);

		mOgreEntity = sceneNode->getCreator()->createEntity(GetRoot().lock()->GetTheme().GetPlaneMesh());

		// Since we have a SceneNode, we presumably have a existant parent, so we can lock.
		if (mHighlighted)
			mOgreEntity->setMaterial(GetRoot().lock()->GetTheme().GetBackgroundMaterial());
		else
			mOgreEntity->setMaterial(GetRoot().lock()->GetTheme().GetBackgroundMaterial());

		sceneNode->attachObject(mOgreEntity);
	}
}

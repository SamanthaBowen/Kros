#include "Cube.hpp"

#include <boost/qvm/vec_access.hpp>

#include <OgreEntity.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Unicorn/Xr/detail/Theme.hpp"

using namespace boost::qvm;
using namespace Unicorn::Xr::Parts;

Cube::Cube() :
	Cube({{0, 0, 0}})
{
}

Cube::Cube(vec<double, 3> size) :
	MovableEntity("Cube"),
	mSize(size),
	mHighlighted(false),
	mOgreEntity(nullptr)
{
}

const vec<double, 3> &Cube::GetSize() const
{
	return mSize;
}

void Cube::SetSize(const vec<double, 3> &size)
{
	mSize = size;

	auto &&sceneNode = GetSceneNode();

	if (sceneNode)
		sceneNode->setScale(X(size), Y(size), Z(size));
}

bool Cube::GetHighlighted() const
{
	return mHighlighted;
}

void Cube::SetHighlighted(bool highlighted)
{
	mHighlighted = highlighted;

	if (mOgreEntity)
	{
		if (mHighlighted)
			mOgreEntity->setMaterial(GetTheme()->GetHighlightedMaterial());
		else
			mOgreEntity->setMaterial(GetTheme()->GetRegularMaterial());
	}
}

void Cube::HandleSceneChanged()
{
	mOgreEntity = nullptr;

	auto &&sceneNode = GetSceneNode();

	if (sceneNode)
	{
		auto &&size = GetSize();

		sceneNode->setScale(X(size), Y(size), Z(size));

		mOgreEntity = sceneNode->getCreator()->createEntity(GetTheme()->GetCubeMesh());

		// Since we have a SceneNode, we presumably have a existant parent, so we can lock.
		if (mHighlighted)
			mOgreEntity->setMaterial(GetTheme()->GetHighlightedMaterial());
		else
			mOgreEntity->setMaterial(GetTheme()->GetRegularMaterial());

		sceneNode->attachObject(mOgreEntity);
	}
}

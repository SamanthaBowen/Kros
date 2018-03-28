#include "InsideOutCube.hpp"

#include <boost/qvm/vec_access.hpp>

#include <OgreEntity.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Unicorn/Xr/detail/Theme.hpp"

using namespace boost::qvm;
using namespace Unicorn::Xr::Parts;

InsideOutCube::InsideOutCube() :
	InsideOutCube({{0, 0, 0}})
{
}

InsideOutCube::InsideOutCube(vec<double, 3> size) :
	MovableEntity("Inside Out Cube"),
	mSize(size),
	mMaterial(Material::Paper),
	mOgreEntity(nullptr)
{
}

vec<double, 3> InsideOutCube::GetSize() const
{
	return mSize;
}

void InsideOutCube::SetSize(const vec<double, 3> &size)
{
	mSize = size;

	auto &&sceneNode = GetSceneNode();

	if (sceneNode)
		sceneNode->setScale(X(size), Y(size), Z(size));
}

InsideOutCube::Material InsideOutCube::GetMaterial() const
{
	return mMaterial;
}

void InsideOutCube::SetMaterial(InsideOutCube::Material material)
{
	mMaterial = material;

	if (mOgreEntity)
	{
		switch (mMaterial)
		{
			case Material::Paper:
			default:
				mOgreEntity->setMaterial(GetTheme()->GetPaperMaterial());
				break;
		}
	}
}

void InsideOutCube::HandleSceneChanged()
{
	mOgreEntity = nullptr;

	auto &&sceneNode = GetSceneNode();

	if (sceneNode)
	{
		auto &&size = GetSize();

		sceneNode->setScale(X(size), Y(size), Z(size));

		mOgreEntity = sceneNode->getCreator()->createEntity(GetTheme()->GetInsideOutCubeMesh());

		// Since we have a SceneNode, we presumably have a existant parent, so we can lock.
		switch (mMaterial)
		{
			case Material::Paper:
			default:
				mOgreEntity->setMaterial(GetTheme()->GetPaperMaterial());
				break;
		}

		sceneNode->attachObject(mOgreEntity);
	}
}

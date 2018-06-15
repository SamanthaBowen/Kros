#include "InsideOutCube.hpp"

#include <OgreEntity.h>
#include <OgreMesh.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;

InsideOutCube::InsideOutCube() :
	InsideOutCube(Material::Test, {1.0, 1.0, 1.0})
{
}

InsideOutCube::InsideOutCube(Material material) :
	InsideOutCube(material, {1.0, 1.0, 1.0})
{
}

InsideOutCube::InsideOutCube(Material material, const vec<double, 3> &size) :
	MovableEntity("Inside Out Cube"),
	mSize(size),
	mMaterial(material),
	mOgreInner(nullptr),
	mOgreEntity(nullptr)
{
}

void InsideOutCube::SetSize(const vec<double, 3> &size)
{
	mSize = size;

	if (mOgreInner)
		mOgreInner->setScale(X(mSize), Y(mSize), Z(mSize));
}

void InsideOutCube::SetMaterial(Material material)
{
	mMaterial = material;

	if (mOgreEntity)
		mOgreEntity->setMaterial(GetTheme()->GetMaterial(mMaterial));
}

void InsideOutCube::HandleSceneChanged()
{
	auto sceneNode = GetSceneNode();

	if (sceneNode)
	{
		auto theme = GetTheme();

		mOgreInner = sceneNode->createChildSceneNode();
		mOgreInner->setScale(X(mSize), Y(mSize), Z(mSize));

		mOgreEntity = sceneNode->getCreator()->createEntity(theme->GetInsideOutCubeMesh());
		mOgreEntity->setMaterial(GetTheme()->GetMaterial(mMaterial));

		mOgreInner->attachObject(mOgreEntity);
	}
	else
		mOgreInner = nullptr;
}

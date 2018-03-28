#include "Cube.hpp"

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

Cube::Cube() :
	Cube({1.0, 1.0, 1.0})
{
}

Cube::Cube(const vec<double, 3> &size) :
	MovableEntity("Cube"),
	mSize(size),
	mMaterial(nullptr),
	mOgreInner(nullptr),
	mOgreEntity(nullptr)
{
}

void Cube::SetSize(const vec<double, 3> &size)
{
	mSize = size;

	if (mOgreInner)
		mOgreInner->setScale(X(mSize), Y(mSize), Z(mSize));
}

void Cube::SetMaterial(const shared_ptr<Ogre::Material> &material)
{
	mMaterial = material;

	if (mOgreEntity)
		mOgreEntity->setMaterial(material);
}

void Cube::HandleSceneChanged()
{
	auto sceneNode = GetSceneNode();
	auto theme = GetTheme();

	mOgreInner = sceneNode->createChildSceneNode();
	mOgreInner->setScale(X(mSize), Y(mSize), Z(mSize));

	mOgreEntity = sceneNode->getCreator()->createEntity(theme->GetCubeMesh());

	if (mMaterial)
		mOgreEntity->setMaterial(mMaterial);
	else
		mOgreEntity->setMaterial(theme->GetTestMaterial());

	mOgreInner->attachObject(mOgreEntity);
}

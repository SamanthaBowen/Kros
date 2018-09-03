#include "Proxy.hpp"

#include <OgreEntity.h>
#include <OgreMesh.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail::Parts;

Proxy::Proxy() :
	Proxy({ 1.0, 1.0, 1.0 })
{
}

Proxy::Proxy(const vec<double, 3> &scale) :
	MovableEntity("Ogre Entity Proxy"),
	mScale(scale),
	mMesh(nullptr),
	mMaterial(nullptr),
	mOgreInner(nullptr),
	mOgreEntity(nullptr)
{
}

void Proxy::SetScale(const vec<double, 3> &scale)
{
	mScale = scale;

	if (mOgreInner)
		mOgreInner->setScale(X(mScale), Y(mScale), Z(mScale));
}

void Proxy::SetMesh(const shared_ptr<Ogre::Mesh> &mesh)
{
	mMesh = mesh;

	if (mOgreInner)
	{
		auto theme = GetTheme();

		mOgreInner->detachObject(mOgreEntity);
		delete mOgreEntity;

		if (mMesh)
			mOgreEntity = mOgreInner->getCreator()->createEntity(mMesh);
		else
			mOgreEntity = mOgreInner->getCreator()->createEntity(theme->GetCubeMesh());

		if (mMaterial)
			mOgreEntity->setMaterial(mMaterial);
		else
			mOgreEntity->setMaterial(theme->GetTestMaterial());

		mOgreEntity->setVisible(GetVisible());
		mOgreInner->attachObject(mOgreEntity);
	}
}

void Proxy::SetMaterial(const shared_ptr<Ogre::Material> &material)
{
	mMaterial = material;

	if (mOgreEntity)
		mOgreEntity->setMaterial(material);
}

void Proxy::HandleSceneChanged()
{
	auto sceneNode = GetSceneNode();

	if (sceneNode)
	{
		auto theme = GetTheme();

		mOgreInner = sceneNode->createChildSceneNode();
		mOgreInner->setScale(X(mScale), Y(mScale), Z(mScale));

		if (mMesh)
			mOgreEntity = mOgreInner->getCreator()->createEntity(mMesh);
		else
			mOgreEntity = mOgreInner->getCreator()->createEntity(theme->GetCubeMesh());

		if (mMaterial)
			mOgreEntity->setMaterial(mMaterial);
		else
			mOgreEntity->setMaterial(theme->GetTestMaterial());

		mOgreEntity->setVisible(GetVisible());
		mOgreInner->attachObject(mOgreEntity);
	}
	else
		mOgreInner = nullptr;
}

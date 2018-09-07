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
	mOgreEntity(nullptr)
{
	InitializeOgre();
}

void Proxy::InitializeOgre()
{
	// TODO: Lock access to OgreInner and OgreEntity.

	auto sceneNode = GetSceneNode();

	auto theme = GetTheme();

	const auto defaultMesh = theme->GetCubeMesh();
	const auto defaultMaterial = theme->GetTestMaterial();

	mOgreInner = sceneNode->createChildSceneNode();
	mOgreInner->setScale(X(mScale), Y(mScale), Z(mScale));

	if (mMesh)
		mOgreEntity = mOgreInner->getCreator()->createEntity(mMesh);
	else if (defaultMesh)
		mOgreEntity = mOgreInner->getCreator()->createEntity(defaultMesh);

	if (mOgreEntity)
	{
		if (mMaterial)
			mOgreEntity->setMaterial(mMaterial);
		else if (defaultMaterial)
			mOgreEntity->setMaterial(defaultMaterial);

		mOgreInner->attachObject(mOgreEntity);
		mOgreEntity->setVisible(GetVisible());
	}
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

	auto theme = GetTheme();
	const auto defaultMesh = theme->GetCubeMesh();
	const auto defaultMaterial = theme->GetTestMaterial();

	{
		// TODO: static Entity::GetOgreSceneManager()
		auto sceneManager = GetSceneNode()->getCreator();

		if (mOgreEntity)
		{
			mOgreInner->detachObject(mOgreEntity);
			sceneManager->destroyMovableObject(mOgreEntity);
			mOgreEntity = nullptr;
		}

		if (mMesh)
			mOgreEntity = mOgreInner->getCreator()->createEntity(mMesh);
		else if (defaultMesh)
			mOgreEntity = mOgreInner->getCreator()->createEntity(defaultMesh);

		if (mOgreEntity)
		{
			if (mMaterial)
				mOgreEntity->setMaterial(mMaterial);
			else if (defaultMaterial)
				mOgreEntity->setMaterial(defaultMaterial);

			mOgreInner->attachObject(mOgreEntity);
			mOgreEntity->setVisible(GetVisible());
		}
	}
}

void Proxy::SetMaterial(const shared_ptr<Ogre::Material> &material)
{
	const auto defaultMaterial = GetTheme()->GetTestMaterial();

	mMaterial = material;

	if (mOgreEntity)
	{
		if (mMaterial)
			mOgreEntity->setMaterial(material);
		else if (defaultMaterial)
			mOgreEntity->setMaterial(defaultMaterial);
	}
}

void Proxy::HandleThemeChanged()
{
	auto theme = GetTheme();

	const auto defaultMesh = theme->GetCubeMesh();
	const auto defaultMaterial = theme->GetTestMaterial();

	if (!mMesh)
		SetMesh(mMesh);

	if (mOgreEntity && defaultMaterial && !mMaterial)
		mOgreEntity->setMaterial(defaultMaterial);
}

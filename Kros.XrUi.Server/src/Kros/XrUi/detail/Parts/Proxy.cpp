#include "Proxy.hpp"

#include <OgreEntity.h>
#include <OgreMesh.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Kros/XrUi/detail/Theme.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace Kros::Utils;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail::Parts;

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

	mIsPresentedEffectiveChangedConnection =
		AddEffectiveIsPresentedChangedHandler(bind(&Proxy::HandleEffectiveIsPresentedChanged, this, _1, _2));
}

void Proxy::InitializeOgre()
{
	auto sceneNode = GetSceneNode();

	auto theme = GetTheme();

	const auto defaultMesh = theme->GetCubeMesh();
	const auto defaultMaterial = theme->GetTestOgreMaterial();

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
		mOgreEntity->setVisible(GetEffectiveIsPresented());
	}
}

void Proxy::SetScale(const vec<double, 3> &scale)
{
	mScale = scale;

	GetOgreInnerSceneNode()->setScale(X(mScale), Y(mScale), Z(mScale));
}

void Proxy::SetMesh(const shared_ptr<Ogre::Mesh> &mesh)
{
	mMesh = mesh;

	auto theme = GetTheme();
	const auto defaultMesh = theme->GetCubeMesh();
	const auto defaultMaterial = theme->GetTestOgreMaterial();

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
			mOgreEntity->setVisible(GetEffectiveIsPresented());
		}

		UpdateClipBoxes();
	}
}

void Proxy::SetMaterial(const shared_ptr<Ogre::Material> &material)
{
	mMaterial = material;

	if (auto ogreEntity = GetOgreEntity())
	{
		if (mMaterial)
			ogreEntity->setMaterial(material);
		else if (const auto defaultMaterial = GetTheme()->GetTestOgreMaterial())
			ogreEntity->setMaterial(defaultMaterial);
	}
}

void Proxy::HandleThemeChanged()
{
	auto theme = GetTheme();

	const auto defaultMesh = theme->GetCubeMesh();
	const auto defaultMaterial = theme->GetTestOgreMaterial();

	if (!mMesh)
		SetMesh(mMesh);

	auto ogreEntity = GetOgreEntity();
	if (ogreEntity && defaultMaterial && !mMaterial)
		ogreEntity->setMaterial(defaultMaterial);
}

locked_ptr<Ogre::SceneNode> Proxy::GetOgreInnerSceneNode()
{
	return locked_ptr(GetSceneNode(), mOgreInner);
}

locked_ptr<Ogre::Entity> Proxy::GetOgreEntity()
{
	return locked_ptr(GetSceneNode(), mOgreEntity);
}

void Proxy::HandleEffectiveIsPresentedChanged(bool oldIsPresented, bool newIsPresented)
{
	if (mOgreEntity)
		mOgreEntity->setVisible(newIsPresented);
}

#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/vec_access.hpp>
#include <OgreSceneManager.h>

#include "Entity.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Xr;

Entity::Entity() :
	Entity("Unnamed Entity")
{
}

Entity::Entity(const string &name) :
	mParent(),
	mName(name),
	mSceneNode(nullptr)
{
}

Entity::~Entity()
{
}

weak_ptr<Entity> Entity::GetParent() const
{
	return mParent;
}

const unordered_set<shared_ptr<Entity>> &Entity::GetChildren() const
{
	return mChildren;
}

const string &Entity::GetName() const
{
	return mName;
}

const Pose &Entity::GetPose() const
{
	return mPose;
}

void Entity::SetParent(weak_ptr<Entity> parent)
{
	shared_ptr<Entity> oldParentSp = mParent.lock();
	shared_ptr<Entity> parentSp = parent.lock();

	if (oldParentSp != parentSp)
	{
		mParent = parent;

		if (oldParentSp)
			oldParentSp->RemoveChild(shared_from_this());

		if (parentSp)
			parentSp->AddChild(shared_from_this());

		UpdateSceneNodes();

		// TODO: Event.
	}
}

bool Entity::AddChild(std::shared_ptr<Entity> child)
{
	if (!mChildren.count(child))
	{
		mChildren.insert(child);
		child->SetParent(weak_from_this());

		// TODO: Event.
		return true;
	}
	else
		return false;
}

bool Entity::RemoveChild(shared_ptr<Entity> child)
{
	if (mChildren.erase(child) > 0)
	{
		child->SetParent(weak_ptr<Entity>());

		// TODO: Event.
		return true;
	}
	else
		return false;
}

void Entity::SetName(const string &name)
{
	mName = name;

	// TODO: Event.
}

void Entity::SetPose(const Pose &pose)
{
	mPose = pose;

	if (mSceneNode)
	{
		mSceneNode->setPosition(Ogre::Vector3(X(pose.Position), Y(pose.Position), Z(pose.Position)));
		mSceneNode->setOrientation(Ogre::Quaternion(S(pose.Orientation), X(pose.Orientation), Y(pose.Orientation), Z(pose.Orientation)));
	}

	// TODO: Event.
}

Ogre::SceneNode *Entity::GetSceneNode()
{
	return mSceneNode;
}

void Entity::UpdateSceneNode()
{
}

Ogre::SceneManager *Entity::GetSceneManager()
{
	return mSceneNode ? mSceneNode->getCreator() : nullptr;
}

void Entity::UpdateSceneNodes()
{
	shared_ptr<Entity> parent = mParent.lock();

	Ogre::SceneManager *sceneManagerOld = GetSceneManager();
	Ogre::SceneManager *sceneManagerNew = parent ? parent->GetSceneManager() : nullptr;

	if (sceneManagerOld == sceneManagerNew)
	{
		if (mSceneNode)
		{
			auto &&snParentOld = mSceneNode->getParentSceneNode();

			if (snParentOld)
				snParentOld->removeChild(mSceneNode);

			parent->mSceneNode->addChild(mSceneNode);
		}
	}
	else
	{
		if (mSceneNode)
		{
			mSceneNode->removeAndDestroyAllChildren();

			auto &&objectIter = mSceneNode->getAttachedObjectIterator();

			while (objectIter.hasMoreElements())
				sceneManagerOld->destroyMovableObject(objectIter.getNext());

			mSceneNode->detachAllObjects();

			auto &&snParent = mSceneNode->getParentSceneNode();

			if (snParent)
				snParent->removeChild(mSceneNode);

			sceneManagerOld->destroySceneNode(mSceneNode);
			mSceneNode = nullptr;
		}

		if (sceneManagerNew)
		{
			mSceneNode =
					parent->mSceneNode->createChildSceneNode
				(
					Ogre::Vector3(X(mPose.Position), Y(mPose.Position), Z(mPose.Position)),
					Ogre::Quaternion(S(mPose.Orientation), X(mPose.Orientation), Y(mPose.Orientation), Z(mPose.Orientation))
				);

			UpdateSceneNode();
		}

		for (auto &&child : mChildren)
			child->UpdateSceneNodes();
	}
}

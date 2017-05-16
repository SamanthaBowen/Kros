#include <OgreSceneManager.h>
#include "Entity.hpp"

using namespace std;
using namespace Unicorn::Xr;

Entity::Entity() :
	Entity("Unnamed Entity")
{
}

Entity::Entity(const string &name) :
	mParent(nullptr),
	mName(name),
	mSceneNode(nullptr)
{
}

Entity::~Entity()
{
}

Entity *Entity::GetParent() const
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

void Entity::SetParent(Entity *parent)
{
	if (mParent != parent)
	{
		Entity *oldParent = mParent;

		mParent = parent;

		if (oldParent)
			oldParent->RemoveChild(shared_from_this());

		if (parent)
			parent->AddChild(shared_from_this());

		UpdateSceneNodes();

		// TODO: Event.
	}
}

bool Entity::AddChild(std::shared_ptr<Entity> child)
{
	if (!mChildren.count(child))
	{
		mChildren.insert(child);
		child->SetParent(this);

		// TODO: Event.
		return true;
	}
	else
		return false;
}

bool Entity::RemoveChild(std::shared_ptr<Entity> child)
{
	if (mChildren.erase(child) > 0)
	{
		child->SetParent(nullptr);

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
		mSceneNode->setPosition(pose.X, pose.Y, pose.Z);
		mSceneNode->setOrientation(pose.Qw, pose.Qx, pose.Qy, pose.Qz);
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
	Ogre::SceneManager *sceneManagerOld = GetSceneManager();
	Ogre::SceneManager *sceneManagerNew = mParent ? mParent->GetSceneManager() : nullptr;

	if (sceneManagerOld == sceneManagerNew)
	{
		if (mSceneNode)
		{
			auto &&snParentOld = mSceneNode->getParentSceneNode();

			if (snParentOld)
				snParentOld->removeChild(mSceneNode);

			mParent->mSceneNode->addChild(mSceneNode);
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

			auto &&parent = mSceneNode->getParentSceneNode();

			if (parent)
				parent->removeChild(mSceneNode);

			sceneManagerOld->destroySceneNode(mSceneNode);
			mSceneNode = nullptr;
		}

		if (sceneManagerNew)
		{
			mSceneNode =
				mParent->mSceneNode->createChildSceneNode
				(
					Ogre::Vector3(mPose.X, mPose.Y, mPose.Z),
					Ogre::Quaternion(mPose.Qw, mPose.Qx, mPose.Qy, mPose.Qz)
				);

			UpdateSceneNode();
		}

		for (auto &&child : mChildren)
			child->UpdateSceneNodes();
	}
}

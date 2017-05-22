#include <limits>
#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/vec_access.hpp>
#include <OgreSceneManager.h>

#include "Entity.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;

Entity::Entity() :
	Entity("Unnamed Entity")
{
}

Entity::Entity(const string &name) :
	mParent(),
	mName(name),
	mBoundingBoxGesture
	(
		Pose(),
		numeric_limits<double>::infinity(),
		numeric_limits<double>::infinity(),
		numeric_limits<double>::infinity()
	),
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

std::weak_ptr<Root> Entity::GetRoot() const
{
	shared_ptr<Entity> parent = mParent.lock();

	if (parent)
	{
		if (auto &&parentRoot = dynamic_pointer_cast<Root>(parent))
			return parentRoot;
		else
			return parent->GetRoot();
	}
	else
		return weak_ptr<Root>();
}

void Entity::SetParent(weak_ptr<Entity> parent)
{
	weak_ptr<Entity> oldParent = mParent;
	shared_ptr<Entity> oldParentSp = oldParent.lock();
	shared_ptr<Entity> parentSp = parent.lock();

	if (oldParentSp != parentSp)
	{
		mParent = parent;

		if (oldParentSp)
			oldParentSp->RemoveChild(shared_from_this());

		if (parentSp)
			parentSp->AddChild(shared_from_this());

		UpdateSceneNodes();

		mParentChanged(oldParent, parent);
	}
}

const unordered_set<shared_ptr<Entity>> &Entity::GetChildren() const
{
	return mChildren;
}

bool Entity::AddChild(std::shared_ptr<Entity> child)
{
	if (!mChildren.count(child))
	{
		mChildren.insert(child);
		child->SetParent(weak_from_this());

		mChildAdded(child);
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

		mChildRemoved(child);
		return true;
	}
	else
		return false;
}

const string &Entity::GetName() const
{
	return mName;
}

void Entity::SetName(const string &name)
{
	if (mName != name)
	{
		string oldName = mName;
		mName = name;

		mNameChanged(oldName, mName);
	}
}

const Pose &Entity::GetPose() const
{
	return mPose;
}

void Entity::SetPose(const Pose &pose)
{
	Pose oldPose = exchange(mPose, pose);

	if (mSceneNode)
	{
		mSceneNode->setPosition(Ogre::Vector3(X(pose.Position), Y(pose.Position), Z(pose.Position)));
		mSceneNode->setOrientation(Ogre::Quaternion(S(pose.Orientation), X(pose.Orientation), Y(pose.Orientation), Z(pose.Orientation)));
	}

	mPoseChanged(oldPose, mPose);
}

const Box &Entity::GetGestureBoundingBox() const
{
	return mBoundingBoxGesture;
}

void Entity::SetGestureBoundingBox(const Box &box)
{
	Box oldBox = exchange(mBoundingBoxGesture, box);

	mBoundingBoxGestureChanged(oldBox, mBoundingBoxGesture);
}

void Entity::OnGestureMade(shared_ptr<Gesture> gesture)
{
}

void Entity::OnGestureUnmade(shared_ptr<Gesture> gesture)
{
}

void Entity::InjectGesture(shared_ptr<Gesture> gesture)
{
	if (!mGestureInfosByBase.count(gesture))
	{
		shared_ptr<Gesture> gestureLocal = gesture->RelativeTo(shared_from_this());

		if (gestureLocal)
		{
			mGestureInfosByBase[gesture].GestureLocal = gestureLocal;

			mGestureInfosByBase[gesture].UpdatedConnection =
				gestureLocal->AddUpdatedHandler
				(
					[this, gesture]()
					{
						InjectGesture(gesture);
					}
				);

			mGestureInfosByBase[gesture].UnmadeConnection =
				gestureLocal->AddUnmadeHandler
				(
					[this, gesture]()
					{
						mGestureInfosByBase.erase(gesture);
						OnGestureUnmade(gesture);
					}
				);

			OnGestureMade(gestureLocal);
			InjectGesturePropogate(gestureLocal);
		}
	}
	else
		InjectGesturePropogate(mGestureInfosByBase[gesture].GestureLocal);
}

void Entity::InjectGesturePropogate(shared_ptr<Gesture> gestureLocal)
{
	for (auto &&child : GetChildren())
		child->InjectGesture(gestureLocal);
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

#include "Entity.hpp"

#include <limits>

#include <boost/qvm/mat_operations.hpp>
#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/vec_access.hpp>

#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Root.hpp"
#include "XrSession.hpp"
#include "detail/ClipNode.hpp"
#include "detail/Theme.hpp"
#include "Flow/ContentFlow.hpp"
#include "Gestures/Gesture.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;

Entity::Entity() :
	Entity("Unnamed Entity")
{
}

namespace
{
	constexpr auto zeroLength = Geometry::Length::from_value(0);
	constexpr auto infLength = Geometry::Length::from_value(numeric_limits<double>::infinity());
}

Entity::Entity(const utf8 &name) :
	mParent(),
	mName(name),
	mVisibleSpecified(true),
	mVisibleGlobal(true),
	mIsClipped(false),
	mBoundingBoxGesture
	(
		Pose(),
		infLength, infLength, infLength
	),
	mBoundingBoxClip
	(
		Pose(),
		zeroLength, zeroLength, zeroLength
	),
	mClipNode(nullptr),
	mSceneNode(XrSession::GetInstance().GetOgreSceneManager()->createSceneNode())
{
	// TODO: Is this needed?
	{
		const auto sceneNode = GetSceneNode();

		sceneNode->setPosition(0, 0, 0);
		sceneNode->setOrientation(Ogre::Quaternion(1.0, 0.0, 0.0, 0.0));
	}
}

Entity::~Entity()
{
	// We need to make a copy of the children set to prevent modification of an iterated collection.
	const auto children = mChildren;

	// This will disconnect the child's event connections to prevent a crash.
	for (const auto child : children)
	{
		child->SetParentInternal(this, nullptr);

		// TODO: Event stuff is wrong because we shouldn't pass a pointer of a destructing object.
		child->mParentChanged(nullptr, nullptr);
	}

	if (mIsClipped)
		delete mClipNode;

	{
		const auto sceneNode = GetSceneNode();
		const auto sceneManager = sceneNode->getCreator();

		// Destroy and remove all attached Ogre objects.
		auto &&objectIter = sceneNode->getAttachedObjectIterator();
		while (objectIter.hasMoreElements())
			sceneManager->destroyMovableObject(objectIter.getNext());
		sceneNode->detachAllObjects();

		// Remove, but don't destory all children, since the child Unicorn Entities still assume that their OGRE scene nodes are valid.
		sceneNode->removeAllChildren();

		sceneManager->destroySceneNode(sceneNode.get());
	}
}

shared_ptr<Entity> Entity::GetParent() const
{
	return mParent.lock();
}

std::shared_ptr<Root> Entity::GetRoot()
{
	shared_ptr<Entity> entity = shared_from_this();

	if (entity)
	{
		if (auto &&entityRoot = dynamic_pointer_cast<Root>(entity))
			return entityRoot;
		else if (shared_ptr<Entity> parent = entity->GetParent())
			return parent->GetRoot();
	}

	return nullptr;
}

void Entity::SetParent(shared_ptr<Entity> parent)
{
	shared_ptr<Entity> oldParent = mParent.lock();

	if (oldParent != parent)
	{
		SetParentInternal(oldParent.get(), parent);
		mParentChanged(oldParent, parent);
	}
}

void Entity::SetParentInternal(Entity *oldParent, const shared_ptr<Entity> &newParent)
{
	const auto keepAlive = shared_from_this();

	const auto oldAbsolutePose = GetAbsolutePose();

	mParent = newParent;

	InvalidateAbsolutePoseCache();

	// Set Clip Node before any events have a chance to trigger.
	bool clipUpdateNeeded = false;
	if (mIsClipped)
		mClipNode->SetParent(newParent ? newParent->mClipNode : nullptr);
	else
	{
		const auto oldClipNode = mClipNode;
		mClipNode = (newParent ? newParent->mClipNode : nullptr);
		clipUpdateNeeded = (mClipNode != oldClipNode);
	}

	if (oldParent)
	{
		mVisibleGlobal = mVisibleSpecified;
		mParentAbsolutePoseChangedConnection.disconnect();
		mParentThemeChangedConnection.disconnect();
		oldParent->RemoveChild(shared_from_this());
	}

	if (newParent)
	{
		mVisibleGlobal = newParent->mVisibleGlobal && mVisibleSpecified;
		newParent->AddChild(shared_from_this());
		mParentThemeChangedConnection = newParent->AddThemeChangedHandler([this]() { OnThemeChanged(); });

		mParentAbsolutePoseChangedConnection =
			newParent->AddAbsolutePoseChangedHandler
			(
				[this](auto &&po, auto &&pn)
				{
					InvalidateAbsolutePoseCache();
					OnAbsolutePoseChanged(po.OffsetBy(mPose), UpdateAbsolutePoseCache(pn.OffsetBy(mPose)));
				}
			);
	}

	// Reparent Ogre scene node.
	{
		const auto sceneNode = GetSceneNode();
		const auto parentSceneNodeOld = sceneNode->getParentSceneNode();

		if (parentSceneNodeOld)
			parentSceneNodeOld->removeChild(sceneNode.get());

		if (newParent)
			newParent->GetSceneNode()->addChild(sceneNode.get());
	}

	// Update cliping.
	if (clipUpdateNeeded)
		UpdateClipBoxes();

	// TODO: Part of this function might have code redundant with the visibility calculation code earlier in this function.
	UpdateVisibile();

	OnAbsolutePoseChanged(oldAbsolutePose, GetAbsolutePose());
	OnThemeChanged();
}

void Entity::AddChildImpl(std::shared_ptr<Entity> child)
{
	if (!mChildren.count(child))
	{
		mChildren.insert(child);
		child->SetParent(shared_from_this());

		mChildAdded(child);
	}
}

bool Entity::RemoveChild(shared_ptr<Entity> child)
{
	if (mChildren.erase(child) > 0)
	{
		child->SetParent(nullptr);

		mChildRemoved(child);
		return true;
	}
	else
		return false;
}

void Entity::SetName(const utf8 &name)
{
	if (mName != name)
	{
		utf8 oldName = mName;
		mName = name;

		mNameChanged(oldName, mName);
	}
}

void Entity::SetPose(const Pose &pose)
{
	// TODO: Consider only triggering event if newPose != oldPose.

	Pose oldPose = exchange(mPose, pose);
	const Pose &newPose = mPose;
	const auto newPositionInMeters = newPose.GetPositionInMeters();

	{
		const auto sceneNode = GetSceneNode();

		sceneNode->setPosition(Ogre::Vector3(X(newPositionInMeters), Y(newPositionInMeters), Z(newPositionInMeters)));
		sceneNode->setOrientation(Ogre::Quaternion(S(pose.Orientation), X(pose.Orientation), Y(pose.Orientation), Z(pose.Orientation)));
	}

	mPoseChanged(oldPose, newPose);

	InvalidateAbsolutePoseCache();

	if (const auto &parent = mParent.lock())
	{
		auto parentAbsPose = parent->GetAbsolutePose();

		OnAbsolutePoseChanged(parentAbsPose.OffsetBy(oldPose), UpdateAbsolutePoseCache(parentAbsPose.OffsetBy(newPose)));
	}
	else
		OnAbsolutePoseChanged(oldPose, UpdateAbsolutePoseCache(newPose));
}

void Entity::InvalidateAbsolutePoseCache()
{
	mAbsolutePoseCache = nullopt;
	InvalidateAbsoluteGestureBoundingBoxCache();
}

const Pose &Entity::UpdateAbsolutePoseCache(const Pose &absolutePose)
{
	mAbsolutePoseCache = absolutePose;
	return absolutePose;
}

Pose Entity::GetAbsolutePose() const
{
	if (!mAbsolutePoseCache)
	{
		if (auto parent = mParent.lock())
			mAbsolutePoseCache = parent->GetAbsolutePose().OffsetBy(mPose);
		else
			mAbsolutePoseCache = mPose;
	}

	return *mAbsolutePoseCache;
}

void Entity::OnAbsolutePoseChanged(const Pose &oldAbsolutePose, const Pose &newAbsolutePose)
{
	if (mIsClipped)
	{
		const auto &clipBox = GetClipBoundingBox();

		mClipNode->SetBox(Box(newAbsolutePose.OffsetBy(clipBox.Pose), clipBox.Size));
	}

	mAbsolutePoseChanged(oldAbsolutePose, newAbsolutePose);
}

vec<Length, 3> Entity::GetAbsolutePosition() const
{
	/*
	if (auto parent = mParent.lock())
	{
		vec<double, 4> position;
		XYZ(position) = mPose.GetPositionInMeters();
		W(position) = 1;

		return vec<double, 3>(XYZ(parent->GetSelfToWorldTransformationMatrix() * position)) * boost::units::si::meters;
	}
	else
		return mPose.Position;
	*/
	return GetAbsolutePose().Position;
}

quat<double> Entity::GetAbsoluteOrientation() const
{
	/*
	if (auto parent = mParent.lock())
		return parent->GetAbsoluteOrientation() * mPose.Orientation;
	else
		return mPose.Orientation;
	*/
	return GetAbsolutePose().Orientation;
}

void Entity::SetAbsoluteOrientation(const quat<double> &orientation)
{
	if (auto parent = mParent.lock())
		SetOrientation(inverse(parent->GetAbsoluteOrientation()) * orientation);
	else
		SetOrientation(orientation);
}

mat<double, 4, 4> Entity::GetSelfToWorldTransformationMatrix() const
{
	if (auto parent = mParent.lock())
		return parent->GetSelfToWorldTransformationMatrix() * mPose.GetSelfToParentTransformationMatrix();
	else
		return mPose.GetSelfToParentTransformationMatrix();
}

mat<double, 4, 4> Entity::GetWorldToSelfTransformationMatrix() const
{
	if (auto parent = mParent.lock())
		return mPose.GetParentToSelfTransformationMatrix() * parent->GetWorldToSelfTransformationMatrix();
	else
		return mPose.GetParentToSelfTransformationMatrix();
}

bool Entity::GetVisible() const
{
	return mVisibleGlobal;
}

bool Entity::GetSpecifiedVisible() const
{
	return mVisibleSpecified;
}

void Entity::SetSpecifiedVisible(bool visible)
{
	if (mVisibleSpecified != visible)
	{
		bool old = exchange(mVisibleSpecified, visible);

		UpdateVisibile();
		mVisibleChanged(old, mVisibleSpecified);
	}
}

void Entity::UpdateVisibile()
{
	if (auto &&parentSp = GetParent())
		mVisibleGlobal = parentSp->mVisibleGlobal && mVisibleSpecified;
	else
		mVisibleGlobal = mVisibleSpecified;

	{
		const auto sceneNode = GetSceneNode();

		sceneNode->setVisible(mVisibleGlobal);

		for (auto &&child : mChildren)
			child->UpdateVisibile();
	}
}

namespace
{
	inline ContentFlow Calcuate(const Entity &entity, optional<ContentFlow> flow)
	{
		// TODO: Use Culture and don't just assume LtrTtb.

		if (flow)
		{
			auto flowC = *flow;

			if (flowC.Orientation == ContentOrientation::Auto)
				flowC.Orientation = ContentOrientation::Horizontal;

			switch (flowC.Orientation)
			{
				case ContentOrientation::Horizontal:
					if (flowC.PrimaryLinearDirection == ContentLinearDirection::Auto)
						flowC.PrimaryLinearDirection = ContentLinearDirection::Increasing;
					if (flowC.SecondaryLinearDirection == ContentLinearDirection::Auto)
						flowC.SecondaryLinearDirection = ContentLinearDirection::Decreasing;
					break;
				case ContentOrientation::Vertical:
					if (flowC.PrimaryLinearDirection == ContentLinearDirection::Auto)
						flowC.PrimaryLinearDirection = ContentLinearDirection::Decreasing;
					if (flowC.SecondaryLinearDirection == ContentLinearDirection::Auto)
						flowC.SecondaryLinearDirection = ContentLinearDirection::Increasing;
					break;
				case ContentOrientation::Auto:
					break;
			}

			return flowC;
		}
		else if (auto parent = entity.GetParent())
			return parent->GetFlow();
		else
			return ContentFlow::LtrTtb;
	}
}

ContentFlow Entity::GetFlow() const
{
	return Calcuate(*this, GetSpecifiedFlow());
}

optional<Flow::ContentFlow> Entity::GetSpecifiedFlow() const
{
	return nullopt;
}

void Entity::OnSpecifiedFlowChange(const optional<ContentFlow> &oldFlow, const optional<ContentFlow> &newFlow)
{
	OnFlowChanged(Calcuate(*this, oldFlow), Calcuate(*this, newFlow));
}

void Entity::OnFlowChanged(const ContentFlow &oldFlow, const ContentFlow &newFlow)
{
	for (auto &&child : mChildren)
	{
		auto childFlow = child->GetSpecifiedFlow();

		if (!childFlow)
			child->OnFlowChanged(oldFlow, newFlow);
	}

	HandleFlowChanged(oldFlow, newFlow);
	mFlowChanged(oldFlow, newFlow);
}

bool Entity::GetIsClipped() const
{
	return mIsClipped;
}

void Entity::SetIsClipped(bool isClipped)
{
	const auto oldIsClipped = exchange(mIsClipped, isClipped);

	// This check is not just helpful to avoid unnecessary event triggers;
	// it is critical to avoid leaking screwing up the Clip Node list.
	if (oldIsClipped != mIsClipped)
	{
		if (mIsClipped)
		{
			const auto &clipBox = GetClipBoundingBox();

			mClipNode = new ClipNode(mClipNode, Box(GetAbsolutePose().OffsetBy(clipBox.Pose), clipBox.Size));
		}
		else
			delete exchange(mClipNode, mClipNode->GetParent());

		UpdateClipBoxes();

		mIsClippedChanged(oldIsClipped, isClipped);
	}
}

Box Entity::GetGestureBoundingBox() const
{
	return mBoundingBoxGesture;
}

void Entity::SetGestureBoundingBox(const Box &box)
{
	Box oldBox = exchange(mBoundingBoxGesture, box);

	InvalidateAbsoluteGestureBoundingBoxCache();

	mBoundingBoxGestureChanged(oldBox, mBoundingBoxGesture);
}

void Entity::InvalidateAbsoluteGestureBoundingBoxCache()
{
	mAbsoluteBoundingBoxGestureCache = nullopt;
}

Geometry::Box Entity::GetAbsoluteGestureBoundingBox() const
{
	if (!mAbsoluteBoundingBoxGestureCache)
		mAbsoluteBoundingBoxGestureCache = Box(GetAbsolutePose().OffsetBy(mBoundingBoxGesture.Pose), mBoundingBoxGesture.Size);

	return *mAbsoluteBoundingBoxGestureCache;
}

Box Entity::GetClipBoundingBox() const
{
	return mBoundingBoxClip;
}

void Entity::SetClipBoundingBox(const Box &box)
{
	Box oldBox = exchange(mBoundingBoxClip, box);

	if (mIsClipped)
		mClipNode->SetBox(Box(GetAbsolutePose().OffsetBy(mBoundingBoxClip.Pose), mBoundingBoxClip.Size));

	mBoundingBoxClipChanged(oldBox, mBoundingBoxClip);
}

bool Entity::GetPointingTargetable() const
{
	return false;
}

bool Entity::GetTouchTargetable() const
{
	return false;
}

bool Entity::GetGrabTargetable() const
{
	return false;
}

bool Entity::GetPushTargetable() const
{
	return false;
}

void Entity::InjectGesture(shared_ptr<Gesture> gesture)
{
	if (gesture->GetIsMade())
		gesture->InjectInto(shared_from_this());
}

void Entity::OnTargetedByGesture(shared_ptr<Gesture> gesture)
{
}

void Entity::OnUntargetedByGesture(shared_ptr<Gesture> gesture)
{
}

const Theme *Entity::GetTheme() const
{
	shared_ptr<const Entity> entity = shared_from_this();
	shared_ptr<const Root> root = nullptr;

	while (entity)
	{
		root = dynamic_pointer_cast<const Root>(entity);

		if (root)
			break;

		entity = entity->mParent.lock();
	}

	if (root)
		return &(root->GetTheme());
	else
		return &(Theme::GetFallbackTheme());
}

void Entity::OnThemeChanged()
{
	HandleThemeChanged();
	mThemeChanged();
}

locked_ptr<Ogre::SceneNode> Entity::GetSceneNode()
{
	// TODO: Should we be using a GetOgreMutex function?
	return locked_ptr(mSceneNode, XrSession::GetInstance().mOgreMutex);
}

locked_ptr<const Ogre::SceneNode> Entity::GetSceneNode() const
{
	// TODO: Should we be using a GetOgreMutex function?
	return locked_ptr((const Ogre::SceneNode *)(mSceneNode), XrSession::GetInstance().mOgreMutex);
}

namespace
{
	void UpdateClipBoxesImpl(Ogre::Renderable *renderable, const ClipNode *clip)
	{
		if (clip)
			renderable->getUserObjectBindings().setUserAny("Unicorn_ClipNode", Ogre::Any(clip));
		else
			renderable->getUserObjectBindings().eraseUserAny("Unicorn_ClipNode");
	}

	class ClipBoxUpdaterRenderableVisitor :
		public Ogre::Renderable::Visitor
	{
		private:
			const ClipNode *mClip;
		public:
			inline explicit ClipBoxUpdaterRenderableVisitor(const ClipNode *clip) :
				mClip(clip)
			{
			}

			inline virtual void visit(Ogre::Renderable *rend, uint16_t lodIndex, bool isDebug, Ogre::Any *any) override
			{
				UpdateClipBoxesImpl(rend, mClip);
			}
	};

	void UpdateClipBoxesImpl(Ogre::MovableObject *object, const ClipNode *clip)
	{
		ClipBoxUpdaterRenderableVisitor visitor(clip);

		object->visitRenderables(&visitor);
	}

	void UpdateClipBoxesImpl(Ogre::Node *node, const ClipNode *clip)
	{
		if (auto sceneNode = dynamic_cast<Ogre::SceneNode*>(node))
		{
			for (auto objItr = sceneNode->getAttachedObjectIterator(); objItr.hasMoreElements(); objItr.moveNext())
				UpdateClipBoxesImpl(*objItr.current(), clip);
		}

		for (auto nodeItr = node->getChildIterator(); nodeItr.hasMoreElements(); nodeItr.moveNext())
			UpdateClipBoxesImpl(*nodeItr.current(), clip);
	}
}

void Entity::UpdateClipBoxes()
{
	// This function should only be called when IsClipped is changed.

	UpdateClipBoxesImpl(GetSceneNode().get(), mClipNode);

	for (const auto &child : mChildren)
	{
		if (child->mIsClipped)
			child->mClipNode->SetParent(mClipNode);
		else
		{
			child->mClipNode = mClipNode;
			child->UpdateClipBoxes();
		}
	}
}

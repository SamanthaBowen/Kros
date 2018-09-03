#include "Entity.hpp"

#include <limits>

#include <boost/qvm/mat_operations.hpp>
#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/vec_access.hpp>

#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Root.hpp"
#include "detail/ClipNode.hpp"
#include "detail/Theme.hpp"
#include "Flow/ContentFlow.hpp"
#include "Gestures/Gesture.hpp"

using namespace std;

using namespace boost::qvm;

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
	mSceneNode(nullptr)
{
}

Entity::~Entity()
{
	// This will disconnect the child's event connections to prevent a crash.
	for (auto &&child : mChildren)
		child->SetParent(nullptr);

	if (mIsClipped)
		delete mClipNode;
}

XrSession *Entity::GetSession() const
{
	if (auto parent = GetParent())
		return parent->GetSession();
	else
		return nullptr;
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
		mParent = parent;

		// Set Clip Node before any events have a chance to trigger.
		if (mIsClipped)
		{
			mClipNode->SetParent(parent ? parent->mClipNode : nullptr);
			UpdateClipBoxes();
		}
		else
			mClipNode = (parent ? parent->mClipNode : nullptr);

		if (oldParent)
		{
			mVisibleGlobal = true;
			mParentAbsolutePoseChangedConnection.disconnect();
			mParentThemeChangedConnection.disconnect();
			oldParent->RemoveChild(shared_from_this());
		}

		if (parent)
		{
			mVisibleGlobal = parent->mVisibleGlobal && mVisibleSpecified;
			parent->AddChild(shared_from_this());
			mParentThemeChangedConnection = parent->AddThemeChangedHandler([this]() { OnThemeChanged(); });

			mParentAbsolutePoseChangedConnection =
				parent->AddAbsolutePoseChangedHandler
				(
					[this](auto &&po, auto &&pn)
					{
						OnAbsolutePoseChanged(po.OffsetBy(mPose), pn.OffsetBy(mPose));
					}
				);
		}

		UpdateSceneNodes();

		mParentChanged(oldParent, parent);
		OnThemeChanged();
	}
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

	if (mSceneNode)
	{
		const auto positionInMeters = pose.GetPositionInMeters();

		mSceneNode->setPosition(Ogre::Vector3(X(positionInMeters), Y(positionInMeters), Z(positionInMeters)));
		mSceneNode->setOrientation(Ogre::Quaternion(S(pose.Orientation), X(pose.Orientation), Y(pose.Orientation), Z(pose.Orientation)));
	}

	mPoseChanged(oldPose, newPose);

	if (const auto &parent = mParent.lock())
	{
		auto parentAbsPose = parent->GetAbsolutePose();

		OnAbsolutePoseChanged(parentAbsPose.OffsetBy(oldPose), parentAbsPose.OffsetBy(newPose));
	}
	else
		OnAbsolutePoseChanged(oldPose, newPose);
}

Pose Entity::GetAbsolutePose() const
{
	if (auto parent = mParent.lock())
	{
		return parent->GetAbsolutePose().OffsetBy(mPose);
	}
	else
		return mPose;
}

void Entity::OnAbsolutePoseChanged(const Pose &oldAbsolutePose, const Pose &newAbsolutePose)
{
	if (mIsClipped)
	{
		const auto &clipBox = GetClipBoundingBox();

		mClipNode->SetBox(Box(newAbsolutePose.OffsetBy(clipBox.Pose), clipBox.Size));
		UpdateClipBoxes();
	}

	mAbsolutePoseChanged(oldAbsolutePose, newAbsolutePose);
}

vec<Length, 3> Entity::GetAbsolutePosition() const
{
	if (auto parent = mParent.lock())
	{
		vec<double, 4> position;
		XYZ(position) = mPose.GetPositionInMeters();
		W(position) = 1;

		return vec<double, 3>(XYZ(parent->GetSelfToWorldTransformationMatrix() * position)) * boost::units::si::meters;
	}
	else
		return mPose.Position;
}

quat<double> Entity::GetAbsoluteOrientation() const
{
	if (auto parent = mParent.lock())
		return parent->GetAbsoluteOrientation() * mPose.Orientation;
	else
		return mPose.Orientation;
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

	if (mSceneNode)
	{
		if (mVisibleGlobal)
		{
			mSceneNode->setVisible(true);

			for (auto &&child : mChildren)
			{
				if (child->mSceneNode)
					child->UpdateVisibile();
			}
		}
		else
			mSceneNode->setVisible(false);
	}
}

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
			UpdateClipBoxes();
		}
		else
			delete exchange(mClipNode, mClipNode->GetParent());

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

	mBoundingBoxGestureChanged(oldBox, mBoundingBoxGesture);
}

Box Entity::GetClipBoundingBox() const
{
	return mBoundingBoxClip;
}

void Entity::SetClipBoundingBox(const Box &box)
{
	Box oldBox = exchange(mBoundingBoxClip, box);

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
	if (gesture->GetMade())
		gesture->Propogate(shared_from_this());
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

Ogre::SceneNode *Entity::GetSceneNode()
{
	return mSceneNode;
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
			UpdateVisibile();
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
			InvalidateSceneNodes();
		}

		if (sceneManagerNew)
		{
			const auto positionInMeters = mPose.GetPositionInMeters();

			mSceneNode =
				parent->mSceneNode->createChildSceneNode
				(
					Ogre::Vector3(X(positionInMeters), Y(positionInMeters), Z(positionInMeters)),
					Ogre::Quaternion(S(mPose.Orientation), X(mPose.Orientation), Y(mPose.Orientation), Z(mPose.Orientation))
				);

			HandleSceneChanged();
			UpdateVisibile();
		}
		else
		{
			mSceneNode = nullptr;
			HandleSceneChanged();
		}

		for (auto &&child : mChildren)
			child->UpdateSceneNodes();
	}
}

void Entity::InvalidateSceneNodes()
{
	mSceneNode = nullptr;

	for (auto &&child : mChildren)
	{
		child->InvalidateSceneNodes();
		child->HandleSceneChanged();
	}
}

namespace
{
	void UpdateClipBoxesImpl(Ogre::Renderable *renderable, const ClipNode *clip)
	{
		// TODO: No need to UpdateClipBoxes unless IsClipped is changed somehow.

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
	// This function should only be called when IsClipped is true.

	if (mSceneNode)
		UpdateClipBoxesImpl(mSceneNode, mClipNode);
}

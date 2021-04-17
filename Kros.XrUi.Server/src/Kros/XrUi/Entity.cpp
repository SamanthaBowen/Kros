#define BOOST_BIND_NO_PLACEHOLDERS

#include "Entity.hpp"

#include <limits>

#include <boost/qvm/mat_operations.hpp>
#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/vec_access.hpp>

#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Root.hpp"
#include "XrUiSession.hpp"
#include "detail/ClipNode.hpp"
#include "detail/OgreConvert.hpp"
#include "detail/Theme.hpp"
#include "detail/Parts/WireCube.hpp"
#include "Styling/SolidColorMaterial.hpp"
#include "Gestures/Gesture.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::signals2;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Styling;

Entity::Entity() :
	Entity("Unnamed Entity")
{
}

namespace
{
	constexpr auto zeroLength = Length::from_value(0);
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());
}

Entity::Entity(const utf8 &name) :
	Entity(utf8(name))
{
}

Entity::Entity(utf8 &&name) :
	mParent(nullptr),
	mName(move(name)),
	mIsPresentedSpecified(true),
	mIsPresentedEffective(false),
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
	mSceneNode(XrUiSession::GetInstance().GetOgreSceneManager()->createSceneNode())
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
	SetParent(nullptr);

	// We need to make a copy of the children set to prevent modification of an iterated collection.
	const auto children = mChildren;

	// This will disconnect the child's event connections to prevent a crash.
	for (const auto child : children)
	{
		RemoveChild(child);
	}

	if (mIsClipped)
		delete mClipNode;

	{
		const auto sceneNode = GetSceneNode();
		const auto sceneManager = sceneNode->getCreator();

		// Destroy and remove all attached Ogre objects.
		for (const auto &obj : sceneNode->getAttachedObjects())
			sceneManager->destroyMovableObject(obj);
		sceneNode->detachAllObjects();

		// Remove, but don't destory all children, since the child Kros Entities still assume that their OGRE scene nodes are valid.
		sceneNode->removeAllChildren();

		sceneManager->destroySceneNode(sceneNode.get());
	}

	mDestroyed();
}

Entity *Entity::GetParent() const
{
	return mParent;
}

bool Entity::GetIsRoot() const
{
	return this == GetRoot();
}

Root *Entity::GetRoot()
{
	if (const auto root = dynamic_cast<Root*>(this))
		return root;
	else if (mParent)
		return mParent->GetRoot();
	else
		return nullptr;
}

const Root *Entity::GetRoot() const
{
	if (const auto root = dynamic_cast<const Root *>(this))
		return root;
	else if (mParent)
		return mParent->GetRoot();
	else
		return nullptr;
}

void Entity::SetParent(Entity *newParent)
{
	const auto oldParent = exchange(mParent, newParent);

	// TODO: Support keep alive with unique_ptr.
	const auto keepAlive =
		oldParent ?
			(oldParent->mChildrenShared.count(this) ? oldParent->mChildrenShared.at(this) : nullptr) :
			nullptr;

	UpdateSpace();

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
		mParentRootChangedConnection.disconnect();
		mParentThemeChangedConnection.disconnect();
		oldParent->RemoveChild(this);
	}

	if (newParent)
	{
		newParent->AddChild(this);
		mParentRootChangedConnection = newParent->AddRootChangedHandler(bind(&Entity::OnRootChanged, this, _1, _2));
		mParentThemeChangedConnection = newParent->AddThemeChangedHandler(bind(&Entity::OnThemeChanged, this));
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

	UpdateEffectiveIsPresented();

	// TODO: Public events related to UpdateSpace are triggered before EffectiveStyle is updated. This might cause a bug.
	UpdateEffectiveStyle();

	OnParentChanged(oldParent, newParent);

	const auto oldRoot = oldParent ? oldParent->GetRoot() : nullptr;
	const auto newRoot = newParent ? newParent->GetRoot() : nullptr;

	if (oldRoot != newRoot)
		OnRootChanged(oldRoot, newRoot);

	OnThemeChanged();
}

void Entity::OnParentChanged(Entity *oldParent, Entity *newParent)
{
	HandleParentChanged(oldParent, newParent);
	mParentChanged(oldParent, newParent);
}

void Entity::OnRootChanged(Root *oldRoot, Root *newRoot)
{
	HandleRootChanged(oldRoot, newRoot);
	mRootChanged(oldRoot, newRoot);
}

const unordered_set<Entity*> &Entity::GetGestureEnterableChildren(bool gestureContactsParent) const
{
	if (gestureContactsParent)
		return mChildren;
	else
		return mChildrenProtruding;
}

void Entity::AddChild(unique_ptr<Entity> child)
{
	AddChildImpl(move(child));
}

void Entity::AddProtrudingChild(Entity *child)
{
	AddChild(child);
	mChildrenProtruding.insert(child);
}

void Entity::AddChildImpl(Entity *child)
{
	if (!mChildren.count(child))
	{
		mChildren.insert(child);
		child->SetParent(this);

		mChildAdded(child);
	}
}

void Entity::AddChildImpl(shared_ptr<Entity> child)
{
	mChildrenShared.emplace(child.get(), child);

	AddChildImpl(child.get());
}

void Entity::AddChildImpl(unique_ptr<Entity> &&child)
{
	// TODO: Have a mChildrenUniqueOwned?
	AddChildImpl(shared_ptr<Entity>(child.release()));
}

bool Entity::RemoveChild(Entity *child)
{
	if (mChildren.erase(child) > 0)
	{
		mChildrenProtruding.erase(child);
		child->SetParent(nullptr);
		mChildRemoved(child);

		// If child was held by shared_ptr, keep it active until we are done with it.
		mChildrenShared.erase(child);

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

Space Entity::GetSpace() const
{
	if (auto spaceOrigin = mSpaceOrigin.lock())
		return spaceOrigin;
	else
	{
		// TODO: Don't cache Space? Allow tracking velocity?
		spaceOrigin = make_shared<SpaceOrigin>();
		mSpaceOrigin = spaceOrigin;

		if (mParent)
			spaceOrigin->Update(mParent->GetSpace(), SpaceRelation::GetStaticRelation(mPose));

		return spaceOrigin;
	}
}

void Entity::UpdateSpace()
{
	if (const auto spaceOrigin = mSpaceOrigin.lock())
	{
		if (mParent)
			spaceOrigin->Update(mParent->GetSpace(), SpaceRelation::GetStaticRelation(mPose));
		else
			spaceOrigin->UpdateNull();
	}
}

void Entity::SetPose(Pose pose)
{
	// TODO: Consider only triggering event if newPose != oldPose.

	if
	(
		isnan(X(pose.Position).value()) or
		isnan(Y(pose.Position).value()) or
		isnan(Z(pose.Position).value()) or
		isnan(S(pose.Orientation)) or
		isnan(X(pose.Orientation)) or
		isnan(Y(pose.Orientation)) or
		isnan(Z(pose.Orientation))
	)
		throw invalid_argument("Pose can not have a nonnumber (i.e. NaN) component.");

	Pose oldPose = exchange(mPose, pose);
	const Pose &newPose = mPose;

	{
		const auto sceneNode = GetSceneNode();

		sceneNode->setPosition(ToOgre(newPose.Position));
		sceneNode->setOrientation(ToOgre(pose.Orientation));
	}

	UpdateSpace();

	// TODO: Since an event handler may destroy this Entity, the events should be unified via GetSpace.
	// HACK: For now though, we're going to check and see if the Entity got destroyed in between events.

	bool thisIsDestroyed = false;
	boost::signals2::scoped_connection thisDestroyedConnection = AddDestroyedHandler([&thisIsDestroyed]() { thisIsDestroyed = true; });

	mPoseChanged(oldPose, newPose);

	thisDestroyedConnection.disconnect();
	if (thisIsDestroyed)
		return;
}

Pose Entity::GetAbsolutePose() const
{
	// We just check absolutePoseChanged to see if mAbsolutePoseCache is valid.
	const auto absolutePoseChanged = mAbsolutePoseChanged.lock();

	if (!mAbsolutePoseCache or !absolutePoseChanged)
	{
		if (mParent)
			mAbsolutePoseCache = mParent->GetAbsolutePose().OffsetBy(mPose);
		else
			mAbsolutePoseCache = mPose;
	}

	return *mAbsolutePoseCache;
}

shared_ptr<signal<void (const Pose &, const Pose &)>> Entity::GetAbsolutePoseChangedEvent()
{
	if (auto absolutePoseChanged = mAbsolutePoseChanged.lock())
		return absolutePoseChanged;

	struct EventInfo
	{
		signal<void (const Pose &, const Pose &)> Event;
		scoped_connection ParentChangedConnection;
		scoped_connection ParentAbsPoseChangedConnection;
		scoped_connection PoseConnection;
	};

	auto eventInfoSp = make_shared<EventInfo>();
	const auto eventInfo = eventInfoSp.get();
	eventInfo->ParentChangedConnection =
		AddParentChangedHandler
		(
			[this, eventInfo](const auto oldParent, const auto newParent)
			{
				if (newParent)
				{
					eventInfo->ParentAbsPoseChangedConnection =
						newParent->AddAbsolutePoseChangedHandler
						(
							[this, eventInfo](const auto &oldParentAbsPose, const auto &newParentAbsPose)
							{
								const auto pose = GetPose();

								mAbsolutePoseCache = newParentAbsPose.OffsetBy(pose);
								return eventInfo->Event(oldParentAbsPose.OffsetBy(pose), *mAbsolutePoseCache);
							}
						);
				}
				else
					eventInfo->ParentAbsPoseChangedConnection.disconnect();

				const auto oldParentAbsPose = oldParent ? oldParent->GetAbsolutePose() : Pose();
				const auto newParentAbsPose = newParent ? newParent->GetAbsolutePose() : Pose();
				const auto pose = GetPose();

				mAbsolutePoseCache = newParentAbsPose.OffsetBy(pose);
				return eventInfo->Event(oldParentAbsPose.OffsetBy(pose), *mAbsolutePoseCache);
			}
		);
	eventInfo->PoseConnection =
		AddPoseChangedHandler
		(
			[this, eventInfo](const auto &oldPose, const auto &newPose)
			{
				const auto parent = GetParent();
				const auto parentAbsPose = parent ? parent->GetAbsolutePose() : Pose();

				mAbsolutePoseCache = parentAbsPose.OffsetBy(newPose);
				return eventInfo->Event(parentAbsPose.OffsetBy(oldPose), *mAbsolutePoseCache);
			}
		);

	if (const auto parent = GetParent())
	{
		eventInfo->ParentAbsPoseChangedConnection =
			parent->AddAbsolutePoseChangedHandler
			(
				[this, eventInfo](const auto &oldParentAbsPose, const auto &newParentAbsPose)
				{
					const auto pose = GetPose();

					mAbsolutePoseCache = newParentAbsPose.OffsetBy(pose);
					return eventInfo->Event(oldParentAbsPose.OffsetBy(pose), *mAbsolutePoseCache);
				}
			);

		mAbsolutePoseCache = parent->GetAbsolutePose().OffsetBy(GetPose());
	}
	else
	{
		eventInfo->ParentAbsPoseChangedConnection.disconnect();
		mAbsolutePoseCache = GetPose();
	}

	auto absolutePoseChanged = shared_ptr<signal<void (const Pose &, const Pose &)>>(move(eventInfoSp), &eventInfo->Event);
	mAbsolutePoseChanged = absolutePoseChanged;
	return absolutePoseChanged;
}

vec<Length, 3> Entity::GetAbsolutePosition() const
{
	/*
	if (mParent)
	{
		vec<double, 4> position;
		XYZ(position) = mPose.GetPositionInMeters();
		W(position) = 1;

		return vec<double, 3>(XYZ(mParent->GetSelfToWorldTransformationMatrix() * position)) * boost::units::si::meters;
	}
	else
		return mPose.Position;
	*/
	return GetAbsolutePose().Position;
}

quat<double> Entity::GetAbsoluteOrientation() const
{
	/*
	if (mParent)
		return mParent->GetAbsoluteOrientation() * mPose.Orientation;
	else
		return mPose.Orientation;
	*/
	return GetAbsolutePose().Orientation;
}

void Entity::SetAbsoluteOrientation(quat<double> orientation)
{
	if (mParent)
		SetOrientation(inverse(mParent->GetAbsoluteOrientation()) * orientation);
	else
		SetOrientation(orientation);
}

mat<double, 4, 4> Entity::GetSelfToWorldTransformationMatrix() const
{
	if (mParent)
		return mParent->GetSelfToWorldTransformationMatrix() * mPose.GetSelfToParentTransformationMatrix();
	else
		return mPose.GetSelfToParentTransformationMatrix();
}

mat<double, 4, 4> Entity::GetWorldToSelfTransformationMatrix() const
{
	if (mParent)
		return mPose.GetParentToSelfTransformationMatrix() * mParent->GetWorldToSelfTransformationMatrix();
	else
		return mPose.GetParentToSelfTransformationMatrix();
}

bool Entity::GetEffectiveIsPresented() const
{
	return mIsPresentedEffective;
}

bool Entity::GetSpecifiedIsPresented() const
{
	return mIsPresentedSpecified;
}

void Entity::SetSpecifiedIsPresented(bool isPresented)
{
	if (mIsPresentedSpecified != isPresented)
	{
		bool oldIsPresentedSpecified = exchange(mIsPresentedSpecified, isPresented);

		UpdateEffectiveIsPresented();
		mIsPresentedSpecifiedChanged(oldIsPresentedSpecified, mIsPresentedSpecified);
	}
}

void Entity::UpdateEffectiveIsPresented()
{
	bool oldIsPresentedEffective;
	
	if (const auto parent = GetParent())
		oldIsPresentedEffective = exchange(mIsPresentedEffective, parent->GetEffectiveIsPresented() and mIsPresentedSpecified);
	else
		oldIsPresentedEffective = exchange(mIsPresentedEffective, GetIsRoot() and mIsPresentedSpecified);

	{
		const auto sceneNode = GetSceneNode();

		sceneNode->setVisible(mIsPresentedSpecified);

		for (auto &&child : mChildren)
			child->UpdateEffectiveIsPresented();
	}
	
	const auto newIsPresentedEffective = mIsPresentedEffective;
	HandleEffectiveIsPresentedChanged(oldIsPresentedEffective, newIsPresentedEffective);
	mIsPresentedEffectiveChanged(oldIsPresentedEffective, newIsPresentedEffective);
}

shared_ptr<Stylesheet> Entity::GetSpecifiedStylesheet() const
{
	return nullptr;
}

const Style &Entity::GetEffectiveStyle() const
{
	static Style sDefaultStyle;

	if (const auto parent = GetParent())
		return parent->GetEffectiveStyle();
	else
		return sDefaultStyle;
}

void Entity::UpdateEffectiveStyle()
{
	for (const auto child : mChildren)
		child->UpdateEffectiveStyle();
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

			mClipAbsolutePoseChangedConnection =
				AddAbsolutePoseChangedHandler
				(
					[this](const auto &oldAbsolutePose, const auto &newAbsolutePose)
					{
						const auto &clipBox = GetClipBoundingBox();

						mClipNode->SetBox(Box(newAbsolutePose.OffsetBy(clipBox.Pose), clipBox.Size));
					}
				);
		}
		else
		{
			delete exchange(mClipNode, mClipNode->GetParent());
			mClipAbsolutePoseChangedConnection.disconnect();
		}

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

	if (mDebugGestureBox)
	{
		mDebugGestureBox->SetPose(mBoundingBoxGesture.Pose);
		mDebugGestureBox->SetSize(mBoundingBoxGesture.Size);
	}

	mBoundingBoxGestureChanged(oldBox, mBoundingBoxGesture);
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
	return GetPointingTargetableImpl();
}

bool Entity::GetTouchTargetable() const
{
	return GetTouchTargetableImpl();
}

bool Entity::GetGrabTargetable() const
{
	return GetGrabTargetableImpl();
}

bool Entity::GetPushTargetable() const
{
	return GetPushTargetableImpl();
}

void Entity::SetIsDebugGestureBoxVisible(bool isDebugGestureBoxVisible)
{
	if (isDebugGestureBoxVisible)
	{
		if (!mDebugGestureBox)
		{
			mDebugGestureBox = make_unique<WireCube>();
			mDebugGestureBox->SetPose(mBoundingBoxGesture.Pose);
			mDebugGestureBox->SetSize(mBoundingBoxGesture.Size);
			
			// TODO: Style debug-gesturebox-material?
			mDebugGestureBox->SetMaterial(SolidColorMaterial(Color(1.0, 0.0, 0.0)));

			AddChildUnowned(mDebugGestureBox);
		}
	}
	else
	{
		if (mDebugGestureBox)
		{
			RemoveChild(mDebugGestureBox);
			mDebugGestureBox = nullptr;
		}
	}
}

void Entity::OnTargetedByGesture(shared_ptr<Gesture> gesture)
{
}

void Entity::OnUntargetedByGesture(shared_ptr<Gesture> gesture)
{
}

const Theme *Entity::GetTheme() const
{
	if (const auto root = GetRoot())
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
	return locked_ptr(mSceneNode, XrUiSession::GetInstance().mOgreMutex);
}

locked_ptr<const Ogre::SceneNode> Entity::GetSceneNode() const
{
	// TODO: Should we be using a GetOgreMutex function?
	return locked_ptr((const Ogre::SceneNode *)(mSceneNode), XrUiSession::GetInstance().mOgreMutex);
}

namespace
{
	void UpdateClipBoxesImpl(Ogre::Renderable *renderable, const ClipNode *clip)
	{
		if (clip)
			renderable->getUserObjectBindings().setUserAny("Kros_ClipNode", Ogre::Any(clip));
		else
			renderable->getUserObjectBindings().eraseUserAny("Kros_ClipNode");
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
			for (const auto &obj : sceneNode->getAttachedObjects())
				UpdateClipBoxesImpl(obj, clip);
		}

		for (const auto &child : node->getChildren())
			UpdateClipBoxesImpl(child, clip);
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

void Entity::FreezeLayout()
{
	// TODO: Fix a potential bug where if the tree changes between a freeze and thaw, old children will remain frozen and new children will be incorrectly thawed.

	for (const auto child : mChildren)
		child->FreezeLayout();
}

void Entity::ThawLayout()
{
	for (const auto child : mChildren)
		child->ThawLayout();
}

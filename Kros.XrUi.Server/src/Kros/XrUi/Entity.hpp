#ifndef Kros_XrUi_Entity_hpp
#define Kros_XrUi_Entity_hpp

#include <memory>
#include <optional>
#include <string>
#include <unordered_set>

#include <boost/qvm/mat.hpp>
#include <boost/signals2/signal.hpp>

#include <Kros/Utils/locked_ptr.hpp>
#include <Kros/Utils/Text/utf.hpp>

#include "Pose.hpp"
#include "Geometry/Box.hpp"
#include "Geometry/SpaceOrigin.hpp"

namespace Ogre
{
	class SceneManager;
	class SceneNode;
}

// TODO: Isolate from Ogre... somehow.
namespace Kros::Sdk::Simulator
{
	namespace Mockups::VoxelCanvas
	{
		class Canvas;
	}

	namespace Viewers
	{
		class ArCamera;
		class SimulatorViewer;
		class CalibrationTool;

		namespace Openvr
		{
			class OpenvrRenderModel;
		}
	}
}

namespace Kros::XrUi
{
	class Root;
	class Light;
	class StylableEntity;
	class Viewer;
	class XrUiSession;

	namespace detail
	{
		class ClipNode;
		class Theme;

		namespace Parts
		{
			class WireCube;
		}
	}
	
	namespace Gestures
	{
		class Gesture;
	}

	// TODO: Human Dummy should use MeshInstance instead of directly accessing scene node.
	namespace Reference
	{
		class HumanDummy;
	}

	namespace Scenes
	{
		class MeshInstance;
		class PointLight;
	}

	namespace Sources
	{
		template <typename T>
		class ThemeDefaultSource;
	}
	
	namespace Styling
	{
		class Style;
		class StyleSpec;
		class Stylesheet;
	}

	namespace Widgets
	{
		class Widget;

		// TODO: Don't require friending ScrollableContainer to let it clip.
		namespace Containers
		{
			class Container;
			class SimpleContainer;
			class ScrollableContainer;
			
			namespace detail
			{
				class DefaultFramePaddingSource;
			}
		}

		// TODO: Yeah, idk what to do to isolate OGRE from BasicTextFeature.
		namespace Features
		{
			class BasicTextFeature;
		}
	}

	//! \brief Base class of all visible objects in an XR UI session.
	class Entity
	{
		friend Root;
		friend Light;
		friend StylableEntity;
		friend Viewer;
		friend XrUiSession;

		friend Gestures::Gesture;
		friend Scenes::MeshInstance;
		friend Scenes::PointLight;
		friend Styling::StyleSpec;

		template <typename T>
		friend class Sources::ThemeDefaultSource;
		
		friend Reference::HumanDummy;
		friend Widgets::Widget;
		friend Widgets::Containers::Container;
		friend Widgets::Containers::SimpleContainer;
		friend Widgets::Features::BasicTextFeature;

		// TODO: Unfriend
		friend Kros::Sdk::Simulator::Mockups::VoxelCanvas::Canvas;
		friend Kros::Sdk::Simulator::Viewers::ArCamera;
		friend Kros::Sdk::Simulator::Viewers::SimulatorViewer;
		friend Kros::Sdk::Simulator::Viewers::CalibrationTool;
		friend Kros::Sdk::Simulator::Viewers::Openvr::OpenvrRenderModel;

		friend Widgets::Containers::ScrollableContainer;
		friend Widgets::Containers::detail::DefaultFramePaddingSource;

		public:
			Entity();

			//! \param name The entity's name, which is just a programmer-friendly tag.
			Entity(const Utils::Text::utf8 &name);

			//! \param name The entity's name, which is just a programmer-friendly tag.
			Entity(Utils::Text::utf8 &&name);

			virtual ~Entity();

			/*!
				\brief Add a handler to be invoked during this entity's destructor.

				\param handler A function object with signiture `void ()`.
			*/
			template <typename Func>
			boost::signals2::connection AddDestroyedHandler(Func &&func) { return mDestroyed.connect(func); }

			/*!
				\brief Get if this is a Root with no parent.

				Even if this has no parent, GetIsRoot only returns true if this is of type Root.
			*/
			bool GetIsRoot() const;

			//! \brief Get the Root this entity is a direct or indirect child of.
			Root *GetRoot();

			const Root *GetRoot() const;

			//! \param handler A function object with signiture `void (Root* oldRoot, Root* newRoot)`.
			template <typename Handler>
			boost::signals2::connection AddRootChangedHandler(Handler &&handler);

			/*!
				\brief Get this entity's parent entity.

				The parent serves as the owner and origin of this entity.

				\return The parent entity.
			*/
			Entity *GetParent() const;

			//! \param handler A function object with signiture `void (Entity* oldParent, Entity* newParent)`.
			template <typename Func>
			boost::signals2::connection AddParentChangedHandler(Func &&func) { return mParentChanged.connect(func); }

			template <typename Func>
			void RemoveParentChangedHandler(Func &&func) { mParentChanged.disconnect(func); }

			//! \brief Get the set of Entities that have this as their parent.
			const std::unordered_set<Entity*> &GetChildren() const;

			const std::unordered_set<Entity*> &GetGestureEnterableChildren(bool gestureContactsParent) const;

			/*!
				\brief Get this entity's name.

				The entity's name is just a programmer-friendly tag.

				\return The name.
			*/
			const Utils::Text::utf8 &GetName() const;

			/*!
				\brief Set this entity's name.

				The entity's name is just a programmer-friendly tag.

				\param name The new name.
			*/
			void SetName(const Utils::Text::utf8 &name);

			//! \param handler A function object with signiture `void (const Utils::Text::utf8& oldName, const Utils::Text::utf8& newName)`.
			template <typename Func>
			boost::signals2::connection AddNameChangedHandler(Func &&func) { return mNameChanged.connect(func); }

			template <typename Func>
			void RemoveNameChangedHandler(Func &&func) { mNameChanged.disconnect(func); }

			//! \brief Get the Space that serves as this Entity's origin.
			Geometry::Space GetSpace() const;

			//! \brief Get this Entity's Pose within the parent's Space.
			Pose GetPose() const;

			//! \param handler A function object with signiture `void (const Pose& oldPose, const Pose& newPose)`.
			template <typename Func>
			boost::signals2::connection AddPoseChangedHandler(Func &&func) { return mPoseChanged.connect(func); }

			template <typename Func>
			void RemovePoseChangedHandler(Func &&func) { mPoseChanged.disconnect(func); }

			//! \brief Get this Entity's position within the parent's Space.
			boost::qvm::vec<Pose::Length, 3> GetPosition() const;

			//! \brief Get this Entity's orientation within the parent's Space.
			boost::qvm::quat<double> GetOrientation() const;

			/*!
				\brief Get this Entity's absolute Pose.

				If this Entity has a Root, this should be the Pose within the Root Space, assuming Root does not have an offset.
			*/
			Pose GetAbsolutePose() const;

			//! \param handler A function object with signiture `void (const Pose& oldAbsolutePose, const Pose& newAbsolutePose)`.
			template <typename Func>
			boost::signals2::connection AddAbsolutePoseChangedHandler(Func &&func);

			//! \brief Get this Entity's absolute position.
			boost::qvm::vec<Pose::Length, 3> GetAbsolutePosition() const;

			//! \brief Get this Entity's absolute orientation.
			boost::qvm::quat<double> GetAbsoluteOrientation() const;

			/*!
				\brief Get the coordinate transformation matrix from coordinates within this Entity to absolute coordinates.

				Should be same as GetAbsolutePose().GetSelfToParentTransformationMatrix().
			*/
			boost::qvm::mat<double, 4, 4> GetSelfToWorldTransformationMatrix() const;

			/*!
				\brief Get the coordinate transformation matrix from absolute coordinates to coordinates within this Entity.

				Should be same as GetAbsolutePose().GetParentToSelfTransformationMatrix().
			*/
			boost::qvm::mat<double, 4, 4> GetWorldToSelfTransformationMatrix() const;

			/*!
				\brief Get whether this Entity is actually visible.

				If not visible, this Entity will also not occupy any space within a Container.
			*/
			bool GetEffectiveIsPresented() const;

			/*!
				\brief Get whether this Entity is specified to be visible.

				If not visible, this Entity will also not occupy any space within a Container.

				Even if whether this is presented is specified to be true,
				if the parent is not effectively presented, then this will not be either.
			*/
			bool GetSpecifiedIsPresented() const;

			/*!
				\brief Set whether this Entity is specified to be visible.

				If not visible, this Entity will also not occupy any space within a Container.

				Even if whether this is presented is specified to be true,
				if the parent is not effectively presented, then this will not be either.
			*/
			void SetSpecifiedIsPresented(bool isPresented);

			//! \brief A function object with the signiture `void (bool, bool)`.
			template <typename Handler>
			boost::signals2::connection AddEffectiveIsPresentedChangedHandler(Handler &&handler);

			/*!
				\brief Get the specified Stylesheet, if available.

				\returns A pointer to the specified Stylesheet if specified, or nullptr if none is specified.
			*/
			virtual std::shared_ptr<Styling::Stylesheet> GetSpecifiedStylesheet() const;

			//! \brief Get the local bounding box within which Gestures must intersect in order to propogate within this Entity.
			Geometry::Box GetGestureBoundingBox() const;

			//! \param handler A function object with the signiture `void (const Geometry::Box &, const Geometry::Box &)`.
			template <typename Handler>
			boost::signals2::connection AddGestureBoundingBoxChangedHandler(Handler &&handler) { return mBoundingBoxGestureChanged.connect(handler); }
			template <typename Handler>
			void RemoveGestureBoundingBoxChangedHandler(Handler &&handler) { mBoundingBoxGestureChanged.disconnect(handler); }

			bool GetPointingTargetable() const;	//!< Get if this can be targeted by a Pointing gesture.
			bool GetTouchTargetable() const;	//!< Get if this can be targeted by a Touch gesture.
			bool GetGrabTargetable() const;		//!< Get if this can be targeted by a Grab gesture.
			bool GetPushTargetable() const;		//!< Get if this can be targeted by a Push gesture.
			
			//! \brief Set the visibility of a wireframe indicating the Gesture Bounding Box for the purpose of debugging.
			void SetIsDebugGestureBoxVisible(bool isDebugGestureBoxVisible);
		protected:
			/*!
				\brief Add a child Entity to this entity, such that this becomes that Entity's parent.

				This overload accepts a raw pointer and does not take ownership of child.

				\param child A pointer to the Entity to add.
			*/
			template <typename E>
			E *AddChild(E *child);

			/*!
				\brief Add a child Entity to this entity, such that this becomes that Entity's parent.

				This overload accepts a shared pointer and takes shared ownership of child.
				You may call this overload to share ownership, even if the child has already been added.

				\param child A shared pointer to the Entity to add.
			*/
			template <typename E>
			const std::shared_ptr<E> &AddChild(const std::shared_ptr<E> &child);

			/*!
				\brief Add a child Entity to this entity, such that this becomes that Entity's parent.

				This overload accepts a unique pointer and takes exclusive ownership of child.
				You may call this overload to pass ownership, even if the child has already been added.

				\param child A unique pointer to the enity to add.
			*/
			void AddChild(std::unique_ptr<Entity> child);

			/*!
				\brief Add a child to this entity and take ownership of it.

				\param child A raw pointer to the enity to add.
			*/
			template <typename T>
			T *AddChildOwned(std::unique_ptr<T> &&child);

			/*!
				\brief Add a child to this entity without taking ownership of it.

				This overload accepts a unique pointer, but does not keep it.

				\param child A unique pointer to the enity to add.
			*/
			template <typename T>
			const std::unique_ptr<T> &AddChildUnowned(const std::unique_ptr<T> &child)
			{
				AddChildImpl(child.get());
				return child;
			}

			/*!
				\brief Add a child to this entity without taking ownership of it.

				This overload accepts a unique pointer, but does not keep it.

				\param child A unique pointer to the enity to add.
			*/
			template <typename T>
			std::unique_ptr<T> &&AddChildUnowned(std::unique_ptr<T> &&child)
			{
				AddChildImpl(child.get());
				return std::forward<std::unique_ptr<T>>(child);
			}

			//! \brief Remove a child Entity from this entity, such that the child no longer has a parent.
			bool RemoveChild(Entity *child);

			//! \brief Remove a child Entity from this entity, such that the child no longer has a parent.
			bool RemoveChild(std::shared_ptr<Entity> child);

			//! \brief Remove a child Entity from this entity, such that the child no longer has a parent.
			template <typename W>
			bool RemoveChild(const std::unique_ptr<W> &child);

			//! \param handler A function object with the signiture `void (Entity* child)`.
			template <typename Handler>
			boost::signals2::connection AddChildAddedHandler(Handler &&handler);

			template <typename Func>
			void RemoveChildAddedHandler(Func &&func) { mChildAdded.disconnect(func); }

			//! \param handler A function object with the signiture `void (Entity* child)`.
			template <typename Handler>
			boost::signals2::connection AddChildRemovedHandler(Handler &&handler);

			template <typename Func>
			void RemoveChildRemovedHandler(Func &&func) { mChildRemoved.disconnect(func); }

			//! \brief Set the Pose within the parent's Space.
			void SetPose(Pose pose);

			//! \brief Set the Pose within the parent's Space.
			void SetPose
			(
				boost::qvm::vec<Geometry::Length, 3> position,
				boost::qvm::quat<double> orientation
			);

			/*!
				\brief Set the Pose within the parent's Space.

				The orientation will be set to the identity roation quaternion.
			*/
			void SetPose(boost::qvm::vec<Geometry::Length, 3> position);

			/*!
				\brief Set the Pose within the parent's Space.

				The orientation will be set to the identity roation quaternion.
			*/
			void SetPose(Geometry::Length x, Geometry::Length y, Geometry::Length z);

			//! \brief Set the position within the parent's Space without changing the orientation.
			void SetPosition(boost::qvm::vec<Geometry::Length, 3> position);

			//! \brief Set the position within the parent's Space without changing the orientation.
			void SetPosition(Geometry::Length x, Geometry::Length y, Geometry::Length z);

			//! \brief Set the orientation within the parent's Space without changing the position.
			void SetOrientation(boost::qvm::quat<double> orientation);

			//! \brief Set the absolute orientation without changing the position.
			void SetAbsoluteOrientation(boost::qvm::quat<double> orientation);

			//! \brief Called when the parent has changed.
			virtual void HandleParentChanged(Entity *oldParent, Entity *newParent) {}

			//! \brief Set the local bounding box within which Gestures must intersect in order to propogate within this Entity.
			void SetGestureBoundingBox(const Geometry::Box &box);

			void SetGestureBoundingBox(const Pose &pose, const boost::qvm::vec<Geometry::Length, 3> &size);

			//! \brief Get if this can be targeted by a Pointing gesture.
			virtual bool GetPointingTargetableImpl() const { return false; }

			//! \brief Get if this can be targeted by a Touch gesture.
			virtual bool GetTouchTargetableImpl() const { return false; }

			//! \brief Get if this can be targeted by a Grab gesture.
			virtual bool GetGrabTargetableImpl() const { return false; }

			//! \brief Get if this can be targeted by a Push gesture.
			virtual bool GetPushTargetableImpl() const { return false; }

			//! \brief Get this Entity's effective Style, computed from applicable Stylesheets and specified Styles.
			virtual const Styling::Style &GetEffectiveStyle() const;
			
			//! \brief Get the detail::Theme associated with this entity.
			const detail::Theme *GetTheme() const;

			//! \brief Called when the detail::Theme associated with this entity has changed.
			virtual void HandleThemeChanged() {}

			//! \param handler A function object with the signiture `void ()`.
			template <typename Handler>
			boost::signals2::connection AddThemeChangedHandler(Handler &&handler) { return mThemeChanged.connect(handler); }

			template <typename Func>
			void RemoveThemeChangedHandler(Func &&func) { mThemeChanged.disconnect(func); }
		private:
			Root *mRoot;
			Entity *mParent;
			std::unordered_set<Entity*> mChildren;
			std::unordered_map<Entity*, std::shared_ptr<Entity>> mChildrenShared;
			std::unordered_set<Entity*> mChildrenProtruding;
			Utils::Text::utf8 mName;

			boost::signals2::signal<void ()> mDestroyed;

			boost::signals2::signal<void (Entity*, Entity*)> mParentChanged;
			boost::signals2::signal<void (Root*, Root*)> mRootChanged;
			boost::signals2::signal<void (Entity*)> mChildAdded;
			boost::signals2::signal<void (Entity*)> mChildRemoved;
			boost::signals2::signal<void (const Utils::Text::utf8 &, const Utils::Text::utf8 &)> mNameChanged;
			boost::signals2::signal<void (const Pose &, const Pose &)> mPoseChanged;
			std::weak_ptr<boost::signals2::signal<void (const Pose &, const Pose &)>> mAbsolutePoseChanged;

			boost::signals2::signal<void (bool, bool)> mIsPresentedEffectiveChanged;

			boost::signals2::signal<void (bool, bool)> mIsClippedChanged;
			boost::signals2::signal<void (const Geometry::Box &, const Geometry::Box &)> mBoundingBoxGestureChanged;
			boost::signals2::signal<void (const Geometry::Box &, const Geometry::Box &)> mBoundingBoxClipChanged;

			/*
				NOTE:

				This should act like a cache, only being altered from a const context when it needs to exist.
				Additionally, except for initialization, the SpaceOrigin being pointed to should only be altered from
				a non-const context.
			*/
			mutable std::weak_ptr<Geometry::SpaceOrigin> mSpaceOrigin;

			Pose mPose;
			mutable std::optional<Pose> mAbsolutePoseCache;

			bool mIsPresentedSpecified;
			bool mIsPresentedEffective;
			bool mIsClipped;
			Geometry::Box mBoundingBoxGesture;
			Geometry::Box mBoundingBoxClip;
			detail::ClipNode *mClipNode;
			boost::signals2::scoped_connection mClipAbsolutePoseChangedConnection;

			boost::signals2::signal<void ()> mThemeChanged;

			Ogre::SceneNode *mSceneNode;

			std::unique_ptr<XrUi::detail::Parts::WireCube> mDebugGestureBox;

			void AddProtrudingChild(Entity *child);
			void AddChildImpl(Entity *child);
			void AddChildImpl(std::shared_ptr<Entity> child);
			void AddChildImpl(std::unique_ptr<Entity> &&child);

			void UpdateSpace();


			void UpdateEffectiveIsPresentedSilently();
			void OnEffectiveIsPresentedChanged(bool oldIsPresentedEffective, bool newIsPresentedEffective);

			void OnRootChanged(Root *oldRoot, Root *newRoot);
			virtual void HandleRootChanged(Root *oldRoot, Root *newRoot) {}
			std::shared_ptr<boost::signals2::signal<void (const Pose &, const Pose &)>> GetAbsolutePoseChangedEvent();

			void OnParentChanged(Entity *oldParent, Entity *newParent);

			virtual void InvalidateStyleKey();
			virtual void InvalidateParentStyleKey();
			virtual void InvalidateStylesheets();
			virtual void InvalidateSpecifiedStyleBlock();
			virtual void InvalidateInheritedStyle();

			virtual void OnTargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture);
			virtual void OnUntargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture);

			void OnThemeChanged();

			// HACK: TODO: Allow 3rd-party programmer clipping with a proper API.
		protected:
			bool GetIsClipped() const;
			void SetIsClipped(bool isClipped);
			Geometry::Box GetClipBoundingBox() const;
			void SetClipBoundingBox(const Geometry::Box &box);
			void UpdateClipBoxes();
		private:
			Utils::locked_ptr<Ogre::SceneNode> GetSceneNode();
			Utils::locked_ptr<const Ogre::SceneNode> GetSceneNode() const;

			void AddParent(Entity *parent);
			void RemoveParent();

			// These functions are used to optimize away redundant layout changes.
			void FreezeLayout();
			void ThawLayout();
			virtual void FreezeLayoutConstraintsImpl() {}
			virtual void FreezeLayoutSizesImpl() {}
			virtual void FreezeLayoutPlacementsImpl() {}
			virtual void ThawLayoutConstraintsImpl() {}
			virtual void ThawLayoutSizesImpl() {}
			virtual void ThawLayoutPlacementsImpl() {}
	};

	template <typename Handler>
	inline boost::signals2::connection Entity::AddRootChangedHandler(Handler &&handler)
	{
		return mRootChanged.connect(std::forward<Handler>(handler));
	}

	inline const std::unordered_set<Entity*> &Entity::GetChildren() const
	{
		return mChildren;
	}

	inline const Utils::Text::utf8 &Entity::GetName() const
	{
		return mName;
	}

	inline Pose Entity::GetPose() const
	{
		return mPose;
	}

	inline void Entity::SetPose
	(
		boost::qvm::vec<Geometry::Length, 3> position,
		boost::qvm::quat<double> orientation
	)
	{
		SetPose(Pose(position, orientation));
	}

	inline void Entity::SetPose(boost::qvm::vec<Geometry::Length, 3> position)
	{
		SetPose(Pose(position));
	}

	inline void Entity::SetPose(Geometry::Length x, Geometry::Length y, Geometry::Length z)
	{
		SetPose({ x, y, z });
	}

	inline boost::qvm::vec<Pose::Length, 3> Entity::GetPosition() const
	{
		return GetPose().Position;
	}

	inline void Entity::SetPosition(boost::qvm::vec<Pose::Length, 3> position)
	{
		SetPose(Pose(position, mPose.Orientation));
	}

	inline void Entity::SetPosition(Geometry::Length x, Geometry::Length y, Geometry::Length z)
	{
		SetPosition({ x, y, z });
	}

	inline boost::qvm::quat<double> Entity::GetOrientation() const
	{
		return GetPose().Orientation;
	}

	inline void Entity::SetOrientation(boost::qvm::quat<double> orientation)
	{
		SetPose(Pose(mPose.Position, orientation));
	}

	template <typename Func>
	inline boost::signals2::connection Entity::AddAbsolutePoseChangedHandler(Func &&func)
	{
		auto eventSp = GetAbsolutePoseChangedEvent();
		const auto event = eventSp.get();

		return
			event->connect
			(
				[func { std::move(func) }, eventSp { std::move(eventSp) }](const auto &o, const auto &n)
				{ func(o, n); }
			);
	}

	template <typename Handler>
	inline boost::signals2::connection Entity::AddEffectiveIsPresentedChangedHandler(Handler &&handler)
	{
		return mIsPresentedEffectiveChanged.connect(std::forward<Handler>(handler));
	}

	template <typename E>
	inline E *Entity::AddChild(E *child)
	{
		AddChildImpl(child);
		return child;
	}

	template <typename E>
	inline const std::shared_ptr<E> &Entity::AddChild(const std::shared_ptr<E> &child)
	{
		AddChildImpl(child);
		return child;
	}

	template <typename T>
	inline T *Entity::AddChildOwned(std::unique_ptr<T> &&child)
	{
		T *childRaw = child.get();
		AddChildImpl(std::move(child));
		return childRaw;
	}

	inline bool Entity::RemoveChild(std::shared_ptr<Entity> child)
	{
		return RemoveChild(child.get());
	}

	template <typename W>
	inline bool Entity::RemoveChild(const std::unique_ptr<W> &child)
	{
		return RemoveChild(child.get());
	}

	template <typename Handler>
	inline boost::signals2::connection Entity::AddChildAddedHandler(Handler &&handler)
	{
		return mChildAdded.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection Entity::AddChildRemovedHandler(Handler &&handler)
	{
		return mChildRemoved.connect(std::forward<Handler>(handler));
	}

	inline void Entity::SetGestureBoundingBox(const Pose &pose, const boost::qvm::vec<Geometry::Length, 3> &size)
	{
		SetGestureBoundingBox(Geometry::Box(pose, size));
	}
}

#include "Root.hpp"
#include "Styling/Style.hpp"
#include "Styling/Stylesheet.hpp"

#endif

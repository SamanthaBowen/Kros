#ifndef Unicorn_Xr_Entity_hpp
#define Unicorn_Xr_Entity_hpp

#include <memory>
#include <optional>
#include <string>
#include <unordered_set>

#include <boost/qvm/mat.hpp>
#include <boost/signals2/signal.hpp>

#include <Unicorn/Utils/auto_shared.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Pose.hpp"
#include "detail/Theme.hpp"
#include "Flow/ContentFlow.hpp"
#include "Geometry/Box.hpp"

namespace Ogre
{
	class SceneManager;
	class SceneNode;
}

namespace Unicorn::Xr
{
	class Root;
	class XrSession;

	namespace detail
	{
		class ClipNode;
		class Theme;

		namespace Parts
		{
			class Proxy;
			class Cube;
			class InsideOutCube;
			class IsoscelesTriangularPrism;
			class Plane;
			class WireCube;
		}
	}

	namespace Gestures
	{
		class Gesture;
	}

	// TODO: Human Dummy should use OgreProxy instead of directly accessing scene node.
	namespace Reference
	{
		class HumanDummy;
	}

	// TODO: Isolate from Ogre... somehow.
	namespace Viewers
	{
		class OpenvrSimulatorViewer;
		class SimulatorViewer;

		namespace Openvr
		{
			class OpenvrRenderModel;
		}
	}


	namespace Widgets
	{
		// TODO: Don't require friending ScrollableContainer to let it clip.
		namespace Containers::detail
		{
			template <typename BaseContainer>
			class ScrollableContainer;
		}

		// TODO: Yeah, idk what to do to isolate OGRE from BasicTextFeature.
		namespace Features
		{
			class BasicTextFeature;
		}
	}

	/*!
		\brief Base class of all visible objects in an XR session.
	*/
	class Entity :
		public Utils::auto_shared<Entity>
	{
		friend class Root;
		friend class XrSession;

		friend class Gestures::Gesture;

		friend class detail::Parts::Proxy;
		friend class detail::Parts::Cube;
		friend class detail::Parts::InsideOutCube;
		friend class detail::Parts::IsoscelesTriangularPrism;
		friend class detail::Parts::Plane;
		friend class detail::Parts::WireCube;
		friend class Reference::HumanDummy;
		friend class Viewers::OpenvrSimulatorViewer;
		friend class Viewers::SimulatorViewer;
		friend class Viewers::Openvr::OpenvrRenderModel;
		friend class Widgets::Features::BasicTextFeature;

		template <typename BaseContainer>
		friend class Widgets::Containers::detail::ScrollableContainer;

		public:
			Entity();
			Entity(const Utils::Text::utf8 &name);

			virtual ~Entity();

			virtual XrSession *GetSession() const;		//!< \return The XR session that this entity is participating in.
			std::shared_ptr<Root> GetRoot();			//!< \return The Root this entity is a direct or indirect child of.

			/*!
				\brief Get this entity's parent entity.

				Get this entity's parent entity, which serves as the owner and origin of this entity.

				\return The parent entity.
			*/
			std::shared_ptr<Entity> GetParent() const;

			// TODO: Make this function private.
			/*!
				\brief Set this entity's parent entity.

				Sets this entity's parent entity, which serves as the owner and origin of this entity.

				\param parent The new parent entity.
			*/
			void SetParent(std::shared_ptr<Entity> parent);

			template <typename Func>
			boost::signals2::connection AddParentChangedHandler(Func &&func) { return mParentChanged.connect(func); }
			template <typename Func>
			void RemoveParentChangedHandler(Func &&func) { mParentChanged.disconnect(func); }

			const std::unordered_set<std::shared_ptr<Entity>> &GetChildren() const;

			/*!
				\brief Get this entity's name.

				Get this entity's name, which is a user-friendly tag for this entity.

				\return The name.
			*/
			const Utils::Text::utf8 &GetName() const;

			/*!
				\brief Set this entity's name.

				Sets this entity's name, which is a user-friendly tag for this entity.

				\param name The new name.
			*/
			void SetName(const Utils::Text::utf8 &name);

			template <typename Func>
			boost::signals2::connection AddNameChangedHandler(Func &&func) { return mNameChanged.connect(func); }
			template <typename Func>
			void RemoveNameChangedHandler(Func &&func) { mNameChanged.disconnect(func); }

			const Pose &GetPose() const;

			template <typename Func>
			boost::signals2::connection AddPoseChangedHandler(Func &&func) { return mPoseChanged.connect(func); }
			template <typename Func>
			void RemovePoseChangedHandler(Func &&func) { mPoseChanged.disconnect(func); }

			const boost::qvm::vec<Pose::Length, 3> &GetPosition() const;
			boost::qvm::vec<double, 3> GetPositionInMeters() const;
			boost::qvm::quat<double> GetOrientation() const;

			Pose GetAbsolutePose() const;

			template <typename Func>
			boost::signals2::connection AddAbsolutePoseChangedHandler(Func &&func) { return mAbsolutePoseChanged.connect(func); }
			template <typename Func>
			void RemoveAbsolutePoseChangedHandler(Func &&func) { mAbsolutePoseChanged.disconnect(func); }

			boost::qvm::vec<Pose::Length, 3> GetAbsolutePosition() const;
			boost::qvm::quat<double> GetAbsoluteOrientation() const;

			boost::qvm::mat<double, 4, 4> GetSelfToWorldTransformationMatrix() const;
			boost::qvm::mat<double, 4, 4> GetWorldToSelfTransformationMatrix() const;

			//bool GetVisible() const;
			bool GetSpecifiedVisible() const;
			// TODO: Rename to SetSpecifiedVisible.
			void SetVisible(bool visible);

			Flow::ContentFlow GetFlow() const;
			virtual std::optional<Flow::ContentFlow> GetSpecifiedFlow() const;

			template <typename Func>
			boost::signals2::connection AddFlowChangedHandler(Func &&func) { return mFlowChanged.connect(func); }
			template <typename Func>
			void RemoveFlowChangedHandler(Func &&func) { mFlowChanged.disconnect(func); }

			Geometry::Box GetGestureBoundingBox() const;

			template <typename Func>
			boost::signals2::connection AddGestureBoundingBoxChangedHandler(Func &&func) { return mBoundingBoxGestureChanged.connect(func); }
			template <typename Func>
			void RemoveGestureBoundingBoxChangedHandler(Func &&func) { mBoundingBoxGestureChanged.disconnect(func); }

			virtual bool GetPointingTargetable() const;
			virtual bool GetTouchTargetable() const;
			virtual bool GetGrabTargetable() const;
			virtual bool GetPushTargetable() const;
		protected:
			template <typename T>
			T AddChild(T &&child)
			{
				AddChildImpl(child);
				return child;
			}

			bool RemoveChild(std::shared_ptr<Entity> child);

			template <typename Func>
			boost::signals2::connection AddChildAddedHandler(Func &&func) { return mChildAdded.connect(func); }
			template <typename Func>
			void RemoveChildAddedHandler(Func &&func) { mChildAdded.disconnect(func); }

			template <typename Func>
			boost::signals2::connection AddChildRemovedHandler(Func &&func) { return mChildRemoved.connect(func); }
			template <typename Func>
			void RemoveChildRemovedHandler(Func &&func) { mChildRemoved.disconnect(func); }

			void SetPose(const Pose &pose);

			void SetPose
			(
				const boost::qvm::vec<Geometry::Length, 3> position,
				const boost::qvm::quat<double> orientation
			);

			// TODO: ? void SetPose(const boost::qvm::vec<double, 3> position);
			// TODO: ? void SetPose(double x, double y, double z);

			void SetPosition(const boost::qvm::vec<Geometry::Length, 3> &position);
			void SetPosition(Geometry::Length x, Geometry::Length y, Geometry::Length z);
			void SetOrientation(const boost::qvm::quat<double> &orientation);
			void SetAbsoluteOrientation(const boost::qvm::quat<double> &orientation);

			void OnSpecifiedFlowChange(const std::optional<Flow::ContentFlow> &oldFlow, const std::optional<Flow::ContentFlow> &newFlow);

			virtual void HandleFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow) {}

			void SetGestureBoundingBox(const Geometry::Box &box);

			const detail::Theme *GetTheme() const;
			virtual void HandleThemeChanged() {}

			template <typename Func>
			boost::signals2::connection AddThemeChangedHandler(Func &&func) { return mThemeChanged.connect(func); }
			template <typename Func>
			void RemoveThemeChangedHandler(Func &&func) { mThemeChanged.disconnect(func); }
		private:
			boost::signals2::signal<void (std::shared_ptr<Entity>, std::shared_ptr<Entity>)> mParentChanged;
			boost::signals2::signal<void (std::shared_ptr<Entity>)> mChildAdded;
			boost::signals2::signal<void (std::shared_ptr<Entity>)> mChildRemoved;
			boost::signals2::signal<void (const Utils::Text::utf8 &, const Utils::Text::utf8 &)> mNameChanged;
			boost::signals2::signal<void (const Pose &, const Pose &)> mPoseChanged;
			boost::signals2::signal<void (const Pose &, const Pose &)> mAbsolutePoseChanged;
			boost::signals2::signal<void (bool, bool)> mVisibleChanged;
			boost::signals2::signal<void (const Flow::ContentFlow &, const Flow::ContentFlow &)> mFlowChanged;
			boost::signals2::signal<void (bool, bool)> mIsClippedChanged;
			boost::signals2::signal<void (const Geometry::Box &, const Geometry::Box &)> mBoundingBoxGestureChanged;
			boost::signals2::signal<void (const Geometry::Box &, const Geometry::Box &)> mBoundingBoxClipChanged;

			std::weak_ptr<Entity> mParent;
			boost::signals2::scoped_connection mParentAbsolutePoseChangedConnection;
			boost::signals2::scoped_connection mParentThemeChangedConnection;
			std::unordered_set<std::shared_ptr<Entity>> mChildren;
			Utils::Text::utf8 mName;
			Pose mPose;
			bool mVisible;
			bool mVisibleGlobal;
			bool mIsClipped;
			Geometry::Box mBoundingBoxGesture;
			Geometry::Box mBoundingBoxClip;
			detail::ClipNode *mClipNode;

			boost::signals2::signal<void ()> mThemeChanged;

			Ogre::SceneNode *mSceneNode;

			void AddChildImpl(std::shared_ptr<Entity> child);
			void UpdateVisibile();

			void OnAbsolutePoseChanged(const Pose &oldAbsolutePose, const Pose &newAbsolutePose);
			void OnFlowChanged(const Flow::ContentFlow &oldFlow, const Flow::ContentFlow &newFlow);

			void InjectGesture(std::shared_ptr<Gestures::Gesture> gesture);
			virtual void OnTargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture);
			virtual void OnUntargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture);

			void OnThemeChanged();

			void UpdateSceneNodes();
			void InvalidateSceneNodes();

			// HACK: TODO: Allow 3rd-party programmer clipping with a proper API.
		protected:
			bool GetIsClipped() const;
			void SetIsClipped(bool isClipped);
			Geometry::Box GetClipBoundingBox() const;
			void SetClipBoundingBox(const Geometry::Box &box);
			void UpdateClipBoxes();
		private:

			Ogre::SceneNode *GetSceneNode();
			Ogre::SceneManager *GetSceneManager();
			virtual void HandleSceneChanged() {}
	};

	inline const std::unordered_set<std::shared_ptr<Entity>> &Entity::GetChildren() const
	{
		return mChildren;
	}

	inline const Utils::Text::utf8 &Entity::GetName() const
	{
		return mName;
	}

	inline const Pose &Entity::GetPose() const
	{
		return mPose;
	}

	inline void Entity::SetPose
	(
		const boost::qvm::vec<Geometry::Length, 3> position,
		const boost::qvm::quat<double> orientation
	)
	{
		SetPose(Pose(position, orientation));
	}

	/* TODO: ?
	inline void Entity::SetPose(const boost::qvm::vec<double, 3> position)
	{
		SetPose(Pose(position));
	}

	inline void Entity::SetPose(double x, double y, double z)
	{
		SetPose({ x, y, z });
	}
	*/

	inline const boost::qvm::vec<Pose::Length, 3> &Entity::GetPosition() const
	{
		return GetPose().Position;
	}

	inline boost::qvm::vec<double, 3> Entity::GetPositionInMeters() const
	{
		return GetPose().GetPositionInMeters();
	}

	inline void Entity::SetPosition(const boost::qvm::vec<Pose::Length, 3> &position)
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

	inline void Entity::SetOrientation(const boost::qvm::quat<double> &orientation)
	{
		SetPose(Pose(mPose.Position, orientation));
	}
}

#endif

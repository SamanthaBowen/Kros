#ifndef Unicorn_Xr_Widgets_Widget
#define Unicorn_Xr_Widgets_Widget

#include <memory>
#include <optional>
#include <string>
#include <unordered_map>

#include <boost/qvm/vec.hpp>
#include <boost/signals2/signal.hpp>

#include <Unicorn/Utils/array_view.hpp>

#include "Unicorn/Xr/SizeConstraints.hpp"
#include "Unicorn/Xr/Entity.hpp"
#include "Unicorn/Xr/detail/Parts/WireCube.hpp"
#include "Unicorn/Xr/Styling/StyleSpec.hpp"
#include "Unicorn/Xr/Styling/StylePseudoTag.hpp"

namespace Unicorn::Xr
{
	namespace Gestures
	{
		class Grab;
		class Push;
		class Touch;
	}

	namespace Widgets
	{
		class Compartment;
		class Widget;

		namespace Containers
		{
			class Container;
		}

		/*!
			\brief Base class of user control Entities that can react to user gestures and input.
		*/
		class Widget :
			public Entity
		{
			friend Compartment;
			friend Containers::Container;
			
			friend Styling::detail::StylePseudoTagSwitchBase;

			public:
				Widget();
				Widget(const Utils::Text::utf8 &name);
				Widget(Utils::Text::utf8 &&name);

				virtual ~Widget();

				Containers::Container *GetContainer();
				const Containers::Container *GetContainer() const;

				void SetPose(const Pose &pose);
				void SetPose(const boost::qvm::vec<Geometry::Length, 3> position);
				void SetPose(Geometry::Length x, Geometry::Length y, Geometry::Length z);

				void SetPose
				(
					const boost::qvm::vec<Geometry::Length, 3> position,
					const boost::qvm::quat<double> orientation
				);

				void SetPosition(const boost::qvm::vec<Geometry::Length, 3> &position);
				void SetPosition(Geometry::Length x, Geometry::Length y, Geometry::Length z);
				void SetOrientation(const boost::qvm::quat<double> &orientation);
				void SetAbsoluteOrientation(const boost::qvm::quat<double> &orientation);

				const boost::qvm::vec<Geometry::Length, 3> &GetSize() const;			//!< \return This widgets's size.
				void SetSize(const boost::qvm::vec<Geometry::Length, 3> &size);		//!< \brief Set this widgets's size.
				void SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth);	//!< \brief Set this widgets's size.
				// TODO: ? void SetSize(double width, double height, double depth);	//!< \brief Set this widgets's size.

				template <typename Func>
				boost::signals2::connection AddSizeChangedHandler(Func &&func) { return mSizeChanged.connect(func); }
				template <typename Func>
				void RemoveSizeChangedHandler(Func &&func) { mSizeChanged.disconnect(func); }

				const SizeConstraints &GetSizeConstraints() const;							//!< \return This widgets's minimum, preferred, and maximum sizes.
				const boost::qvm::vec<Geometry::Length, 3> &GetMinimumSize() const;	//!< \return This widgets's minimum size.
				const boost::qvm::vec<Geometry::Length, 3> &GetMaximumSize() const;	//!< \return This widgets's maximum size.

				/*!
					\brief Gets this widget's preferred size.

					The preferred size is used when IsAutoSized is true for each dimension where the Container (if there is one)
					leaves unaltered.

					\return This widgets's preferred size.
				*/
				const boost::qvm::vec<Geometry::Length, 3> &GetPreferredSize() const;

				bool GetIsAutoSized() const;			//!< \return Whether this widget's size is automatically set.

				/*!
					\brief Sets whether this widget's size is automatically set.

					If IsAutoSized is true, the preferred size is used for each dimension where the Container (if there is one)
					leaves unaltered.

					If the programmer manually calls SetSize, it may cause IsAutoSized to be set to false.
				*/
				void SetIsAutoSized(bool isAutoSized);

				virtual std::shared_ptr<Styling::Stylesheet> GetSpecifiedStylesheet() const override final;
				void SetSpecifiedStylesheet(std::shared_ptr<Styling::Stylesheet> stylesheet);
				const Styling::StyleSpec &GetSpecifiedStyle() const;
				void SetSpecifiedStyle(Styling::StyleSpec style);
				virtual Styling::Style GetEffectiveStyle() const override final;
				bool GetHasStyleTag(Styling::StyleTag tag) const;
				bool GetHasStylePseudoTag(Styling::StylePseudoTag tag) const;
				
				const Styling::Flow &GetEffectiveFlow() const;

				template <typename Func>
				boost::signals2::connection AddSizeConstraintsChangedHandler(Func &&func) { return mSizeConstraintsChanged.connect(func); }
				template <typename Func>
				void RemoveSizeConstraintsChangedHandler(Func &&func) { mSizeConstraintsChanged.disconnect(func); }

				template <typename Func>
				boost::signals2::connection AddMinimumSizeChangedHandler(Func &&func) { return mSizeMinimumChanged.connect(func); }
				template <typename Func>
				void RemoveMinimumSizeChangedHandler(Func &&func) { mSizeMinimumChanged.disconnect(func); }

				template <typename Func>
				boost::signals2::connection AddMaximumSizeChangedHandler(Func &&func) { return mSizeMaximumChanged.connect(func); }
				template <typename Func>
				void RemoveMaximumSizeChangedHandler(Func &&func) { mSizeMaximumChanged.disconnect(func); }

				template <typename Func>
				boost::signals2::connection AddPreferredSizeChangedHandler(Func &&func) { return mSizePreferredChanged.connect(func); }
				template <typename Func>
				void RemovePreferredSizeChangedHandler(Func &&func) { mSizePreferredChanged.disconnect(func); }

				template <typename Func>
				boost::signals2::connection AddIsAutoSizedChangedHandler(Func &&func) { return mIsAutoSizedChanged.connect(func); }
				template <typename Func>
				void RemoveIsAutoSizedChangedHandler(Func &&func) { mIsAutoSizedChanged.disconnect(func); }

				template <typename Handler>
				boost::signals2::connection AddEffectiveStyleChangedHandler(Handler &&handler)
				{ return mStyleEffectiveChanged.connect(std::forward<Handler>(handler)); }
				
				template <typename Func>
				boost::signals2::connection AddTargetedByGestureHandler(Func &&func) { return mTargetedByGesture.connect(func); }
				template <typename Func>
				void RemoveTargetedByGestureHandler(Func &&func) { mTargetedByGesture.disconnect(func); }

				template <typename Func>
				boost::signals2::connection AddUntargetedByGestureHandler(Func &&func) { return mUntargetedByGesture.connect(func); }
				template <typename Func>
				void RemoveUntargetedByGestureHandler(Func &&func) { mUntargetedByGesture.disconnect(func); }

				void SetIsDebugSizeBoxVisible(bool debugSizeBoxVisible);
			protected:
				void SetSizeConstraints(const SizeConstraints &sizeConstraints);
				void SetMinimumSize(const boost::qvm::vec<Geometry::Length, 3> &minimumSize);
				void SetMinimumSize(Geometry::Length minimumWidth, Geometry::Length minimumHeight, Geometry::Length minimumDepth);
				void SetMaximumSize(const boost::qvm::vec<Geometry::Length, 3> &maximumSize);
				void SetMaximumSize(Geometry::Length maximumWidth, Geometry::Length maximumHeight, Geometry::Length maximumDepth);
				void SetPreferredSize(const boost::qvm::vec<Geometry::Length, 3> &preferredSize);
				void SetPreferredSize(Geometry::Length preferredWidth, Geometry::Length preferredHeight, Geometry::Length preferredDepth);

				template <typename... Tags>
				Styling::StylePseudoTagSwitch<sizeof...(Tags)> CreateStylePseudoTagSwitch(Tags &&... tags);

				bool GetIsBeingTouched() const;
				bool GetIsBeingGrabbed() const;
				void SetGestureBoundingBox(const Geometry::Box &gestureBoundingBox);
				void SetGestureBoundingBox(const Pose &pose, const boost::qvm::vec<Geometry::Length, 3> &size);

				virtual void HandleSizeChanged
				(
					const boost::qvm::vec<Geometry::Length, 3> &oldSize,
					const boost::qvm::vec<Geometry::Length, 3> &newSize
				) {}

				// HACK: Seems to only be overriden by TextLineField, for hacky reasons.
				virtual void HandlePreferredSizeChanged
				(
					const boost::qvm::vec<Geometry::Length, 3> &oldPreferredSize,
					const boost::qvm::vec<Geometry::Length, 3> &newPreferredSize
				) {}
				
				virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) {}
				
				virtual void HandlePointingStarted();
				virtual void HandlePointingEnded();
				virtual void HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched) {}
				virtual void HandleIsBeingGrabbedChanged(bool oldIsTouched, bool newIsTouched) {}
				virtual void HandleTouchStarted(const std::shared_ptr<Gestures::Touch> &touch);
				virtual void HandleTouchEnded(const std::shared_ptr<Gestures::Touch> &touch);
				virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab);
				virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab);
				virtual void HandlePushStarted(const std::shared_ptr<Gestures::Push> &push);
				virtual void HandlePushEnded(const std::shared_ptr<Gestures::Push> &push);
			private:
				using Entity::SetPose;
				using Entity::SetPosition;
				using Entity::SetOrientation;
				using Entity::SetAbsoluteOrientation;

				void SetSize
				(
					std::optional<Geometry::Length> width,
					std::optional<Geometry::Length> height,
					std::optional<Geometry::Length> depth
				);

				boost::signals2::scoped_connection mParentChangedConnection;
				boost::signals2::scoped_connection mThemeChangedConnection;

				boost::signals2::signal<void (const boost::qvm::vec<Geometry::Length, 3> &, const boost::qvm::vec<Geometry::Length, 3> &)> mSizeChanged;
				boost::qvm::vec<Geometry::Length, 3> mSize;

				boost::signals2::signal<void (const SizeConstraints &, const SizeConstraints &)> mSizeConstraintsChanged;
				boost::signals2::signal<void (const boost::qvm::vec<Geometry::Length, 3> &, const boost::qvm::vec<Geometry::Length, 3> &)> mSizeMinimumChanged;
				boost::signals2::signal<void (const boost::qvm::vec<Geometry::Length, 3> &, const boost::qvm::vec<Geometry::Length, 3> &)> mSizePreferredChanged;
				boost::signals2::signal<void (const boost::qvm::vec<Geometry::Length, 3> &, const boost::qvm::vec<Geometry::Length, 3> &)> mSizeMaximumChanged;
				SizeConstraints mSizeConstraints;

				boost::signals2::signal<void (bool, bool)> mIsAutoSizedChanged;
				bool mIsAutoSized;

				boost::signals2::signal<void (const Styling::Style &, const Styling::Style &)> mStyleEffectiveChanged;
				
				std::shared_ptr<Styling::Stylesheet> mStylesheetSpecified;
				Styling::StyleSpec mStyleSpecified;
				std::unique_ptr<Styling::Style> mStyleEffectiveOldCache;
				std::vector<Styling::StylePseudoTag> mStylePseudoTagsReserved;
				std::vector<Styling::StylePseudoTag> mStylePseudoTagsActive;

				Styling::Flow mStyleEffectiveFlow;

				boost::signals2::signal<void (std::shared_ptr<Gestures::Gesture>)> mTargetedByGesture;
				boost::signals2::signal<void (std::shared_ptr<Gestures::Gesture>)> mUntargetedByGesture;

				std::unordered_set<std::shared_ptr<const Gestures::Gesture>> mTargetingGestures;
				int mPointingCount;
				int mTouchCount;
				int mGrabCount;

				std::unique_ptr<Xr::detail::Parts::WireCube> mDebugSizeBox;

				using Entity::SetGestureBoundingBox;

				void SetPoseInternal(const Pose &pose);
				void SetSizeInternal(const Geometry::Size &size);

				void UpdateAutoSize();
				
				virtual void CacheEffectiveStyle() override final;
				void SetHasStylePseudoTag(Styling::StylePseudoTag tag, bool hasTag);
				void GrabStylePseudoTagSwitch(Styling::StylePseudoTag tag);
				void ReleaseStylePseudoTagSwitch(Styling::StylePseudoTag tag);
				
				void GrabStylePseudoTagSwitches();
				
				template <typename Arg0, typename... ArgsR>
				void GrabStylePseudoTagSwitches(Arg0 && arg0, ArgsR &&... argsR);
				
				void SetHasStylePseudoTags(Utils::array_view<const Styling::StylePseudoTag> tags, unsigned long flags);

				void OnStylesheetChanged(const std::shared_ptr<Styling::Stylesheet> &oldStylesheet, const std::shared_ptr<Styling::Stylesheet> &newStylesheet);
				virtual void OnEffectiveStyleChanged() override final;

				virtual void OnTargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture) override final;
				virtual void OnUntargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture) override final;
		};

		inline void Widget::SetPose
		(
			const boost::qvm::vec<Geometry::Length, 3> position,
			const boost::qvm::quat<double> orientation
		)
		{
			SetPose(Pose(position, orientation));
		}

		inline void Widget::SetPose(const boost::qvm::vec<Geometry::Length, 3> position)
		{
			SetPose(Pose(position));
		}

		inline void Widget::SetPose(Geometry::Length x, Geometry::Length y, Geometry::Length z)
		{
			SetPose({x, y, z});
		}

		inline void Widget::SetPosition(const boost::qvm::vec<Geometry::Length, 3> &position)
		{
			SetPose(Pose(position, GetOrientation()));
		}

		inline void Widget::SetPosition(Geometry::Length x, Geometry::Length y, Geometry::Length z)
		{
			SetPosition({ x, y, z });
		}

		inline void Widget::SetOrientation(const boost::qvm::quat<double> &orientation)
		{
			SetPose(Pose(GetPosition(), orientation));
		}

		inline const boost::qvm::vec<Geometry::Length, 3> &Widget::GetSize() const
		{
			return mSize;
		}

		inline void Widget::SetSize(Geometry::Length width, Geometry::Length height, Geometry::Length depth)
		{
			SetSize(boost::qvm::vec<Geometry::Length, 3>{ width, height, depth });
		}

		inline const SizeConstraints &Widget::GetSizeConstraints() const
		{
			return mSizeConstraints;
		}

		inline const boost::qvm::vec<Geometry::Length, 3> &Widget::GetMinimumSize() const
		{
			return GetSizeConstraints().Minimum;
		}

		inline const boost::qvm::vec<Geometry::Length, 3> &Widget::GetMaximumSize() const
		{
			return GetSizeConstraints().Maximum;
		}

		inline const boost::qvm::vec<Geometry::Length, 3> &Widget::GetPreferredSize() const
		{
			return GetSizeConstraints().Preferred;
		}

		inline bool Widget::GetIsAutoSized() const
		{
			return mIsAutoSized;
		}

		inline void Widget::SetMinimumSize(Geometry::Length minimumWidth, Geometry::Length minimumHeight, Geometry::Length minimumDepth)
		{
			SetMinimumSize({ minimumWidth, minimumHeight, minimumDepth });
		}

		inline void Widget::SetMaximumSize(Geometry::Length maximumWidth, Geometry::Length maximumHeight, Geometry::Length maximumDepth)
		{
			SetMaximumSize({ maximumWidth, maximumHeight, maximumDepth });
		}

		inline void Widget::SetPreferredSize(Geometry::Length preferredWidth, Geometry::Length preferredHeight, Geometry::Length preferredDepth)
		{
			SetPreferredSize({ preferredWidth, preferredHeight, preferredDepth });
		}
		
		template <typename... Tags>
		inline Styling::StylePseudoTagSwitch<sizeof...(Tags)> Widget::CreateStylePseudoTagSwitch(Tags &&... tags)
		{
			GrabStylePseudoTagSwitches(tags...);
			
			return Styling::StylePseudoTagSwitch<sizeof...(Tags)>(this, std::forward<Tags>(tags)...);
		}
		
		
		inline void Widget::GrabStylePseudoTagSwitches()
		{
		}
		
		template <typename Arg0, typename... ArgsR>
		inline void Widget::GrabStylePseudoTagSwitches(Arg0 && arg0, ArgsR &&... argsR)
		{
			GrabStylePseudoTagSwitch(std::forward<Arg0>(arg0));
			GrabStylePseudoTagSwitches(std::forward<ArgsR>(argsR)...);
		}
		
		inline void Widget::SetGestureBoundingBox
		(
			const Pose &pose,
			const boost::qvm::vec<Geometry::Length, 3> &size
		)
		{
			SetGestureBoundingBox(Geometry::Box(pose, size));
		}
	}
}

#include "Containers/Container.hpp"
#include "../Gestures/Grab.hpp"
#include "../Gestures/Push.hpp"
#include "../Gestures/Touch.hpp"

#endif

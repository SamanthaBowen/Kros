/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_XrUi_UiElement_hpp
#define Kros_XrUi_UiElement_hpp

#include "StylableEntity.hpp"

namespace Kros::XrUi
{
	namespace detail
	{
		namespace Parts
		{
			class WireCube;
		}
	}

	namespace Gestures
	{
		class Touch;
		class Grab;
		class Push;
	}

	class UiElement :
		public StylableEntity
	{
		friend Styling::detail::StylePseudoTagSwitchBase;

		public:
			UiElement();
			UiElement(const Utils::Text::utf8 &name);
			UiElement(Utils::Text::utf8 &&name);

			virtual ~UiElement();

			//! \param handler A function object with signiture `void (std::shared_ptr<Gestures::Gesture>)`.
			template <typename Func>
			boost::signals2::connection AddTargetedByGestureHandler(Func &&handler) { return mTargetedByGesture.connect(handler); }

			//! \param handler A function object with signiture `void (std::shared_ptr<Gestures::Gesture>)`.
			template <typename Func>
			boost::signals2::connection AddUntargetedByGestureHandler(Func &&handler) { return mUntargetedByGesture.connect(handler); }

			//! \brief Set the visibility of a wireframe indicating the Gesture Bounding Box for the purpose of debugging.
			void SetIsDebugGestureBoxVisible(bool isDebugGestureBoxVisible);

			virtual Geometry::Box GetGestureBoundingBox() const override final;
			virtual bool GetHasStylePseudoTag(Styling::StylePseudoTag tag) const override final;
			virtual std::pair<const Styling::StylePseudoTag *, const Styling::StylePseudoTag *> GetStylePseudoTags() const override final;
		protected:
			//! \brief Set the local bounding box within which Gestures must intersect in order to propogate within this Entity.
			void SetGestureBoundingBox(const Geometry::Box &box);

			void SetGestureBoundingBox(const Pose &pose, const boost::qvm::vec<Geometry::Length, 3> &size);

			bool GetIsBeingPointedAt() const;
			bool GetIsBeingTouched() const;
			bool GetIsBeingGrabbed() const;

			virtual void HandlePointingStarted() {}
			virtual void HandlePointingEnded() {}
			virtual void HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched) {}
			virtual void HandleIsBeingGrabbedChanged(bool oldIsGrabbed, bool newIsGrabbed) {}
			virtual void HandleTouchStarted(const std::shared_ptr<Gestures::Touch> &touch) {}
			virtual void HandleTouchEnded(const std::shared_ptr<Gestures::Touch> &touch) {}
			virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) {}
			virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab) {}
			virtual void HandlePushStarted(const std::shared_ptr<Gestures::Push> &push) {}
			virtual void HandlePushEnded(const std::shared_ptr<Gestures::Push> &push) {}

			template <typename... Tags>
			Styling::StylePseudoTagSwitch<sizeof...(Tags)> CreateStylePseudoTagSwitch(Tags &&... tags);
		private:
			Geometry::Box mBoundingBoxGesture;
			std::unique_ptr<XrUi::detail::Parts::WireCube> mDebugGestureBox;

			std::unordered_set<std::shared_ptr<const Gestures::Gesture>> mTargetingGestures;
			int mPointingCount;
			int mTouchCount;
			int mGrabCount;

			boost::signals2::signal<void (std::shared_ptr<Gestures::Gesture>)> mTargetedByGesture;
			boost::signals2::signal<void (std::shared_ptr<Gestures::Gesture>)> mUntargetedByGesture;

			std::vector<Styling::StylePseudoTag> mStylePseudoTagsReserved;
			std::vector<Styling::StylePseudoTag> mStylePseudoTagsActive;
			boost::signals2::signal<void (Styling::StylePseudoTag tag, bool hasTag)> mStylePseudoTagHasTagChanged;

			Styling::StylePseudoTagSwitch<1> mStyleGrabbedSwitch;

			virtual void OnTargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture) override final;
			virtual void OnUntargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture) override final;

			void OnIsBeingGrabbedChanged(bool oldIsGrabbed, bool newIsGrabbed);

			void SetHasStylePseudoTag(Styling::StylePseudoTag tag, bool hasTag);
			void GrabStylePseudoTagSwitch(Styling::StylePseudoTag tag);
			void ReleaseStylePseudoTagSwitch(Styling::StylePseudoTag tag);
			
			void GrabStylePseudoTagSwitches();
			
			template <typename Arg0, typename... ArgsR>
			void GrabStylePseudoTagSwitches(Arg0 && arg0, ArgsR &&... argsR);
			
			void SetHasStylePseudoTags(Utils::array_view<const Styling::StylePseudoTag> tags, unsigned long flags);
	};

	inline void UiElement::SetGestureBoundingBox(const Pose &pose, const boost::qvm::vec<Geometry::Length, 3> &size)
	{
		SetGestureBoundingBox(Geometry::Box(pose, size));
	}

	template <typename... Tags>
	inline Styling::StylePseudoTagSwitch<sizeof...(Tags)> UiElement::CreateStylePseudoTagSwitch(Tags &&... tags)
	{
		GrabStylePseudoTagSwitches(tags...);
		
		return Styling::StylePseudoTagSwitch<sizeof...(Tags)>(this, std::forward<Tags>(tags)...);
	}

	inline void UiElement::GrabStylePseudoTagSwitches()
	{
	}

	template <typename Arg0, typename... ArgsR>
	inline void UiElement::GrabStylePseudoTagSwitches(Arg0 && arg0, ArgsR &&... argsR)
	{
		GrabStylePseudoTagSwitch(std::forward<Arg0>(arg0));
		GrabStylePseudoTagSwitches(std::forward<ArgsR>(argsR)...);
	}
}

#include "Gestures/Grab.hpp"
#include "Gestures/Push.hpp"
#include "Gestures/Touch.hpp"

#endif

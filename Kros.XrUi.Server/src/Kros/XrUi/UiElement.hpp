#ifndef Kros_XrUi_UiElement_hpp
#define Kros_XrUi_UiElement_hpp

#include "StylableEntity.hpp"

namespace Kros::XrUi
{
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

			virtual ~UiElement() = default;

			//! \param handler A function object with signiture `void (std::shared_ptr<Gestures::Gesture>)`.
			template <typename Func>
			boost::signals2::connection AddTargetedByGestureHandler(Func &&handler) { return mTargetedByGesture.connect(handler); }

			//! \param handler A function object with signiture `void (std::shared_ptr<Gestures::Gesture>)`.
			template <typename Func>
			boost::signals2::connection AddUntargetedByGestureHandler(Func &&handler) { return mUntargetedByGesture.connect(handler); }

			bool GetHasStylePseudoTag(Styling::StylePseudoTag tag) const;

			//! \param handler A function object with signiture `void (Styling::StylePseudoTag tag, bool hasTag)`.
			template <typename Handler>
			boost::signals2::connection AddStylePseudoTagHasTagChangedHandler(Handler &&handler);
		protected:
			bool GetIsBeingPointedAt() const;
			bool GetIsBeingTouched() const;
			bool GetIsBeingGrabbed() const;

			virtual void HandlePointingStarted() {}
			virtual void HandlePointingEnded() {}
			virtual void HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched) {}
			virtual void HandleIsBeingGrabbedChanged(bool oldIsTouched, bool newIsTouched) {}
			virtual void HandleTouchStarted(const std::shared_ptr<Gestures::Touch> &touch) {}
			virtual void HandleTouchEnded(const std::shared_ptr<Gestures::Touch> &touch) {}
			virtual void HandleGrabStarted(const std::shared_ptr<Gestures::Grab> &grab) {}
			virtual void HandleGrabEnded(const std::shared_ptr<Gestures::Grab> &grab) {}
			virtual void HandlePushStarted(const std::shared_ptr<Gestures::Push> &push) {}
			virtual void HandlePushEnded(const std::shared_ptr<Gestures::Push> &push) {}

			template <typename... Tags>
			Styling::StylePseudoTagSwitch<sizeof...(Tags)> CreateStylePseudoTagSwitch(Tags &&... tags);
		private:
			std::unordered_set<std::shared_ptr<const Gestures::Gesture>> mTargetingGestures;
			int mPointingCount;
			int mTouchCount;
			int mGrabCount;

			boost::signals2::signal<void (std::shared_ptr<Gestures::Gesture>)> mTargetedByGesture;
			boost::signals2::signal<void (std::shared_ptr<Gestures::Gesture>)> mUntargetedByGesture;

			std::vector<Styling::StylePseudoTag> mStylePseudoTagsReserved;
			std::vector<Styling::StylePseudoTag> mStylePseudoTagsActive;
			boost::signals2::signal<void (Styling::StylePseudoTag tag, bool hasTag)> mStylePseudoTagHasTagChanged;

			virtual void OnTargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture) override final;
			virtual void OnUntargetedByGesture(std::shared_ptr<Gestures::Gesture> gesture) override final;

			void SetHasStylePseudoTag(Styling::StylePseudoTag tag, bool hasTag);
			void GrabStylePseudoTagSwitch(Styling::StylePseudoTag tag);
			void ReleaseStylePseudoTagSwitch(Styling::StylePseudoTag tag);
			
			void GrabStylePseudoTagSwitches();
			
			template <typename Arg0, typename... ArgsR>
			void GrabStylePseudoTagSwitches(Arg0 && arg0, ArgsR &&... argsR);
			
			void SetHasStylePseudoTags(Utils::array_view<const Styling::StylePseudoTag> tags, unsigned long flags);
	};

	template <typename Handler>
	inline boost::signals2::connection UiElement::AddStylePseudoTagHasTagChangedHandler(Handler &&handler)
	{
		return mStylePseudoTagHasTagChanged.connect(std::forward<Handler>(handler));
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

#ifndef Kros_Sdk_Simulator_Viewers_detail_HandGestureController_hpp
#define Kros_Sdk_Simulator_Viewers_detail_HandGestureController_hpp

#include <Kros/XrUi/detail/Parts/Cube.hpp>
#include <Kros/XrUi/Root.hpp>
#include <Kros/XrUi/Input/Skeletons/Skeleton.hpp>

namespace Kros::XrUi
{
	class Viewer;

	namespace Gestures
	{
		class AbsolutePointing;
		class AbsoluteTouch;
		class AbsoluteGrab;
		class AbsolutePush;
	}
}

namespace Kros::Sdk::Simulator::Viewers::detail
{
	class HandGestureController
	{
		public:
			HandGestureController(XrUi::Viewer *viewer, const XrUi::Input::Skeletons::Skeleton *skeleton);

			void InjectInto(XrUi::Root *root);
		private:
			struct DigitGestures
			{
				std::shared_ptr<XrUi::Gestures::AbsoluteTouch> Touch;
				std::shared_ptr<XrUi::Gestures::AbsolutePush> Push;
				std::unique_ptr<XrUi::detail::Parts::Cube> DebugCube;

				~DigitGestures();
			};

			struct HandGestures
			{
				DigitGestures Thumb;
				DigitGestures IndexFinger;
				DigitGestures MiddleFinger;
				DigitGestures RingFinger;
				DigitGestures PinkyFinger;

				std::shared_ptr<XrUi::Gestures::AbsolutePointing> IndexPointing;
				std::shared_ptr<XrUi::Gestures::AbsoluteGrab> Pinch;
				std::shared_ptr<XrUi::Gestures::AbsoluteGrab> Grab;
				
				std::unique_ptr<XrUi::detail::Parts::Cube> DebugCube;

				~HandGestures();
			};

			XrUi::Viewer *mViewer;
			const XrUi::Input::Skeletons::Skeleton *mSkeleton;
			HandGestures mLeftHand;
			HandGestures mRightHand;

			// TODO: Should Skeletons::Thumb and Skeletons::Finger inherit from a Skeletons::Digit?
			void InjectInto(XrUi::Root *root, const XrUi::Input::Skeletons::Hand &hand, HandGestures &gestures);
			void InjectThumbInto(XrUi::Root *root, const XrUi::Input::Skeletons::Hand &hand, DigitGestures &gestures);
			void InjectInto(XrUi::Root *root, const XrUi::Input::Skeletons::Finger &digit, DigitGestures &gestures);\

			void InjectIndexPointingInto
			(
				XrUi::Root *root,
				const XrUi::Input::Skeletons::Hand &hand,
				std::shared_ptr<XrUi::Gestures::AbsolutePointing> &gesture
			);

			void InjectPinchInto
			(
				XrUi::Root *root,
				const XrUi::Input::Skeletons::Hand &hand,
				std::shared_ptr<XrUi::Gestures::AbsoluteGrab> &gesture,
				HandGestures &gestures
			);
	};
}

#endif

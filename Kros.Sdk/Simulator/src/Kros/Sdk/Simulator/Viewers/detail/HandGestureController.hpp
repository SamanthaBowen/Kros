#ifndef Unicorn_Sdk_Simulator_Viewers_detail_HandGestureController_hpp
#define Unicorn_Sdk_Simulator_Viewers_detail_HandGestureController_hpp

#include <Unicorn/Xr/detail/Parts/Cube.hpp>
#include <Unicorn/Xr/Root.hpp>
#include <Unicorn/Xr/Input/Skeletons/Skeleton.hpp>

namespace Unicorn::Xr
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

namespace Unicorn::Sdk::Simulator::Viewers::detail
{
	class HandGestureController
	{
		public:
			HandGestureController(Xr::Viewer *viewer, const Xr::Input::Skeletons::Skeleton *skeleton);

			void InjectInto(Xr::Root *root);
		private:
			struct DigitGestures
			{
				std::shared_ptr<Xr::Gestures::AbsoluteTouch> Touch;
				std::shared_ptr<Xr::Gestures::AbsolutePush> Push;
				std::unique_ptr<Xr::detail::Parts::Cube> DebugCube;

				~DigitGestures();
			};

			struct HandGestures
			{
				DigitGestures Thumb;
				DigitGestures IndexFinger;
				DigitGestures MiddleFinger;
				DigitGestures RingFinger;
				DigitGestures PinkyFinger;

				std::shared_ptr<Xr::Gestures::AbsolutePointing> IndexPointing;
				std::shared_ptr<Xr::Gestures::AbsoluteGrab> Pinch;
				std::shared_ptr<Xr::Gestures::AbsoluteGrab> Grab;
				
				std::unique_ptr<Xr::detail::Parts::Cube> DebugCube;

				~HandGestures();
			};

			Xr::Viewer *mViewer;
			const Xr::Input::Skeletons::Skeleton *mSkeleton;
			HandGestures mLeftHand;
			HandGestures mRightHand;

			// TODO: Should Skeletons::Thumb and Skeletons::Finger inherit from a Skeletons::Digit?
			void InjectInto(Xr::Root *root, const Xr::Input::Skeletons::Hand &hand, HandGestures &gestures);
			void InjectThumbInto(Xr::Root *root, const Xr::Input::Skeletons::Hand &hand, DigitGestures &gestures);
			void InjectInto(Xr::Root *root, const Xr::Input::Skeletons::Finger &digit, DigitGestures &gestures);\

			void InjectIndexPointingInto
			(
				Xr::Root *root,
				const Xr::Input::Skeletons::Hand &hand,
				std::shared_ptr<Xr::Gestures::AbsolutePointing> &gesture
			);

			void InjectPinchInto
			(
				Xr::Root *root,
				const Xr::Input::Skeletons::Hand &hand,
				std::shared_ptr<Xr::Gestures::AbsoluteGrab> &gesture,
				HandGestures &gestures
			);
	};
}

#endif

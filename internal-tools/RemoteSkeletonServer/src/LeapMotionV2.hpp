#ifndef LeapMotionV2_hpp
#define LeapMotionV2_hpp

#include <atomic>

#ifdef WITH_LEAPORION
#include <LeapC++.h>
#else
#include <Leap.h>
#endif

#include "Unicorn/InternalTools/RemoteSkeleton/Frame.hpp"

class LeapMotionV2 :
	private Leap::Listener
{
	public:
		LeapMotionV2();
		~LeapMotionV2();

		void Update(Unicorn::InternalTools::RemoteSkeleton::Frame &frame);
	private:
		Leap::Controller mController;
		int64_t mNextFrameId;
		std::atomic_bool mConnected;

		virtual void onConnect(const Leap::Controller &controller) override final;
		virtual void onDisconnect(const Leap::Controller &controller) override final;
		virtual void onFrame(const Leap::Controller &controller) override final;
};

#endif

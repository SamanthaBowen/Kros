#ifndef Unicorn_Xr_Input_Skeletons_Hand_hpp
#define Unicorn_Xr_Input_Skeletons_Hand_hpp

#include "Unicorn/Xr/Handedness.hpp"

#include "Site.hpp"
#include "Thumb.hpp"
#include "Finger.hpp"

namespace Unicorn::Xr::Input::Skeletons
{
	class Joint;

	class Hand
	{
		private:
			Handedness mSide;
		public:
			Bone Carpus;
			Site Palm;
			Site Back;
			Thumb Thumb;
			Finger FirstFinger;
			Finger SecondFinger;
			Finger ThirdFinger;
			Finger ForthFinger;

			Hand(Handedness side, Joint *wrist);
	};
}

#endif

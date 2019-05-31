#ifndef Unicorn_Xr_Input_Skeletons_Finger_hpp
#define Unicorn_Xr_Input_Skeletons_Finger_hpp

#include "Joint.hpp"
#include "Bone.hpp"
#include "EndSite.hpp"

namespace Unicorn::Xr::Input::Skeletons
{
	class Finger
	{
		public:
			Joint Cmc;
			Bone Metacarpal;
			Joint Mcp;
			Bone ProximalPhalanx;
			Joint Pip;
			Bone IntermediatePhalanx;
			Joint Dip;
			Bone DistalPhalanx;
			EndSite Tip;

			Finger();
	};
}

#endif

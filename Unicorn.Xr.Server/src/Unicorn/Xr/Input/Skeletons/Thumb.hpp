#ifndef Unicorn_Xr_Input_Skeletons_Thumb_hpp
#define Unicorn_Xr_Input_Skeletons_Thumb_hpp

#include "Joint.hpp"
#include "Bone.hpp"
#include "EndSite.hpp"

namespace Unicorn::Xr::Input::Skeletons
{
	class Thumb
	{
		public:
			Joint Cmc;
			Bone Metacarpal;
			Joint Mcp;
			Bone ProximalPhalanx;
			Joint Ip;
			Bone DistalPhalanx;
			EndSite Tip;

			Thumb();
	};
}

#endif

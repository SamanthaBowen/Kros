#ifndef Unicorn_Xr_Input_Skeletons_Finger_hpp
#define Unicorn_Xr_Input_Skeletons_Finger_hpp

#include "Joint.hpp"
#include "Bone.hpp"
#include "EndSite.hpp"

namespace Unicorn::Xr::Input::Skeletons
{
	//! \brief Represents a finger (not a thumb) of a Hand.
	class Finger
	{
		public:
			Joint Cmc;					//!< Carpometacarpal (CMC) joint
			Bone Metacarpal;			//!< Metacarpal bone
			Joint Mcp;					//!< Metacarpophalangeal (MCP) joint
			Bone ProximalPhalanx;		//!< Proximal Phalanx bone
			Joint Pip;					//!< Proximal Interphalangeal (PIP) joint
			Bone IntermediatePhalanx;	//!< Intermediate Phalanx bone
			Joint Dip;					//!< Distal Interphalangeal (DIP) joint
			Bone DistalPhalanx;			//!< Distal Phalanx bone
			EndSite Tip;				//!< Tip of this Finger

			Finger();
	};
}

#endif

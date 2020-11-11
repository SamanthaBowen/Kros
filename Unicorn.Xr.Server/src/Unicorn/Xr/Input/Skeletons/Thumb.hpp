#ifndef Unicorn_Xr_Input_Skeletons_Thumb_hpp
#define Unicorn_Xr_Input_Skeletons_Thumb_hpp

#include "Joint.hpp"
#include "Bone.hpp"
#include "EndSite.hpp"

namespace Unicorn::Xr::Input::Skeletons
{
	/*!
		\brief Represents a thumb of a Hand.
	*/
	class Thumb
	{
		public:
			Joint Cmc;				//!< Carpometacarpal (CMC) joint
			Bone Metacarpal;		//!< Metacarpal bone
			Joint Mcp;				//!< Metacarpophalangeal (MCP) joint
			Bone ProximalPhalanx;	//!< Proximal Phalanx bone
			Joint Ip;				//!< Interphalangeal (IP) joint
			Bone DistalPhalanx;		//!< Distal Phalanx bone
			EndSite Tip;			//!< Tip of this Thumb

			Thumb();
	};
}

#endif

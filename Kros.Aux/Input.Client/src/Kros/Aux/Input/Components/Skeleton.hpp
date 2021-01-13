#ifndef Unicorn_Xr_Input_Components_Skeleton_hpp
#define Unicorn_Xr_Input_Components_Skeleton_hpp

#include "Unicorn/Aux/Input/Component.hpp"

//! \brief %Skeleton %Components.
namespace Unicorn::Aux::Input::Components::Skeleton
{
	// TODO: How to attach OpenXR metadata?
	// TODO: Joint and Bone components

	extern Component<void> Skeleton;

	extern Component<void> LeftArm;
	extern Component<void> RightArm;
	
	namespace Arm
	{
		extern Component<void> Hand;
	}

	namespace Hand
	{
		extern Component<void> Wrist;
		extern Component<void> Carpus;
		extern Component<void> Palm;
		extern Component<void> Thumb;
		extern Component<void> FirstFinger;		//!< The first finger, also called the index finger.
		extern Component<void> SecondFinger;	//!< The second finger, also called the middle finger.
		extern Component<void> ThirdFinger;		//!< The third finger, also called the ring finger.
		extern Component<void> ForthFinger;		//!< The forth finger, also called the pinky.
	}

	namespace Digit
	{
		extern Component<void> Cmc;				//!< Carpometacarpal (CMC) joint
		extern Component<void> Metacarpal;		//!< Metacarpal bone
		extern Component<void> Mcp;				//!< Metacarpophalangeal (MCP) joint
		extern Component<void> ProximalPhalanx;	//!< Proximal Phalanx bone
		extern Component<void> DistalPhalanx;	//!< Distal Phalanx bone
		extern Component<void> Tip;				//!< Tip of this Digit
	}

	namespace Thumb
	{
		using Digit::Cmc;
		using Digit::Metacarpal;
		using Digit::Mcp;
		using Digit::ProximalPhalanx;
		extern Component<void> Ip;				//!< Interphalangeal (IP) joint
		using Digit::DistalPhalanx;
		using Digit::Tip;
	}

	namespace Finger
	{
		using Digit::Cmc;
		using Digit::Metacarpal;
		using Digit::Mcp;
		using Digit::ProximalPhalanx;
		extern Component<void> Pip;					//!< Proximal Interphalangeal (PIP) joint
		extern Component<void> IntermediatePhalanx;	//!< Intermediate Phalanx bone
		extern Component<void> Dip;					//!< Distal Interphalangeal (DIP) joint
		using Digit::DistalPhalanx;
		using Digit::Tip;
	}
}

#endif

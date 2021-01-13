#ifndef Kros_XrUi_Handedness_hpp
#define Kros_XrUi_Handedness_hpp

namespace Kros::XrUi
{
	//! \brief The hand preference of the user, device, or whatever.
	enum class Handedness
	{
		None        = 0, //!< No preference exists or preference is unspecified.
		LeftHanded  = 1, //!< Left hand is preferred.
		RightHanded = 2, //!< Right hand is preferred.
	};
}

#endif

#ifndef Unicorn_Xr_Handedness_hpp
#define Unicorn_Xr_Handedness_hpp

namespace Unicorn
{
namespace Xr
{
	//! \brief The hand preference of the user, device, or whatever.
	enum class Handedness
	{
		None        = 0, //!< No preference exists or preference is unspecified.
		LeftHanded  = 1, //!< Left hand is preferred.
		RightHanded = 2, //!< Right hand is preferred.
	};
}
}

#endif

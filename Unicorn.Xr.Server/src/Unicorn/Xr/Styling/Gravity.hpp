#ifndef Unicorn_Xr_Styling_Gravity_hpp
#define Unicorn_Xr_Styling_Gravity_hpp

#include "Flow.hpp"
#include "LinearGravity.hpp"

namespace Unicorn::Xr::Styling
{
	//! \brief A vector by which to align content.
	class Gravity
	{
		public:
			static const Gravity CenterCenter;	//!< Center along all axises.
			static const Gravity CenterBack;	//!< Center horizontally and vertically, but place towards the back.

			LinearGravity X;
			LinearGravity Y;
			LinearGravity Z;

			constexpr Gravity(LinearGravity x, LinearGravity y, LinearGravity z);
			constexpr Gravity(Axis axis, LinearGravity linearGravity);
			boost::qvm::vec<double, 3> GetVector() const;
	};

	constexpr Gravity::Gravity(LinearGravity x, LinearGravity y, LinearGravity z) :
		X(x), Y(y), Z(z)
	{
	}

	inline constexpr Gravity Gravity::CenterCenter =
		Gravity(LinearGravity::Center, LinearGravity::Center, LinearGravity::Center);
	inline constexpr Gravity Gravity::CenterBack =
		Gravity(LinearGravity::Center, LinearGravity::Center, LinearGravity::Negative);

	inline constexpr Gravity::Gravity(Axis axis, LinearGravity linearGravity) :
		X(axis == Axis::X ? linearGravity : LinearGravity::Center),
		Y(axis == Axis::Y ? linearGravity : LinearGravity::Center),
		Z(axis == Axis::Z ? linearGravity : LinearGravity::Center)
	{
	}

	inline boost::qvm::vec<double, 3> Gravity::GetVector() const
	{
		return
			boost::qvm::vec<double, 3> { double(X), double(Y), double(Z) };
	}
}

#endif

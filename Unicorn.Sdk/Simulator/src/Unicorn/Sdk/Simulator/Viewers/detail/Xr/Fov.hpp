#ifndef Xr_Fov_hpp
#define Xr_Fov_hpp

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/plane_angle.hpp>
#include <openxr/openxr.h>

#include <Unicorn/Utils/Geometry/Fov.hpp>

namespace Xr
{
	class Fov
	{
		public:
			using Angle = boost::units::quantity<boost::units::si::plane_angle, float>;
			
			Fov() = default;
			constexpr Fov(XrFovf internal);
			
			constexpr operator XrFovf() const;
			constexpr operator Unicorn::Utils::Geometry::Fov() const;
			
			constexpr Angle GetLeft() const;
			constexpr Angle GetRight() const;
			constexpr Angle GetUp() const;
			constexpr Angle GetDown() const;
		private:
			XrFovf mInternal;
	};
	
	inline constexpr Fov::Fov(XrFovf internal) :
		mInternal(internal)
	{
	}
	
	inline constexpr Fov::operator XrFovf() const
	{
		return mInternal;
	}
	
	inline constexpr Fov::operator Unicorn::Utils::Geometry::Fov() const
	{
		Unicorn::Utils::Geometry::Fov result;

		result.Left = GetLeft();
		result.Right = GetRight();
		result.Top = GetUp();
		result.Bottom = GetDown();

		return result;
	}

	inline constexpr Fov::Angle Fov::GetLeft() const
	{
		return Angle::from_value(mInternal.angleLeft);
	}
	
	inline constexpr Fov::Angle Fov::GetRight() const
	{
		return Angle::from_value(mInternal.angleRight);
	}
	
	inline constexpr Fov::Angle Fov::GetUp() const
	{
		return Angle::from_value(mInternal.angleUp);
	}
	
	inline constexpr Fov::Angle Fov::GetDown() const
	{
		return Angle::from_value(mInternal.angleDown);
	}
}

#endif

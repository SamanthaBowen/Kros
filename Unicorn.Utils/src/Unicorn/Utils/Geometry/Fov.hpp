#ifndef Unicorn_Utils_Geometry_Fov_hpp
#define Unicorn_Utils_Geometry_Fov_hpp

#include <boost/units/cmath.hpp>
#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/plane_angle.hpp>

namespace Unicorn::Utils::Geometry
{
	struct Fov
	{
		public:
			using Angle = boost::units::quantity<boost::units::si::plane_angle>;

			static const Fov Zero;
			
			Angle Left;
			Angle Right;
			Angle Up;
			Angle Down;

			constexpr Fov(Angle x, Angle y);
			constexpr Fov(Angle left, Angle right, Angle up, Angle down);

			double GetAspectRatio() const;
	};

	inline constexpr Fov::Fov(Angle x, Angle y) :
		Left(-x/2.0),
		Right(x/2.0),
		Up(y/2.0),
		Down(-y/2.0)
	{
	}
	
	inline constexpr Fov::Fov(Angle left, Angle right, Angle up, Angle down) :
		Left(left),
		Right(right),
		Up(up),
		Down(down)
	{
	}

	inline constexpr const Fov Fov::Zero = Fov(Fov::Angle::from_value(0), Fov::Angle::from_value(0));

	inline double Fov::GetAspectRatio() const
	{
		return (tan(-Left)+tan(Right))/(tan(Up)+tan(-Down));
	}
}

#endif

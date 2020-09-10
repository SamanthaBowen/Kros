#ifndef Unicorn_Utils_Geometry_Fov_hpp
#define Unicorn_Utils_Geometry_Fov_hpp

#include <boost/qvm/mat.hpp>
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
			Angle Top;
			Angle Bottom;

			constexpr Fov();
			constexpr Fov(Angle x, Angle y);
			constexpr Fov(Angle left, Angle right, Angle top, Angle bottom);

			double GetAspectRatio() const;
			boost::qvm::mat<double, 4, 4> GetIntrinsicCameraMatrix() const;
	};

	inline constexpr Fov::Fov() :
		Fov(Angle::from_value(0), Angle::from_value(0))
	{
	}

	inline constexpr Fov::Fov(Angle x, Angle y) :
		Left(-x/2.0),
		Right(x/2.0),
		Top(y/2.0),
		Bottom(-y/2.0)
	{
	}
	
	inline constexpr Fov::Fov(Angle left, Angle right, Angle top, Angle bottom) :
		Left(left),
		Right(right),
		Top(top),
		Bottom(bottom)
	{
	}

	inline constexpr const Fov Fov::Zero = Fov(Fov::Angle::from_value(0), Fov::Angle::from_value(0));

	inline double Fov::GetAspectRatio() const
	{
		return (tan(Right)-tan(Left))/(tan(Top)-tan(Bottom));
	}
}

#endif

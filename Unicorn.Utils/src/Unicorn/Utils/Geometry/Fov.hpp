#ifndef Unicorn_Utils_Geometry_Fov_hpp
#define Unicorn_Utils_Geometry_Fov_hpp

#include <boost/qvm/mat.hpp>
#include <boost/units/cmath.hpp>
#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/plane_angle.hpp>

namespace Unicorn::Utils::Geometry
{
	/*!
		\brief Holds Field of View (FOV) angles.

		This can store asymmetric FOVs where, for example, the magnitudes of the left and right angle are not equal.

		The left and right angles have the same direction, so, for example,
		a symmmetric horizontal FOV of 90° would have a left angle of -45° and a right angle of 45°.
		The top and bottom angles also have the same direction, so similar statements are true vertically.

		This uses the right-hand convention where positive X is towards the right and positive Y is upwards.
	*/
	struct Fov
	{
		public:
			using Angle = boost::units::quantity<boost::units::si::plane_angle>;

			/*!
				\brief A Field of View (FOV) where all angles are 0.
			*/
			static const Fov Zero;
			
			Angle Left;		//!< The left angle, where negative angles are towards the left.
			Angle Right;	//!< The right angle, where positive angles are towards the right.
			Angle Top;		//!< The top angle, where positive angles are towards the top.
			Angle Bottom;	//!< The bottom angle, where negative angles are towards the bottom.

			/*!
				\brief Construct a zero FOV.
			*/
			constexpr Fov();

			/*!
				\brief Construct a symmetric FOV with a total horizontal angle of x and vertical of y.
			*/
			constexpr Fov(Angle x, Angle y);

			constexpr Fov(Angle left, Angle right, Angle top, Angle bottom);

			/*!
				\brief Gets the aspect ratio.

				\returns The total horizontal angle divided by the total vertical angle.
			*/
			double GetAspectRatio() const;

			/*!
				\brief Gets intrinsic camera matrix of a camera with this FOV.

				This uses the right-hand convention where positive X is rightwards, positive Y is upwards, and positive Z is backwards.

				The 4th row and column are both always (0, 0, 0, 1), and may be omitted for some calculations.
			*/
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

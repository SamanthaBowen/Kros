#ifndef Unicorn_Utils_Geometry_Ray_hpp
#define Unicorn_Utils_Geometry_Ray_hpp

#include <boost/qvm/mat.hpp>
#include <boost/qvm/swizzle.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_mat_operations.hpp>

#include "Pose.hpp"

namespace Unicorn::Utils::Geometry
{
	class Ray
	{
		public:
			Ray();
			Ray(boost::qvm::vec<double, 3> direction);
			Ray(const boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> &start, const boost::qvm::vec<double, 3> &direction);

			Ray Transformed(const Pose &pose) const;
			Ray RelativeTo(const Pose &pose) const;

			const boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> &GetStart() const;
			const boost::qvm::vec<double, 3> &GetDirection() const;

			boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> GetPointAtLength(boost::units::quantity<boost::units::si::length> length) const;
		private:
			boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> mStart;
			boost::qvm::vec<double, 3> mDirection;
	};

	inline Ray::Ray() :
		mStart(boost::qvm::zero_vec<boost::units::quantity<boost::units::si::length>, 3>()),
		mDirection({ 0.0, 0.0, -1.0 })
	{
	}

	inline Ray::Ray(boost::qvm::vec<double, 3> direction) :
		mStart(boost::qvm::zero_vec<boost::units::quantity<boost::units::si::length>, 3>()),
		mDirection(normalized(direction))
	{
	}

	inline Ray::Ray(const boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> &start, const boost::qvm::vec<double, 3> &direction) :
		mStart(start),
		mDirection(normalized(direction))
	{
	}

	inline Ray Ray::Transformed(const Pose &pose) const
	{
		return
			Ray
			(
				pose.Position + pose.Orientation * mStart,
				pose.Orientation * mDirection
			);
	}

	inline Ray Ray::RelativeTo(const Pose &pose) const
	{
		return
			Ray
			(
				boost::qvm::inverse(pose.Orientation) * (mStart - pose.Position),
				boost::qvm::inverse(pose.Orientation) * mDirection
			);
	}

	inline const boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> &Ray::GetStart() const
	{
		return mStart;
	}

	inline const boost::qvm::vec<double, 3> &Ray::GetDirection() const
	{
		return mDirection;
	}

	inline boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> Ray::GetPointAtLength
	(
		boost::units::quantity<boost::units::si::length> length
	) const
	{
		return mStart + mDirection * length;
	}

	inline Ray operator*(const boost::qvm::mat<double, 4, 4> &left, const Ray &right)
	{
		return
			Ray
			(
				boost::qvm::vec<double, 3>
				(boost::qvm::XYZ(left * boost::qvm::XYZ1(right.GetStart() / boost::units::si::meters)))
					* boost::units::si::meters,
				boost::qvm::XYZ(left * boost::qvm::XYZ0(right.GetDirection()))
			);
	}

	inline Ray operator*(const boost::qvm::quat<double> &left, const Ray &right)
	{
		return Ray(left * right.GetStart(), left * right.GetDirection());
	}
}

#endif

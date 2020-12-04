#ifndef Unicorn_Xr_Geometry_Plane_hpp
#define Unicorn_Xr_Geometry_Plane_hpp

#include <boost/qvm/mat.hpp>
#include <boost/qvm/swizzle.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_mat_operations.hpp>

#include "Quantities.hpp"
#include "Box.hpp"

namespace Unicorn::Xr::Geometry
{
	class Plane;

	Plane operator*(const boost::qvm::mat<double, 4, 4> &lhs, const Plane &rhs);

	//! \brief Describes a one-sided plane with a normal direction and a shortest distance from the origin.
	class Plane
	{
		friend Plane Geometry::operator*(const boost::qvm::mat<double, 4, 4> &lhs, const Plane &rhs);

		public:
			Plane(const boost::qvm::vec<double, 4> &equation);
			Plane(const boost::qvm::vec<double, 3> &normal, double distance);

			//! \brief Get the a, b, c, and d values of the plane equation ax + by + cz = d as a vector.
			const boost::qvm::vec<double, 4> &GetEquation() const;

			boost::qvm::vec<double, 3> GetNormal() const;
			Length GetDistance() const;
		private:
			boost::qvm::vec<double, 4> mEquation;
	};

	inline Plane::Plane(const boost::qvm::vec<double, 4> &equation) :
		mEquation(equation)
	{
	}

	inline Plane::Plane(const boost::qvm::vec<double, 3> &normal, double distance)
	{
		XYZ(mEquation) = normalized(normal);
		W(mEquation) = -distance;
	}

	inline Plane operator*(const boost::qvm::mat<double, 4, 4> &lhs, const Plane &rhs)
	{
		return Plane(transposed(inverse(lhs))*rhs.mEquation);
	}

	inline const boost::qvm::vec<double, 4> &Plane::GetEquation() const
	{
		return mEquation;
	}

	inline boost::qvm::vec<double, 3> Plane::GetNormal() const
	{
		return XYZ(mEquation);
	}

	inline Length Plane::GetDistance() const
	{
		return -W(mEquation) * boost::units::si::meters;
	}
}

#endif

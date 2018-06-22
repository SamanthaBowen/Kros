#ifndef Unicorn_Xr_Geometry_Plane_hpp
#define Unicorn_Xr_Geometry_Plane_hpp

#include <boost/qvm/mat.hpp>
#include <boost/qvm/swizzle.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_mat_operations.hpp>

#include <boost/optional.hpp>

#include "Box.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Geometry
{
	class Plane;

	Plane operator*(const boost::qvm::mat<double, 4, 4> &lhs, const Plane &rhs);

	class Plane
	{
		friend Plane Geometry::operator*(const boost::qvm::mat<double, 4, 4> &lhs, const Plane &rhs);

		public:
			Plane(const boost::qvm::vec<double, 4> &equation);
			Plane(const boost::qvm::vec<double, 3> &normal, double distance);

			const boost::qvm::vec<double, 4> &GetEquation() const;
			boost::qvm::vec<double, 3> GetNormal() const;
			double GetDistance() const;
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

	inline double Plane::GetDistance() const
	{
		return -W(mEquation);
	}
}
}
}

#endif

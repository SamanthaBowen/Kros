#ifndef Unicorn_Xr_Geometry_Box_hpp
#define Unicorn_Xr_Geometry_Box_hpp

#include <array>
#include <cmath>

#include <boost/optional/optional.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_mat_operations.hpp>
#include <boost/qvm/swizzle.hpp>

#include "Unicorn/Xr/Pose.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Geometry
{
	struct Sphere;

	struct Box
	{
		Xr::Pose Pose;
		boost::qvm::vec<double, 3> Size;

		Box() :
			Box(Xr::Pose(), boost::qvm::zero_vec<double, 3>())
		{
		}

		Box(const Xr::Pose &pose, const boost::qvm::vec<double, 3> &size) :
			Pose(pose),
			Size(size)
		{
		}

		Box(const Xr::Pose &pose, double width, double height, double depth) :
			Box(pose, boost::qvm::vec<double, 3>({{width, height, depth}}))
		{
		}

		double GetVolume() const;

		/*!
			(-x, -y, -z) -> (-x, -y, z) -> (-x, y, -z) -> ... -> (x, -y, -z) -> ... -> (x, y, z)
		*/
		std::array<boost::qvm::vec<double, 3>, 8> GetCorners() const;

		inline bool Contains(const boost::qvm::vec<double, 3> &point) const
		{
			boost::qvm::vec<double, 4> pointAdapted = Pose.GetParentToSelfTransformationMatrix() * boost::qvm::XYZ1(point);

			return
				std::abs(boost::qvm::X(pointAdapted)) <= boost::qvm::X(Size)/2 &&
				std::abs(boost::qvm::Y(pointAdapted)) <= boost::qvm::Y(Size)/2 &&
				std::abs(boost::qvm::Z(pointAdapted)) <= boost::qvm::Z(Size)/2;
		}

		Box RelativeTo(const Xr::Pose &pose) const;

		bool Contains(const Sphere &sphere) const;
		bool Intersects(const Sphere &sphere) const;

		bool Contains(const Box &other) const;

		boost::optional<boost::qvm::vec<double, 3>> Penetrates
		(
			const Box &other,
			const boost::optional<boost::qvm::vec<double, 3>> &direction = boost::none
		) const;

		boost::qvm::vec<double, 3> GetContactOffsetFrom
		(
			const Box &other,
			const boost::qvm::vec<double, 3> &direction
		) const;

		boost::qvm::vec<double, 3> GetContainmentOffsetFrom(const Box &other) const;
	};

	inline Box Box::RelativeTo(const Xr::Pose &pose) const
	{
		return Box(Pose.RelativeTo(pose), Size);
	}
}
}
}

#include "detail/BoxSphere.hpp"

inline double Unicorn::Xr::Geometry::Box::GetVolume() const
{
	return boost::qvm::X(Size) * boost::qvm::Y(Size) * boost::qvm::Z(Size);
}

inline bool Unicorn::Xr::Geometry::Box::Contains(const Unicorn::Xr::Geometry::Sphere &sphere) const
{
	Unicorn::Xr::Geometry::Sphere sphereAdapted = sphere.RelativeTo(Pose);
	auto boxHalfSize = Size/2;

	return
		Unicorn::Xr::Geometry::detail::BoxSphereContainmentCheck<0>(boxHalfSize, sphereAdapted) &&
		Unicorn::Xr::Geometry::detail::BoxSphereContainmentCheck<1>(boxHalfSize, sphereAdapted) &&
		Unicorn::Xr::Geometry::detail::BoxSphereContainmentCheck<2>(boxHalfSize, sphereAdapted);
}

inline bool Unicorn::Xr::Geometry::Box::Intersects(const Unicorn::Xr::Geometry::Sphere &sphere) const
{
	Unicorn::Xr::Geometry::Sphere sphereAdapted = sphere.RelativeTo(Pose);
	auto boxHalfSize = Size/2;

	return
		Unicorn::Xr::Geometry::detail::BoxSphereIntersectionCheck<0>(boxHalfSize, sphereAdapted) &&
		Unicorn::Xr::Geometry::detail::BoxSphereIntersectionCheck<1>(boxHalfSize, sphereAdapted) &&
		Unicorn::Xr::Geometry::detail::BoxSphereIntersectionCheck<2>(boxHalfSize, sphereAdapted);
}

#endif

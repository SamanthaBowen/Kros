#include <boost/qvm/mat.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_mat_operations.hpp>
#include <boost/qvm/swizzle.hpp>
#include "Box.hpp"

using namespace boost::qvm;
using namespace Unicorn::Xr::Geometry;

bool PointInPerfectBox(const vec<double, 3> &size, const vec<double, 4> &point)
{
	return
		abs(X(point)) <= X(size)/2 &&
		abs(Y(point)) <= Y(size)/2 &&
		abs(Z(point)) <= Z(size)/2;
}

bool Box::Contains(const vec<double, 3> &point) const
{
	vec<double, 4> pointAdapted = {{X(point), Y(point), Z(point), 1}};
	pointAdapted = Pose.GetParentToSelfTransformationMatrix() * pointAdapted;

	return PointInPerfectBox(Size, pointAdapted);
}

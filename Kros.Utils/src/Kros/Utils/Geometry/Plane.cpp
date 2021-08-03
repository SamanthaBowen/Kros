#include "Plane.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils::Geometry;

optional<vec<quantity<si::length>, 3>> Plane::GetIntersectionPoint(Ray ray) const
{
	// https://en.wikipedia.org/wiki/Line%E2%80%93plane_intersection
	// (p - p_0) dot n = 0
	// p = r_0 + r*d
	// ((r_0 + r*d) - p_0) dot n = 0
	// r*d dot n + (r_0 - p_0) dot n = 0
	// r*d dot n = (p_0 - r_0) dot n
	// d = ((p_0 - r_0) dot n)/(r dot n)

	const auto &normal = GetNormal();
	const auto &rayDir = ray.GetDirection();

	const auto rayDirDotNormal = dot(rayDir, normal);

	if (rayDirDotNormal == 0)
		return nullopt;
	else
	{
		const auto &point = GetPoint();

		const auto rayDistance =
			dot(point - ray.GetStart(), normal)/rayDirDotNormal;
		
		return ray.GetPointAtLength(rayDistance);
	}
}

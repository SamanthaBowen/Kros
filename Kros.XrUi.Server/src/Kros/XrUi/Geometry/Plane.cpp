#include "Plane.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils::Geometry;
using namespace Kros::XrUi::Geometry;

optional<Length> Plane::Intersects(const Ray& ray) const
{
	/*
		Let n = plane.Normal.
		n dot (ray.Start + ray.Direction * t) = plane.Distance
		n dot ray.Start + n dot ray.Direction * t = plane.Distance
		t = (plane.Distance - (n dot ray.Start)) / (n dot ray.Direction)

		Should intersect regardless of from the front or back of the plane.
	*/

	const auto n = GetNormal();
	const auto t = (GetDistance() - dot(n, ray.GetStart())) / dot(n, ray.GetDirection());

	if (t >= Length::from_value(0))
		return t;
	else
		return nullopt;
}

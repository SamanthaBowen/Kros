/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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

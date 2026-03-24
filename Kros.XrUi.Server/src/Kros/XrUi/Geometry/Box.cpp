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

#include "Box.hpp"

#include <array>
#include <limits>

#include <boost/qvm/map_mat_mat.hpp>
#include <boost/qvm/vec_operations.hpp>

#include "Plane.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils::Geometry;
using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;

namespace
{
	constexpr auto infLen = Length::from_value(numeric_limits<double>::infinity());

	inline Length Sum(const vec<Length, 3> &vec)
	{
		return abs(X(vec)) + abs(Y(vec)) + abs(Z(vec));
	}

	array<vec<Length, 3>, 8> GetCorners(const Box &box, const Box &fallback)
	{
		// HACK: Because quaternions * vectors with an infinite value component doesn't work.
		const auto fallbackExtreme = Sum(box.Pose.Position) + Sum(fallback.Pose.Position);

		const auto &sizeHalf = box.Size/2;
		const auto x = (X(sizeHalf) == infLen) ? fallbackExtreme : X(sizeHalf);
		const auto y = (Y(sizeHalf) == infLen) ? fallbackExtreme : Y(sizeHalf);
		const auto z = (Z(sizeHalf) == infLen) ? fallbackExtreme : Z(sizeHalf);

		return
			array<vec<Length, 3>, 8>
			{
				box.Pose.Position + box.Pose.Orientation * vec<Length, 3>{-x, -y, -z},
				box.Pose.Position + box.Pose.Orientation * vec<Length, 3>{-x, -y, z},
				box.Pose.Position + box.Pose.Orientation * vec<Length, 3>{-x, y, -z},
				box.Pose.Position + box.Pose.Orientation * vec<Length, 3>{-x, y, z},
				box.Pose.Position + box.Pose.Orientation * vec<Length, 3>{x, -y, -z},
				box.Pose.Position + box.Pose.Orientation * vec<Length, 3>{x, -y, z},
				box.Pose.Position + box.Pose.Orientation * vec<Length, 3>{x, y, -z},
				box.Pose.Position + box.Pose.Orientation * vec<Length, 3>{x, y, z}
			};
	}

	template <typename Mpv, typename DepthFunc>
	Mpv BoxGetMpv(const Box &subject, const Box &other, DepthFunc &&getDepth)
	{
		constexpr auto infLength =
			Length::from_value(numeric_limits<double>::infinity());

		// HACK: So much hack trying to get infinite sizes not to break everything.

		array<optional<vec<double, 3>>, 6> axises =
			{
				(X(subject.Size) == infLen) ? nullopt : make_optional(subject.Pose.Orientation * vec<double, 3>{ 1, 0, 0 }),
				(Y(subject.Size) == infLen) ? nullopt : make_optional(subject.Pose.Orientation * vec<double, 3>{ 0, 1, 0 }),
				(Z(subject.Size) == infLen) ? nullopt : make_optional(subject.Pose.Orientation * vec<double, 3>{ 0, 0, 1 }),
				(X(other.Size) == infLen) ? nullopt : make_optional(other.Pose.Orientation * vec<double, 3>{ 1, 0, 0 }),
				(Y(other.Size) == infLen) ? nullopt : make_optional(other.Pose.Orientation * vec<double, 3>{ 0, 1, 0 }),
				(Z(other.Size) == infLen) ? nullopt : make_optional(other.Pose.Orientation * vec<double, 3>{ 0, 0, 1 }),
			};

		const auto corners0 = GetCorners(subject, other);
		const auto corners1 = GetCorners(other, subject);

		vec<Length, 3> minimumVector;
		auto minimumDepth = infLength;

		for (const auto &axisOpt : axises)
		{
			if (axisOpt)
			{
				const auto &axis = *axisOpt;

				auto min0 = infLength;
				auto max0 = -infLength;
				auto min1 = infLength;
				auto max1 = -infLength;

				for (const auto &corner0 : corners0)
				{
					auto val = dot(axis, corner0);
					min0 = min(min0, val);
					max0 = max(max0, val);
				}

				for (const auto &corner1 : corners1)
				{
					auto val = dot(axis, corner1);
					min1 = min(min1, val);
					max1 = max(max1, val);
				}

				if (optional<Length> depth = getDepth(axis, min0, max0, min1, max1))
				{
					if (abs(*depth) < minimumDepth)
					{
						minimumDepth = abs(*depth);
						minimumVector = *depth * axis;
					}
				}
				else
					return Mpv();
			}
		}

		return minimumVector;
	}
}

array<vec<Length, 3>, 8> Box::GetCorners() const
{
	return ::GetCorners(*this, *this);
}


// TODO: ...I have no idea how this code works... There's probably a public domain algorithm I got this from, but it would be nice to have the origin for reference.
bool Box::Contains(const Box &other) const
{
	return
		bool
		(
			BoxGetMpv<optional<vec<Length, 3>>>
			(
				*this, other,
				[](auto &&axis, auto &&min0, auto &&max0, auto &&min1, auto &&max1) ->
					optional<Length>
				{
					if (min0 <= min1 && max1 <= max0)
						return 1.0*si::meters; // HACK: ...shouldn't have units?
					else
						return nullopt;
				}
			)
		);
}

optional<vec<Length, 3>> Box::Penetrates(const Box &other, const optional<vec<double, 3>> &direction) const
{
	return
		BoxGetMpv<optional<vec<Length, 3>>>
		(
			*this, other,
			[direction](auto &&axis, auto &&min0, auto &&max0, auto &&min1, auto &&max1) ->
				optional<Length>
			{
				if (max1 < min0 || max0 < min1)
					return nullopt;
				else
				{
					Length depth;

					if (direction)
					{
						double dir = dot(*direction, axis);

						if (0 < dir)
							depth = max0 - min1;
						else
							depth = min0 - max1;
					}
					else
					{
						auto depth0 = max0 - min1;
						auto depth1 = min0 - max1;

						if (abs(depth0) < abs(depth1))
							depth = depth0;
						else
							depth = depth1;
					}

					return make_optional(depth);
				}
			}
		);
}

vec<Length, 3> Box::GetContactOffsetFrom(const Box &other, const boost::qvm::vec<double, 3> &direction) const
{
	return
		BoxGetMpv<vec<Length, 3>>
		(
			*this, other,
			[direction](auto &&axis, auto &&min0, auto &&max0, auto &&min1, auto &&max1)
			{
				Length depth;

				double dir = dot(direction, axis);

				if (0 < dir)
					depth = max0 - min1;
				else
					depth = min0 - max1;

				return depth;
			}
		);
}

vec<Length, 3> Box::GetContainmentOffsetFrom(const Box &other) const
{
	return
		BoxGetMpv<vec<Length, 3>>
		(
			*this, other,
			[](auto &&axis, auto &&min0, auto &&max0, auto &&min1, auto &&max1)
			{
				Length depth;

				auto depth0 = min0 - min1;
				auto depth1 = max0 - max1;

				if (abs(depth0) < abs(depth1))
					depth = depth0;
				else
					depth = depth1;

				return depth;
			}
		);
}

namespace
{
	optional<Length> max_drop_null(optional<Length> a, optional<Length> b)
	{
		if (!a)
			return b;
		else if (!b)
			return a;
		else
			return max(a.value(), b.value());
	}
}

optional<Length> Box::Intersects(const Ray& ray) const
{
	// TODO: Test that this function actually works.

	const Ray rayLocal = Pose.GetParentToSelfTransformationMatrix() * ray;

	const Plane x0 = Plane(vec<double, 3> { -1,  0,  0 }, X(Size)/2);
	const Plane x1 = Plane(vec<double, 3> {  1,  0,  0 }, X(Size)/2);
	const Plane y0 = Plane(vec<double, 3> {  0, -1,  0 }, Y(Size)/2);
	const Plane y1 = Plane(vec<double, 3> {  0,  1,  0 }, Y(Size)/2);
	const Plane z0 = Plane(vec<double, 3> {  0,  0, -1 }, Z(Size)/2);
	const Plane z1 = Plane(vec<double, 3> {  0,  0,  1 }, Z(Size)/2);

	// Since rays are infinite, if the start is inside, a plane will always be intersected.
	optional<Length> result;
	result = max_drop_null(result, x0.Intersects(ray));
	result = max_drop_null(result, x1.Intersects(ray));
	result = max_drop_null(result, y0.Intersects(ray));
	result = max_drop_null(result, y1.Intersects(ray));
	result = max_drop_null(result, z0.Intersects(ray));
	result = max_drop_null(result, z1.Intersects(ray));

	return result;
}

#include <array>
#include <limits>

#include <boost/optional.hpp>
#include <boost/qvm/vec_operations.hpp>

#include "Box.hpp"

using namespace std;

using boost::optional;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;

inline double Sum(const vec<double, 3> &vec)
{
	return abs(X(vec)) + abs(Y(vec)) + abs(Z(vec));
}

array<vec<double, 3>, 8> GetCorners(const Box &box, const Box &fallback)
{
	// HACK: Because quaternions * vectors with an infinite value component doesn't work.
	double fallbackExtreme = Sum(box.Pose.Position) + Sum(fallback.Pose.Position);

	const auto &sizeHalf = box.Size/2;
	double x = (X(sizeHalf) == numeric_limits<double>::infinity()) ? fallbackExtreme : X(sizeHalf);
	double y = (Y(sizeHalf) == numeric_limits<double>::infinity()) ? fallbackExtreme : Y(sizeHalf);
	double z = (Z(sizeHalf) == numeric_limits<double>::infinity()) ? fallbackExtreme : Z(sizeHalf);

	return
		array<vec<double, 3>, 8>
		{{
			box.Pose.Position + box.Pose.Orientation * vec<double, 3>{{-x, -y, -z}},
			box.Pose.Position + box.Pose.Orientation * vec<double, 3>{{-x, -y, z}},
			box.Pose.Position + box.Pose.Orientation * vec<double, 3>{{-x, y, -z}},
			box.Pose.Position + box.Pose.Orientation * vec<double, 3>{{-x, y, z}},
			box.Pose.Position + box.Pose.Orientation * vec<double, 3>{{x, -y, -z}},
			box.Pose.Position + box.Pose.Orientation * vec<double, 3>{{x, -y, z}},
			box.Pose.Position + box.Pose.Orientation * vec<double, 3>{{x, y, -z}},
			box.Pose.Position + box.Pose.Orientation * vec<double, 3>{{x, y, z}}
		}};
}

optional<vec<double, 3>> Box::Penetrates(const Box &other, const optional<vec<double, 3>> &direction) const
{
	// HACK: So much hack trying to get infinite sizes not to break everything.

	array<boost::optional<vec<double, 3>>, 6> axises =
		{{
			(X(Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(Pose.Orientation * vec<double, 3>{{1, 0, 0}}),
			(Y(Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(Pose.Orientation * vec<double, 3>{{0, 1, 0}}),
			(Z(Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(Pose.Orientation * vec<double, 3>{{0, 0, 1}}),
			(X(other.Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(other.Pose.Orientation * vec<double, 3>{{1, 0, 0}}),
			(Y(other.Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(other.Pose.Orientation * vec<double, 3>{{0, 1, 0}}),
			(Z(other.Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(other.Pose.Orientation * vec<double, 3>{{0, 0, 1}}),
		}};

	array<vec<double, 3>, 8> corners0 = GetCorners(*this, other);
	array<vec<double, 3>, 8> corners1 = GetCorners(other, *this);

	vec<double, 3> minimumVector;
	double minimumDepth = numeric_limits<double>::infinity();

	for (const auto &axisOpt : axises)
	{
		if (axisOpt)
		{
			const auto &axis = *axisOpt;

			double min0 = numeric_limits<double>::infinity();
			double max0 = -numeric_limits<double>::infinity();
			double min1 = numeric_limits<double>::infinity();
			double max1 = -numeric_limits<double>::infinity();

			for (const auto &corner0 : corners0)
			{
				double val = dot(axis, corner0);
				min0 = min(min0, val);
				max0 = max(max0, val);
			}

			for (const auto &corner1 : corners1)
			{
				double val = dot(axis, corner1);
				min1 = min(min1, val);
				max1 = max(max1, val);
			}

			if (max1 < min0 || max0 < min1)
				return boost::none;
			else
			{
				double depth;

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
					double depth0 = max0 - min1;
					double depth1 = min0 - max1;

					if (abs(depth0) < abs(depth1))
						depth = depth0;
					else
						depth = depth1;
				}

				if (abs(depth) < minimumDepth)
				{
					minimumDepth = abs(depth);
					minimumVector = depth * axis;
				}
			}
		}
	}

	return minimumVector;
}

vec<double, 3> Box::GetContactOffsetFrom(const Box &other, const boost::qvm::vec<double, 3> &direction) const
{
	// HACK: So much hack trying to get infinite sizes not to break everything.

	array<boost::optional<vec<double, 3>>, 6> axises =
		{{
			(X(Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(Pose.Orientation * vec<double, 3>{{1, 0, 0}}),
			(Y(Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(Pose.Orientation * vec<double, 3>{{0, 1, 0}}),
			(Z(Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(Pose.Orientation * vec<double, 3>{{0, 0, 1}}),
			(X(other.Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(other.Pose.Orientation * vec<double, 3>{{1, 0, 0}}),
			(Y(other.Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(other.Pose.Orientation * vec<double, 3>{{0, 1, 0}}),
			(Z(other.Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(other.Pose.Orientation * vec<double, 3>{{0, 0, 1}}),
		}};

	array<vec<double, 3>, 8> corners0 = GetCorners(*this, other);
	array<vec<double, 3>, 8> corners1 = GetCorners(other, *this);

	vec<double, 3> minimumVector;
	double minimumDepth = numeric_limits<double>::infinity();

	for (const auto &axisOpt : axises)
	{
		if (axisOpt)
		{
			const auto &axis = *axisOpt;

			double min0 = numeric_limits<double>::infinity();
			double max0 = -numeric_limits<double>::infinity();
			double min1 = numeric_limits<double>::infinity();
			double max1 = -numeric_limits<double>::infinity();

			for (const auto &corner0 : corners0)
			{
				double val = dot(axis, corner0);
				min0 = min(min0, val);
				max0 = max(max0, val);
			}

			for (const auto &corner1 : corners1)
			{
				double val = dot(axis, corner1);
				min1 = min(min1, val);
				max1 = max(max1, val);
			}

			double depth;

			double dir = dot(direction, axis);

			if (0 < dir)
				depth = max0 - min1;
			else
				depth = min0 - max1;

			if (abs(depth) < minimumDepth)
			{
				minimumDepth = abs(depth);
				minimumVector = depth * axis;
			}
		}
	}

	return minimumVector;
}

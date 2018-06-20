#include "Box.hpp"

#include <array>
#include <limits>

#include <boost/optional.hpp>
#include <boost/qvm/map_mat_mat.hpp>
#include <boost/qvm/vec_operations.hpp>

using namespace std;

using boost::optional;
using boost::make_optional;

using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;

namespace
{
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
			{
				box.Pose.Position + box.Pose.Orientation * vec<double, 3>{-x, -y, -z},
				box.Pose.Position + box.Pose.Orientation * vec<double, 3>{-x, -y, z},
				box.Pose.Position + box.Pose.Orientation * vec<double, 3>{-x, y, -z},
				box.Pose.Position + box.Pose.Orientation * vec<double, 3>{-x, y, z},
				box.Pose.Position + box.Pose.Orientation * vec<double, 3>{x, -y, -z},
				box.Pose.Position + box.Pose.Orientation * vec<double, 3>{x, -y, z},
				box.Pose.Position + box.Pose.Orientation * vec<double, 3>{x, y, -z},
				box.Pose.Position + box.Pose.Orientation * vec<double, 3>{x, y, z}
			};
	}

	inline bool IsGoodDepth(const double &depth, double &out)
	{
		out = depth;
		return true;
	}

	inline bool IsGoodDepth(const optional<double> &depth, double &out)
	{
		if (depth)
		{
			out = *depth;
			return true;
		}
		else
			return false;
	}

	template <typename Mpv, typename DepthFunc>
	Mpv BoxGetMpv(const Box &subject, const Box &other, DepthFunc &&getDepth)
	{
		// HACK: So much hack trying to get infinite sizes not to break everything.

		array<boost::optional<vec<double, 3>>, 6> axises =
			{{
				(X(subject.Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(subject.Pose.Orientation * vec<double, 3>{{1, 0, 0}}),
				(Y(subject.Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(subject.Pose.Orientation * vec<double, 3>{{0, 1, 0}}),
				(Z(subject.Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(subject.Pose.Orientation * vec<double, 3>{{0, 0, 1}}),
				(X(other.Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(other.Pose.Orientation * vec<double, 3>{{1, 0, 0}}),
				(Y(other.Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(other.Pose.Orientation * vec<double, 3>{{0, 1, 0}}),
				(Z(other.Size) == numeric_limits<double>::infinity()) ? boost::none : boost::make_optional(other.Pose.Orientation * vec<double, 3>{{0, 0, 1}}),
			}};

		array<vec<double, 3>, 8> corners0 = GetCorners(subject, other);
		array<vec<double, 3>, 8> corners1 = GetCorners(other, subject);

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

				if (IsGoodDepth(getDepth(axis, min0, max0, min1, max1), depth))
				{
					if (abs(depth) < minimumDepth)
					{
						minimumDepth = abs(depth);
						minimumVector = depth * axis;
					}
				}
				else
					return Mpv();
			}
		}

		return minimumVector;
	}
}

array<vec<double, 3>, 8> Box::GetCorners() const
{
	return ::GetCorners(*this, *this);
}

bool Box::Contains(const Box &other) const
{
	return
		bool
		(
			BoxGetMpv<optional<vec<double, 3>>>
			(
				*this, other,
				[](auto &&axis, auto &&min0, auto &&max0, auto &&min1, auto &&max1) -> optional<double>
				{
					if (min0 <= min1 && max1 <= max0)
						return 1;
					else
						return boost::none;
				}
			)
		);
}

optional<vec<double, 3>> Box::Penetrates(const Box &other, const optional<vec<double, 3>> &direction) const
{
	return
		BoxGetMpv<optional<vec<double, 3>>>
		(
			*this, other,
			[direction](auto &&axis, auto &&min0, auto &&max0, auto &&min1, auto &&max1) -> optional<double>
			{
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

					return make_optional(depth);
				}
			}
		);
}

vec<double, 3> Box::GetContactOffsetFrom(const Box &other, const boost::qvm::vec<double, 3> &direction) const
{
	return
		BoxGetMpv<vec<double, 3>>
		(
			*this, other,
			[direction](auto &&axis, auto &&min0, auto &&max0, auto &&min1, auto &&max1)
			{
				double depth;

				double dir = dot(direction, axis);

				if (0 < dir)
					depth = max0 - min1;
				else
					depth = min0 - max1;

				return depth;
			}
		);
}

vec<double, 3> Box::GetContainmentOffsetFrom(const Box &other) const
{
	return
		BoxGetMpv<vec<double, 3>>
		(
			*this, other,
			[](auto &&axis, auto &&min0, auto &&max0, auto &&min1, auto &&max1)
			{
				double depth;

				double depth0 = min0 - min1;
				double depth1 = max0 - max1;

				if (abs(depth0) < abs(depth1))
					depth = depth0;
				else
					depth = depth1;

				return depth;
			}
		);
}

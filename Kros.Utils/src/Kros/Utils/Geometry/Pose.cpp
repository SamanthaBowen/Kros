#include "Pose.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils;
using namespace Kros::Utils::Geometry;

Pose Geometry::operator*(const boost::qvm::quat<double> &lhs, const Pose &rhs)
{
	return
		Pose
		(
			lhs * rhs.Position,
			lhs * rhs.Orientation
		);
}

inline std::string Geometry::to_string(const Pose &pose)
{
	const auto positionInMeters = pose.Position / boost::units::si::meters;

	return
		std::string("[(") +
		"x=" + std::to_string(boost::qvm::X(positionInMeters)) + "m" ", " +
		"y=" + std::to_string(boost::qvm::Y(positionInMeters)) + "m" ", " +
		"z=" + std::to_string(boost::qvm::Z(positionInMeters)) + "m" "), (" +
		"qs=" + std::to_string(boost::qvm::S(pose.Orientation)) + ", " +
		"qx=" + std::to_string(boost::qvm::X(pose.Orientation)) + ", " +
		"qy=" + std::to_string(boost::qvm::Y(pose.Orientation)) + ", " +
		"qz=" + std::to_string(boost::qvm::Z(pose.Orientation)) + ")]";
}

Pose Pose::OffsetBy(Pose offset) const
{
	return
		Pose
		(
			Position + (Orientation * offset.Position),
			Orientation * offset.Orientation
		);
}

Pose Pose::OffsetBy(boost::qvm::vec<Length, 3> positionOffset) const
{
	return
		Pose
		(
			Position + (Orientation * positionOffset),
			Orientation
		);
}

Pose Pose::OffsetBy(quat<double> orientationOffset) const
{
	return
		Pose
		(
			Position,
			Orientation * orientationOffset
		);
}

Pose Pose::RelativeTo(Pose origin) const
{
	return
		Pose
		(
			boost::qvm::inverse(origin.Orientation) * (Position - origin.Position),
			boost::qvm::inverse(origin.Orientation) * Orientation
		);
}

mat<double, 4, 4> Pose::GetSelfToParentTransformationMatrix() const
{
	mat<double, 4, 4> m;

	XYZ(col<0>(m)) = Orientation * vec<double, 3>({ 1, 0, 0 });
	XYZ(col<1>(m)) = Orientation * vec<double, 3>({ 0, 1, 0 });
	XYZ(col<2>(m)) = Orientation * vec<double, 3>({ 0, 0, 1 });
	XYZ(col<3>(m)) = Position / si::meters;

	row<3>(m) = vec<double, 4>({ 0, 0, 0, 1 });

	return m;
}

mat<double, 4, 4> Pose::GetParentToSelfTransformationMatrix() const
{
	return inverse(GetSelfToParentTransformationMatrix());
}

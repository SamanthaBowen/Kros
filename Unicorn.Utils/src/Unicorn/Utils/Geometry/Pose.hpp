#ifndef Unicorn_Utils_Geometry_Pose_hpp
#define Unicorn_Utils_Geometry_Pose_hpp

#include <boost/qvm/mat.hpp>
#include <boost/qvm/mat_operations.hpp>

#include <boost/qvm/map_mat_vec.hpp>
#include <boost/qvm/map_vec_mat.hpp>

#include <boost/qvm/quat.hpp>
#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/quat_operations.hpp>
#include <boost/qvm/quat_vec_operations.hpp>

#include <boost/qvm/swizzle.hpp>

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_operations.hpp>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

#include "BoostExtension/qvm_units.hpp"

namespace Unicorn::Utils::Geometry
{
	/*!
		\ingroup Unicorn_Cpp_Utils
		\brief Represents a position and orientation.

		This uses the right-hand convention where positive X is rightwards, positive Y is upwards, and positive Z is backwards.
	*/
	struct Pose
	{
		using Length = boost::units::quantity<boost::units::si::length>;

		boost::qvm::vec<Length, 3> Position;	//!< The point in the parent space.
		boost::qvm::quat<double> Orientation;	//!< The orientation in the parent space.

		/*!
			\brief Construct a pose at the center of the parent space with no rotation in the parent space
		*/
		Pose() :
			Pose(boost::qvm::zero_vec<Length, 3>(), boost::qvm::identity_quat<double>())
		{
		}

		explicit Pose(const boost::qvm::vec<Length, 3> &position, const boost::qvm::quat<double> &orientation) :
			Position(position),
			Orientation(orientation)
		{
		}

		/*!
			\brief Construct a pose with the given position and with no rotation in the parent space.
		*/
		explicit Pose(boost::qvm::vec<Length, 3> position) :
			Pose(position, boost::qvm::identity_quat<double>())
		{
		}

		/*!
			\brief Construct a pose with the given orientation at the center of the parent space.
		*/
		explicit Pose(boost::qvm::quat<double> orientation) :
			Position(boost::qvm::zero_vec<Length, 3>()),
			Orientation(orientation)
		{
		}

		/*!
			\brief Construct a pose with the given position and with no rotation in the parent space.
		*/
		explicit Pose(Length x, Length y, Length z) :
			Pose({ x, y, z }, boost::qvm::identity_quat<double>())
		{
		}

		explicit Pose(Length x, Length y, Length z, const boost::qvm::quat<double> &orientation) :
			Pose({ x, y, z }, orientation)
		{
		}

		bool operator==(const Pose &rhs) const;
		bool operator!=(const Pose &rhs) const;

		/*!
			\brief Gets the position in meters.

			\returns The position with each element divided by 1 meter.
		*/
		inline boost::qvm::vec<double, 3> GetPositionInMeters() const
		{
			return Position / boost::units::si::meters;
		}

		/*!
			Get the transformation matrix from the self/local space to the parent space.

			Since boost::qvm::mat can't have elements are different types, what should be length
			elements are converted to unitless numbers assumed to be in meters.

			\return The transformation matrix from the self/local space to the parent space.
		*/
		inline boost::qvm::mat<double, 4, 4> GetSelfToParentTransformationMatrix() const
		{
			boost::qvm::mat<double, 4, 4> m;

			XYZ(boost::qvm::col<0>(m)) = Orientation * boost::qvm::vec<double, 3>({ 1, 0, 0 });
			XYZ(boost::qvm::col<1>(m)) = Orientation * boost::qvm::vec<double, 3>({ 0, 1, 0 });
			XYZ(boost::qvm::col<2>(m)) = Orientation * boost::qvm::vec<double, 3>({ 0, 0, 1 });
			XYZ(boost::qvm::col<3>(m)) = GetPositionInMeters();

			boost::qvm::row<3>(m) = boost::qvm::vec<double, 4>({ 0, 0, 0, 1 });

			return m;
		}

		/*!
			Get the transformation matrix from the parent space to the self/local space.

			Since boost::qvm::mat can't have elements are different types, what should be length
			elements are converted to unitless numbers assumed to be in meters.

			\return The transformation matrix from the parent space to the self/local space.
		*/
		boost::qvm::mat<double, 4, 4> GetParentToSelfTransformationMatrix() const
		{
			return boost::qvm::inverse(GetSelfToParentTransformationMatrix());
		}

		/*!
			\return The absolute Pose of this space's child with offset.
		*/
		Pose OffsetBy(const Pose &offset) const;

		/*!
			\return If this Pose and origin are in the same space, this Pose transformed to origin's space.
		*/
		Pose RelativeTo(const Pose &origin) const;
	};

	inline bool Pose::operator==(const Pose &rhs) const
	{
		return
			(Position == rhs.Position) &&
			(Orientation == rhs.Orientation);
	}

	inline bool Pose::operator!=(const Pose &rhs) const
	{
		return
			(Position != rhs.Position) ||
			(Orientation != rhs.Orientation);
	}

	inline Pose Pose::OffsetBy(const Pose &offset) const
	{
		return
			Pose
			(
				Position + (Orientation * offset.Position),
				Orientation * offset.Orientation
			);
	}

	inline Pose Pose::RelativeTo(const Pose &origin) const
	{
		return
			Pose
			(
				boost::qvm::inverse(origin.Orientation) * (Position - origin.Position),
				boost::qvm::inverse(origin.Orientation) * Orientation
			);
	}

	inline Pose operator*(const boost::qvm::quat<double> &lhs, const Pose &rhs)
	{
		return
			Pose
			(
				lhs * rhs.Position,
				lhs * rhs.Orientation
			);
	}

	inline void swap(Pose &lhs, Pose &rhs)
	{
		std::swap(X(lhs.Position), X(rhs.Position));
		std::swap(Y(lhs.Position), Y(rhs.Position));
		std::swap(Z(lhs.Position), Z(rhs.Position));

		std::swap(S(lhs.Orientation), S(rhs.Orientation));
		std::swap(X(lhs.Orientation), X(rhs.Orientation));
		std::swap(Y(lhs.Orientation), Y(rhs.Orientation));
		std::swap(Z(lhs.Orientation), Z(rhs.Orientation));
	}

	inline std::string to_string(const Pose &pose)
	{
		const auto positionInMeters = pose.GetPositionInMeters();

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
}

#endif

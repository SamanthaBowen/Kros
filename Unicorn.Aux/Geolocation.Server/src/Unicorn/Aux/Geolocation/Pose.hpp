#ifndef Unicorn_Aux_Geolocation_Pose_hpp
#define Unicorn_Aux_Geolocation_Pose_hpp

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

#include <Unicorn/Utils/Math/BoostExtension/qvm_units.hpp>

namespace Unicorn
{
namespace Aux
{
namespace Geolocation
{
	/*!
		\brief Represents a position and orientation.
	*/
	struct Pose
	{
		public:
			using Length = boost::units::quantity<boost::units::si::length>;

			Pose() :
				Pose(boost::qvm::zero_vec<Length, 3>(), boost::qvm::identity_quat<double>())
			{
			}

			explicit Pose(const boost::qvm::vec<Length, 3> &position, const boost::qvm::quat<double> &orientation) :
				Position(position),
				Orientation(orientation)
			{
			}

			explicit Pose(const boost::qvm::vec<Length, 3> &position) :
				Pose(position, boost::qvm::identity_quat<double>())
			{
			}

			explicit Pose(Length x, Length y, Length z) :
				Pose({ x, y, z }, boost::qvm::identity_quat<double>())
			{
			}

			explicit Pose(Length x, Length y, Length z, const boost::qvm::quat<double> &orientation) :
				Pose({ x, y, z }, orientation)
			{
			}

			boost::qvm::vec<Length, 3> Position;
			boost::qvm::quat<double> Orientation;

			bool operator==(const Pose &rhs) const;
			bool operator!=(const Pose &rhs) const;

			// TODO: Document that this assumes meters.
			/*!
				\return The transformation matrix from the self/local space to the parent space.
			*/
			boost::qvm::mat<double, 4, 4> GetSelfToParentTransformationMatrix() const
			{
				boost::qvm::mat<double, 4, 4> m;

				XYZ(boost::qvm::col<0>(m)) = Orientation * boost::qvm::vec<double, 3>({ 1, 0, 0 });
				XYZ(boost::qvm::col<1>(m)) = Orientation * boost::qvm::vec<double, 3>({ 0, 1, 0 });
				XYZ(boost::qvm::col<2>(m)) = Orientation * boost::qvm::vec<double, 3>({ 0, 0, 1 });
				XYZ(boost::qvm::col<3>(m)) =
					boost::qvm::vec<double, 3>
					{
						double(X(Position) / boost::units::si::meters),
						double(Y(Position) / boost::units::si::meters),
						double(Z(Position) / boost::units::si::meters)
					};

				boost::qvm::row<3>(m) = boost::qvm::vec<double, 4>({ 0, 0, 0, 1 });

				return m;
			}

			// TODO: Document that this assumes meters.
			/*!
				\return The transformation matrix from the parent space to the self/local space.
			*/
			boost::qvm::mat<double, 4, 4> GetParentToSelfTransformationMatrix() const
			{
				return boost::qvm::inverse(GetSelfToParentTransformationMatrix());
			}

			// TODO: Document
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
				boost::qvm::vec<Pose::Length, 3>(lhs * rhs.Position),
				lhs * rhs.Orientation
			);
	}
}
}
}

#endif

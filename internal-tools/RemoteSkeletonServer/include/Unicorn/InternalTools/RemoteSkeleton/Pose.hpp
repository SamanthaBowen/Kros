#ifndef Unicorn_InternalTools_RemoteSkeleton_Pose_hpp
#define Unicorn_InternalTools_RemoteSkeleton_Pose_hpp

#if __cplusplus >= 201703L
	#ifndef UNICORN_USING_CPP_LEAST2017
	#define UNICORN_USING_CPP_LEAST2017
	#endif
#endif

#ifdef UNICORN_USING_CPP_LEAST2017
#include <Unicorn/Utils/Math/Pose.hpp>
#else
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_operations.hpp>
#include <boost/qvm/quat.hpp>
#include <boost/qvm/quat_operations.hpp>
#endif

namespace Unicorn::InternalTools::RemoteSkeleton
{
	#ifdef UNICORN_USING_CPP_LEAST2017
	using Pose = Unicorn::Utils::Math::Pose;
	#else
	struct Pose
	{
		using Length = double;

		boost::qvm::vec<double, 3> Position;
		boost::qvm::quat<double> Orientation;

		inline Pose() :
			Position(boost::qvm::zero_vec<double, 3>()),
			Orientation(boost::qvm::identity_quat<double>())
		{
		}

		inline Pose(const boost::qvm::vec<double, 3> &position, const boost::qvm::quat<double> &orientation) :
			Position(position),
			Orientation(orientation)
		{
		}
	};

	static_assert
	(
		std::is_standard_layout<Pose>::value and
		sizeof(Pose) ==
			3*sizeof(double) +
			4*sizeof(double)
	);
	#endif
}

#endif

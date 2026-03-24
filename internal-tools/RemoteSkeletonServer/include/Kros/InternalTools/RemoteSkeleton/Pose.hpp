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

#ifndef Kros_InternalTools_RemoteSkeleton_Pose_hpp
#define Kros_InternalTools_RemoteSkeleton_Pose_hpp

#ifndef NO_KROS
#include <Kros/Utils/Geometry/Pose.hpp>
#else
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_operations.hpp>
#include <boost/qvm/quat.hpp>
#include <boost/qvm/quat_operations.hpp>
#endif

namespace Kros::InternalTools::RemoteSkeleton
{
	#ifndef NO_KROS
	using Pose = Kros::Utils::Geometry::Pose;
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

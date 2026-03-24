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

#ifndef Kros_XrUi_Gestures_PushInfo_hpp
#define Kros_XrUi_Gestures_PushInfo_hpp

#include <boost/qvm/quat.hpp>

#include "Kros/XrUi/Pose.hpp"
#include "Kros/XrUi/Geometry/Sphere.hpp"

namespace Kros::XrUi::Gestures
{
	//! \brief Describes a push state with a box and direction.
	class PushInfo
	{
		public:
			PushInfo();
			PushInfo(const Geometry::Box &box, const boost::qvm::vec<double, 3> &direction);

			PushInfo RelativeTo(const Pose &pose) const;

			Geometry::Box GetBox() const;
			boost::qvm::vec<double, 3> GetDirection() const;

			//! \brief Get the Pose of the box.
			Pose GetPose() const;
		private:
			Geometry::Box mBox;
			boost::qvm::vec<double, 3> mDirection;
	};

	inline PushInfo::PushInfo() :
		PushInfo(Geometry::Box(), { 0, 0, 0 })
	{
	}

	inline PushInfo::PushInfo(const Geometry::Box &box, const boost::qvm::vec<double, 3> &direction) :
		mBox(box),
		mDirection(direction)
	{
	}

	inline PushInfo PushInfo::RelativeTo(const Pose &pose) const
	{
		return PushInfo(mBox.RelativeTo(pose), inverse(pose.Orientation)*mDirection);
	}

	inline Geometry::Box PushInfo::GetBox() const
	{
		return mBox;
	}

	inline boost::qvm::vec<double, 3> PushInfo::GetDirection() const
	{
		return mDirection;
	}

	inline Pose PushInfo::GetPose() const
	{
		return mBox.Pose;
	}
}

#endif

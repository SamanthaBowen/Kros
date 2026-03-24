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

#ifndef Kros_XrUi_Gestures_GrabInfo_hpp
#define Kros_XrUi_Gestures_GrabInfo_hpp

#include <boost/qvm/quat.hpp>

#include "Kros/XrUi/Pose.hpp"
#include "Kros/XrUi/Geometry/Sphere.hpp"

namespace Kros::XrUi::Gestures
{
	//! \brief Describes a grab state with a sphere and orientation.
	class GrabInfo
	{
		public:
			GrabInfo();
			GrabInfo(const Geometry::Sphere &sphere, const boost::qvm::quat<double> &orientation);
			GrabInfo(const Pose &pose, Geometry::Length radius);

			GrabInfo RelativeTo(const Pose &pose) const;

			Geometry::Sphere GetSphere() const;
			boost::qvm::quat<double> GetOrientation() const;

			//! \brief Get the Pose with the position of the sphere and this GrabInfo's orientation.
			Pose GetPose() const;

			//! \brief Get the radius of the sphere.
			Geometry::Length GetRadius() const;
		private:
			Geometry::Sphere mSphere;
			boost::qvm::quat<double> mOrientation;
	};

	inline GrabInfo::GrabInfo() :
		GrabInfo(Pose(), Pose::Length::from_value(0))
	{
	}

	inline GrabInfo::GrabInfo(const Geometry::Sphere &sphere, const boost::qvm::quat<double> &orientation) :
		mSphere(sphere),
		mOrientation(orientation)
	{
	}

	inline GrabInfo::GrabInfo(const Pose &pose, Geometry::Length radius) :
		mSphere(pose.Position, radius),
		mOrientation(pose.Orientation)
	{
	}

	inline GrabInfo GrabInfo::RelativeTo(const Pose &pose) const
	{
		return GrabInfo(mSphere.RelativeTo(pose), inverse(pose.Orientation)*mOrientation);
	}

	inline Geometry::Sphere GrabInfo::GetSphere() const
	{
		return mSphere;
	}

	inline boost::qvm::quat<double> GrabInfo::GetOrientation() const
	{
		return mOrientation;
	}

	inline Pose GrabInfo::GetPose() const
	{
		return Pose(mSphere.Center, mOrientation);
	}

	inline Geometry::Length GrabInfo::GetRadius() const
	{
		return mSphere.Radius;
	}
}

#endif

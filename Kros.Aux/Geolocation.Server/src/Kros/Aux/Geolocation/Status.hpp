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

#ifndef Kros_Aux_Geolocation_Status_hpp
#define Kros_Aux_Geolocation_Status_hpp

#include "Location.hpp"
#include "CompassOrientation.hpp"
#include "Pose.hpp"

namespace Kros::Aux::Geolocation
{
	//! \brief Represents a pose measurement in Earth's reference frame.
	class Status
	{
		public:
			//! \brief Construct with default pose.
			Status() = default;
			// TODO: ApproximateLocation and ApproximateOrientation.
			explicit Status(const Pose &pose);
			explicit Status(const Location &location);
			Status(const Location &location, const CompassOrientation &compassOrientation);

			//! \brief Explicit cast to Pose with ECEF coordinates relative to Earth's reference frame.
			explicit operator const Pose &() const;

			// TODO: ApproximatePose
			Status OffsetBy(const Pose &offset) const;

			Location GetLocation() const;
			CompassOrientation GetCompassOrientation() const;
		private:
			Pose mPose;
	};

	inline Status::Status(const Pose &pose) :
		mPose(pose)
	{
	}

	inline Status::Status(const Location &location) :
		Status(location, CompassOrientation())
	{
	}

	inline Status::operator const Pose &() const
	{
		return mPose;
	}

	inline Status Status::OffsetBy(const Pose &offset) const
	{
		return Status(mPose.OffsetBy(offset));
	}

	inline Location Status::GetLocation() const
	{
		return Location(mPose.Position);
	}
}

#endif

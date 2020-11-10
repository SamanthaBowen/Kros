#ifndef Unicorn_Aux_Geolocation_Status_hpp
#define Unicorn_Aux_Geolocation_Status_hpp

#include "Location.hpp"
#include "CompassOrientation.hpp"
#include "Pose.hpp"

namespace Unicorn::Aux::Geolocation
{
	/*!
		\brief Represents a pose measurement in Earth's reference frame.
	*/
	class Status
	{
		public:
			/*!
				\brief Construct with default pose.
			*/
			Status() = default;
			// TODO: ApproximateLocation and ApproximateOrientation.
			explicit Status(const Pose &pose);
			explicit Status(const Location &location);
			Status(const Location &location, const CompassOrientation &compassOrientation);

			/*!
				\brief Explicit cast to Pose with ECEF coordinates relative to Earth's reference frame.
			*/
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

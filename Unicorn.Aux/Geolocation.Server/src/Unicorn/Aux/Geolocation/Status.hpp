#ifndef Unicorn_Aux_Geolocation_Status_hpp
#define Unicorn_Aux_Geolocation_Status_hpp

#include "Location.hpp"
#include "Orientation.hpp"
#include "Pose.hpp"

namespace Unicorn::Aux::Geolocation
{
	class Status
	{
		public:
			Status() = default;
			// TODO: ApproximateLocation and ApproximateOrientation.
			explicit Status(const Pose &pose);
			explicit Status(const Location &location);
			Status(const Location &location, const Orientation &orientation);

			explicit operator const Pose &() const;

			// TODO: ApproximatePose
			Status OffsetBy(const Pose &offset) const;

			Location GetLocation() const;
			Orientation GetOrientation() const;
		private:
			Pose mPose;
	};

	inline Status::Status(const Pose &pose) :
		mPose(pose)
	{
	}

	inline Status::Status(const Location &location) :
		Status(location, Orientation())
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

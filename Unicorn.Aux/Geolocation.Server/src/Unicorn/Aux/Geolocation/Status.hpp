#ifndef Unicorn_Aux_Geolocation_Status_hpp
#define Unicorn_Aux_Geolocation_Status_hpp

#include "Location.hpp"
#include "Orientation.hpp"
#include "Pose.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Geolocation
{
	class Status
	{
		public:
			Status() = default;
			// TODO: ApproximateLocation and ApproximateOrientation.
			Status(const Pose &pose);
			Status(const Location &location, const Orientation &orientation);

			// TODO: ApproximatePose
			Status OffsetBy(const Pose &offset) const;
		private:
			Pose mPose;
	};

	inline Status::Status(const Pose &pose) :
		mPose(pose)
	{
	}

	inline Status::Status(const Location &location, const Orientation &orientation) :
		mPose(location.GetXYZ(), orientation.GetQuaternion())
	{
	}

	inline Status Status::OffsetBy(const Pose &offset) const
	{
		return Status(mPose.OffsetBy(offset));
	}
}
}
}

#endif

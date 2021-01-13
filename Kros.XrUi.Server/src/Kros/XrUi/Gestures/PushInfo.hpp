#ifndef Unicorn_Xr_Gestures_PushInfo_hpp
#define Unicorn_Xr_Gestures_PushInfo_hpp

#include <boost/qvm/quat.hpp>

#include "Unicorn/Xr/Pose.hpp"
#include "Unicorn/Xr/Geometry/Sphere.hpp"

namespace Unicorn::Xr::Gestures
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

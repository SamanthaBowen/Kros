#ifndef Xr_Pose_hpp
#define Xr_Pose_hpp

#include <openxr/openxr.h>
#include <Unicorn/Xr/Pose.hpp>

namespace Xr
{
	class Pose
	{
		public:
			static const Pose Identity;
			
			Pose(const Unicorn::Xr::Pose &other);
			constexpr Pose(const XrPosef &other);
			
			operator Unicorn::Xr::Pose() const;
			constexpr operator const XrPosef &() const;
		private:
			XrPosef mInternal;
	};
	
	inline Pose::Pose(const Unicorn::Xr::Pose &other)
	{
		mInternal.orientation.x = X(other.Orientation);
		mInternal.orientation.y = Y(other.Orientation);
		mInternal.orientation.z = Z(other.Orientation);
		mInternal.orientation.w = S(other.Orientation);
		
		mInternal.position.x = X(other.Position) / boost::units::si::meters;
		mInternal.position.y = Y(other.Position) / boost::units::si::meters;
		mInternal.position.z = Z(other.Position) / boost::units::si::meters;
	}
	
	inline constexpr Pose::Pose(const XrPosef &other) :
		mInternal(other)
	{
	}
	
	inline constexpr const Pose Pose::Identity(XrPosef { { 0, 0, 0, 1}, { 0, 0, 0 } });
	
	inline Pose::operator Unicorn::Xr::Pose() const
	{
		Unicorn::Xr::Pose pose;
		
		pose.Orientation =
			normalized
			(
				boost::qvm::quat<double>
				{
					mInternal.orientation.w,
					mInternal.orientation.x,
					mInternal.orientation.y,
					mInternal.orientation.z
				}
			);
		
		pose.Position =
			boost::qvm::vec<Unicorn::Xr::Geometry::Length, 3>
			{
				mInternal.position.x * boost::units::si::meters,
				mInternal.position.y * boost::units::si::meters,
				mInternal.position.z * boost::units::si::meters
			};
		
		return pose;
	}
	
	inline constexpr Pose::operator const XrPosef &() const
	{
		return mInternal;
	}
}

#endif

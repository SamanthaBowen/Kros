#ifndef Xr_Space_hpp
#define Xr_Space_hpp

#include <openxr/openxr.h>
#include <Unicorn/Xr/Geometry/SpaceRelation.hpp>

#include "Time.hpp"

namespace Xr
{
	class Session;
	
	class Space
	{
		friend Session;
		
		public:
			constexpr Space();
			constexpr Space(std::nullptr_t np);
			Space(const Space &other);
			Space(Space &&other);
			
			operator XrSpace() const;
			
			Space &operator =(const Space &rhs) = delete;
			Space &operator =(Space &&rhs);
			constexpr Space &operator =(std::nullptr_t np);
			
			Unicorn::Xr::Geometry::SpaceRelation Locate(XrSpace base, Time time, void *next, Result &result);
			Unicorn::Xr::Geometry::SpaceRelation Locate(XrSpace base, Time time, Result &result);
			Unicorn::Xr::Geometry::SpaceRelation Locate(XrSpace base, Time time);
		private:
			std::shared_ptr<XrSpace> mInternal;
			
			explicit Space(XrSpace internal);
			
			XrSpace GetInternal() const;
	};
	
	inline constexpr Space::Space() :
		mInternal(nullptr)
	{
	}
	
	inline constexpr Space::Space(std::nullptr_t np) :
		mInternal(np)
	{
	}
	
	inline Space::Space(const Space &other) :
		mInternal(other.mInternal)
	{
	}
	
	inline Space::Space(Space &&other) :
		mInternal(std::move(other.mInternal))
	{
	}
	
	inline Space::Space(XrSpace internal)
	{
		if (internal == XR_NULL_HANDLE)
			mInternal = nullptr;
		else
			mInternal = std::make_shared<XrSpace>(internal);
	}
	
	inline Space::operator XrSpace() const
	{
		return GetInternal();
	}
	
	inline Space &Space::operator =(Space &&rhs)
	{
		std::swap(mInternal, rhs.mInternal);
		return *this;
	}
	
	inline constexpr Space &Space::operator =(std::nullptr_t np)
	{
		mInternal = np;
		return *this;
	}
	
	inline Unicorn::Xr::Geometry::SpaceRelation Space::Locate(XrSpace base, Time time, void *next, Result &result)
	{
		XrSpaceVelocity velocity { XR_TYPE_SPACE_VELOCITY, next, 0 };
		XrSpaceLocation location { XR_TYPE_SPACE_LOCATION, &velocity, 0 };
		
		result = xrLocateSpace(GetInternal(), base, time, &location);
		
		Unicorn::Xr::Geometry::SpaceRelation relation;
		
		// TODO: Provide Tracked bits, somehow.
		
		if (location.locationFlags & XR_SPACE_LOCATION_ORIENTATION_VALID_BIT)
		{
			relation.Orientation =
				normalized
				(
					boost::qvm::quat<double>
					{
						location.pose.orientation.w,
						location.pose.orientation.x,
						location.pose.orientation.y,
						location.pose.orientation.z
					}
				);
		}
		if (location.locationFlags & XR_SPACE_LOCATION_POSITION_VALID_BIT)
		{
			relation.Position =
				boost::qvm::vec<Unicorn::Xr::Geometry::Length, 3>
				{
					location.pose.position.x * boost::units::si::meters,
					location.pose.position.y * boost::units::si::meters,
					location.pose.position.z * boost::units::si::meters
				};
		}
		
		if (velocity.velocityFlags & XR_SPACE_VELOCITY_LINEAR_VALID_BIT)
		{
			relation.LinearVelocity =
				boost::qvm::vec<boost::units::quantity<boost::units::si::velocity>, 3>
				{
					velocity.linearVelocity.x * boost::units::si::meters / boost::units::si::second,
					velocity.linearVelocity.y * boost::units::si::meters / boost::units::si::second,
					velocity.linearVelocity.z * boost::units::si::meters / boost::units::si::second
				};
		}
		if (velocity.velocityFlags & XR_SPACE_VELOCITY_ANGULAR_VALID_BIT)
		{
			relation.AngularVelocity =
				boost::qvm::vec<boost::units::quantity<boost::units::si::angular_velocity>, 3>
				{
					velocity.angularVelocity.x * boost::units::si::radians / boost::units::si::second,
					velocity.angularVelocity.y * boost::units::si::radians / boost::units::si::second,
					velocity.angularVelocity.z * boost::units::si::radians / boost::units::si::second
				};
		}
		
		return relation;
	}
	
	inline Unicorn::Xr::Geometry::SpaceRelation Space::Locate(XrSpace base, Time time, Result &result)
	{
		return Locate(base, time, nullptr, result);
	}
	
	inline Unicorn::Xr::Geometry::SpaceRelation Space::Locate(XrSpace base, Time time)
	{
		Result result;
		auto relation = Locate(base, time, result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return relation;
	}
	
	inline XrSpace Space::GetInternal() const
	{
		return mInternal ? *mInternal : XR_NULL_HANDLE;
	}
}

#endif

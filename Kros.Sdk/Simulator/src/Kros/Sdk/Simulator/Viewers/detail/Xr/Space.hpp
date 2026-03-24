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

#ifndef Xr_Space_hpp
#define Xr_Space_hpp

#include <openxr/openxr.h>

#include "SpaceRelation.hpp"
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
			Space &operator =(std::nullptr_t np);
			
			SpaceRelation Locate(XrSpace base, Time time, void *next, Result &result);
			SpaceRelation Locate(XrSpace base, Time time, Result &result);
			SpaceRelation Locate(XrSpace base, Time time);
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
	
	inline Space &Space::operator =(std::nullptr_t np)
	{
		mInternal = np;
		return *this;
	}
	
	inline SpaceRelation Space::Locate(XrSpace base, Time time, void *next, Result &result)
	{
		XrSpaceVelocity velocity { XR_TYPE_SPACE_VELOCITY, next, 0 };
		XrSpaceLocation location { XR_TYPE_SPACE_LOCATION, &velocity, 0 };

		result = xrLocateSpace(GetInternal(), base, time, &location);

		return SpaceRelation(location, velocity);
	}
	
	inline SpaceRelation Space::Locate(XrSpace base, Time time, Result &result)
	{
		return Locate(base, time, nullptr, result);
	}
	
	inline SpaceRelation Space::Locate(XrSpace base, Time time)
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

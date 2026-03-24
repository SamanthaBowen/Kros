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

#ifndef Xr_Time_hpp
#define Xr_Time_hpp

#include <chrono>
#include <ctime>
#include <openxr/openxr.h>
#include <openxr/openxr_platform.h>

#include "Result.hpp"

namespace Xr
{
	namespace detail
	{
		inline std::timespec SteadyToTimespec(std::chrono::steady_clock::time_point tp)
		{
			const auto seconds = std::chrono::duration_cast<std::chrono::seconds>(tp.time_since_epoch()).count();
			const auto nanoseconds = std::chrono::duration_cast<std::chrono::nanoseconds>(tp.time_since_epoch() - std::chrono::seconds(seconds)).count();
			
			return std::timespec { seconds, nanoseconds };
		}
		
		inline std::chrono::steady_clock::time_point TimespecToSteady(std::timespec ts)
		{
			return
				std::chrono::steady_clock::time_point
				(
					std::chrono::seconds(ts.tv_sec) + std::chrono::nanoseconds(ts.tv_nsec)
				);
		}
	}
	
	class Time
	{
		public:
			Time() = default;
			constexpr Time(XrTime internal);
			
			#ifdef XR_USE_TIMESPEC
			Time(XrInstance instance, std::chrono::steady_clock::time_point other);
			Time(XrInstance instance, std::timespec other);
			#endif
			
			constexpr operator XrTime() const;
			
			std::chrono::steady_clock::time_point ToTimePoint(XrInstance instance) const;
			std::timespec ToTimespec(XrInstance instance) const;
		private:
			XrTime mInternal;
	};
	
	inline constexpr Time::Time(XrTime internal) :
		mInternal(internal)
	{
	}
	
	inline constexpr Time::operator XrTime() const
	{
		return mInternal;
	}
	
	#ifdef XR_USE_TIMESPEC
	inline Time::Time(XrInstance instance, std::chrono::steady_clock::time_point other) :
		Time(instance, detail::SteadyToTimespec(other))
	{
	}
	
	inline Time::Time(XrInstance instance, std::timespec other)
	{
		Result result = xrConvertTimespecTimeToTimeKHR(instance, &other, &mInternal);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
	}
	inline std::chrono::steady_clock::time_point Time::ToTimePoint(XrInstance instance) const
	{
		return detail::TimespecToSteady(ToTimespec(instance));
	}
	
	inline std::timespec Time::ToTimespec(XrInstance instance) const
	{
		std::timespec timespec;
		Result result = xrConvertTimeToTimespecTimeKHR(instance, mInternal, &timespec);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return timespec;
	}
	#endif
}

#endif

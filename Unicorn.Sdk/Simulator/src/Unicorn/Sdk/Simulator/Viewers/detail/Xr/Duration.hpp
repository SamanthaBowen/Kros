#ifndef Xr_Duration_hpp
#define Xr_Duration_hpp

#include <chrono>
#include <openxr/openxr.h>

namespace Xr
{
	class Duration
	{
		public:
			static const Duration Zero;
			static const Duration Infinity;
			
			Duration() = default;
			constexpr Duration(std::chrono::nanoseconds internal);
			constexpr Duration(XrDuration internal);
			
			constexpr operator std::chrono::nanoseconds() const;
			constexpr operator XrDuration() const;
		private:
			XrDuration mInternal;
	};
	
	inline constexpr Duration::Duration(std::chrono::nanoseconds internal) :
		mInternal(internal.count())
	{
	}
	
	inline constexpr Duration::Duration(XrDuration internal) :
		mInternal(internal)
	{
	}
	
	constexpr const Duration Duration::Zero(XR_NO_DURATION);
	constexpr const Duration Duration::Infinity(XR_INFINITE_DURATION);
	
	inline constexpr Duration::operator std::chrono::nanoseconds() const
	{
		return std::chrono::nanoseconds(mInternal);
	}
	
	inline constexpr Duration::operator XrDuration() const
	{
		return mInternal;
	}
}

#endif

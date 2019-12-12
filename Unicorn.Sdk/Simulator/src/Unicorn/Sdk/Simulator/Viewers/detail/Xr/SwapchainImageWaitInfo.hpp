#ifndef Xr_SwapchainImageWaitInfo_hpp
#define Xr_SwapchainImageWaitInfo_hpp

#include <openxr/openxr.h>

#include "Duration.hpp"

namespace Xr
{
	class SwapchainImageWaitInfo
	{
		public:
			constexpr SwapchainImageWaitInfo();
			constexpr SwapchainImageWaitInfo(Duration duration);
			
			constexpr operator XrSwapchainImageWaitInfo &();
			constexpr operator const XrSwapchainImageWaitInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
			
			constexpr Duration GetTimeout() const;
			constexpr void SetTimeout(Duration timeout);
		private:
			XrSwapchainImageWaitInfo mInternal;
	};
	
	inline constexpr SwapchainImageWaitInfo::SwapchainImageWaitInfo() :
		SwapchainImageWaitInfo(Duration::Infinity)
	{
	}
	
	inline constexpr SwapchainImageWaitInfo::SwapchainImageWaitInfo(Duration timeout) :
		mInternal({ XR_TYPE_SWAPCHAIN_IMAGE_WAIT_INFO })
	{
		SetNext(nullptr);
		SetTimeout(timeout);
	}
	
	inline constexpr SwapchainImageWaitInfo::operator XrSwapchainImageWaitInfo &()
	{
		return mInternal;
	}
	
	inline constexpr SwapchainImageWaitInfo::operator const XrSwapchainImageWaitInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *SwapchainImageWaitInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void SwapchainImageWaitInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
	
	inline constexpr Duration SwapchainImageWaitInfo::GetTimeout() const
	{
		return mInternal.timeout;
	}
	
	inline constexpr void SwapchainImageWaitInfo::SetTimeout(Duration timeout)
	{
		mInternal.timeout = timeout;
	}
}

#endif

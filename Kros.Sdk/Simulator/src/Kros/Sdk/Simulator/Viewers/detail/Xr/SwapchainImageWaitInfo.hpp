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

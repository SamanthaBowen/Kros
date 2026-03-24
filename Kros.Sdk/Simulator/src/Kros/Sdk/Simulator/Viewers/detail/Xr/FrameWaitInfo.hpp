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

#ifndef Xr_FrameWaitInfo_hpp
#define Xr_FrameWaitInfo_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class FrameWaitInfo
	{
		public:
			constexpr FrameWaitInfo();
			
			constexpr operator const XrFrameWaitInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
		private:
			XrFrameWaitInfo mInternal;
	};
	
	inline constexpr FrameWaitInfo::FrameWaitInfo() :
		mInternal({ XR_TYPE_FRAME_WAIT_INFO })
	{
		SetNext(nullptr);
	}
	
	inline constexpr FrameWaitInfo::operator const XrFrameWaitInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *FrameWaitInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void FrameWaitInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
}

#endif

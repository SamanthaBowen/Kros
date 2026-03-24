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

#ifndef Xr_FrameBeginInfo_hpp
#define Xr_FrameBeginInfo_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class FrameBeginInfo
	{
		public:
			constexpr FrameBeginInfo();
			
			constexpr operator const XrFrameBeginInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
		private:
			XrFrameBeginInfo mInternal;
	};
	
	inline constexpr FrameBeginInfo::FrameBeginInfo() :
		mInternal({ XR_TYPE_FRAME_BEGIN_INFO })
	{
		SetNext(nullptr);
	}
	
	inline constexpr FrameBeginInfo::operator const XrFrameBeginInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *FrameBeginInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void FrameBeginInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
}

#endif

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

#ifndef Xr_SessionBeginInfo_hpp
#define Xr_SessionBeginInfo_hpp

#include <openxr/openxr.h>

#include "ViewConfigurationType.hpp"

namespace Xr
{
	class SessionBeginInfo
	{
		public:
			SessionBeginInfo();
			explicit SessionBeginInfo(ViewConfigurationType primaryViewConfigurationType);
			
			constexpr operator const XrSessionBeginInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
			
			ViewConfigurationType GetPrimaryViewConfigurationType() const;
			void SetPrimaryViewConfigurationType(ViewConfigurationType viewConfigurationType);
		private:
			XrSessionBeginInfo mInternal;
	};
	
	inline SessionBeginInfo::SessionBeginInfo() :
		mInternal({ XR_TYPE_SESSION_BEGIN_INFO })
	{
		SetNext(nullptr);
	}
	
	inline SessionBeginInfo::SessionBeginInfo(ViewConfigurationType primaryViewConfigurationType) :
		mInternal({ XR_TYPE_SESSION_BEGIN_INFO })
	{
		SetNext(nullptr);
		SetPrimaryViewConfigurationType(primaryViewConfigurationType);
	}
	
	inline constexpr SessionBeginInfo::operator const XrSessionBeginInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *SessionBeginInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void SessionBeginInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
	
	inline ViewConfigurationType SessionBeginInfo::GetPrimaryViewConfigurationType() const
	{
		return mInternal.primaryViewConfigurationType;
	}
	
	inline void SessionBeginInfo::SetPrimaryViewConfigurationType(ViewConfigurationType primaryViewConfigurationType)
	{
		mInternal.primaryViewConfigurationType = primaryViewConfigurationType;
	}
}

#endif

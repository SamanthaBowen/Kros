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

#ifndef Xr_ActionSetCreateInfo_hpp
#define Xr_ActionSetCreateInfo_hpp

#include <algorithm>
#include <string_view>

#include <openxr/openxr.h>

namespace Xr
{
	class ActionSetCreateInfo
	{
		public:
			ActionSetCreateInfo();
			
			constexpr operator const XrActionSetCreateInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
			
			std::string_view GetName() const;
			void SetName(std::string_view name);
			std::string_view GetLocalizedName() const;
			void SetLocalizedName(std::string_view name);
			uint32_t GetPriority() const;
			void SetPriority(uint32_t priority);
		private:
			XrActionSetCreateInfo mInternal;
	};
	
	inline ActionSetCreateInfo::ActionSetCreateInfo() :
		mInternal({ XR_TYPE_ACTION_SET_CREATE_INFO })
	{
		SetNext(nullptr);
		SetName("");
		SetLocalizedName("");
		SetPriority(0);
	}
	
	inline constexpr ActionSetCreateInfo::operator const XrActionSetCreateInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *ActionSetCreateInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void ActionSetCreateInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
	
	inline std::string_view ActionSetCreateInfo::GetName() const
	{
		return mInternal.actionSetName;
	}
	
	inline void ActionSetCreateInfo::SetName(std::string_view name)
	{
		if (XR_MAX_ACTION_SET_NAME_SIZE < name.size() + 1)
			throw std::logic_error("name too long.");
		
		std::copy_n(name.data(), name.size(), mInternal.actionSetName);
		mInternal.actionSetName[name.size()] = '\0';
	}
	
	inline std::string_view ActionSetCreateInfo::GetLocalizedName() const
	{
		return mInternal.localizedActionSetName;
	}
	
	inline void ActionSetCreateInfo::SetLocalizedName(std::string_view name)
	{
		if (XR_MAX_ACTION_SET_NAME_SIZE < name.size() + 1)
			throw std::logic_error("name too long.");
		
		std::copy_n(name.data(), name.size(), mInternal.localizedActionSetName);
		mInternal.localizedActionSetName[name.size()] = '\0';
	}
	
	inline uint32_t ActionSetCreateInfo::GetPriority() const
	{
		return mInternal.priority;
	}
	
	inline void ActionSetCreateInfo::SetPriority(uint32_t priority)
	{
		mInternal.priority = priority;
	}
}

#endif

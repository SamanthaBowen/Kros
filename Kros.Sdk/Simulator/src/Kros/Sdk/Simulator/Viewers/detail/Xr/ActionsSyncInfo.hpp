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

#ifndef Xr_ActionsSyncInfo_hpp
#define Xr_ActionsSyncInfo_hpp

#include <openxr/openxr.h>
#include "ActionSubset.hpp"

namespace Xr
{
	class ActionsSyncInfo
	{
		public:
			ActionsSyncInfo();
			ActionsSyncInfo(std::initializer_list<ActionSubset> actionSubsets);
			
			constexpr operator XrActionsSyncInfo &();
			constexpr operator const XrActionsSyncInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
			
			void AddActionSubset(const ActionSubset &actionSubset);
			void AddActionSubsets(std::initializer_list<ActionSubset> actionSubsets);
		private:
			XrActionsSyncInfo mInternal;
			std::vector<XrActiveActionSet> mActiveActionSets;
	};
	
	inline ActionsSyncInfo::ActionsSyncInfo() :
		mInternal({ XR_TYPE_ACTIONS_SYNC_INFO })
	{
		SetNext(nullptr);
		mInternal.countActiveActionSets = mActiveActionSets.size();
		mInternal.activeActionSets = mActiveActionSets.data();
	}
	
	inline ActionsSyncInfo::ActionsSyncInfo(std::initializer_list<ActionSubset> actionSubsets) :
		mInternal({ XR_TYPE_ACTIONS_SYNC_INFO })
	{
		SetNext(nullptr);
		AddActionSubsets(actionSubsets);
	}
	
	inline constexpr ActionsSyncInfo::operator XrActionsSyncInfo &()
	{
		return mInternal;
	}
	
	inline constexpr ActionsSyncInfo::operator const XrActionsSyncInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *ActionsSyncInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void ActionsSyncInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
	
	inline void ActionsSyncInfo::AddActionSubset(const ActionSubset &actionSubset)
	{
		mActiveActionSets.push_back(actionSubset);
		mInternal.countActiveActionSets = mActiveActionSets.size();
		mInternal.activeActionSets = mActiveActionSets.data();
	}
	
	inline void ActionsSyncInfo::AddActionSubsets(std::initializer_list<ActionSubset> actionSubsets)
	{
		mActiveActionSets.reserve(mActiveActionSets.size() + actionSubsets.size());
		
		for (auto &&actionSubset : actionSubsets)
			mActiveActionSets.push_back(actionSubset);
		
		mInternal.countActiveActionSets = mActiveActionSets.size();
		mInternal.activeActionSets = mActiveActionSets.data();
	}
}

#endif

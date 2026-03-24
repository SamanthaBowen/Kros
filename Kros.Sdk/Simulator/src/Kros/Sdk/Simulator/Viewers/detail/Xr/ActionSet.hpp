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

#ifndef Xr_ActionSet_hpp
#define Xr_ActionSet_hpp

#include <openxr/openxr.h>
#include "ActionSetCreateInfo.hpp"

namespace Xr
{
	class Instance;
	
	class ActionSet
	{
		friend Instance;
		
		public:
			ActionSet(const ActionSet &) = delete;
			
			constexpr ActionSet();
			ActionSet(ActionSet &&other);
			constexpr ActionSet(std::nullptr_t np);
			constexpr explicit ActionSet(XrActionSet internal);
			
			~ActionSet();
			
			operator XrActionSet();
		private:
			XrActionSet mInternal;
			
			ActionSet(XrInstance instance, const ActionSetCreateInfo &createInfo, Result &result);
	};
	
	inline constexpr ActionSet::ActionSet() :
		mInternal(XR_NULL_HANDLE)
	{
	}
	
	inline ActionSet::ActionSet(ActionSet &&other) :
		mInternal(std::exchange(other.mInternal, XR_NULL_HANDLE))
	{
	}
	
	inline constexpr ActionSet::ActionSet(std::nullptr_t np) :
		mInternal(XR_NULL_HANDLE)
	{
	}
	
	inline constexpr ActionSet::ActionSet(XrActionSet internal) :
		mInternal(internal)
	{
	}
	
	inline ActionSet::ActionSet(XrInstance instance, const ActionSetCreateInfo &createInfo, Result &result)
	{
		result = xrCreateActionSet(instance, &(const XrActionSetCreateInfo &)createInfo, &mInternal);
	}
	
	inline ActionSet::~ActionSet()
	{
		if (mInternal)
			xrDestroyActionSet(mInternal);
	}
	
	inline ActionSet::operator XrActionSet()
	{
		return mInternal;
	}
}

#endif

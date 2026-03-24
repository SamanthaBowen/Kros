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

#ifndef Xr_ActionSubset_hpp
#define Xr_ActionSubset_hpp

#include <openxr/openxr.h>
#include "ActionSet.hpp"
#include "Path.hpp"

namespace Xr
{
	class ActionSubset
	{
		public:
			constexpr ActionSubset(XrActiveActionSet internal);
			constexpr ActionSubset(XrActionSet actionSet);
			constexpr ActionSubset(XrActionSet actionSet, Path subactionPath);
			
			operator const XrActiveActionSet &() const;
		private:
			XrActiveActionSet mInternal;
	};
	
	inline constexpr ActionSubset::ActionSubset(XrActiveActionSet internal) :
		mInternal(internal)
	{
	}
	
	inline constexpr ActionSubset::ActionSubset(XrActionSet actionSet) :
		ActionSubset(actionSet, Path::Null)
	{
	}
	
	inline constexpr ActionSubset::ActionSubset(XrActionSet actionSet, Path subactionPath) :
		mInternal({ actionSet, subactionPath })
	{
	}
	
	inline ActionSubset::operator const XrActiveActionSet &() const
	{
		return mInternal;
	}
}

#endif

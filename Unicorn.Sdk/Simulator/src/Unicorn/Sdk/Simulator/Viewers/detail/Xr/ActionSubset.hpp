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

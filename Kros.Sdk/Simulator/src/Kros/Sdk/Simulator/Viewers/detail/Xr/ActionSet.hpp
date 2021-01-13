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

#ifndef Xr_ViewState_hpp
#define Xr_ViewState_hpp

#include <openxr/openxr.h>

namespace Xr
{
	using ViewStateFlags = XrViewStateFlags;
	
	class ViewState
	{
		public:
			constexpr ViewState();
			
			constexpr operator XrViewState &();
			constexpr operator const XrViewState &() const;
			
			constexpr void *GetNext() const;
			constexpr void SetNext(void *next);
			
			constexpr ViewStateFlags GetFlags() const;
			constexpr void SetFlags(ViewStateFlags flags);
		private:
			XrViewState mInternal;
	};
	
	inline constexpr ViewState::ViewState() :
		mInternal({ XR_TYPE_VIEW_STATE })
	{
		SetNext(nullptr);
	}
	
	inline constexpr ViewState::operator XrViewState &()
	{
		return mInternal;
	}
	
	inline constexpr ViewState::operator const XrViewState &() const
	{
		return mInternal;
	}
	
	inline constexpr void *ViewState::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void ViewState::SetNext(void *next)
	{
		mInternal.next = next;
	}
	
	inline constexpr ViewStateFlags ViewState::GetFlags() const
	{
		return mInternal.viewStateFlags;
	}
	
	inline constexpr void ViewState::SetFlags(ViewStateFlags flags)
	{
		mInternal.viewStateFlags = flags;
	}
}

#endif

#ifndef Xr_SessionState_hpp
#define Xr_SessionState_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class SessionState
	{
		public:
			constexpr SessionState(XrSessionState other);
			
			constexpr operator XrSessionState() const;
			
			constexpr bool GetIsSynchronized() const;
			constexpr bool GetIsVisible() const;
			constexpr bool GetIsFocused() const;
		private:
			XrSessionState mInternal;
	};
	
	inline constexpr SessionState::SessionState(XrSessionState other) :
		mInternal(other)
	{
	}
	
	inline constexpr SessionState::operator XrSessionState() const
	{
		return mInternal;
	}
	
	inline constexpr bool SessionState::GetIsSynchronized() const
	{
		switch (mInternal)
		{
			case XR_SESSION_STATE_SYNCHRONIZED:
			case XR_SESSION_STATE_VISIBLE:
			case XR_SESSION_STATE_FOCUSED:
				return true;
			default:
				return false;
		}
	}
	
	inline constexpr bool SessionState::GetIsVisible() const
	{
		switch (mInternal)
		{
			case XR_SESSION_STATE_VISIBLE:
			case XR_SESSION_STATE_FOCUSED:
				return true;
			default:
				return false;
		}
	}
	
	inline constexpr bool SessionState::GetIsFocused() const
	{
		switch (mInternal)
		{
			case XR_SESSION_STATE_FOCUSED:
				return true;
			default:
				return false;
		}
	}
}

#endif

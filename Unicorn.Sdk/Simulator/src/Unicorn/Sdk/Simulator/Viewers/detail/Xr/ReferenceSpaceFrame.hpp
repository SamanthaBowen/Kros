#ifndef Xr_ReferenceSpaceFrame_hpp
#define Xr_ReferenceSpaceFrame_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class ReferenceSpaceFrame
	{
		public:
			ReferenceSpaceFrame() = default;
			constexpr ReferenceSpaceFrame(XrReferenceSpaceType internal);
			
			constexpr operator XrReferenceSpaceType() const;
		private:
			XrReferenceSpaceType mInternal;
	};
	
	inline constexpr ReferenceSpaceFrame::ReferenceSpaceFrame(XrReferenceSpaceType internal) :
		mInternal(internal)
	{
	}
	
	inline constexpr ReferenceSpaceFrame::operator XrReferenceSpaceType() const
	{
		return mInternal;
	}
}

#endif

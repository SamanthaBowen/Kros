#ifndef Xr_ReferenceSpaceFrame_hpp
#define Xr_ReferenceSpaceFrame_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class ReferenceSpaceFrame
	{
		public:
			constexpr static const XrReferenceSpaceType View = XR_REFERENCE_SPACE_TYPE_VIEW;
			constexpr static const XrReferenceSpaceType Local = XR_REFERENCE_SPACE_TYPE_LOCAL;
			constexpr static const XrReferenceSpaceType Stage = XR_REFERENCE_SPACE_TYPE_STAGE;
			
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

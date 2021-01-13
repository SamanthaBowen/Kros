#ifndef Xr_ReferenceSpaceCreateInfo_hpp
#define Xr_ReferenceSpaceCreateInfo_hpp

#include <openxr/openxr.h>

#include "Pose.hpp"
#include "ReferenceSpaceFrame.hpp"

namespace Xr
{
	class ReferenceSpaceCreateInfo
	{
		public:
			ReferenceSpaceCreateInfo(ReferenceSpaceFrame frame);
			ReferenceSpaceCreateInfo(ReferenceSpaceFrame frame, const Pose &offset);
			
			constexpr operator const XrReferenceSpaceCreateInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
			
			constexpr ReferenceSpaceFrame GetFrame() const;
			constexpr void SetFrame(ReferenceSpaceFrame frame);
			
			constexpr Pose GetOffset() const;
			constexpr void SetOffset(const Pose &offset);
		private:
			XrReferenceSpaceCreateInfo mInternal;
	};
	
	inline ReferenceSpaceCreateInfo::ReferenceSpaceCreateInfo(ReferenceSpaceFrame frame) :
		mInternal({ XR_TYPE_REFERENCE_SPACE_CREATE_INFO })
	{
		SetNext(nullptr);
		SetFrame(frame);
		SetOffset(Pose::Identity);
	}
	
	inline ReferenceSpaceCreateInfo::ReferenceSpaceCreateInfo(ReferenceSpaceFrame frame, const Pose &offset) :
		mInternal({ XR_TYPE_REFERENCE_SPACE_CREATE_INFO })
	{
		SetNext(nullptr);
		SetFrame(frame);
		SetOffset(offset);
	}
	
	inline constexpr ReferenceSpaceCreateInfo::operator const XrReferenceSpaceCreateInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *ReferenceSpaceCreateInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void ReferenceSpaceCreateInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
	
	inline constexpr ReferenceSpaceFrame ReferenceSpaceCreateInfo::GetFrame() const
	{
		return mInternal.referenceSpaceType;
	}
	
	inline constexpr void ReferenceSpaceCreateInfo::SetFrame(ReferenceSpaceFrame frame)
	{
		mInternal.referenceSpaceType = frame;
	}
	
	inline constexpr Pose ReferenceSpaceCreateInfo::GetOffset() const
	{
		return mInternal.poseInReferenceSpace;
	}
	
	inline constexpr void ReferenceSpaceCreateInfo::SetOffset(const Pose &offset)
	{
		mInternal.poseInReferenceSpace = offset;
	}
}

#endif

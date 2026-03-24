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

#ifndef Xr_SwapchainCreateInfo_hpp
#define Xr_SwapchainCreateInfo_hpp

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <openxr/openxr.h>

#include "ViewConfigurationView.hpp"

namespace Xr
{
	enum class SwapchainCreateFlags :
		XrSwapchainCreateFlags
	{
		ProtectedContent	= XR_SWAPCHAIN_CREATE_PROTECTED_CONTENT_BIT,
		StaticImage			= XR_SWAPCHAIN_CREATE_STATIC_IMAGE_BIT,
	};
	
	enum class SwapchainUsageFlags :
		XrSwapchainUsageFlags
	{
		ColorAttachment			= XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT,
		DepthStencilAttachment	= XR_SWAPCHAIN_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
		UnorderedAccess			= XR_SWAPCHAIN_USAGE_UNORDERED_ACCESS_BIT,
		TransferSource			= XR_SWAPCHAIN_USAGE_TRANSFER_SRC_BIT,
		TransferDestination		= XR_SWAPCHAIN_USAGE_TRANSFER_DST_BIT,
		Sampled					= XR_SWAPCHAIN_USAGE_SAMPLED_BIT,
		MutableFormat			= XR_SWAPCHAIN_USAGE_MUTABLE_FORMAT_BIT,
	};
	
	inline constexpr SwapchainUsageFlags operator |(SwapchainUsageFlags lhs, SwapchainUsageFlags rhs)
	{
		return SwapchainUsageFlags(XrSwapchainUsageFlags(lhs) | XrSwapchainUsageFlags(rhs));
	}
	
	class SwapchainCreateInfo
	{
		public:
			SwapchainCreateInfo();
			SwapchainCreateInfo(int64_t format, const ViewConfigurationView &view);
			
			constexpr operator XrSwapchainCreateInfo &();
			constexpr operator const XrSwapchainCreateInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
			
			constexpr SwapchainCreateFlags GetCreateFlags() const;
			constexpr void SetCreateFlags(SwapchainCreateFlags createFlags);
			
			constexpr SwapchainUsageFlags GetUsageFlags() const;
			constexpr void SetUsageFlags(SwapchainUsageFlags usageFlags);
			
			constexpr int64_t GetFormat() const;
			constexpr void SetFormat(int64_t format);
			
			constexpr uint32_t GetSampleCount() const;
			constexpr void SetSampleCount(uint32_t sampleCount);
			
			boost::qvm::vec<uint32_t, 2> GetSize() const;
			void SetSize(boost::qvm::vec<uint32_t, 2> size);
			void SetSize(uint32_t width, uint32_t height);
			uint32_t GetWidth() const;
			uint32_t GetHeight() const;
			
			constexpr uint32_t GetFaceCount() const;
			constexpr void SetFaceCount(uint32_t faceCount);
			
			constexpr uint32_t GetArraySize() const;
			constexpr void SetArraySize(uint32_t arraySize);
			
			constexpr uint32_t GetMipCount() const;
			constexpr void SetMipCount(uint32_t mipCount);
		private:
			XrSwapchainCreateInfo mInternal;
	};
	
	inline SwapchainCreateInfo::SwapchainCreateInfo() :
		mInternal({ XR_TYPE_SWAPCHAIN_CREATE_INFO })
	{
		SetNext(nullptr);
	}
	
	inline SwapchainCreateInfo::SwapchainCreateInfo(int64_t format, const ViewConfigurationView &view) :
		SwapchainCreateInfo()
	{
		SetFormat(format);
		SetSampleCount(view.GetRecommendedSwapchainSampleCount());
		SetSize(view.GetRecommendedImageSize());
		SetFaceCount(1);
		SetArraySize(1);
		SetMipCount(1);
	}
	
	inline constexpr SwapchainCreateInfo::operator XrSwapchainCreateInfo &()
	{
		return mInternal;
	}
	
	inline constexpr SwapchainCreateInfo::operator const XrSwapchainCreateInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *SwapchainCreateInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void SwapchainCreateInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
	
	inline constexpr SwapchainCreateFlags SwapchainCreateInfo::GetCreateFlags() const
	{
		return SwapchainCreateFlags(mInternal.createFlags);
	}
	
	inline constexpr void SwapchainCreateInfo::SetCreateFlags(SwapchainCreateFlags createFlags)
	{
		mInternal.createFlags = XrSwapchainCreateFlags(createFlags);
	}
	
	inline constexpr SwapchainUsageFlags SwapchainCreateInfo::GetUsageFlags() const
	{
		return SwapchainUsageFlags(mInternal.usageFlags);
	}
	
	inline constexpr void SwapchainCreateInfo::SetUsageFlags(SwapchainUsageFlags usageFlags)
	{
		mInternal.usageFlags = XrSwapchainUsageFlags(usageFlags);
	}
	
	inline constexpr int64_t SwapchainCreateInfo::GetFormat() const
	{
		return mInternal.format;
	}
	
	inline constexpr void SwapchainCreateInfo::SetFormat(int64_t format)
	{
		mInternal.format = format;
	}
	
	inline constexpr uint32_t SwapchainCreateInfo::GetSampleCount() const
	{
		return mInternal.sampleCount;
	}
	
	inline constexpr void SwapchainCreateInfo::SetSampleCount(uint32_t sampleCount)
	{
		mInternal.sampleCount = sampleCount;
	}
	
	inline boost::qvm::vec<uint32_t, 2> SwapchainCreateInfo::GetSize() const
	{
		return { mInternal.width, mInternal.height };
	}
	
	inline void SwapchainCreateInfo::SetSize(boost::qvm::vec<uint32_t, 2> size)
	{
		mInternal.width = X(size);
		mInternal.height = Y(size);
	}
	
	inline void SwapchainCreateInfo::SetSize(uint32_t width, uint32_t height)
	{
		SetSize({ width, height });
	}
	
	inline uint32_t SwapchainCreateInfo::GetWidth() const
	{
		return mInternal.width;
	}
	
	inline uint32_t SwapchainCreateInfo::GetHeight() const
	{
		return mInternal.height;
	}
	
	inline constexpr uint32_t SwapchainCreateInfo::GetFaceCount() const
	{
		return mInternal.faceCount;
	}
	
	inline constexpr void SwapchainCreateInfo::SetFaceCount(uint32_t faceCount)
	{
		mInternal.faceCount = faceCount;
	}
	
	inline constexpr uint32_t SwapchainCreateInfo::GetArraySize() const
	{
		return mInternal.arraySize;
	}
	
	inline constexpr void SwapchainCreateInfo::SetArraySize(uint32_t arraySize)
	{
		mInternal.arraySize = arraySize;
	}
	
	inline constexpr uint32_t SwapchainCreateInfo::GetMipCount() const
	{
		return mInternal.mipCount;
	}
	
	inline constexpr void SwapchainCreateInfo::SetMipCount(uint32_t mipCount)
	{
		mInternal.mipCount = mipCount;
	}
}

#endif

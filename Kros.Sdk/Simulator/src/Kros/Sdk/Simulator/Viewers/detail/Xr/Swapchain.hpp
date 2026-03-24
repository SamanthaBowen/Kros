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

#ifndef Xr_Swapchain_hpp
#define Xr_Swapchain_hpp

#include <openxr/openxr.h>

#include "Result.hpp"
#include "SwapchainCreateInfo.hpp"
#include "SwapchainImageWaitInfo.hpp"

namespace Xr
{
	class Session;
	
	class SwapchainImageAcquireInfo
	{
		public:
			constexpr SwapchainImageAcquireInfo();
			
			constexpr operator const XrSwapchainImageAcquireInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
		private:
			XrSwapchainImageAcquireInfo mInternal;
	};
	
	inline constexpr SwapchainImageAcquireInfo::SwapchainImageAcquireInfo() :
		mInternal({ XR_TYPE_SWAPCHAIN_IMAGE_ACQUIRE_INFO })
	{
		SetNext(nullptr);
	}
	
	inline constexpr SwapchainImageAcquireInfo::operator const XrSwapchainImageAcquireInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *SwapchainImageAcquireInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void SwapchainImageAcquireInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
	
	class SwapchainImageReleaseInfo
	{
		public:
			constexpr SwapchainImageReleaseInfo();
			
			constexpr operator const XrSwapchainImageReleaseInfo &() const;
			
			constexpr const void *GetNext() const;
			constexpr void SetNext(const void *next);
		private:
			XrSwapchainImageReleaseInfo mInternal;
	};
	
	inline constexpr SwapchainImageReleaseInfo::SwapchainImageReleaseInfo() :
		mInternal({ XR_TYPE_SWAPCHAIN_IMAGE_RELEASE_INFO })
	{
		SetNext(nullptr);
	}
	
	inline constexpr SwapchainImageReleaseInfo::operator const XrSwapchainImageReleaseInfo &() const
	{
		return mInternal;
	}
	
	inline constexpr const void *SwapchainImageReleaseInfo::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void SwapchainImageReleaseInfo::SetNext(const void *next)
	{
		mInternal.next = next;
	}
	
	class Swapchain
	{
		friend Session;
		
		public:
			Swapchain(const Swapchain &) = delete;
			
			constexpr Swapchain();
			Swapchain(Swapchain &&other);
			constexpr Swapchain(std::nullptr_t np);
			
			~Swapchain();
			
			operator XrSwapchain() const;
			
			Swapchain &operator =(Swapchain &&rhs);
			
			template <typename Image>
			std::vector<Image> GetImages(Result &result);
			
			template <typename Image>
			std::vector<Image> GetImages();
			
			uint32_t AcquireImageIndex(const SwapchainImageAcquireInfo &info, Result &result);
			uint32_t AcquireImageIndex(Result &result);
			uint32_t AcquireImageIndex();
			
			void WaitImage(const SwapchainImageWaitInfo &info, Result &result);
			bool WaitImage(Duration timeout);
			
			void ReleaseImage(const SwapchainImageReleaseInfo &info, Result &result);
			void ReleaseImage(Result &result);
			void ReleaseImage();
		private:
			XrSwapchain mInternal;
			
			constexpr explicit Swapchain(XrSwapchain internal);
	};
	
	inline constexpr Swapchain::Swapchain() :
		mInternal(XR_NULL_HANDLE)
	{
	}
	
	inline Swapchain::Swapchain(Swapchain &&other) :
		mInternal(std::exchange(other.mInternal, XR_NULL_HANDLE))
	{
	}
	
	inline constexpr Swapchain::Swapchain(std::nullptr_t np) :
		mInternal(XR_NULL_HANDLE)
	{
	}
	
	inline constexpr Swapchain::Swapchain(XrSwapchain internal) :
		mInternal(internal)
	{
	}
	
	inline Swapchain::~Swapchain()
	{
		if (mInternal)
			xrDestroySwapchain(mInternal);
	}
	
	inline Swapchain::operator XrSwapchain() const
	{
		return mInternal;
	}
	
	inline Swapchain &Swapchain::operator =(Swapchain &&rhs)
	{
		std::swap(mInternal, rhs.mInternal);
		return *this;
	}
	
	template <typename Image>
	inline std::vector<Image> Swapchain::GetImages(Result &result)
	{
		uint32_t count;
		Result result0 = xrEnumerateSwapchainImages(mInternal, 0, &count, nullptr);
		
		if (!result0.GetIsSuccess())
		{
			result = result0;
			return std::vector<Image>();
		}
		
		std::vector<typename Image::Internal> items(count, { Image::StructureType });
		Result result1 = xrEnumerateSwapchainImages(mInternal, items.size(), &count, (XrSwapchainImageBaseHeader *)(items.data()));
		
		if (!result1.GetIsSuccess())
		{
			result = result1;
			return std::vector<Image>();
		}
		
		result = result1;
		return std::vector<Image>(items.begin(), items.end());
	}
	
	template <typename Image>
	inline std::vector<Image> Swapchain::GetImages()
	{
		Result result;
		auto images = GetImages<Image>(result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return images;
	}
	
	inline uint32_t Swapchain::AcquireImageIndex(const SwapchainImageAcquireInfo &info, Result &result)
	{
		uint32_t index;
		result = xrAcquireSwapchainImage(mInternal, &(const XrSwapchainImageAcquireInfo &)(info), &index);
		return index;
	}
	
	inline uint32_t Swapchain::AcquireImageIndex(Result &result)
	{
		return AcquireImageIndex(SwapchainImageAcquireInfo(), result);
	}
	
	inline uint32_t Swapchain::AcquireImageIndex()
	{
		Result result;
		auto index = AcquireImageIndex(SwapchainImageAcquireInfo(), result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return index;
	}
	
	inline void Swapchain::WaitImage(const SwapchainImageWaitInfo &info, Result &result)
	{
		result = xrWaitSwapchainImage(mInternal, &(const XrSwapchainImageWaitInfo &)(info));
	}
	
	inline bool Swapchain::WaitImage(Duration timeout)
	{
		Result result;
		WaitImage(SwapchainImageWaitInfo(timeout), result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		else
			return result.GetIsNonTimeoutSuccess();
	}
	
	inline void Swapchain::ReleaseImage(const SwapchainImageReleaseInfo &info, Result &result)
	{
		result = xrReleaseSwapchainImage(mInternal, &(const XrSwapchainImageReleaseInfo &)(info));
	}
	
	inline void Swapchain::ReleaseImage(Result &result)
	{
		ReleaseImage(SwapchainImageReleaseInfo(), result);
	}
	
	inline void Swapchain::ReleaseImage()
	{
		Result result;
		ReleaseImage(SwapchainImageReleaseInfo(), result);
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
	}
}

#endif

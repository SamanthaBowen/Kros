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

#ifndef Xr_Images_VulkanImage_hpp
#define Xr_Images_VulkanImage_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class VulkanImage
	{
		public:
			using Internal = XrSwapchainImageVulkanKHR;
			static constexpr auto StructureType = XR_TYPE_SWAPCHAIN_IMAGE_VULKAN_KHR;
			
			constexpr VulkanImage();
			constexpr VulkanImage(const XrSwapchainImageVulkanKHR &internal);
			constexpr explicit VulkanImage(VkImage image);
			
			constexpr operator XrSwapchainImageVulkanKHR &();
			constexpr operator const XrSwapchainImageVulkanKHR &() const;
			operator XrSwapchainImageBaseHeader &();
			operator const XrSwapchainImageBaseHeader &() const;
			
			constexpr void *GetNext() const;
			constexpr void SetNext(void *next);
			
			constexpr VkImage GetImage() const;
			constexpr void SetImage(VkImage image);
		private:
			Internal mInternal;
	};
	
	inline constexpr VulkanImage::VulkanImage() :
		mInternal({ StructureType })
	{
		SetNext(nullptr);
	}
	
	inline constexpr VulkanImage::VulkanImage(const XrSwapchainImageVulkanKHR &internal) :
		mInternal(internal)
	{
	}
	
	inline constexpr VulkanImage::VulkanImage(VkImage image) :
		VulkanImage()
	{
		SetImage(image);
	}
	
	inline constexpr VulkanImage::operator XrSwapchainImageVulkanKHR &()
	{
		return mInternal;
	}
	
	inline constexpr VulkanImage::operator const XrSwapchainImageVulkanKHR &() const
	{
		return mInternal;
	}
	
	inline VulkanImage::operator XrSwapchainImageBaseHeader &()
	{
		return (XrSwapchainImageBaseHeader &)(mInternal);
	}
	
	inline VulkanImage::operator const XrSwapchainImageBaseHeader &() const
	{
		return (const XrSwapchainImageBaseHeader &)(mInternal);
	}
	
	inline constexpr void *VulkanImage::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void VulkanImage::SetNext(void *next)
	{
		mInternal.next = next;
	}
	
	inline constexpr VkImage VulkanImage::GetImage() const
	{
		return mInternal.image;
	}
	
	inline constexpr void VulkanImage::SetImage(VkImage image)
	{
		mInternal.image = image;
	}
}

#endif

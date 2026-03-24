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

#ifndef Xr_Images_OpenglImage_hpp
#define Xr_Images_OpenglImage_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class OpenglImage
	{
		public:
			using Internal = XrSwapchainImageOpenGLKHR;
			static constexpr auto StructureType = XR_TYPE_SWAPCHAIN_IMAGE_OPENGL_KHR;
			
			constexpr OpenglImage();
			constexpr OpenglImage(const XrSwapchainImageOpenGLKHR &internal);
			constexpr explicit OpenglImage(uint32_t texture);
			
			constexpr operator XrSwapchainImageOpenGLKHR &();
			constexpr operator const XrSwapchainImageOpenGLKHR &() const;
			operator XrSwapchainImageBaseHeader &();
			operator const XrSwapchainImageBaseHeader &() const;
			
			constexpr void *GetNext() const;
			constexpr void SetNext(void *next);
			
			constexpr uint32_t GetTexture() const;
			constexpr void SetTexture(uint32_t texture);
		private:
			Internal mInternal;
	};
	
	inline constexpr OpenglImage::OpenglImage() :
		mInternal({ StructureType })
	{
		SetNext(nullptr);
	}
	
	inline constexpr OpenglImage::OpenglImage(const XrSwapchainImageOpenGLKHR &internal) :
		mInternal(internal)
	{
	}
	
	inline constexpr OpenglImage::OpenglImage(uint32_t texture) :
		OpenglImage()
	{
		SetTexture(texture);
	}
	
	inline constexpr OpenglImage::operator XrSwapchainImageOpenGLKHR &()
	{
		return mInternal;
	}
	
	inline constexpr OpenglImage::operator const XrSwapchainImageOpenGLKHR &() const
	{
		return mInternal;
	}
	
	inline OpenglImage::operator XrSwapchainImageBaseHeader &()
	{
		return (XrSwapchainImageBaseHeader &)(mInternal);
	}
	
	inline OpenglImage::operator const XrSwapchainImageBaseHeader &() const
	{
		return (const XrSwapchainImageBaseHeader &)(mInternal);
	}
	
	inline constexpr void *OpenglImage::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void OpenglImage::SetNext(void *next)
	{
		mInternal.next = next;
	}
	
	inline constexpr uint32_t OpenglImage::GetTexture() const
	{
		return mInternal.image;
	}
	
	inline constexpr void OpenglImage::SetTexture(uint32_t texture)
	{
		mInternal.image = texture;
	}
}

#endif

#ifndef Xr_OpenglImage_hpp
#define Xr_OpenglImage_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class OpenglImage
	{
		public:
			constexpr OpenglImage();
			constexpr OpenglImage(const XrSwapchainImageOpenGLKHR &internal);
			constexpr explicit OpenglImage(uint32_t texture);
			
			constexpr operator XrSwapchainImageOpenGLKHR &();
			constexpr operator const XrSwapchainImageOpenGLKHR &() const;
			constexpr operator XrSwapchainImageBaseHeader &();
			constexpr operator const XrSwapchainImageBaseHeader &() const;
			
			constexpr void *GetNext() const;
			constexpr void SetNext(void *next);
			
			constexpr uint32_t GetTexture() const;
			constexpr void SetTexture(uint32_t texture);
		private:
			XrSwapchainImageOpenGLKHR mInternal;
	};
	
	constexpr OpenglImage::OpenglImage() :
		mInternal({ XR_TYPE_SWAPCHAIN_IMAGE_OPENGL_KHR })
	{
		SetNext(nullptr);
	}
	
	constexpr OpenglImage::OpenglImage(const XrSwapchainImageOpenGLKHR &internal) :
		mInternal(internal)
	{
	}
	
	constexpr explicit OpenglImage::OpenglImage(uint32_t texture) :
		OpenglImage()
	{
		SetTexture(texture);
	}
	
	constexpr OpenglImage::operator XrSwapchainImageOpenGLKHR &()
	{
		return mInternal;
	}
	
	constexpr OpenglImage::operator const XrSwapchainImageOpenGLKHR &() const
	{
		return mInternal;
	}
	
	constexpr OpenglImage::operator XrSwapchainImageBaseHeader &()
	{
		return mInternal;
	}
	
	constexpr OpenglImage::operator const XrSwapchainImageBaseHeader &() const
	{
		return mInternal;
	}
	
	constexpr void *OpenglImage::GetNext() const
	{
		return mInternal.next;
	}
	
	constexpr void OpenglImage::SetNext(void *next)
	{
		mInternal.next = next;
	}
	
	constexpr uint32_t OpenglImage::GetTexture() const
	{
		return mInternal.image;
	}
	
	constexpr void OpenglImage::SetTexture(uint32_t texture)
	{
		mInternal.image = texture;
	}
}

#endif

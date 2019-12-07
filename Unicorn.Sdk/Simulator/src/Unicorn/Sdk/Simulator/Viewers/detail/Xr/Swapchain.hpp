#ifndef Xr_Swapchain_hpp
#define Xr_Swapchain_hpp

#include <openxr/openxr.h>
#include "SwapchainCreateInfo.hpp"

namespace Xr
{
	class Session;
	
	class Swapchain
	{
		friend Session;
		
		public:
			Swapchain(const Swapchain &) = delete;
			
			constexpr Swapchain();
			Swapchain(Swapchain &&other);
			constexpr Swapchain(std::nullptr_t np);
			constexpr explicit Swapchain(XrSwapchain internal);
			
			~Swapchain();
			
			operator XrSwapchain();
			
			template <typename Image>
			std::vector<Image> GetImages(Result &result);
			
			template <typename Image>
			std::vector<Image> GetImages();
		private:
			XrSwapchain mInternal;
			
			Swapchain(XrSession session, const SwapchainCreateInfo &createInfo, Result &result);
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
	
	inline Swapchain::Swapchain(XrSession session, const SwapchainCreateInfo &createInfo, Result &result)
	{
		result = xrCreateSwapchain(session, &(const XrSwapchainCreateInfo &)createInfo, &mInternal);
	}
	
	inline Swapchain::~Swapchain()
	{
		if (mInternal)
			xrDestroySwapchain(mInternal);
	}
	
	inline Swapchain::operator XrSwapchain()
	{
		return mInternal;
	}
	
	template <typename Image>
	std::vector<Image> Swapchain::GetImages(Result &result)
	{
		uint32_t count;
		
		Result result0 = xrEnumerateSwapchainImages(mInternal, 0, &count, nullptr);
		
		if (!result0.GetIsSuccess())
		{
			result = result0;
			return std::vector<Image>();
		}
		
		std::vector<Image> images(count);
		
		Result result1 = xrEnumerateSwapchainImages(mInternal, images.size(), &count, images.data());
		
		if (!result1.GetIsSuccess())
		{
			result = result1;
			return std::vector<Image>();
		}
		
		result = result1;
		return images;
	}
	
	template <typename Image>
	std::vector<Image> Swapchain::GetImages()
	{
		Result result;
		auto images = GetImages<Image>();
		
		if (!result.GetIsSuccess())
			throw std::system_error(make_error_code(result));
		
		return images;
	}
}

#endif

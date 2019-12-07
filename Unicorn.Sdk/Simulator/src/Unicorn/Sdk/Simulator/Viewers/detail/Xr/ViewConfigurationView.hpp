#ifndef Xr_ViewConfigurationView_hpp
#define Xr_ViewConfigurationView_hpp

#include <openxr/openxr.h>
#include <boost/qvm/vec.hpp>

namespace Xr
{
	class ViewConfigurationView
	{
		public:
			ViewConfigurationView();
			ViewConfigurationView(const XrViewConfigurationView &internal);
			
			operator XrViewConfigurationView &();
			operator const XrViewConfigurationView &() const;
			
			boost::qvm::vec<uint32_t, 2> GetRecommendedImageSize() const;
			boost::qvm::vec<uint32_t, 2> GetMaxImageSize() const;
			constexpr uint32_t GetRecommendedSwapchainSampleCount() const;
			constexpr uint32_t GetMaxSwapchainSampleCount() const;
		private:
			XrViewConfigurationView mInternal;
	};
	
	inline ViewConfigurationView::ViewConfigurationView() :
		mInternal({ XR_TYPE_VIEW_CONFIGURATION_VIEW })
	{
	}
	
	inline ViewConfigurationView::ViewConfigurationView(const XrViewConfigurationView &internal) :
		mInternal(internal)
	{
	}
	
	inline ViewConfigurationView::operator XrViewConfigurationView &()
	{
		return mInternal;
	}
	
	inline ViewConfigurationView::operator const XrViewConfigurationView &() const
	{
		return mInternal;
	}
	
	inline boost::qvm::vec<uint32_t, 2> ViewConfigurationView::GetRecommendedImageSize() const
	{
		return { mInternal.recommendedImageRectWidth, mInternal.recommendedImageRectHeight };
	}
	
	inline boost::qvm::vec<uint32_t, 2> ViewConfigurationView::GetMaxImageSize() const
	{
		return { mInternal.maxImageRectWidth, mInternal.maxImageRectHeight };
	}
	
	inline constexpr uint32_t ViewConfigurationView::GetRecommendedSwapchainSampleCount() const
	{
		return mInternal.recommendedSwapchainSampleCount;
	}
	
	inline constexpr uint32_t ViewConfigurationView::GetMaxSwapchainSampleCount() const
	{
		return mInternal.maxSwapchainSampleCount;
	}
}

#endif

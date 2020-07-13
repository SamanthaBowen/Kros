#ifndef Unicorn_Xr_LayerFrame_hpp
#define Unicorn_Xr_LayerFrame_hpp

#include <unordered_map>

#include "LayerViewImage.hpp"

namespace Unicorn::Xr
{
	class View;

	class LayerFrame
	{
		public:
			LayerViewImage &GetViewImage(const View *view);
			const LayerViewImage &GetViewImage(const View *view) const;

			void SetViewImage(const View *view, LayerViewImage image);
			void RemoveViewImage(const View *view);
		private:
			std::unordered_map<const View *, LayerViewImage> mViews;
	};

	inline LayerViewImage &LayerFrame::GetViewImage(const View *view)
	{
		return mViews.at(view);
	}

	inline const LayerViewImage &LayerFrame::GetViewImage(const View *view) const
	{
		return mViews.at(view);
	}

	inline void LayerFrame::SetViewImage(const View *view, LayerViewImage image)
	{
		if (mViews.count(view))
			mViews.at(view) = std::move(image);
		else
			mViews.emplace(view, std::move(image));
	}

	inline void LayerFrame::RemoveViewImage(const View *view)
	{
		mViews.erase(view);
	}
}

#endif

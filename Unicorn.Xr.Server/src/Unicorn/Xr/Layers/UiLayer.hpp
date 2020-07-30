#ifndef Unicorn_Xr_Layers_UiLayer_hpp
#define Unicorn_Xr_Layers_UiLayer_hpp

#include <Unicorn/Aux/Media/Video/PixelImageEncoding.hpp>
#include "Unicorn/Xr/Layer.hpp"

namespace Unicorn::Xr::Layers
{
	class UiLayer :
		public Layer
	{
		public:
			UiLayer(Aux::Media::Video::PixelImageEncoding imageEncoding);
			~UiLayer();
		protected:
			virtual void HandleViewAdded(const View *view) override;
			virtual void HandleViewRemoved(const View *view) override;

			virtual LayerFrame Render(const Viewer *viewer) override;
		private:
			struct ViewInfo;

			Aux::Media::Video::PixelImageEncoding mImageEncoding;
			std::unordered_map<const View *, ViewInfo> mViewInfos;

			LayerViewImage Render(const View *view);
	};
}

#endif

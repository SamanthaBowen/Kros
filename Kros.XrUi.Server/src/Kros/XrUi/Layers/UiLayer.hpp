#ifndef Unicorn_Xr_Layers_UiLayer_hpp
#define Unicorn_Xr_Layers_UiLayer_hpp

#include <Unicorn/Aux/Media/Video/PixelImageEncoding.hpp>
#include "Unicorn/Xr/Layer.hpp"

namespace Unicorn::Xr::Widgets
{
	class LayerPreview;
}

namespace Unicorn::Xr::Layers
{
	//! \brief A virtual reality (VR) Layer where the user interface Entities are visible.
	class UiLayer :
		public Layer
	{
		public:
			UiLayer(Root *root, Aux::Media::Video::PixelImageEncoding imageEncoding);
			~UiLayer();
		protected:
			virtual void HandleViewerAdded(Viewer *viewer) override;
			virtual void HandleViewerRemoved(Viewer *viewer) override;
			virtual void HandleViewAdded(const View *view) override;
			virtual void HandleViewRemoved(const View *view) override;

			virtual LayerFrame Render(const Viewer *viewer) override;
		private:
			struct ViewInfo;

			Root *mRoot;
			Aux::Media::Video::PixelImageEncoding mImageEncoding;
			boost::signals2::scoped_connection mRootLayerPreviewAddedConnection;
			boost::signals2::scoped_connection mRootLayerPreviewRemovedConnection;

			std::unordered_map
			<
				std::pair<Widgets::LayerPreview *, Viewer *>,
				Utils::registration<Viewer *>,
				boost::hash<std::pair<Widgets::LayerPreview *, Viewer *>>
			>
			mLayerPreviewViewerRegistrations;

			std::unordered_set<Viewer *> mViewers;
			std::unordered_map<const View *, std::unique_ptr<ViewInfo>> mViewInfos;

			LayerViewImage Render(const View *view);
	};
}

#endif

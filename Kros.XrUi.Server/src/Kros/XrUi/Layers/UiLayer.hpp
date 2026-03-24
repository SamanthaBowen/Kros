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

#ifndef Kros_XrUi_Layers_UiLayer_hpp
#define Kros_XrUi_Layers_UiLayer_hpp

#include <Kros/Aux/Media/Video/PixelImageEncoding.hpp>
#include "Kros/XrUi/Layer.hpp"

namespace Kros::XrUi::Widgets
{
	class LayerPreview;
}

namespace Kros::XrUi::Layers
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

			Root* mRoot;
			Aux::Media::Video::PixelImageEncoding mImageEncoding;
			boost::signals2::scoped_connection mRootLayerPreviewAddedConnection;
			boost::signals2::scoped_connection mRootLayerPreviewRemovedConnection;

			std::unordered_map
			<
				std::pair<Widgets::LayerPreview *, Viewer *>,
				cupl::registration<Viewer *>,
				boost::hash<std::pair<Widgets::LayerPreview *, Viewer *>>
			>
			mLayerPreviewViewerRegistrations;

			std::unordered_set<Viewer *> mViewers;
			std::unordered_map<const View *, std::unique_ptr<ViewInfo>> mViewInfos;

			LayerViewImage Render(const View *view);
	};
}

#endif

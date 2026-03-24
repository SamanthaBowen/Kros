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

#ifndef Kros_XrUi_Widgets_LayerPreview_hpp
#define Kros_XrUi_Widgets_LayerPreview_hpp

#include <memory>
#include <cupl/registries/registry_set.hpp>

#include "Kros/XrUi/Layer.hpp"
#include "Kros/XrUi/detail/Parts/Cube.hpp"
#include "Kros/XrUi/Scenes/Materials/TextureWindowMaterial.hpp"
#include "Widget.hpp"

namespace Kros::XrUi::Layers
{
	class UiLayer;
}

namespace Kros::XrUi::Widgets
{
	//! \brief A Widget that shows a preview of a Layer, confined to the bounds of the Widget.
	class LayerPreview :
		public Widget
	{
		friend Layers::UiLayer;

		public:
			LayerPreview(Aux::Media::Video::PixelImageEncoding imageEncoding = Aux::Media::Video::PixelImageEncoding::R8G8B8A8);
			virtual ~LayerPreview();

			std::shared_ptr<Layer> GetLayer() const;
			void SetLayer(std::shared_ptr<Layer> layer);
		private:
			class ViewerInfo;

			Aux::Media::Video::PixelImageEncoding mImageEncoding;
			std::unique_ptr<XrUi::detail::Parts::Cube> mCube;
			std::shared_ptr<Layer> mLayer;
			cupl::registry_set<Viewer *> mViewers;
			std::unordered_map<const Viewer *, std::unique_ptr<ViewerInfo>> mViewerInfos;
			Scenes::TextureWindowMaterial mPreviewMaterial;
			std::shared_ptr<Scenes::TextureUnitView> mPreviewTextureUnitView;
			Scenes::SamplerHandle mPreviewSampler;

			cupl::registration<Viewer *> RegisterViewer(Viewer *viewer);
			void Prerender(std::nullptr_t np);
			void Prerender(const Viewer *viewer);
			void Prerender(const View *view);

			virtual void HandleRootChanged(Root *oldRoot, Root *newRoot) override;

			virtual void HandleSizeChanged
			(
				const boost::qvm::vec<Geometry::Length, 3> &oldSize, const boost::qvm::vec<Geometry::Length, 3> &newSize
			)
			override;
	};
}

#endif

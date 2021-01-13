#ifndef Unicorn_Xr_Widgets_LayerPreview_hpp
#define Unicorn_Xr_Widgets_LayerPreview_hpp

#include <memory>
#include <Unicorn/Utils/registry.hpp>

#include "Unicorn/Xr/Layer.hpp"
#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Unicorn/Xr/Styling/detail/OgreMaterial.hpp"
#include "Widget.hpp"

namespace Unicorn::Xr::Layers
{
	class UiLayer;
}

namespace Unicorn::Xr::Widgets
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
			std::unique_ptr<Xr::detail::Parts::Cube> mCube;
			std::shared_ptr<Layer> mLayer;
			Utils::registry<Viewer *> mViewers;
			std::unordered_map<const Viewer *, std::unique_ptr<ViewerInfo>> mViewerInfos;
			Styling::detail::OgreMaterial mPreviewMaterial;
			Ogre::TextureUnitState *mPreviewTextureUnitState;

			Utils::registration<Viewer *> RegisterViewer(Viewer *viewer);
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

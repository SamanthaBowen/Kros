#ifndef Unicorn_Xr_Widgets_LayerPreview_hpp
#define Unicorn_Xr_Widgets_LayerPreview_hpp

#include <Unicorn/Utils/registry.hpp>

#include "Unicorn/Xr/Layer.hpp"
#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Widget.hpp"

namespace Unicorn::Xr::Layers
{
	class UiLayer;
}

namespace Unicorn::Xr::Widgets
{
	class LayerPreview :
		public Widget
	{
		friend Layers::UiLayer;

		public:
			LayerPreview();
			virtual ~LayerPreview();

			std::shared_ptr<Layer> GetLayer() const;
			void SetLayer(std::shared_ptr<Layer> layer);
		private:
			std::unique_ptr<Xr::detail::Parts::Cube> mCube;

			// TODO: Compositor
			std::shared_ptr<Layer> mLayer;
			Utils::registry<Viewer *> mViewers;
			std::unordered_map<Viewer *, Utils::registration<Viewer *>> mLayerViewerRegistrations;

			Utils::registration<Viewer *> RegisterViewer(Viewer *viewer);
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

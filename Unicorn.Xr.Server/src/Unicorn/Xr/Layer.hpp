#ifndef Unicorn_Xr_Layer_hpp
#define Unicorn_Xr_Layer_hpp

#include <unordered_map>

#include <Unicorn/Utils/registry.hpp>

#include "LayerFrame.hpp"
#include "LayerViewImage.hpp"
#include "View.hpp"
#include "detail/RenderSurface.hpp"

namespace Unicorn::Xr
{
	class Viewer;

	namespace Layers
	{
		class WrapperLayer;
	}

	namespace Widgets
	{
		class LayerPreview;
	}

	/*!
		\brief Represents a reality, or layer of reality, that can be seen by Viewers.
	*/
	class Layer
	{
		friend Xr::Viewer;
		friend Xr::Layers::WrapperLayer;
		friend Xr::Widgets::LayerPreview;

		protected:
			Layer();

			const Utils::registry<Viewer *> &GetViewers();

			virtual void HandleViewerAdded(Viewer *viewer) {};
			virtual void HandleViewerRemoved(Viewer *viewer) {};
			virtual void HandleViewAdded(const View *view) {};
			virtual void HandleViewRemoved(const View *view) {};

			virtual LayerFrame Render(const Viewer *viewer) = 0;

			// TODO: GetLatency? Or time from Render start to Render end?
		private:
			Utils::registry<Viewer *> mViewers;
			std::unordered_map<Viewer *, boost::signals2::scoped_connection> mViewRemovedConnections;
			std::unordered_map<Viewer *, boost::signals2::scoped_connection> mViewAddedConnections;

			Utils::registration<Viewer *> RegisterViewer(Viewer *viewer);

			void OnViewerAdded(Viewer *viewer);
			void OnViewerRemoved(Viewer *viewer);
	};
}

#endif

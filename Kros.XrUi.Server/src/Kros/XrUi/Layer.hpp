#ifndef Kros_XrUi_Layer_hpp
#define Kros_XrUi_Layer_hpp

#include <unordered_map>

#include <Kros/Utils/registry.hpp>

#include "LayerFrame.hpp"
#include "LayerViewImage.hpp"
#include "View.hpp"
#include "detail/RenderSurface.hpp"

namespace Kros::XrUi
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
		friend XrUi::Viewer;
		friend XrUi::Layers::WrapperLayer;
		friend XrUi::Widgets::LayerPreview;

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

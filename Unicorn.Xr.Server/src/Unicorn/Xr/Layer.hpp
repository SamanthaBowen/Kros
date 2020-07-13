#ifndef Unicorn_Xr_Layer_hpp
#define Unicorn_Xr_Layer_hpp

#include <unordered_map>

#include "LayerFrame.hpp"
#include "LayerViewImage.hpp"
#include "View.hpp"
#include "detail/RenderSurface.hpp"

namespace Unicorn::Xr
{
	class Viewer;

	class Layer
	{
		friend class Viewer;

		protected:
			virtual void HandleViewAdded(const View *view) = 0;
			virtual void HandleViewRemoved(const View *view) = 0;

			virtual LayerViewImage Render(const View *view) = 0;
		private:
			std::unordered_map<Viewer *, boost::signals2::scoped_connection> mViewAddedConnections;

			LayerFrame Render(const Viewer *viewer);

			void HandleViewerAdded(Viewer *viewer);
			void HandleViewerRemoved(Viewer *viewer);
	};
}

#endif

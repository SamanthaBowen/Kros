#ifndef Unicorn_Xr_Layer_hpp
#define Unicorn_Xr_Layer_hpp

#include <unordered_map>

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

			virtual void Render(const View *view) = 0;
		private:
			std::unordered_map<Viewer *, boost::signals2::scoped_connection> mViewAddedConnections;

			void HandleViewerAdded(Viewer *viewer);
			void HandleViewerRemoved(Viewer *viewer);
	};
}

#endif

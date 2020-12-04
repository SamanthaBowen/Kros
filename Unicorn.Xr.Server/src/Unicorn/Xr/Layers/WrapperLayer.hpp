#ifndef Unicorn_Xr_Layers_WrapperLayer_hpp
#define Unicorn_Xr_Layers_WrapperLayer_hpp

#include <Unicorn/Aux/Graphics/Colors/Color.hpp>

#include "Unicorn/Xr/Layer.hpp"

namespace Unicorn::Xr::Layers
{
	/*!
		\brief A wrapper for an inner Layer that can be changed at runtime.

		This is useful for reserving a slot in a Viewer's Layer list that can be filled and swapped later without direct access to the Viewer.
	*/
	class WrapperLayer :
		public Layer
	{
		public:
			WrapperLayer(const WrapperLayer &other) = delete;
			WrapperLayer(WrapperLayer &&other) = delete;

			WrapperLayer();
			WrapperLayer(std::shared_ptr<Layer> innerLayer);

			std::shared_ptr<Layer> GetInnerLayer();
			void SetInnerLayer(std::shared_ptr<Layer> innerLayer);
		protected:
			virtual void HandleViewerAdded(Viewer *viewer) override;
			virtual void HandleViewerRemoved(Viewer *viewer) override;

			virtual LayerFrame Render(const Viewer *viewer) override;
		private:
			std::shared_ptr<Layer> mInnerLayer;
			std::unordered_map<const Viewer *, Utils::registration<Viewer *>> mViewerRegistrations;
	};
}

#endif

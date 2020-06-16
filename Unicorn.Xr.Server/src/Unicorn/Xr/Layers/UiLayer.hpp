#ifndef Unicorn_Xr_Layers_UiLayer_hpp
#define Unicorn_Xr_Layers_UiLayer_hpp

#include "Unicorn/Xr/Layer.hpp"

namespace Unicorn::Xr::Layers
{
	class UiLayer :
		public Layer
	{
		protected:
			virtual void HandleViewAdded(const View *view) override;
			virtual void HandleViewRemoved(const View *view) override;

			virtual void Render(const View *view) override;
	};
}

#endif

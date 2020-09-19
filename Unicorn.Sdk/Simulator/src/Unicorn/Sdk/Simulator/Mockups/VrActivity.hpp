#ifndef Unicorn_Sdk_Simulator_Mockups_VrActivity_hpp
#define Unicorn_Sdk_Simulator_Mockups_VrActivity_hpp

#include <Unicorn/Xr/Widgets/LayerPreview.hpp>

#include "Unicorn/Sdk/Simulator/Mockups/Activity.hpp"

namespace Unicorn::Sdk::Simulator::Mockups
{
	class VrActivity :
		public Activity
	{
		public:
			VrActivity(ActivityIntent intent);

			bool GetIsFullspace() const;
			void SetIsFullspace(bool isFullspace);
		private:
			std::shared_ptr<Xr::Layer> mLayer;
			std::unique_ptr<Xr::Widgets::LayerPreview> mLayerPreview;
			bool mIsFullspace;

			virtual void HandleWindowChanged(ActivityWindow *oldWindow, ActivityWindow *newWindow) override;
	};
}

#endif

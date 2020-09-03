#ifndef Unicorn_Sdk_Simulator_Mockups_Activities_VrActivity_hpp
#define Unicorn_Sdk_Simulator_Mockups_Activities_VrActivity_hpp

#include <Unicorn/Xr/Widgets/LayerPreview.hpp>

#include "Unicorn/Sdk/Simulator/Mockups/Activity.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::Activities
{
	class VrActivity :
		public Activity
	{
		public:
			VrActivity(ActivityIntent intent);
		private:
			std::unique_ptr<Xr::Widgets::LayerPreview> mLayerPreview;

			virtual void HandleWindowChanged(ActivityWindow *oldWindow, ActivityWindow *newWindow) override;
	};
}

#endif

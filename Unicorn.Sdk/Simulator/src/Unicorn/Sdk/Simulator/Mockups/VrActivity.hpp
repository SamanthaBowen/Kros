#ifndef Unicorn_Sdk_Simulator_Mockups_VrActivity_hpp
#define Unicorn_Sdk_Simulator_Mockups_VrActivity_hpp

#include <Unicorn/Xr/Widgets/LayerPreview.hpp>

#include "Unicorn/Sdk/Simulator/Mockups/Activity.hpp"

namespace Unicorn::Sdk::Simulator::Mockups
{
	//! \brief Represents an Activity intended to be experienced as an immersive VR environment.
	class VrActivity :
		public Activity
	{
		public:
			VrActivity(Utils::Text::utf8 title, Aux::Graphics::Colors::Color accentColor, ActivityIntent intent, std::shared_ptr<Xr::Layer> layer);
			~VrActivity();

			std::shared_ptr<Xr::Layer> GetLayer();

			bool GetIsFullspace() const;
			void SetIsFullspace(bool isFullspace);

			template <typename Handler>
			boost::signals2::connection AddIsFullspaceChangedHandler(Handler &&handler);
		private:
			std::shared_ptr<Xr::Layer> mLayer;
			std::unique_ptr<Xr::Widgets::LayerPreview> mLayerPreview;
			bool mIsFullspace;

			boost::signals2::connection mWindowChangedConnection;
	};
}

#endif

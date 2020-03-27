#ifndef Unicorn_Sdk_Simulator_Mockups_Statuses_GeolocationStatus_hpp
#define Unicorn_Sdk_Simulator_Mockups_Statuses_GeolocationStatus_hpp

#include <Unicorn/Aux/Geolocation/Measurer.hpp>
#include <Unicorn/Aux/Graphics/Colors/Color.hpp>

#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>

#include "StatusSection.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::Statuses
{
	class GeolocationStatus :
		public StatusSection
	{
		public:
			GeolocationStatus(std::shared_ptr<Aux::Geolocation::Measurer> geolocationMeasurer);
		private:
			std::shared_ptr<Aux::Geolocation::Measurer> mGeolocationMeasurer;

			// TODO: Use table instead.
			std::unique_ptr<Xr::Widgets::Features::Label> mLabel;
	};
}

#endif

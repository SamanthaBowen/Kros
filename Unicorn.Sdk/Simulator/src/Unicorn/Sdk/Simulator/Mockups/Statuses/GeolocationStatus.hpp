#ifndef Unicorn_Sdk_Simulator_Mockups_Statuses_GeolocationStatus_hpp
#define Unicorn_Sdk_Simulator_Mockups_Statuses_GeolocationStatus_hpp

#include <Unicorn/Aux/Geolocation/Measurer.hpp>
#include <Unicorn/Aux/Graphics/Colors/Color.hpp>
#include <Unicorn/Xr/Widgets/Containers/Grid2dContainer.hpp>

#include "StatusSection.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::Statuses
{
	//! \brief Status section for displaying geolocation.
	class GeolocationStatus :
		public StatusSection
	{
		public:
			GeolocationStatus(std::shared_ptr<Aux::Geolocation::Measurer> geolocationMeasurer);
		private:
			std::shared_ptr<Aux::Geolocation::Measurer> mGeolocationMeasurer;
			std::unique_ptr<Xr::Widgets::Containers::Grid2dContainer> mGrid;
	};
}

#endif

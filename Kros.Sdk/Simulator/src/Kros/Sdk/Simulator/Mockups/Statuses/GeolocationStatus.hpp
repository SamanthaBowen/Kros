#ifndef Kros_Sdk_Simulator_Mockups_Statuses_GeolocationStatus_hpp
#define Kros_Sdk_Simulator_Mockups_Statuses_GeolocationStatus_hpp

#include <Kros/Aux/Geolocation/Measurer.hpp>
#include <Kros/Aux/Graphics/Colors/Color.hpp>
#include <Kros/XrUi/Widgets/Containers/Grid2dContainer.hpp>

#include "StatusSection.hpp"

namespace Kros::Sdk::Simulator::Mockups::Statuses
{
	//! \brief Status section for displaying geolocation.
	class GeolocationStatus :
		public StatusSection
	{
		public:
			GeolocationStatus(std::shared_ptr<Aux::Geolocation::Measurer> geolocationMeasurer);
		private:
			std::shared_ptr<Aux::Geolocation::Measurer> mGeolocationMeasurer;
			std::unique_ptr<XrUi::Widgets::Containers::Grid2dContainer> mGrid;
	};
}

#endif

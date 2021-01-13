#ifndef Kros_Sdk_Simulator_Playgrounds_GeolocationSign_hpp
#define Kros_Sdk_Simulator_Playgrounds_GeolocationSign_hpp

#include <Kros/Aux/Geolocation/Measurer.hpp>

#include <Kros/XrUi/Widgets/Features/Label.hpp>

namespace Kros::XrUi::Tests
{
	class GeolocationSign :
		public XrUi::Widgets::Features::Label
	{
		public:
			GeolocationSign(const std::shared_ptr<Aux::Geolocation::Measurer> &geolocationMeasurer);
		private:
			std::shared_ptr<Aux::Geolocation::Measurer> mGeolocationMeasurer;
	};
}

#endif

#ifndef Unicorn_Xr_Tests_GeolocationSign_hpp
#define Unicorn_Xr_Tests_GeolocationSign_hpp

#include <Unicorn/Aux/Geolocation/Measurer.hpp>

#include "Unicorn/Xr/Widgets/Features/Label.hpp"

namespace Unicorn::Xr::Tests
{
	class GeolocationSign :
		public Widgets::Features::Label
	{
		public:
			GeolocationSign(const std::shared_ptr<Aux::Geolocation::Measurer> &geolocationMeasurer);
		private:
			std::shared_ptr<Aux::Geolocation::Measurer> mGeolocationMeasurer;
	};
}

#endif

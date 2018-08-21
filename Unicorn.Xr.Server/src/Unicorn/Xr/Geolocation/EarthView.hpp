#ifndef Unicorn_Xr_Geolocation_EarthView_hpp
#define Unicorn_Xr_Geolocation_EarthView_hpp

#include <Unicorn/Aux/Geolocation/Measurer.hpp>

#include "Earth.hpp"

namespace Unicorn::Xr::Geolocation
{
	class EarthView :
		public MovableEntity
	{
		public:
			EarthView(const std::shared_ptr<Earth> &earth, const std::shared_ptr<Aux::Geolocation::Measurer> &originMeasurer);
		private:
			std::shared_ptr<Earth> mEarth;
			std::shared_ptr<Aux::Geolocation::Measurer> mOriginMeasurer;

			const Pose mDefaultEarthPose;

			void HandleOriginStatusChanged(const Aux::Geolocation::Status &newStatus);
	};
}

#endif

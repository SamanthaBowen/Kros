#ifndef Unicorn_Sdk_Simulator_SimulatorViewer_hpp
#define Unicorn_Sdk_Simulator_SimulatorViewer_hpp

#include <Unicorn/Aux/Geolocation/Measurer.hpp>
#include <Unicorn/Xr/Viewer.hpp>
#include <Unicorn/Xr/Geolocation/Earth.hpp>

namespace Unicorn::Sdk::Simulator::Viewers
{
	class Viewer :
		public Xr::Viewer
	{
		public:
			Viewer(const std::shared_ptr<Xr::Geolocation::Earth> &earth);
			Viewer(const Utils::Text::utf8 &name, const std::shared_ptr<Xr::Geolocation::Earth> &earth);

			std::shared_ptr<Aux::Geolocation::Measurer> GetGeolocationMeasurer();
		protected:
			using Xr::Entity::GetSceneNode;

			std::shared_ptr<Aux::Geolocation::Measurer> mGeolocationMeasurer;
	};
}

#endif

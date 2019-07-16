#ifndef Unicorn_Sdk_Simulator_SimulatorViewer_hpp
#define Unicorn_Sdk_Simulator_SimulatorViewer_hpp

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/time.hpp>

#include <Unicorn/Aux/Geolocation/Measurer.hpp>
#include <Unicorn/Xr/Viewer.hpp>
#include <Unicorn/Xr/Geolocation/Earth.hpp>

#include "Unicorn/Sdk/Simulator/Controllers/RemoteSkeletonController.hpp"

namespace Unicorn::Sdk::Simulator::Viewers
{
	class SimulatorViewer :
		public Xr::Viewer
	{
		public:
			using Duration = boost::units::quantity<boost::units::si::time>;

			SimulatorViewer(Xr::Geolocation::Earth *earth);
			SimulatorViewer(const Utils::Text::utf8 &name, Xr::Geolocation::Earth *earth);

			virtual ~SimulatorViewer() = default;

			// TODO: Use boost::units::quantity
			virtual double GetAverageFps() = 0;
			virtual double GetArPossibleFps() = 0;
			virtual double GetArActualFps() = 0;
			virtual Duration GetArLatency() = 0;

			std::shared_ptr<Aux::Geolocation::Measurer> GetGeolocationMeasurer();
		protected:
			static
			std::unique_ptr<Controllers::RemoteSkeletonController>
			CreateSkeletonController
			(const Controllers::RemoteSkeletonAuthority &remoteSkeletonAuthority);

			using Xr::Entity::GetSceneNode;

			std::shared_ptr<Aux::Geolocation::Measurer> mGeolocationMeasurer;
	};
}

#endif

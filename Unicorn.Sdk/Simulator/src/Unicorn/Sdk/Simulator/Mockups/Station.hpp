#ifndef Unicorn_Sdk_Simulator_Mockups_Station_hpp
#define Unicorn_Sdk_Simulator_Mockups_Station_hpp

#include <Unicorn/Xr/Entity.hpp>
#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>

#include "StatusWindow.hpp"

namespace Unicorn::Sdk::Simulator::Mockups
{
	class Station :
		public Xr::Entity
	{
		public:
			Station();
			virtual ~Station();
		private:
			std::unique_ptr<Xr::Widgets::Containers::LinearContainer> mActivityWindowsContainer;
			std::unique_ptr<StatusWindow> mStatusWindow;
	};
}

#endif

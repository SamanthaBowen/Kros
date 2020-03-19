#ifndef Unicorn_Sdk_Simulator_Mockups_Statuses_FramerateStatus_hpp
#define Unicorn_Sdk_Simulator_Mockups_Statuses_FramerateStatus_hpp

#include <Unicorn/Aux/Graphics/Colors/Color.hpp>

#include <Unicorn/Xr/Widgets/Section.hpp>
#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>

namespace Unicorn::Sdk::Simulator::Viewers
{
	class SimulatorViewer;
}

namespace Unicorn::Sdk::Simulator::Mockups::Statuses
{
	class FramerateStatus :
		public Xr::Widgets::Section
	{
		public:
			FramerateStatus(Viewers::SimulatorViewer *viewer);
		private:
			// TODO: Use table instead.
			std::unique_ptr<Xr::Widgets::Features::Label> mLabel;
	};
}

#endif

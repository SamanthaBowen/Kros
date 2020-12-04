#ifndef Unicorn_Sdk_Simulator_Mockups_EmailPanel_hpp
#define Unicorn_Sdk_Simulator_Mockups_EmailPanel_hpp

#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>

namespace Unicorn::Sdk::Simulator::Mockups
{
	//! \brief Widget used by mockup email drafting activity.
	class EmailPanel :
		public Xr::Widgets::Containers::LinearContainer
	{
		public:
			EmailPanel();
	};
}

#endif

#ifndef Kros_Sdk_Simulator_Mockups_EmailPanel_hpp
#define Kros_Sdk_Simulator_Mockups_EmailPanel_hpp

#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>

namespace Kros::Sdk::Simulator::Mockups
{
	//! \brief Widget used by mockup email drafting activity.
	class EmailPanel :
		public XrUi::Widgets::Containers::LinearContainer
	{
		public:
			EmailPanel();
	};
}

#endif

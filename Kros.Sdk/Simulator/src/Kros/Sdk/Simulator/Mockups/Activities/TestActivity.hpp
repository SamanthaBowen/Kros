#ifndef Kros_Sdk_Simulator_Mockups_Activities_TestActivity_hpp
#define Kros_Sdk_Simulator_Mockups_Activities_TestActivity_hpp

#include "Kros/Sdk/Simulator/Mockups/Activity.hpp"

namespace Kros::Sdk::Simulator::Mockups::Activities
{
	class TestActivity :
		public Activity
	{
		public:
			TestActivity(ActivityIntent intent, std::unique_ptr<XrUi::Widgets::Widget> widget);
	};
}

#endif

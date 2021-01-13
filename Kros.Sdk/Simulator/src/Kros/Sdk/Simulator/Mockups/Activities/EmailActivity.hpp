#ifndef Unicorn_Sdk_Simulator_Mockups_Activities_EmailActivity_hpp
#define Unicorn_Sdk_Simulator_Mockups_Activities_EmailActivity_hpp

#include "Unicorn/Sdk/Simulator/Mockups/Activity.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::Activities
{
	//! \brief Activity for editing email drafts.
	class EmailActivity :
		public Activity
	{
		public:
			EmailActivity(ActivityIntent intent);
	};
}

#endif

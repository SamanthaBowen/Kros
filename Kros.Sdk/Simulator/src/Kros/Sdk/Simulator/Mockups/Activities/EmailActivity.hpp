#ifndef Kros_Sdk_Simulator_Mockups_Activities_EmailActivity_hpp
#define Kros_Sdk_Simulator_Mockups_Activities_EmailActivity_hpp

#include "Kros/Sdk/Simulator/Mockups/Activity.hpp"

namespace Kros::Sdk::Simulator::Mockups::Activities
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

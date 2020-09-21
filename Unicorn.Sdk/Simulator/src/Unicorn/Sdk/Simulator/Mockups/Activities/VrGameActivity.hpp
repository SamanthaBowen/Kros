#ifndef Unicorn_Sdk_Simulator_Mockups_Activities_VrGameActivity_hpp
#define Unicorn_Sdk_Simulator_Mockups_Activities_VrGameActivity_hpp

#include "Unicorn/Sdk/Simulator/Mockups/VrActivity.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::Activities
{
	class VrGameActivity :
		public VrActivity
	{
		public:
			VrGameActivity(ActivityIntent intent);
	};
}

#endif

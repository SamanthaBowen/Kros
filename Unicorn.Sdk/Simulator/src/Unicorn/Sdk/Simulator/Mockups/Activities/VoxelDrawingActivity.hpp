#ifndef Unicorn_Sdk_Simulator_Mockups_Activities_VoxelDrawingActivity_hpp
#define Unicorn_Sdk_Simulator_Mockups_Activities_VoxelDrawingActivity_hpp

#include "Unicorn/Sdk/Simulator/Mockups/Activity.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::Activities
{
	//! \brief Activity for editing voxel drawings.
	class VoxelDrawingActivity :
		public Activity
	{
		public:
			VoxelDrawingActivity(ActivityIntent intent);
	};
}

#endif

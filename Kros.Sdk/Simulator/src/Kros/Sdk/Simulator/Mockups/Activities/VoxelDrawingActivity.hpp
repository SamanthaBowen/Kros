#ifndef Kros_Sdk_Simulator_Mockups_Activities_VoxelDrawingActivity_hpp
#define Kros_Sdk_Simulator_Mockups_Activities_VoxelDrawingActivity_hpp

#include "Kros/Sdk/Simulator/Mockups/Activity.hpp"

namespace Kros::Sdk::Simulator::Mockups::Activities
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

#ifndef Kros_Sdk_Simulator_Mockups_Activities_PictureViewerActivity_hpp
#define Kros_Sdk_Simulator_Mockups_Activities_PictureViewerActivity_hpp

#include "Kros/Sdk/Simulator/Mockups/Activity.hpp"

namespace Kros::Sdk::Simulator::Mockups::Activities
{
	class PictureViewerActivity :
		public Activity
	{
		public:
			PictureViewerActivity(ActivityIntent intent);
	};
}

#endif

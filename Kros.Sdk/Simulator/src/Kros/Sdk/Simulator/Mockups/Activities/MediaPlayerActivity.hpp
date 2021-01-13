#ifndef Kros_Sdk_Simulator_Mockups_Activities_MediaPlayerActivity_hpp
#define Kros_Sdk_Simulator_Mockups_Activities_MediaPlayerActivity_hpp

#include "Kros/Sdk/Simulator/Mockups/Activity.hpp"

namespace Kros::Sdk::Simulator::Mockups::Activities
{
	//! \brief Activity for viewing multimedia.
	class MediaPlayerActivity :
		public Activity
	{
		public:
			MediaPlayerActivity(ActivityIntent intent);
		private:
			virtual void HandleWindowChanged(ActivityWindow *oldWindow, ActivityWindow *newWindow) override;
	};
}

#endif

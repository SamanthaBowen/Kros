#ifndef Unicorn_Sdk_Simulator_Mockups_Activities_MediaPlayerActivity_hpp
#define Unicorn_Sdk_Simulator_Mockups_Activities_MediaPlayerActivity_hpp

#include "Unicorn/Sdk/Simulator/Mockups/Activity.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::Activities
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

#ifndef Unicorn_Sdk_Simulator_Mockups_Activities_VrGameActivity_hpp
#define Unicorn_Sdk_Simulator_Mockups_Activities_VrGameActivity_hpp

#include "Unicorn/Sdk/Simulator/Mockups/VrActivity.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/VrGame/World.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::Activities
{
	class VrGameActivity :
		public VrActivity
	{
		public:
			VrGameActivity(ActivityIntent intent);
		private:
			std::shared_ptr<VrGame::World> mWorld;
			boost::signals2::scoped_connection mPalmMoved;

			VrGameActivity(ActivityIntent intent, std::shared_ptr<VrGame::World> world);

			virtual void HandleWindowChanged(ActivityWindow *oldWindow, ActivityWindow *newWindow) override;
	};
}

#endif

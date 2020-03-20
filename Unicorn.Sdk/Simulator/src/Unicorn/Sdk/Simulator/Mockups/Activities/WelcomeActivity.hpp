#ifndef Unicorn_Sdk_Simulator_Mockups_Activities_WelcomeActivity_hpp
#define Unicorn_Sdk_Simulator_Mockups_Activities_WelcomeActivity_hpp

#include <Unicorn/Xr/Widgets/Containers/ScrollableContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>

#include "Unicorn/Sdk/Simulator/Mockups/Activity.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::Activities
{
	class WelcomeActivity :
		public Activity
	{
		public:
			WelcomeActivity(ActivityIntent intent);
		private:
			// TODO: How to initialize Activity's Widget and still keep unique_ptr?
			Xr::Widgets::Containers::ScrollableContainer *mContainer;
			std::unique_ptr<Xr::Widgets::Features::Label> mLabel;
	};
}

#endif

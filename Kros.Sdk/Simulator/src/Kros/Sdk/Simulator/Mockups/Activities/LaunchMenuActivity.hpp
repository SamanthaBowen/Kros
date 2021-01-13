#ifndef Unicorn_Sdk_Simulator_Mockups_Activities_LaunchMenuActivity_hpp
#define Unicorn_Sdk_Simulator_Mockups_Activities_LaunchMenuActivity_hpp

#include <Unicorn/Xr/Widgets/Containers/ScrollableContainer.hpp>
#include <Unicorn/Xr/Widgets/Containers/FlowContainer.hpp>

#include "Unicorn/Sdk/Simulator/Mockups/Activity.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::Activities
{
	//! \brief Activity for viewing the Launch Menu.
	class LaunchMenuActivity :
		public Activity
	{
		public:
			LaunchMenuActivity(ActivityIntent intent);
		private:
			class LaunchMenuItem;
			class LaunchMenuCategory;

			//std::unique_ptr<Xr::Widgets::Containers::ScrollableContainer> mScrollableContainer;
			std::unique_ptr<Xr::Widgets::Containers::FlowContainer> mCategoriesContainer;
	};
}

#endif

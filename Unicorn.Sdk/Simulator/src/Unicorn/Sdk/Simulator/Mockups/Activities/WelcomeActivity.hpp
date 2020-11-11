#ifndef Unicorn_Sdk_Simulator_Mockups_Activities_WelcomeActivity_hpp
#define Unicorn_Sdk_Simulator_Mockups_Activities_WelcomeActivity_hpp

#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Containers/ScrollableContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include <Unicorn/Xr/Widgets/Features/ProcedureButton.hpp>

#include "Unicorn/Sdk/Simulator/Mockups/Activity.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::Activities
{
	//! \brief Activity for viewing the Welcome page.
	class WelcomeActivity :
		public Activity
	{
		public:
			WelcomeActivity(ActivityIntent intent);
		private:
			std::unique_ptr<Xr::Widgets::Containers::ScrollableContainer> mScrollableContainer;
			std::unique_ptr<Xr::Widgets::Containers::LinearContainer> mLinearContainer;
			std::unique_ptr<Xr::Widgets::Features::Label> mLabel;
			std::unique_ptr<Xr::Widgets::Features::ProcedureButton> mLaunchMenuButton;
	};
}

#endif

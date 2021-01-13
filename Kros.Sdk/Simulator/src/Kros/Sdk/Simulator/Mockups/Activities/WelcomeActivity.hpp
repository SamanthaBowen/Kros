#ifndef Kros_Sdk_Simulator_Mockups_Activities_WelcomeActivity_hpp
#define Kros_Sdk_Simulator_Mockups_Activities_WelcomeActivity_hpp

#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>
#include <Kros/XrUi/Widgets/Containers/ScrollableContainer.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>
#include <Kros/XrUi/Widgets/Features/ProcedureButton.hpp>

#include "Kros/Sdk/Simulator/Mockups/Activity.hpp"

namespace Kros::Sdk::Simulator::Mockups::Activities
{
	//! \brief Activity for viewing the Welcome page.
	class WelcomeActivity :
		public Activity
	{
		public:
			WelcomeActivity(ActivityIntent intent);
		private:
			std::unique_ptr<XrUi::Widgets::Containers::ScrollableContainer> mScrollableContainer;
			std::unique_ptr<XrUi::Widgets::Containers::LinearContainer> mLinearContainer;
			std::unique_ptr<XrUi::Widgets::Features::Label> mLabel;
			std::unique_ptr<XrUi::Widgets::Features::ProcedureButton> mLaunchMenuButton;
	};
}

#endif

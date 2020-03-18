#ifndef Unicorn_Sdk_Simulator_Mockups_ActivityWindow_hpp
#define Unicorn_Sdk_Simulator_Mockups_ActivityWindow_hpp

#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include <Unicorn/Xr/Widgets/Features/ProcedureButton.hpp>

#include "Activity.hpp"
#include "ActivityIntentBar.hpp"
#include "Window.hpp"

namespace Unicorn::Sdk::Simulator::Mockups
{
	class ActivityWindow :
		public Window
	{
		public:
			ActivityWindow();
			ActivityWindow(Utils::Text::utf8 title, Aux::Graphics::Colors::Color accentColor, std::unique_ptr<Widget> innerWidget);

			Utils::Text::utf8 GetTitle() const;
			void SetTitle(Utils::Text::utf8 title);

			void SetActivity(std::unique_ptr<Activity> activity);
		private:
			std::unique_ptr<Xr::Widgets::Containers::LinearContainer> mTitleContainer;
			std::unique_ptr<Xr::Widgets::Containers::LinearContainer> mTitleMainRow;
			std::unique_ptr<Xr::Widgets::Features::ProcedureButton> mBackButton;
			std::unique_ptr<Xr::Widgets::Features::ProcedureButton> mForwardButton;
			std::unique_ptr<Xr::Widgets::Features::ProcedureButton> mCloseButton;
			std::unique_ptr<Xr::Widgets::Features::Label> mTitleLabel;
			std::unique_ptr<ActivityIntentBar> mIntentBar;

			std::unique_ptr<Activity> mActivity;
			boost::signals2::scoped_connection mTitleChangedConnection;
			boost::signals2::scoped_connection mColorChangedConnection;
			boost::signals2::scoped_connection mIntentChangedConnection;
	};
}

#endif

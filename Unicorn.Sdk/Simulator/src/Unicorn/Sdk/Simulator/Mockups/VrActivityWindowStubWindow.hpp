#ifndef Unicorn_Sdk_Simulator_Mockups_VrActivityWindowStubWindow_hpp
#define Unicorn_Sdk_Simulator_Mockups_VrActivityWindowStubWindow_hpp

#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include <Unicorn/Xr/Widgets/Features/ToggleButton.hpp>
#include <Unicorn/Xr/Widgets/Features/ProcedureButton.hpp>

#include "Window.hpp"
#include "ActivityWindow.hpp"

namespace Unicorn::Sdk::Simulator::Mockups
{
	class Activity;
	class ActivityWindowStub;
	class Station;

	//! \brief A reduced stub of an ActivityWindow to be presented when fully immersed in a VrActivity.
	class VrActivityWindowStubWindow :
		public Window
	{
		public:
			VrActivityWindowStubWindow(ActivityWindow *activityWindow);
		private:
			ActivityWindow *mActivityWindow;

			Utils::Text::utf8 mTitle;
			Aux::Graphics::Colors::Color mColor;

			std::unique_ptr<Xr::Widgets::Containers::LinearContainer> mTitleContainer;
			std::shared_ptr<Xr::Sources::Source<bool>> mWindowIsFullspaceSource;
			std::shared_ptr<Xr::Sources::Source<bool>> mWindowIsHiddenSource;
			std::unique_ptr<Xr::Widgets::Features::Label> mTitleLabel;
			std::unique_ptr<Xr::Widgets::Features::ToggleButton> mIsFullspaceButton;
			std::unique_ptr<Xr::Widgets::Features::ToggleButton> mIsHiddenButton;
			std::unique_ptr<Xr::Widgets::Features::ProcedureButton> mCloseButton;

			boost::signals2::scoped_connection mColorChangedConnection;
	};
}

#endif

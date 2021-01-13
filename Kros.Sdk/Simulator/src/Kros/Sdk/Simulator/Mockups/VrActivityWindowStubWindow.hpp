#ifndef Kros_Sdk_Simulator_Mockups_VrActivityWindowStubWindow_hpp
#define Kros_Sdk_Simulator_Mockups_VrActivityWindowStubWindow_hpp

#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>
#include <Kros/XrUi/Widgets/Features/ToggleButton.hpp>
#include <Kros/XrUi/Widgets/Features/ProcedureButton.hpp>

#include "Window.hpp"
#include "ActivityWindow.hpp"

namespace Kros::Sdk::Simulator::Mockups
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

			std::unique_ptr<XrUi::Widgets::Containers::LinearContainer> mTitleContainer;
			std::shared_ptr<XrUi::Sources::Source<bool>> mWindowIsFullspaceSource;
			std::shared_ptr<XrUi::Sources::Source<bool>> mWindowIsHiddenSource;
			std::unique_ptr<XrUi::Widgets::Features::Label> mTitleLabel;
			std::unique_ptr<XrUi::Widgets::Features::ToggleButton> mIsFullspaceButton;
			std::unique_ptr<XrUi::Widgets::Features::ToggleButton> mIsHiddenButton;
			std::unique_ptr<XrUi::Widgets::Features::ProcedureButton> mCloseButton;

			boost::signals2::scoped_connection mColorChangedConnection;
	};
}

#endif

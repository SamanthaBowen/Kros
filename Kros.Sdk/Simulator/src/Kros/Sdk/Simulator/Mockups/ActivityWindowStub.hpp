#ifndef Kros_Sdk_Simulator_Mockups_ActivityWindowStub_hpp
#define Kros_Sdk_Simulator_Mockups_ActivityWindowStub_hpp

#include <Kros/XrUi/Widgets/Section.hpp>
#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>
#include <Kros/XrUi/Widgets/Features/WrapperFeature.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>
#include <Kros/XrUi/Widgets/Features/ToggleButton.hpp>
#include <Kros/XrUi/Widgets/Features/ProcedureButton.hpp>

namespace Kros::Sdk::Simulator::Mockups
{
	class ActivityWindow;

	//! \brief A stub in the ActivityManagementWindow to represent an ActivityWindow.
	class ActivityWindowStub :
		public XrUi::Widgets::Features::WrapperFeature<ActivityWindow*, XrUi::Widgets::Section>
	{
		public:
			ActivityWindowStub(ActivityWindow *value);
		private:
			Utils::Text::utf8 mTitle;
			Aux::Graphics::Colors::Color mColor;

			std::unique_ptr<XrUi::Widgets::Containers::LinearContainer> mContainer;
			std::unique_ptr<XrUi::Widgets::Features::Label> mTitleLabel;
			std::shared_ptr<XrUi::Sources::Source<bool>> mWindowIsHiddenSource;
			std::unique_ptr<XrUi::Widgets::Features::ToggleButton> mIsHiddenButton;
			std::unique_ptr<XrUi::Widgets::Features::Label> mIsHiddenButtonLabel;
			std::unique_ptr<XrUi::Widgets::Features::ProcedureButton> mCloseButton;

			boost::signals2::scoped_connection mTitleChangedConnection;
			boost::signals2::scoped_connection mColorChangedConnection;
			boost::signals2::scoped_connection mIsHiddenChangedConnection;

			virtual void HandleValueChanged(const std::optional<ActivityWindow *> &oldValue, const std::optional<ActivityWindow *> &newValue) override final;

			void HandleValueChanged(const std::optional<ActivityWindow *> &newValue);
			void SetTitle(const Utils::Text::utf8 &title);
			void SetAccentColor(const Aux::Graphics::Colors::Color &accentColor);
			void UpdateEffectiveAccentColor();
	};
}

#endif

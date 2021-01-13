#ifndef Unicorn_Sdk_Simulator_Mockups_ActivityWindowStub_hpp
#define Unicorn_Sdk_Simulator_Mockups_ActivityWindowStub_hpp

#include <Unicorn/Xr/Widgets/Section.hpp>
#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/WrapperFeature.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include <Unicorn/Xr/Widgets/Features/ToggleButton.hpp>
#include <Unicorn/Xr/Widgets/Features/ProcedureButton.hpp>

namespace Unicorn::Sdk::Simulator::Mockups
{
	class ActivityWindow;

	//! \brief A stub in the ActivityManagementWindow to represent an ActivityWindow.
	class ActivityWindowStub :
		public Xr::Widgets::Features::WrapperFeature<ActivityWindow*, Xr::Widgets::Section>
	{
		public:
			ActivityWindowStub(ActivityWindow *value);
		private:
			Utils::Text::utf8 mTitle;
			Aux::Graphics::Colors::Color mColor;

			std::unique_ptr<Xr::Widgets::Containers::LinearContainer> mContainer;
			std::unique_ptr<Xr::Widgets::Features::Label> mTitleLabel;
			std::shared_ptr<Xr::Sources::Source<bool>> mWindowIsHiddenSource;
			std::unique_ptr<Xr::Widgets::Features::ToggleButton> mIsHiddenButton;
			std::unique_ptr<Xr::Widgets::Features::Label> mIsHiddenButtonLabel;
			std::unique_ptr<Xr::Widgets::Features::ProcedureButton> mCloseButton;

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

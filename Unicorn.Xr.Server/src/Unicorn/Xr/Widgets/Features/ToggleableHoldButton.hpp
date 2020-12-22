#ifndef Unicorn_Xr_Widgets_Features_ToggleableHoldButton_hpp
#define Unicorn_Xr_Widgets_Features_ToggleableHoldButton_hpp

#include <functional>

#include "WrapperFeature.hpp"
#include "Unicorn/Xr/Sources/WrapperSource.hpp"
#include "Unicorn/Xr/Widgets/ButtonBase.hpp"

namespace Unicorn::Xr::Widgets::Features
{
	// TODO: Disable when Source can not be written.
	//! \brief Button Feature that primarily acts like a HoldButton, but also has a Source that reflects if this is toggled.
	class ToggleableHoldButton :
		public WrapperFeature<bool, ButtonBase>
	{
		public:
			ToggleableHoldButton();
			ToggleableHoldButton(Utils::Text::utf8 name);
			ToggleableHoldButton(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<bool>> source);

			virtual ~ToggleableHoldButton() = default;

			Widget *GetFaceWidget() const;
			void SetFaceWidget(Widget *faceWidget);
			void SetFaceWidget(std::shared_ptr<Widget> faceWidget);

			std::optional<bool> TryGetIsToggled() const;
			bool GetIsToggled() const;
			void SetIsToggled(bool isToggled);
			std::shared_ptr<Sources::Source<bool>> GetIsToggledSource();
			void SetIsToggledSource(std::shared_ptr<Sources::Source<bool>> source);
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			Styling::StylePseudoTagSwitch<1> mStylePressedSwitch;
			Styling::StylePseudoTagSwitch<2> mStyleToggledSwitch;

			boost::signals2::scoped_connection mPressedConnection;
			boost::signals2::scoped_connection mReleasedConnection;

			Sources::WrapperSource<bool> mIsToggledSource;

			void HandleIsToggledChanged(std::optional<bool> oldValue, std::optional<bool> newValue);
	};
}

#endif

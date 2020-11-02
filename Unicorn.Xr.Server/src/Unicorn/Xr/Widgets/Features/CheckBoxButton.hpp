#ifndef Unicorn_Xr_Widgets_Features_CheckBoxButton_hpp
#define Unicorn_Xr_Widgets_Features_CheckBoxButton_hpp

#include <functional>

#include "Unicorn/Xr/Sources/StorageSource.hpp"
#include "Unicorn/Xr/Widgets/ButtonBase.hpp"

#include "Label.hpp"
#include "WrapperFeature.hpp"

namespace Unicorn::Xr::Widgets::Features
{
	/*!
		\brief A button that toggles a binded boolean when pressed.
	*/
	class CheckBoxButton :
		public WrapperFeature<bool, ButtonBase>
	{
		public:
			CheckBoxButton();
			CheckBoxButton(Utils::Text::utf8 name);
			CheckBoxButton(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<bool>> source);
			CheckBoxButton(Utils::Text::utf8 name, bool value);
			CheckBoxButton(std::shared_ptr<Sources::Source<bool>> source);
			CheckBoxButton(bool value);

			virtual ~CheckBoxButton() = default;
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			std::unique_ptr<Label> mLabel;

			Styling::StylePseudoTagSwitch<1> mStylePressedSwitch;
			Styling::StylePseudoTagSwitch<2> mStyleToggledSwitch;

			boost::signals2::scoped_connection mPressedConnection;
			boost::signals2::scoped_connection mReleasedConnection;

			virtual void HandleValueChanged(const std::optional<bool> &oldValue, const std::optional<bool> &newValue) override;
	};
}

#endif

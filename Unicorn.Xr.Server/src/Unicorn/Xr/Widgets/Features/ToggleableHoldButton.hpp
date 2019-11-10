#ifndef Unicorn_Xr_Widgets_Features_ToggleableHoldButton_hpp
#define Unicorn_Xr_Widgets_Features_ToggleableHoldButton_hpp

#include <functional>

#include "WrapperFeature.hpp"
#include "Unicorn/Xr/Sources/WrapperSource.hpp"
#include "Unicorn/Xr/Widgets/ButtonBase.hpp"

namespace Unicorn::Xr::Widgets::Features
{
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

			// TODO: GetSource, SetSource, and ResetSource UntoggledMaxTravel and ToggledMaxTravel
			Geometry::Length GetUntoggledMaxTravel() const;
			void SetUntoggledMaxTravel(Geometry::Length untoggledMaxTravel);
			Geometry::Length GetToggledMaxTravel() const;
			void SetToggledMaxTravel(Geometry::Length toggledMaxTravel);
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			std::shared_ptr<Sources::Source<Geometry::Length>>
			CreateDefaultUntoggledMaxTravelSource();

			std::shared_ptr<Sources::Source<Geometry::Length>>
			CreateDefaultToggledMaxTravelSource();

			Styling::StylePseudoTagSwitch<1> mStylePressedSwitch;
			Styling::StylePseudoTagSwitch<2> mStyleToggledSwitch;

			boost::signals2::scoped_connection mPressedConnection;
			boost::signals2::scoped_connection mReleasedConnection;

			Sources::WrapperSource<bool> mIsToggledSource;
			Sources::WrapperSource<Geometry::Length> mUntoggledMaxTravelSource;
			Sources::WrapperSource<Geometry::Length> mToggledMaxTravelSource;

			void HandleIsToggledChanged(std::optional<bool> oldValue, std::optional<bool> newValue);

			Geometry::Length GetMaxMaxTravel() const;
			void UpdateMaxTravel();
	};
}

#endif

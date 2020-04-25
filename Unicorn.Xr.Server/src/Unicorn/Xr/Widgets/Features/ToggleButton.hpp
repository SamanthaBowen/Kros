#ifndef Unicorn_Xr_Widgets_Features_ToggleButton_hpp
#define Unicorn_Xr_Widgets_Features_ToggleButton_hpp

#include <functional>

#include "WrapperFeature.hpp"
#include "Unicorn/Xr/Sources/StorageSource.hpp"
#include "Unicorn/Xr/Widgets/ButtonBase.hpp"

namespace Unicorn::Xr::Widgets::Features
{
	/*!
		\brief A button that toggles a binded boolean when pressed.
	*/
	class ToggleButton :
		public WrapperFeature<bool, ButtonBase>
	{
		public:
			ToggleButton();
			ToggleButton(Utils::Text::utf8 name);
			ToggleButton(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<bool>> source);
			ToggleButton(Utils::Text::utf8 name, bool value);

			virtual ~ToggleButton() = default;

			Widget *GetFaceWidget() const;
			void SetFaceWidget(Widget *faceWidget);
			void SetFaceWidget(std::shared_ptr<Widget> faceWidget);

			// TODO: GetSource, SetSource, and ResetSource UntoggledMaxTravel and ToggledMaxTravel
			Geometry::Length GetUntoggledMaxTravel() const;
			void SetUntoggledMaxTravel(Geometry::Length untoggledMaxTravel);

			template <typename Handler>
			boost::signals2::connection AddUntoggledMaxTravelChangedHandler(Handler &&handler);

			Geometry::Length GetToggledMaxTravel() const;
			void SetToggledMaxTravel(Geometry::Length toggledMaxTravel);

			template <typename Handler>
			boost::signals2::connection AddToggledMaxTravelChangedHandler(Handler &&handler);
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

			Sources::WrapperSource<Geometry::Length> mUntoggledMaxTravelSource;
			Sources::WrapperSource<Geometry::Length> mToggledMaxTravelSource;

			virtual void HandleValueChanged(const std::optional<bool> &oldValue, const std::optional<bool> &newValue) override;

			Geometry::Length GetMaxMaxTravel() const;
			void UpdateMaxTravel();
	};

	template <typename Handler>
	inline boost::signals2::connection ToggleButton::AddUntoggledMaxTravelChangedHandler(Handler &&handler)
	{
		return mUntoggledMaxTravelSource.AddValueChangedHandler(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection ToggleButton::AddToggledMaxTravelChangedHandler(Handler &&handler)
	{
		return mToggledMaxTravelSource.AddValueChangedHandler(std::forward<Handler>(handler));
	}
}

#endif

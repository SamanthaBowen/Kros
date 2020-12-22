#ifndef Unicorn_Xr_Widgets_Features_ToggleButton_hpp
#define Unicorn_Xr_Widgets_Features_ToggleButton_hpp

#include <functional>

#include "WrapperFeature.hpp"
#include "Unicorn/Xr/Sources/StorageSource.hpp"
#include "Unicorn/Xr/Widgets/ButtonBase.hpp"

namespace Unicorn::Xr::Widgets::Features
{
	// TODO: Disable when Source can not be written.
	//! \brief A button that toggles a binded boolean when pressed.
	class ToggleButton :
		public WrapperFeature<bool, ButtonBase>
	{
		public:
			ToggleButton();
			ToggleButton(Utils::Text::utf8 name);
			ToggleButton(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<bool>> source);
			ToggleButton(Utils::Text::utf8 name, bool value);
			ToggleButton(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<bool>> source, std::shared_ptr<Widget> faceWidget);
			ToggleButton(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<bool>> source, std::unique_ptr<Widget> faceWidget);

			template <typename W>
			ToggleButton(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<bool>> source, std::shared_ptr<W> faceWidget);

			template <typename W>
			ToggleButton(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<bool>> source, std::unique_ptr<W> faceWidget);

			virtual ~ToggleButton() = default;

			Widget *GetFaceWidget() const;
			void SetFaceWidget(Widget *faceWidget);
			void SetFaceWidget(std::shared_ptr<Widget> faceWidget);

			template <typename W>
			void SetFaceWidget(std::unique_ptr<W> faceWidget);
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			Styling::StylePseudoTagSwitch<1> mStylePressedSwitch;
			Styling::StylePseudoTagSwitch<2> mStyleToggledSwitch;

			boost::signals2::scoped_connection mPressedConnection;
			boost::signals2::scoped_connection mReleasedConnection;

			void SetFaceWidgetImpl(std::unique_ptr<Widget> faceWidget);

			virtual void HandleValueChanged(const std::optional<bool> &oldValue, const std::optional<bool> &newValue) override;
	};

	template <typename W>
	inline ToggleButton::ToggleButton(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<bool>> source, std::shared_ptr<W> faceWidget) :
		ToggleButton(std::move(name), std::move(source), std::shared_ptr<Widget>(std::move(faceWidget)))
	{
	}

	template <typename W>
	inline ToggleButton::ToggleButton(Utils::Text::utf8 name, std::shared_ptr<Sources::Source<bool>> source, std::unique_ptr<W> faceWidget) :
		ToggleButton(std::move(name), std::move(source), std::unique_ptr<Widget>(std::move(faceWidget)))
	{
	}

	template <typename W>
	inline void ToggleButton::SetFaceWidget(std::unique_ptr<W> faceWidget)
	{
		SetFaceWidgetImpl(std::unique_ptr<Widget>(move(faceWidget)));
	}

	/*
	template <typename Handler>
	inline boost::signals2::connection ToggleButton::AddUntoggledTravelChangedHandler(Handler &&handler)
	{
		return mUntoggledTravelSource.AddValueChangedHandler(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection ToggleButton::AddToggledTravelChangedHandler(Handler &&handler)
	{
		return mToggledTravelSource.AddValueChangedHandler(std::forward<Handler>(handler));
	}
	*/
}

#endif

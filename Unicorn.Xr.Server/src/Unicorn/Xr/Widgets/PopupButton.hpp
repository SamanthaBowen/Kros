#ifndef Unicorn_Xr_Widgets_PopupButton_hpp
#define Unicorn_Xr_Widgets_PopupButton_hpp

#include "Popup.hpp"
#include "WrapperWidget.hpp"
#include "Features/ToggleButton.hpp"

namespace Unicorn::Xr::Widgets
{
	class PopupButton :
		public WrapperWidget<Features::ToggleButton>
	{
		public:
			PopupButton();
			PopupButton(Utils::Text::utf8 name);

			virtual ~PopupButton() = default;

			Widget *GetFaceWidget() const;
			void SetFaceWidget(Widget *faceWidget);
			void SetFaceWidget(std::unique_ptr<Widget> faceWidget);

			void SetPopupWidget(Widget *popupWidget);
			void SetPopupWidget(std::unique_ptr<Widget> popupWidget);

			bool GetIsToggled() const;
			void SetIsToggled(bool isToggled);

			template <typename Handler>
			boost::signals2::connection AddIsToggledChangedHandler(Handler &&handler);

			template <typename Handler>
			boost::signals2::connection AddUntoggledTravelChangedHandler(Handler &&handler);

			Geometry::Length GetToggledTravel() const;

			template <typename Handler>
			boost::signals2::connection AddToggledTravelChangedHandler(Handler &&handler);
		protected:
			std::unique_ptr<Popup> mPopup;
		private:
			boost::signals2::scoped_connection mIsToggledChangedConnection;

			virtual void HandleRootChanged(Root *oldRoot, Root *newRoot) override;
			void HandleIsToggledChanged(std::optional<bool> newIsToggled);
	};

	inline bool PopupButton::GetIsToggled() const
	{
		return mInnerWidget->GetValue();
	}

	inline void PopupButton::SetIsToggled(bool isToggled)
	{
		mInnerWidget->SetValue(isToggled);
	}

	template <typename Handler>
	inline boost::signals2::connection PopupButton::AddIsToggledChangedHandler(Handler &&handler)
	{
		return
			mInnerWidget->AddValueChangedHandler
			(
				[handler { std::forward<Handler>(handler) }](const auto o, const auto n)
				{
					handler(o.value_or(false), n.value_or(false));
				}
			);
	}

	template <typename Handler>
	inline boost::signals2::connection PopupButton::AddUntoggledTravelChangedHandler(Handler &&handler)
	{
		return mInnerWidget->AddUntoggledTravelChangedHandler(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection PopupButton::AddToggledTravelChangedHandler(Handler &&handler)
	{
		return mInnerWidget->AddToggledTravelChangedHandler(std::forward<Handler>(handler));
	}
}

#endif

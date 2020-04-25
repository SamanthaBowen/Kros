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

			template <typename Handler>
			boost::signals2::connection AddUntoggledMaxTravelChangedHandler(Handler &&handler);

			Geometry::Length GetToggledMaxTravel() const;

			template <typename Handler>
			boost::signals2::connection AddToggledMaxTravelChangedHandler(Handler &&handler);
		protected:
			std::unique_ptr<Popup> mPopup;
		private:
			boost::signals2::scoped_connection mIsToggledChangedConnection;

			bool GetIsToggled() const;

			virtual void HandleRootChanged(Root *oldRoot, Root *newRoot) override;
			void HandleIsToggledChanged(std::optional<bool> newIsToggled);
	};

	template <typename Handler>
	inline boost::signals2::connection PopupButton::AddUntoggledMaxTravelChangedHandler(Handler &&handler)
	{
		return mInnerWidget->AddValueChangedHandler(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection PopupButton::AddToggledMaxTravelChangedHandler(Handler &&handler)
	{
		return mInnerWidget->AddValueChangedHandler(std::forward<Handler>(handler));
	}
}

#endif

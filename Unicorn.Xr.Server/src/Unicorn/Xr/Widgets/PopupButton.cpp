#define BOOST_BIND_NO_PLACEHOLDERS

#include "PopupButton.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;

PopupButton::PopupButton() :
	PopupButton("Unnamed Popup Button")
{
}

PopupButton::PopupButton(utf8 name) :
	WrapperWidget(move(name)),
	mPopup(unique_ptr<Popup>(new Popup(this))),
	mStyleToggledSwitch(CreateStylePseudoTagSwitch(StylePseudoTag::Untoggled, StylePseudoTag::Toggled))
{
	mIsToggledChangedConnection =
		mInnerWidget->AddValueChangedHandler(bind(&PopupButton::HandleIsToggledChanged, this, _2));

	mStyleToggledSwitch.Set(mInnerWidget->TryGetValue().value_or(false) ? 0b10 : 0b01);
}

Widget *PopupButton::GetFaceWidget() const
{
	return mInnerWidget->GetFaceWidget();
}

void PopupButton::SetFaceWidget(Widget *faceWidget)
{
	mInnerWidget->SetFaceWidget(faceWidget);
}

void PopupButton::SetFaceWidget(unique_ptr<Widget> faceWidget)
{
	mInnerWidget->SetFaceWidget(move(faceWidget));
}

void PopupButton::SetPopupWidget(Widget *popupWidget)
{
	mPopup->AddWidget(popupWidget);
}

void PopupButton::SetPopupWidget(unique_ptr<Widget> popupWidget)
{
	mPopup->AddWidget(move(popupWidget));
}

void PopupButton::HandleRootChanged(Root *oldRoot, Root *newRoot)
{
	if (GetIsToggled())
		mPopup->SetParent(newRoot);
}

void PopupButton::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	mInnerWidget->SetSpecifiedStyle
	(
		StyleBlock
		{
			ColorStyleSpec(newStyle.Colors),
			ModelStyleSpec(newStyle.Model),
			ButtonStyleSpec(newStyle.Buttons)
		}
	);
}

void PopupButton::HandleIsToggledChanged(optional<bool> newIsToggled)
{
	if (newIsToggled.value_or(false))
	{
		if (const auto root = GetRoot())
			mPopup->SetParent(root);

		mStyleToggledSwitch.Set(0b10);
	}
	else
	{
		mPopup->SetParent(nullptr);
		mStyleToggledSwitch.Set(0b01);
	}
}

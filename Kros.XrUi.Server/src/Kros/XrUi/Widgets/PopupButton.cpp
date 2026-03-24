/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#define BOOST_BIND_NO_PLACEHOLDERS

#include "PopupButton.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Kros::Utils::Text;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;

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
	{
		if (oldRoot)
			oldRoot->RemoveChild(mPopup);

		if (newRoot)
			newRoot->AddChildUnowned(mPopup);
	}
}

void PopupButton::HandleIsToggledChanged(optional<bool> newIsToggled)
{
	if (newIsToggled.value_or(false))
	{
		if (const auto root = GetRoot())
			root->AddChildUnowned(mPopup);

		mStyleToggledSwitch.Set(0b10);
	}
	else
	{
		if (const auto root = GetRoot())
			root->RemoveChild(mPopup);

		mStyleToggledSwitch.Set(0b01);
	}
}

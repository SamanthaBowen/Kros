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

#include "ToggleableHoldButton.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;

ToggleableHoldButton::ToggleableHoldButton() :
	ToggleableHoldButton("Toggleable Hold Button")
{
}

ToggleableHoldButton::ToggleableHoldButton(utf8 name) :
	ToggleableHoldButton(move(name), make_shared<StorageSource<bool>>(false))
{
}

ToggleableHoldButton::ToggleableHoldButton(utf8 name, shared_ptr<Source<bool>> source) :
	WrapperFeature(move(name), move(source)),
	mStylePressedSwitch(CreateStylePseudoTagSwitch(StylePseudoTag::Pressed)),
	mStyleToggledSwitch(CreateStylePseudoTagSwitch(StylePseudoTag::Untoggled, StylePseudoTag::Toggled)),
	mIsToggledSource(make_shared<StorageSource<bool>>(false))
{
	SetValue(false);

	mPressedConnection =
		mInnerWidget->AddPressedHandler
		(
			[this]()
			{
				mStylePressedSwitch.Set(true);
				SetValue(true);
			}
		);

	mReleasedConnection =
		mInnerWidget->AddReleasedHandler
		(
			[this]()
			{
				mStylePressedSwitch.Set(false);
				SetValue(false);
			}
		);

	mIsToggledSource.AddValueChangedHandler
	(
		[this](auto o, auto n)
		{
			HandleIsToggledChanged(o, n);
		}
	);
	
	mStylePressedSwitch.Set(false);
	mStyleToggledSwitch.Set(TryGetIsToggled().value_or(false) ? 0b10 : 0b01);
}

Widget *ToggleableHoldButton::GetFaceWidget() const
{
	return mInnerWidget->GetFaceWidget();
}

void ToggleableHoldButton::SetFaceWidget(Widget *faceWidget)
{
	mInnerWidget->SetFaceWidget(faceWidget);
}

void ToggleableHoldButton::SetFaceWidget(shared_ptr<Widget> faceWidget)
{
	mInnerWidget->SetFaceWidget(move(faceWidget));
}

optional<bool> ToggleableHoldButton::TryGetIsToggled() const
{
	return mIsToggledSource.TryGetValue();
}

bool ToggleableHoldButton::GetIsToggled() const
{
	return mIsToggledSource.GetValue();
}

void ToggleableHoldButton::SetIsToggled(bool isToggled)
{
	mIsToggledSource.SetValue(isToggled);
}

shared_ptr<Source<bool>> ToggleableHoldButton::GetIsToggledSource()
{
	return mIsToggledSource.GetInnerSource();
}

void ToggleableHoldButton::SetIsToggledSource(shared_ptr<Source<bool>> source)
{
	mIsToggledSource.SetInnerSource(move(source));
}

void ToggleableHoldButton::HandleIsToggledChanged(optional<bool> oldValue, optional<bool> newValue)
{
	if (newValue.value_or(false))
	{
		// Toggled

		mStyleToggledSwitch.Set(0b10);
	}
	else
	{
		// Untoggled or Noread

		mStyleToggledSwitch.Set(0b01);
	}
}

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

#include "CheckBoxButton.hpp"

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

// TODO: Disable block-move when read-only.
// TODO: Give obvious indication of being block-move disabled when read-only.
// TODO: Super disable when noread and nowrite.
// TODO: Give obvious indication of being super disabled when reading and writing does not work.

CheckBoxButton::CheckBoxButton() :
	CheckBoxButton("Check Box Button")
{
}

CheckBoxButton::CheckBoxButton(shared_ptr<Source<bool>> source) :
	CheckBoxButton("Check Box Button", move(source))
{
}

CheckBoxButton::CheckBoxButton(bool value) :
	CheckBoxButton("Check Box Button", value)
{
}

CheckBoxButton::CheckBoxButton(utf8 name) :
	CheckBoxButton(move(name), false)
{
}

CheckBoxButton::CheckBoxButton(utf8 name, shared_ptr<Source<bool>> source) :
	WrapperFeature(move(name), move(source)),
	mLabel(make_unique<Label>("l", " ")),
	mStylePressedSwitch(CreateStylePseudoTagSwitch(StylePseudoTag::Pressed)),
	mStyleToggledSwitch(CreateStylePseudoTagSwitch(StylePseudoTag::Untoggled, StylePseudoTag::Toggled))
{
	mInnerWidget->SetFaceWidget(mLabel.get());

	/*
		TODO: This should be able to update "toggle" state even if the Source does not provie a value changed event.
		Since if we SetValue, the value has probably changed and can be verified with GetValue.
	*/

	mPressedConnection =
		mInnerWidget->AddPressedHandler
		(
			[this]()
			{
				mStylePressedSwitch.Set(true);
				SetValue(!GetValue());
			}
		);

	mReleasedConnection =
		mInnerWidget->AddReleasedHandler
		(
			[this]()
			{
				mStylePressedSwitch.Set(false);
			}
		);

	mStylePressedSwitch.Set(false);
	mStyleToggledSwitch.Set(TryGetValue().value_or(false) ? 0b10 : 0b01);
}

CheckBoxButton::CheckBoxButton(utf8 name, bool value) :
	CheckBoxButton
	(
		move(name),
		static_pointer_cast<Source<bool>>
		(
			make_shared<StorageSource<bool>>(value)
		)
	)
{
}

void CheckBoxButton::HandleValueChanged(const optional<bool> &oldValue, const optional<bool> &newValue)
{
	if (auto valueOpt = TryGetValue())
	{
		if (*valueOpt)
		{
			// Toggled
			mStyleToggledSwitch.Set(0b10);
			mLabel->SetValue("✓");
		}
		else
		{
			// Untoggled
			mStyleToggledSwitch.Set(0b01);
			mLabel->SetValue(" ");
		}
	}
	else
	{
		// Noread
		mStyleToggledSwitch.Set(0b01);
		mLabel->SetValue(" ");
	}
}

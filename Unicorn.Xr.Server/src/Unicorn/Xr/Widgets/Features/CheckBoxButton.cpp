#include "CheckBoxButton.hpp"

#include "Unicorn/Xr/Sources/ThemeDefaultSource.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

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

			// TODO: Use "✓" instead of "X".
			mLabel->SetValue("X");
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

void CheckBoxButton::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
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

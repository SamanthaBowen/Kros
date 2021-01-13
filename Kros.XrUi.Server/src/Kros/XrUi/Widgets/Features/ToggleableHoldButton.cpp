#include "ToggleableHoldButton.hpp"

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

void ToggleableHoldButton::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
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
